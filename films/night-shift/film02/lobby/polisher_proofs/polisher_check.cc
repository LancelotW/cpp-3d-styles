// Geometry and choreography checks, with no images rendered.
// Build from lobby/
// clang++ -std=c++17 -O3 polisher_proofs/polisher_check.cc geometry.cpp polisher.cpp -o polisher_check && ./polisher_check
#include "../polisher_running.h"
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <array>
using namespace automatic64;
static void check(bool good,const char* issue,double t){
    if(!good){fprintf(stderr,"FAIL at %.5f s, %s\n",t,issue);std::exit(1);}
}
static void near(double a,double b,const char* issue,double t,double eps=1.e-6){
    check(std::abs(a-b)<=eps,issue,t);
}
static void dynamics(){
    constexpr double dt=1./240.;
    Pose previous=pose(0.);
    double high=0,turn=0,slide=0,travel=0;
    int triggers=0;
    for(int k=1;k<=75*240;k++){
        double t=k*dt;Pose p=pose(t);double dx=p.x-previous.x,dz=p.z-previous.z;
        double v=std::hypot(dx,dz)/dt,w=(p.yaw-previous.yaw)/dt;
        double q=.5*(p.yaw+previous.yaw);
        slide=std::max(slide,std::abs((dx*std::cos(q)+dz*std::sin(q))/dt));
        high=std::max(v,high);turn=std::max(turn,std::abs(w));travel+=v*dt;
        if(p.z<=1.450001&&previous.z>1.450001) {
            near(t,triggers==0?20.10:45.75,"sensor line",t);
            triggers++;
        }
        check(std::isfinite(p.x+p.z+p.yaw+p.pitch+p.roll+p.heave+p.spin+p.turret),"invalid transform",t);
        for(double q:{p.brush,p.reach,p.light,entry(t),lift(t)})
            check(q>=-1.e-6&&q<=1.000001,"motor or door excursion",t);
        check(p.z>.8&&p.z<10.04&&std::abs(p.x)<2.10,"trajectory escaped stage",t);
        check(v<1.52&&std::abs(w)<4.55,"path discontinuity",t);
        previous=p;
    }
    check(triggers==2,"sensor count",75);
    for(double t:{9.7,20.4,30.6,46.1,53.9,74.99})near(entry(t),0,"hotel doors closed",t);
    for(double t:{0.,8.025,21.6,29.3,47.65,52.6})near(entry(t),1,"hotel doors open",t);
    for(double t:{62.8,69.45})near(lift(t),0,"lift closed",t);
    for(double t:{64.43,67.7})near(lift(t),1,"lift open",t);
    near(pose(6.05).x,.28,"initial stop x",6.05);
    near(pose(6.05).z,4.1,"initial stop z",6.05);
    near(pose(33.43).x,0.,"slalom centre",33.43);
    near(pose(52.15).z,3.4,"reverse stop",52.15);
    near(pose(52.15).brush,0.,"main motor stopped",52.15);
    near(pose(60.85).yaw,pi64,"resignation about-turn",60.85);
    near(pose(65.50).z,9.0,"elevator sill",65.5);
    near(pose(67.20).yaw,0.,"elevator turn",67.2);
    near(pose(73.25).yaw,pi64*.1,"18 degree decision",73.25);
    near(pose(14.25).light,0,"indicator still dark",14.25);
    near(pose(14.375).light,1,"indicator lit",14.375);
    near(pose(59.04).light,1,"indicator before resignation",59.04);
    near(pose(59.25).light,0,"indicator after resignation",59.25);
    near(pose(74.125).light,0,"indicator before final cue",74.125);
    near(pose(74.208).light,1,"indicator after final cue",74.208);
    near(pose(45.75).reach,1,"full reach",45.75);
    near((pose(59.25).spin-pose(57.5).spin)/(2*pi64),.5,"half-turn",57.55,1.e-5);
    struct Cue{double t,x,z;};
    for(auto c:{Cue{22.4,.28,.475},Cue{28.2,-.59,2.08},Cue{30.15,.422,2.676},Cue{32.25,-.06,3.58}}){
        Pose p=pose(c.t);
        near(p.x+.34*std::sin(p.yaw),c.x,"capture x",c.t);
        near(p.z-.34*std::cos(p.yaw),c.z,"capture z",c.t);
    }
    std::printf("18,000 motion samples, 2 sensor crossings and 4 captures verified.\n"
           "Travel %.2f m, maximum speed %.3f m/s and yaw rate %.3f rad/s, lateral %.3f m/s.\n",travel,high,turn,slide);
}
// Build just the four wheel meshes at every frame of the action. Require
// actual tyre surface within 0.1 mm of the floor near each hub projection.
// This also catches an errant rear pivot or a missing contact shadow.
static void runningGear(){
    Scene s;s.faces.reserve(14000);
    int count=0;
    for(int frame=0;frame<75*24;frame++){
        float t=frame/24.f;Pose p=pose(t);
        int quality=(t<7||(t>=13&&t<17)||t>=70)?2:
            (t<13||(t>=27&&t<34)||(t>=41&&t<47)||(t>=56&&t<64))?1:0;
        s.faces.clear();s.contacts.clear();
        officina::Jig rigid(s,p,false,quality);
        officina::wheels(rigid,p,t);
        std::array<V,4> hubs{};
        std::array<bool,4> hit{};
        int n=0;
        for(auto c:s.contacts)if(c.rx>.10f){
            check(n<4,"duplicate contact",t);
            hubs[n++]=c.p;
        }
        check(n==4,"wheel contact count",t);
        for(const Facet& f:s.faces)if(f.m.texture==LEATHER){
            for(V v:{f.a,f.b,f.c}){
                check(v.y>=-.0001f,"tyre through floor",t);
                if(v.y>.0001f)continue;
                for(int i=0;i<n;i++){
                    float dx=v.x-hubs[i].x,dz=v.z-hubs[i].z;
                    if(dx*dx+dz*dz<.032f*.032f)hit[i]=true;
                }
            }
        }
        for(int i=0;i<n;i++){
            check(hit[i],"tyre clear of floor",t);
            count++;
        }
    }
    std::printf("%d physical wheel contacts verified over 1,800 frames.\n",count);
}
static void mesh(){
    constexpr double cues[]={0.,.125,.5,1.25,1.5,2.3,3.1,4.4,4.65,5.,6.,8.,11.2,13.,13.91,14.32,15.7,
        16.35,17.3,20.1,20.57,21.2,22.4,25.8,26.3,27.5,28.2,29.2,30.15,31.25,32.25,33.3,34.3,
        36.2,38.,40.,41.3,42.,43.1,44.6,45.75,46.3,47.,48.3,49.,51.,52.15,55.2,56.4,57.55,57.7,
        58.1,59.25,59.8,60.85,61.7,63.3,64.,65.5,66.32,66.9,67.2,69.,70.,71.3,72.65,73.25,74.2};
    constexpr const char* shots[]={"polish","visitor","notice","catch","collect","again","reach","gust","resign","escape","passenger"};
    constexpr double ends[]={7,13,17,27,34,41,47,56,64,70,75};
    Scene s;s.width=1998;s.height=1080;s.faces.reserve(184000);
    int index=0,peak=0,minCount=500000;float low=10.f,high=-10.f;
    for(double t:cues){
        while(ends[index]<=t)index++;
        auto p=pose(t);s.eye={p.x+.83,.26,p.z-.43};s.shot=shots[index];
        s.faces.clear();s.contacts.clear();
        polisher(s,t);
        peak=std::max((int)s.faces.size(),peak);minCount=std::min((int)s.faces.size(),minCount);
        check(!s.contacts.empty()&&!s.faces.empty(),"empty mesh",t);
        for(const auto& f:s.faces){
            for(V v:{f.a,f.b,f.c}){
                check(std::isfinite(v.x+v.y+v.z),"nonfinite vertex",t);
                check(std::hypot(v.x-p.x,v.z-p.z)<.57,"detached part",t);
                low=std::min(low,v.y);high=std::max(high,v.y);
                check(v.y>-.00012f&&v.y<.525f,"vertical clearance",t);
            }
            for(V v:{f.na,f.nb,f.nc})check(std::abs(dot(v,v)-1)<.008f,"bad normal",t);
        }
    }
    std::printf("%zu mesh probes. %d to %d triangles, vertical range %.6f to %.4f m.\n",
        std::size(cues),minCount,peak,low,high);
}
int main(){dynamics();runningGear();mesh();}
