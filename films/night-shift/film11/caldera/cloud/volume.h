#pragma once
#include "air.h"
#include "mesh.h"
#include "scoria.h"

namespace vesuvio {
#include "gust.h"
struct Fog:Grid{
    Outrider along;
    const Day& day;
    V eye;
    float time,front;
    bool draft,empty,trial;
    vector<vec> velocity;
    Fog(const Day& d,const Stage& g):Grid(248,72,104,V(-517,-5,-116),V(5.87f,4.47f,4.2f)),along(g,d),day(d),
        eye(0),time(d.time-71),front(origin(d.time)),draft(g.w<1152),empty(getenv("CALDERA_DRY")),trial(getenv("CALDERA_A")){
        if(d.shot!=SURGE){empty=true;return;}
        base.z+=front;
        eye=(swath(d.cam.p)-base)*inv;
        if(empty)return;
        Timer clock;
        if(trial)field();else current();
        if(!trial)gully();clock.mark("shear");
        shadows(un(trial?V(-.88f,.74f,.404f):V(-.77f,.42f,.61f)));clock.mark("self-shadow");
        light(g);clock.mark("medium");
    }
    void current(){
        static Packed file(ASH_FILE);
        vector<vec> a,b;
        int step=std::clamp(int(time/Domain::interval),0,Domain::nsteps-2);
        file.read(a,step);file.read(b,step+1);
        float t=sat(time/Domain::interval-step);
        velocity.resize(plane*ny);
        for(int y=0;y<ny;y++)for(int z=0;z<nz;z++){
            for(int x=0;x<nx;x++){
                int k=ix(x,y,z);
                vec before=a[k],after=b[k];
                if(before.w+after.w<.0001f)continue;
                float qa=before.w>0?1-t:0,qb=after.w>0?t:0;
                float weight=qa+qb;
                if(weight<=.0001f)continue;
                V vel=v3((before*qa+after*qb)*(1.f/weight));
                V d=vel*inv*Domain::interval;
                V p(x,y,z);
                float m=before.w;
                if(t>.0001f){
                    float from=Domain::field(a.data(),Domain::clamp(p-d*t)).w;
                    float into=Domain::field(b.data(),Domain::clamp(p+d*(1.f-t))).w;
                    m=mix(from,into,t);
                }
                if(m<.00002f)continue;
                V pos=at(x,y,z);pos.z-=front;
                float rust=sat(.77f*ss(120,7,pos.y)+.49f*ss(.12f,.66f,m));
                float dye=sat(m*1.01f);
                float seam=ss(0,7.f,x)*ss(nx-1.f,nx-6.f,x)*ss(0,5.f,z)*ss(ny-1.f,ny-9.f,y);
                float tau=.186f*m*(.509f+ss(.0001f,.054f,m)*.491f);
                dust[k]=vec{rust,dye,sat(.019f*abs(vel.y)+.29f*ss(44.f,1.f,pos.y)),tau*seam};
                velocity[k]=v4(vel,m);
            }
        }
    }
    // Column collapse feeds the front unevenly along convergent gullies.
    // Lift and deform the transported volume before solving for occlusion.
    // The bed follows the real grade of the bluff including its drop to sea.
    void gully(){
        auto t=std::move(velocity);
        velocity.assign(t.size(),vec{});
        auto& e=eddy();
        for(int z=0;z<nz;z++)for(int x=0;x<nx;x++){
            V b=at(x,0,z); V p=world(b);
            float u=b.x,w=b.z-front,hg=land(p.x,p.z);
            float shelf=(.624f+1.113f*ss(489,13,u+time*8))+
                .20f*sinf(.0181f*u+time*.44f)+.156f*sinf(.0065f*u-time*.93f);
            float surf=ss(12,4,p.z);
            float curve=7.9f*sinf(.0253f*u+.481f*time)+6.4f*sinf(.014f*u-1.2f*time);
            float fingers=17.f*sinf(.0394f*u+.28f*time)+10.f*cosf(.126f*u-.96f*time)+9.f*sinf(.017f*u-.91f*time);
            float chute=33.f*ss(13,-68,w)*ss(41,2,hg);
            for(int y=0;y<ny;y++){
                int k=ix(x,y,z);
                float H=base.y+y*delta.y;
                float h=H-hg;
                dust[k]=vec{};
                if(h< -9)continue;
                float top=ss(9,99,h),baseFlow=ss(41.f,1.f,h);
                // The standing eddies at the lip have a shallow upstream
                // cusp, then tilt into the fast ground current.
                V seed(u+time*7.41f,h-time*12.33f,w-8.51f*time);
                vec suction=e.sample(seed*V(.0091f,.0093f,.0144f));
                float shift=mix(fingers*.42f,curve,top)+channel(u,time)*(.16f+.487f*ss(95,6,h));
                float loft=max(.31f,1.f+(shelf-1.f)*top);
                float spray=7.4f*baseFlow*surf;
                V loc(u+.348f*h+12.1f*suction.x*top,
                      hg+h/loft+(1.2f+9.7f*top)*suction.z+spray-3.1f*top*curve*.42f,
                      w+shift+18.f*top*suction.w+(3.51f+8.1f*top)*suction.y+chute*.44f*baseFlow
                      -.159f*max(0.f,h));
                V q=(loc-Domain::margin)*inv;
                if(q.x<0||q.x>=nx-1||q.z<=0||q.z>=nz-1||q.y<-.06f||q.y>=ny-1)continue;
                q.y=max(0.f,q.y);
                vec v=Domain::field(t.data(),q);
                V yr=v3(v);
                // Torn-out loess in a low, broken precursor. Water and
                // pockets of paving accelerate it in separate filaments.
                float detached=ss(31,4,h)*ss(-84.f,-38.f,w-shift-2.7f*suction.x);
                float sheet=.0101f*detached*ss(.27f,.72f,suction.z+.61f*suction.w+.32f);
                float m=v.w;
                if(m+sheet<.00012f)continue;
                float rust=sat(.908f*ss(120,7,h)+.49f*ss(.1f,.63f,m));
                float seam=ss(0,6.f,x)*ss(nx-1.f,nx-5.f,x)*ss(0,5.f,z)*ss(ny-1.f,ny-9.f,y)*ss(-7,-.37f,h);
                float wind=sat(.024f*abs(yr.y)+.37f*ss(46,4,h));
                float tau=(.413f*m*(.17f+.843f*ss(.031f,.171f,m))+sheet*.43f)*seam;
                dust[k]=vec{rust,m,wind,tau};
                velocity[k]=vec{v.x,v.y*loft,v.z,m};
            }
        }
    }
    void field(){
        auto& e=eddy();
        for(int z=0;z<nz;z++)for(int x=0;x<nx;x++){
            V bp=at(x,0,z);
            V wr=world(bp);
            float u=bp.x,w=bp.z-front;
            float terrain=land(wr.x,wr.z),skirt=shear(u,time);
            float rumple=1.3f*(fb(u*.0071f+time*.063f,w*.0064f,123)-.5f);
            float loft=175.f+93.f*sinf(u*.0113f-.41f-.48f*time)+54.f*sinf(u*.00631f+.41f*time+2.751f)+105.f*rumple;
            float boom=ss(122.f,262.f,loft),wide=(54.f+123.f*boom);
            for(int y=0;y<ny;y++){
                int k=ix(x,y,z);
                float h=delta.y*y+base.y-terrain;
                if(h< -5.f||h>loft+118.f)continue;
                V q(u+6.f*time,h-16.f*time,w-8.f*time);
                vec twist=e.sample(q*V(.0103f,.0148f,.012f));
                V uw=v3(twist);
                V r=q+uw*10.f;
                vec t=e.sample(r*.039f);
                float skin=twist.x*14+twist.y*10+t.y*6.1f+twist.z*7;
                float cap=loft+twist.y*19+twist.w*30+t.x*8.f;
                float shearUp=ss(-1.f,116.f,h);
                float slope=.59f*h+.0036f*sq(max(0.f,h-126.f));
                float toe=skirt+skin*mix(.42f,1.f,shearUp)+rumple*62.f;
                float cutoff=w-slope-toe+wide*.34f*ss(44.f,98.f,h)+49.f*rumple;
                float head=ss(-18.f,28.f,cutoff)*ss(cap+8,cap-11,h);
                float smoke=ss(-75.f,22.f,cutoff+2*skin)*ss(cap+50,cap-14,h);
                float husk=h+4*t.z+7*twist.y;
                float run=ss(-46.f,13.f,w-skirt+twist.y*5.f+skin*.26f)*ss(20,5,husk);
                float middle=ss(-25.f,14.f,w-toe+4.f)*ss(68,21,husk);
                float mixin=sat(.49f+.26f*twist.z+.221f*t.z+.12f*t.w);
                float density=(.064f*head+.003f*smoke+.025f*run+.086f*middle)*(.14f+1.81f*mixin*mixin);
                float border=ss(0.f,5.1f,x)*ss(nx-1.f,nx-7.f,x)*ss(ny-1.f,ny-9.f,y)*ss(-6.f,-.45f,h);
                float rust=sat(.09f+.28f*twist.w+.91f*ss(63,4,h)+.18f*t.y);
                dust[k]=vec{rust,mixin,run,density*border};
            }
        }
    }
    void light(const Stage& g){
        vector<float> roll(plane*ny);
        V line=un(V(.714f,.46f,-.531f));
        V d=line*inv*(delta.y/line.y);
        for(int y=ny-1;y>=0;y--)for(int z=0;z<nz;z++)for(int x=0;x<nx;x++){
            int k=ix(x,y,z);
            float low=y+1==ny?0.f:bilinear(roll,x+d.x,y+1,z+d.z);
            roll[k]=low+dust[k].w*delta.y/line.y;
        }
        vector<float> point(plane*ny);
        for(auto l:g.lights){
            V b=(swath(l.p)-base)*inv;
            if(b.z< -2||b.z>=nz+2)continue;
            for(int j=max(0,int(b.y)-2);j<=min(ny-1,int(b.y)+2);j++)
            for(int k=max(0,int(b.z)-2);k<=min(nz-1,int(b.z)+2);k++)
            for(int i=max(0,int(b.x)-2);i<=min(nx-1,int(b.x)+2);i++){
                float d=len2((V(i,j,k)-b)*delta);
                point[ix(i,j,k)]+=.078f*l.c.x*max(0.f,1.f-.0073f*d)/(1.f+.136f*d);
            }
        }
        V pos1(117,151,39),pos2(37,62,21);
        V key=V(.126f,.152f,.191f);
        for(int y=0;y<ny;y++)for(int z=0;z<nz;z++)for(int x=0;x<nx;x++){
            int k=ix(x,y,z);vec a=dust[k];
            if(a.w<.000001f){dust[k]=vec{};continue;}
            V pos=at(x,y,z);pos.z-=front;
            float tau=max(.0f,direct[k]-.5f*a.w*delta.y);
            float through=expf(-tau*.97f);
            float bowl=1.f/(1.f+.45f*up[k]);
            float haze=sat(.25f+.7f*a.y);
            float ember=sat(a.x*.96f+.35f*(1.f-bowl));
            V ore=mix(V(.74f,.834f,1.f),V(1.12f,.775f,.484f),ember);
            V shaft=pos-pos1;shaft.x-=.46f*shaft.y;
            V flick=pos-pos2;flick.y+=.412f*flick.x;
            float glint=(day.flash*1.53f)/sq(1.f+len2(shaft*V(.0061f,.0133f,.009f)))
                +day.second*1.57f/sq(1.f+len2(flick*V(.0106f,.0187f,.0143f)));
            V imbue=V(.275f,.338f,.474f)*(glint*(.29f+.5f*through+.95f*bowl));
            V src=V(.0091f,.0083f,.008f)+key*(.773f*through+.259f*bowl+.155f*a.z*.37f)+imbue;
            src*=ore*(1.083f-.302f*haze);
            if(!trial){
                // The infalling curtain extinguishes the moonlight in
                // broad lanes. One colder slit breaks against the loose
                // leading skin. The reflected key from seawards penetrates
                // farther into the lower suspended grit.
                V vein(pos.x+.61f*pos.z+5.21f*time,pos.y-.36f*pos.z-9.7f*time,pos.z);
                vec k0=eddy().sample(vein*V(.0069f,.0097f,.0071f));
                float gap=ss(-.426f,1.2f,.546f*k0.x+.65f*k0.w+.289f*k0.z);
                float open=ss(-.11f,1.02f,k0.z+.34f*k0.x+.166f*k0.y);
                float graze=ss(.721f,.054f,a.y);
                float flank=expf(-.834f*max(0.f,roll[k]-a.w*4.f));
                float cap=expf(-.814f*tau);
                float ceiling=1.f/(1.f+.776f*up[k]);
                float under=ss(127.f,12.f,pos.y);
                float hollow=.21f+.77f*gap;
                V rim=mix(V(.242f,.306f,.405f),V(.208f,.137f,.092f),.805f*a.x);
                V clay=mix(V(.003f,.0046f,.0068f),V(.0053f,.0036f,.0027f),a.x);
                V lee=mix(V(.048f,.069f,.089f),V(.091f,.059f,.038f),a.x);
                src=clay*(.801f+.561f*a.z+.334f*hollow);
                float fringe=ss(38.f,105.f,pos.y)*(.27f+.73f*open);
                src+=rim*(hollow*(.781f*cap+.128f*ceiling)+.094f*ceiling+.087f*cap);
                src+=V(.199f,.248f,.287f)*fringe*(.48f*ceiling+.16f*cap);
                src+=lee*(.874f*flank+.047f*graze)*(.497f+.883f*open)*(.717f+.316f*under);
                src+=V(.027f,.019f,.016f)*(.228f+open)*sq(graze)*under;
                src+=V(.273f,.32f,.433f)*glint*(.101f+.51f*through+.69f*bowl+.143f*flank)*(.42f+1.16f*open);
            }
            src+=V(1.33f,.465f,.112f)*point[k];
            dust[k]=v4(src*a.w,a.w);
        }
    }
    float shadow(V)const{return 1.f;}
    float crush(V p)const{
        float over=swath(p).z-front;
        float near=sat((over+143.f)*.007f);
        if(near<=0)return 1.f;
        return 1.f-.37f*sm(near);
    }
    float clear(V p)const{return ss(7.f,-27.f,swath(p).z-front)*along.clear(p);}
    V reflected(const Camera&,V dir,V outside)const{
        if(empty)return outside;
        float cue=ss(.13f,.81f,dot(dir,upflow));
        return mix(outside,V(.026f,.027f,.032f),cue*.76f);
    }
    vec ray(V dir,float depth,int x,int y)const{
        if(empty)return vec{0,0,0,1};
        V delta=swath(dir)*inv;
        float start=0,end=depth;
        bool big=window(eye,delta,start,end);
        float jitter=.081f*fr(.5385f*x+.553f*y)+.919f*h(x,y,11382);
        if(!big){
            vec low=along.integrate(dir,depth,jitter);
            return low;
        }
        float covered=FAR,weighted=0;
        V integrated=0;
        float trans=1.f;
        float ds=draft?4.12f:3.16f;
        float finish=ss(78.774f,79.67f,day.time);
        for(float t=start;t<end&&trans>.0085f;t+=ds){
            float step=min(ds,end-t);
            V pos=eye+delta*(t+step*(.281f+.438f*jitter));
            vec m=sample(pos);
            if(!trial){
                if(m.w<=.000003f)continue;
                int a=pos.x,b=pos.y,c=pos.z;
                vec k=eight(velocity.data()+ix(a,b,c),nx,plane,pos.x-a,pos.z-c,pos.y-b);
                V p=pos*Grid::delta+Domain::margin;
                V v=v3(k);
                float cycle=fr(time*1.49f),other=fr(cycle+.5f);
                float q=ss(0,1,abs(cycle*2-1));
                vec curl=blend(eddy().field((p-v*((cycle-.5f)*.533f))*.065f),
                               eddy().field((p-v*((other-.5f)*.533f))*.065f),q);
                V adv=p-v*((cycle-.5f)*.38f);
                V pace=V(1.17f,1.816f,.766f);
                auto m0=grit().at((adv+v3(curl)*1.473f)*pace);
                auto m1=grit().at((p-v*((other-.5f)*.38f)+v3(curl)*1.473f)*pace);
                auto gritSample=blend(m0,m1,q);
                V grain=v3(curl)*.516f+V(.08f,.18f,.413f)*(gritSample.x-.96f);
                vec warped=sample(Domain::clamp(pos+grain));
                float lift=sat(.583f+.249f*curl.w);
                m=blend(m,warped,.972f);
                m*=(.057f+1.157f*gritSample.x)*(.174f+1.74f*lift*lift);
                float shine=max(.11f,.298f+.692f*gritSample.y)*(.561f+.808f*lift);
                // Light details flare only on broken, shallow folds. The
                // same grain becomes a soft extinction in the dark mass.
                float details=.186f+.808f*ss(.012f,.107f,luma(v3(m))/max(m.w,.0000001f));
                m.xyz*=1.f+details*(shine-1.f);
            }
            if(m.w<.000001f)continue;
            float thick=m.w*step;
            float enter=1.f/(1.f+thick*(1.f+thick*.56f));
            float weight=trans*(1.f-enter);
            integrated+=v3(m)*(weight/m.w);
            weighted+=weight*t;
            if(trans>.35f&&trans*enter<=.35f)covered=t;
            trans*=enter;
        }
        float scatter=ss(18.f,781.f,weighted/max(.01f,1-trans));
        V steel=day.aerial*(.523f+.51f*day.flash+.39f*day.second);
        integrated=mix(integrated,steel*(1.f-trans),scatter*.29f);
        vec low=along.integrate(dir,min(depth,covered),jitter);
        vec result=v4(integrated*low.w+v3(low),trans*low.w);
        if(finish>.0001f){
            V path=dir*12.f+V(6.2f,3.5f,23.f)*(time-8.21f);
            vec peel=eddy().sample(path*.126f);
            float current=sat(.49f+.174f*peel.x+.129f*peel.y-.046f*peel.z);
            result.xyz=blend(result.xyz,v4(V(.0111f,.0078f,.0064f)*(.41f+.823f*current)).xyz,finish*.891f);
            result.w*=1.f-.84f*finish;
        }
        return result;
    }
    void resolve(Frame& f,const Mask& limits)const{if(!empty)transport(*this,f,limits,1036);}
};
}
