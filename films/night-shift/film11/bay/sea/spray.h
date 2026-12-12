#pragma once
#include "wakes.h"

namespace littoral {

// Ballistic fragments of a breaking lip. Each particle is identified by
// a world-space event and a time of birth. Drawing a later plate first
// therefore gives exactly the same spray as a continuous camera pass.
struct Spray {
    const Stage&g;
    const Weather&weather;
    Frame&f;
    const Field&sea;
    V eyeSpeed;
    float t;
    Spray(const Stage&g,const Weather&w,Frame&f,const Field&s):
        g(g),weather(w),f(f),sea(s),t(g.s){
        if(g.shot==COAST)eyeSpeed=V(2.136f,0,3.52f);
        if(g.shot==RUN)eyeSpeed=V(3.646f,0,-.38f+.51f*cosf(g.t*PI));
    }
    inline void drop(V p,V vel,float radius,float weight,float phase){
        if(weight<=.0001f)return;
        const auto&cam=g.cam;
        V center=cam.project(p);
        if(center.z<.91f||center.z>88.f||center.x< -10||center.x>f.w+10||
                center.y< -10||center.y>f.h+10)return;
        float r=.613f*radius*cam.F/center.z;
        if(r<.094f)return;
        V next=cam.project(p+(vel-eyeSpeed)*.0083f);
        float dx=next.x-center.x,dy=next.y-center.y;
        float length=sqrtf(dx*dx+dy*dy);
        float aa=.62f;
        float dx1=abs(dx)+r+aa,dy1=abs(dy)+r+aa;
        int i0=max(0,int(floorf(center.x-dx1))),i1=min(f.w-1,int(center.x+dx1));
        int j0=max(0,int(floorf(center.y-dy1))),j1=min(f.h-1,int(center.y+dy1));
        if(i1<i0||j1<j0)return;
        float inv=1/max(.00001f,dx*dx+dy*dy);
        float gain=min(1.f,1.57f*r)*weight*min(1.f,(1.43f*r+.27f)/(.43f+length));
        gain*=.56f+.41f*sunshine(p,Y);
        float speck=q8(sat(.5f+.5f*sinf(phase*54.993f+4.31f*t)));
        V c=weather.ambient*V(.91f,1.04f,1.16f)+
            weather.direct*((.167f+.228f*phase)+.73f*speck);
        for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
            float depth=f.z(i,j);
            if(center.z>depth+.021f)continue;
            float x=i+.5f-center.x,y=j+.5f-center.y;
            float l=clip((x*dx+y*dy)*inv,-1.f,1.f);
            float a=sqrtf(sq(x-l*dx)+sq(y-l*dy));
            float b=ss(r+aa,r-aa,a)*gain*(1.f-.167f*l*l);
            if(b<.003f)continue;
            f.color(i,j)=mix(f.color(i,j),c,min(.97f,b));
            if(b>.36f)f.z(i,j)=min(depth,center.z);
        }
    }
    void bow(const Keel&b){
        if(b.speed<.896f||len2(b.p-g.cam.p)>sq(80.f))return;
        float wind=sea.wind;
        for(int side:{-1,1}){
            float Hz=b.rig==LENS?82.f:b.id==20?46.f:31.f;
            int tick=int(floorf(t*Hz));
            for(int n=tick-int(Hz*.61f)-1;n<=tick;n++){
                RNG rng(key(n,side,b.id*1471));
                float born=(n+rng())/Hz,age=t-born;
                if(age<-.001f||age>.61f)continue;
                float where=rng(.55f,.924f);
                float wave=.53f+.47f*sinf(2.68f*born+.77f*b.id+side*.463f);
                float oomph=ss(.56f,3.21f,b.speed)*(.51f+.603f*wave);
                float amount=.374f+.317f*wave;
                V start=b.to((.806f*b.beam(where)+.105f)*side,.0f,b.L*.469f*where)-
                        b.course*(age*b.speed);
                start.y=largeWave(start.x,start.z,born,wind).y+.049f+.056f*wave;
                if(!g.visible(start,1.6f))continue;
                float run=rng(.19f,.69f)*b.speed;
                float up=rng(.53f,2.07f)*oomph;
                float away=rng(.61f,1.68f);
                int count=5+rng.i(11);
                for(int i=0;i<count;i++){
                    float v=up*rng(.54f,1.34f);
                    V vel=b.course*(run+rng(-.28f,.28f))+
                        b.right*(side*away*rng(.52f,1.32f))+Y*v;
                    V point=start+vel*age-Y*(4.905f*age*age)+
                        b.course*rng(-.059f,.051f)+b.right*rng(-.049f,.064f);
                    float alpha=amount*ss(.61f,.32f,age)*ss(-.043f,.092f,point.y);
                    float d=rng(.0037f,.0185f)*(.74f+.41f*wind);
                    drop(point,vel-Y*(9.81f*age),d,alpha*rng(.39f,.93f),rng());
                }
            }
        }
    }
    void oars(const Keel&b){
        if(b.id!=20)return;
        for(int side:{-1,1})for(int j=0;j<3;j++){
            float beat=oarBeat(t,j,side);
            for(int k=0;k<2;k++){
                float dt=k?.641f:.029f;
                int cycle=int(floorf(beat-dt/1.25f));
                float since=(beat-cycle)*1.25f-dt;
                if(since>.672f)continue;
                Stroke oar(b,t-since,j,side);
                V pivot=b.to(oar.blade)-b.course*(since*b.speed);
                pivot.y=largeWave(pivot.x,pivot.z,t-since,sea.wind).y+.047f;
                RNG rng(key(j,side,cycle+9147*k));
                V trailing=b.course*(k?.61f:-.86f);
                for(int i=0;i<161;i++){
                    float lag=rng()*(k?.122f:.087f);
                    float age=since-lag;
                    float lobe=rng();
                    float vertical=(.27f+1.917f*lobe)*(k?1.22f:.83f);
                    V velocity=trailing*(.863f+.53f*rng())+Y*vertical+
                      b.right*(side*(rng()-.267f)*1.67f);
                    V p=pivot+velocity*age-Y*(4.905f*age*age)+
                         b.course*rng(-.108f,.118f)+b.right*(side*rng(-.183f,.068f));
                    float radius=rng(.0051f,.024f)*(1.f-.416f*lobe);
                    float strength=ss(-.002f,.021f,age)*ss(.573f,.361f,age)*ss(-.047f,.066f,p.y);
                    drop(p,velocity-Y*9.81f*age,radius,strength*.847f,rng());
                }
            }
        }
    }
    void surf(){
        if(g.shot!=RUN)return;
        // Breaker crowns are fed by local shoaling events. Release little
        // groups rather than a veil of noise over the foreshore.
        int ageKey=int(t*12);
        float startX=g.cam.p.x;
        for(int tick=ageKey-5;tick<=ageKey;tick++){
            for(int i=int(startX*4)-9;i<int(startX*4)+200;i++){
                RNG rng(key(i,tick,8651));
                float birth=(tick+rng())/12.f,age=t-birth;if(age<0)continue;
                float x=(i+rng())*.25f;
                float z=rng(-3.67f,.02f);
                float h=beach(x,z),k=5.9f*h;
                float wave=.941f*k+.074f*x-2.177f*birth+
                    .67f*sinf(.17f*x+.41f*birth)+.26f*sinf(.56f*x-.45f*birth);
                float lip=ss(.188f,.997f,cosf(wave));
                if(lip<.35f||k>-.42f||!g.visible({x,0,z},.87f))continue;
                float y=largeWave(x,z,birth,sea.wind).y*.71f+.25f*lip;
                float up=rng(.32f,1.83f)*lip;
                for(int j=0;j<9;j++){
                    V v(rng(-.73f,.73f),up*rng(.47f,1.27f),rng(.17f,1.62f));
                    V point=V(x+rng(-.116f,.116f),y,z+rng(-.054f,.054f))+
                             v*age-Y*(4.905f*age*age);
                    float alpha=ss(.39f,.138f,age)*lip*.72f;
                    drop(point,v-Y*(9.81f*age),rng(.0039f,.016f),alpha,rng());
                }
            }
        }
    }
    void scatter(const Fleet&fleet){
        if(g.shot!=COAST&&g.shot!=RUN)return;
        for(auto&b:fleet.ships){bow(b);oars(b);}
        surf();
    }
};
}
