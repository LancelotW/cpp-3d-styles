#include "../forest/forest.hpp"
#include "pond.hpp"
#include "../director.hpp"
#include <cstdio>
#include <map>
#include <set>
#include <ctime>
namespace stage {
struct Range { V lo=V(1000),hi=V(-1000);int n=0; };
struct Inspect {
    std::array<Range,32> extent;
    int triangles=0,bad=0;
    void vertex(int type,V p) {
        for(int k=0;k<3;k++){
            if(!std::isfinite(p[k]))bad++;
            extent[type].lo[k]=std::min(extent[type].lo[k],p[k]);
            extent[type].hi[k]=std::max(extent[type].hi[k],p[k]);
        }
        extent[type].n++;
    }
    void run(float t){
        Scene s;s.time=t;s.shot=t<63?"visitor":"jump";s.h=880;s.w=2112;s.cam.p=pond::hero(t)+V(0,.1f,-.4f);s.cam.focal=1440;
        s.renderData=this;
        s.submit=[](Scene& s,const Tri& tri){
            auto& p=*(Inspect*)s.renderData;
            int region=tri.m.tag%pond::TAG;
            p.vertex(region,tri.a);p.vertex(region,tri.b);p.vertex(region,tri.c);
            p.triangles++;
        };
        pond::build(s);
        using namespace pond;
        Life a=occupants[0];
        float maxError=0;
        for(int i=0;i<(int)skinBinding.triangles.size();i+=67){
            auto f=skinBinding.triangles[i];
            V p=(skinBinding.current[f.a]+skinBinding.current[f.b]+skinBinding.current[f.c])/3.f;
            V rest=(skinBinding.neutral[f.a]+skinBinding.neutral[f.b]+skinBinding.neutral[f.c])/3.f;
            V uv=skinBinding.at((i+Registration::PartOffset)*TAG,p,false);
            maxError=std::max(maxError,len(uv-rest));
        }
        printf("%6.3f    %-7d  %d    %5.2f   %5.1f    %5.2f   %5.2f   %5.2f    %5.2f     %5.3f\n", t,triangles,bad,a.p.y*1000,a.pitch*57.3,
               extent[Hide].lo.y*1000,extent[Arm].lo.y*1000,extent[Leg].lo.y*1000,extent[Toe].lo.y*1000,maxError);
    }
};
// Margin in delivery pixels. Check every sampled shutter centre without
// executing the lighting or producing any film frames.
struct RegistrationTest {
    float left=1e8f,top=1e8f,right=1e8f,bottom=1e8f;
    int high=0,low=0;
    void study(int shot,int frames){
        using namespace pond;
        Scene s;s.w=2112;s.h=880;s.renderData=this;
        s.submit=[](Scene& s,const Tri& tri){
            auto& test=*static_cast<RegistrationTest*>(s.renderData);
            for(V v:{tri.a,tri.b,tri.c}){
                V q=s.cam.project(v);
                if(!std::isfinite(q.x)||!std::isfinite(q.y)||q.z<.001f){fprintf(stderr,"Invalid projection at %.4f\n",s.time);std::abort();}
                test.left=std::min(test.left,q.x);test.right=std::min(test.right,s.w-q.x);
                if(q.y<test.top){test.top=q.y;test.high=int(s.t*24+.5f);}
                if(s.h-q.y<test.bottom){test.bottom=s.h-q.y;test.low=int(s.t*24+.5f);}
            }
        };
        float duration=director::cuts[shot].end-director::cuts[shot].at;
        for(int f=0;f<frames;f++){
            director::block(s,shot,f,duration*24);
            Life a=shot==16?procession::animate(procession::flock().all[0],1,s.time):score(s.time);
            Sculpt sc{s,a,a.identity,0};body::sculpt(sc);limbs::sculpt(sc);
            s.contacts.clear();
        }
        printf("%s, %d poses, margin left %.1f, right %.1f, top %.1f f%d, bottom %.1f f%d\n",
          director::cuts[shot].shot,frames,left,right,top,high,bottom,low);
    }
};
void traffic(){
    using namespace pond::procession;
    auto start=clock();
    auto& group=flock().all;
    fprintf(stderr,"Cohort %d generated in %.3fs\n",(int)group.size(),double(clock()-start)/CLOCKS_PER_SEC);
    int overlap=0;
    int beats=0,over=0,riders=0,sours=0,pipe=0;
    float gap=100;
    for(auto& v:group) {
        riders+=v.pair;
        if(v.seed>=311850u && v.seed<312430u)++pipe;
        for(int i=1;i<v.count;i++) {
            ++beats;
            float clear=v.action[i].start-v.action[i-1].start-v.action[i-1].duration;
            if(clear<0)over++;
            if(clear<.12f)sours++;
            gap=std::min(gap,clear);
        }
    }
    printf("%zu tracks, %d riders, %d adjacent movements checked, %.4fs shortest rest, %d overlaps, %d rests under .12s\n",group.size(),riders,beats,gap,over,sours);
    printf("%d from culvert\n",pipe);
    float lowest=100;
    for(int j=0;j<=432;j++){
        float t=74.f+j/24.f;
        std::vector<pond::Life> crowd;
        int N=0,leap=0,walk=0;
        for(int k=0;k<(int)group.size();k++){
            auto a=animate(group[k],k+1,t);
            if(std::abs(a.p.x)>4.5f)continue;
            N++;leap+=a.air>.28f;walk+=a.walk>.22f;crowd.push_back(a);
        }
        if(j%24==0)printf("%5.2f: %4d on the road, %3d leaping %3d ambling\n", t,N,leap,walk);
        for(int k=0;k<(int)crowd.size();k++)for(int i=k+1;i<(int)crowd.size();i++){
            auto& a=crowd[k];auto& b=crowd[i];
            V d=a.p-b.p;if(std::abs(d.x)>.36f||std::abs(d.z)>.36f)continue;
            float sep=len(d)/(a.size+b.size);if(sep<.057f)++overlap;lowest=std::min(lowest,sep);
        }
    }
    printf("Minimum 3D centre distance per summed scale %.6f, contacts < .057 × summed scale %d\n",lowest,overlap);
}
}
int main(){
    printf("times     triangles errors  height pitch   belly     arm    leg    digits  delta\n");
    for(float t: {58.3f,59.23f,60.7f,61.57f,62.3f,63.5f,64.77f,64.98f,65.035f,65.084f,65.1f,65.125f,65.15f,65.23f,65.34f,65.41f,65.46f,65.48f,65.52f,65.57f,65.68f,66.32f,67.19f,67.25f,67.53f,67.61f,69.93f}){
        stage::Inspect i;i.run(t);
    }
    stage::traffic();
    stage::RegistrationTest{}.study(13,120);
    stage::RegistrationTest{}.study(14,168);
    stage::RegistrationTest{}.study(16,52);
}
