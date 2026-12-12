#pragma once
#include "floor.h"
namespace coast {
inline V foundation(float x,float z,float rise=0){return V(x,ground(x,z)+rise,z);}
inline V strata(V p){return foundation(p.x,p.z,p.y);}
inline V limestone(float a,float b){
    if(a<.061f)return mix(rgb(46,27,19),rgb(113,75,49),b);
    if(a<.129f)return mix(rgb(67,48,38),rgb(147,131,106),b);
    if(a<.176f)return mix(rgb(111,58,34),rgb(211,99,50),b);
    if(a<.212f)return mix(rgb(98,49,52),rgb(214,139,111),b);
    if(a<.252f)return mix(rgb(82,74,45),rgb(154,144,101),b);
    if(a<.534f)return mix(rgb(141,91,55),rgb(245,199,155),b);
    if(a<.733f)return mix(rgb(162,140,110),rgb(227,201,168),b);
    return mix(rgb(215,193,162),rgb(255,254,223),b);
}
inline void marl(Texel&t){
    V p=t.p;
    float x=(p.x+.69f*p.y)*11.64f,z=(p.z-.428f*p.y)*12.39f;
    float imp=noise(x,z,t.m.seed);
    float flat=noise(x*3.17f+3.45f,z*3.28f,t.m.seed+5);
    float quartz=noise(x*7.11f,z*6.47f,953);
    float scale=ss(.031f,.008f,t.pixel);
    float strand=sinf(z*3.1f+1.78f*x+.47f*flat+2.26f*imp);
    t.c*=.84f+.298f*imp+.21f*(flat-.5f)*scale+.091f*strand;
    t.n=un(t.n+V(flat-.48f,quartz-.5f,imp-.5f)*(.137f+.129f*scale));
    t.m.rough-=.177f*ss(.76f,.91f,quartz);
}
// Fractured mineral grains. Shapes are generated from addresses on the beach,
// so a slow lens move reveals new crystal faces but never re-rolls their colour.
inline void grain(Stage&g,V p,V u,float width,float depth,float height,M m,RNG&rand,int n,bool chip){
    V v=cross(u,Y);
    float bevel=rand(.37f,.69f),dihedral=rand(-.28f,.27f);
    V zenith=p+Y*(.96f*height)+u*(width*rand(-.35f,.29f))+v*(depth*rand(-.25f,.25f));
    V ZN=un(Y+u*dihedral+v*rand(-.09f,.23f));
    PN A[9],B[9];
    float edge=rand(.23f,.49f),squash=rand(.17f,.49f);
    for(int i=0;i<n;i++){
        float s=TAU*(i+rand(-.23f,.217f))/float(n);
        float sn=sinf(s),cs=cosf(s);
        V off=(u*(width*cs)+v*(depth*sn))*rand(.84f,1.18f);
        V xh=un(u*(cs*depth)+v*(sn*width));
        float high=height*(bevel+dihedral*cs+.14f*sn+rand(-.172f,.171f));
        V side=p+off-Y*(height*squash+.0067f);
        V cut=p+off*rand(.438f,.992f)+Y*high;
        A[i]={side,un(xh-Y*edge)};
        B[i]={cut,un(xh*rand(.38f,1.52f)+Y*(.25f+height/max(.002f,width)*.4f))};
    }
    for(int i=0;i<n;i++){
        int j=i+1==n?0:i+1;
        PN a=A[i],b=A[j],c=B[i],d=B[j];
        if(chip){
            V f=un(cross(c.p-a.p,b.p-a.p));
            if(dot(f,c.n)<0)f=-f;
            V w=un(cross(d.p-c.p,zenith-c.p));if(w.y<0)w=-w;
            g.smooth(a.p,b.p,c.p,un(f+1.3f*a.n),un(f+1.3f*b.n),un(f+1.3f*c.n),m);
            g.smooth(b.p,c.p,d.p,un(f+1.3f*b.n),un(f+1.3f*c.n),un(f+1.3f*d.n),m);
            g.smooth(c.p,d.p,zenith,un(w+1.53f*c.n),un(w+1.53f*d.n),un(w+1.52f*ZN),m);
        }else{
            g.facet(a,b,c,m);g.facet(b,c,d,m);g.facet(c,d,{zenith,ZN},m);
        }
    }
}
inline void ejecta(Stage&g,const StageFloor&floor){
    auto&cam=g.cam;
    V focal=cam.p+cam.f*cam.focus;
    float F=cam.F/cam.w;
    float width=cam.focus/F;
    if(g.s>=8.f&&g.s<14.f){focal=V(-6,0,0);width=26;}
    bool wide=width>28;
    for(int k=0;k<4;k++){
        float step=array<float,4>{.0781f,.1847f,.4468f,1.847f}[k];
        float range=array<float,4>{9.1f,19.3f,39.f,79.f}[k];
        if(k==0&&width>17.33f)continue;
        if(k==1&&width>41.81f)continue;
        int a=std::max(-800,int(floorf((focal.x-range)/step))),b=int(ceilf((focal.x+range)/step));
        int l=std::max(-740,int(floorf((focal.z-range)/step))),r=int(ceilf(min(focal.z+range,13.f)/step));
        for(int i=a;i<=b;i++)for(int j=l;j<=r;j++){
            U id=key(i,j,123+k*71);
            RNG rand(id);
            float x=(i+rand(-.314f,1.26f))*step,z=(j+rand(-.174f,1.24f))*step;
            V p(x,0,z);
            float zcam=dot(p-cam.p,cam.f);
            if(zcam<.073f||!g.visible(p,.077f+step*.71f))continue;
            float span=zcam/F;
            if((!k&&span>15.f)||(k==1&&span>36.f)||(k==2&&span>89.f))continue;
            float focus=copysignf(1.f,zcam)*abs(1-cam.focus/zcam);
            if(k==0&&focus>.47f)continue;
            float bed=fb(x*.343f+z*.197f,z*.768f,144);
            float deposit=ss(.284f,.685f,bed);
            float cluster=noise(x*2.17f+z,2.68f*z,874);
            float gate=(.32f+.787f*deposit+.31f*cluster)*array<float,4>{.496f,.314f,.207f,.267f}[k];
            if(k==3)gate*=ss(4.3f,9.f,-z)+.81f*ss(10.6f,19.3f,abs(x))+.29f*ss(2.26f,3.73f,z);
            if(!rand.test(gate))continue;
            float a=rand(),b=rand();
            float radius=step*(.097f+.319f*sq(rand()));
            if(k==3)radius*=.727f;
            float height=radius*rand(.255f,.93f);
            float approx=radius/max(1.f,span);
            if(approx<.00051f)continue;
            float grainSize=ss(.00051f,.00089f,approx);
            if(k==0)grainSize*=ss(.47f,.293f,focus)*ss(15.f,12.13f,span)*ss(17.33f,14.41f,width);
            if(k==1)grainSize*=ss(36.f,29.f,span)*ss(41.81f,34.f,width);
            if(k==2)grainSize*=ss(89.f,73.f,span);
            float distance=max(abs(x-focal.x),abs(z-focal.z));
            grainSize*=ss(range,range*.83f,distance);
            if(k==3&&abs(x)<16.f&&z> -11)height*=.48f;
            if(z>-1.97f&&z<1.85f&&abs(x)<15)height*=.866f;
            if(height*grainSize<.0016f)continue;
            V base=limestone(a,b);
            V u=horizon(rand()*TAU+.121f*z);
            float depth=radius*rand(.361f,.972f);
            p.y=ground(x,z)-.152f*height;
            V impression=floor.pressure.read(x,z);
            p.y-=max(.0f,impression.z)*radius*.47f;
            float wet=surfWet(p,g.s);
            float glossy=ss(.671f,.93f,a);
            M stone(base*mix(1.f,.553f,wet),SAND,id,rand(.411f,.79f)-.196f*glossy,wet*.747f,k>1?marl:nullptr);
            if(stone.rough<.225f)stone.rough=.225f;
            int sides=int(k+4)+rand.i(k>0?2:1);
            grain(g,p,u,radius,depth,height*grainSize,stone,rand,sides,k>0);
        }
    }
    // The initial blue cap is bedded in a ragged tide-stamped impression.
    if(g.s<16.55f){
        for(int i=0;i<337;i++){
            RNG rand(key(i,61013));
            float a=rand()*TAU,r=1.205f+rand(-.179f,.14f);
            float x=-10+cosf(a)*r,z=2.85f+sinf(a)*r;
            float bank=.064f+.083f*ss(.04f,.97f,sinf(a))+.064f*(noise(x*3.8f,z*3.1f,111)-.5f);
            float rad=rand(.02f,.101f);
            V p=foundation(x,z,rand(-.021f,.011f));
            float high=bank*ss(.197f,.021f,abs(r-1.22f))*rand(.31f,1.04f)*ss(16.54f,10.41f,g.s);
            if(!g.visible(p,.29f))continue;
            M m(limestone(rand(.096f,1),rand())*.693f,SAND,i,.487f,.73f);
            grain(g,p,horizon(a),rad,rad*rand(.56f,.89f),high,m,rand,5,true);
        }
    }
    if(g.s>=17.24f){
        for(int i=0;i<292;i++){
           RNG rand(key(i,554983));
           float u=rand(),a=rand(-1.08f,.99f);
           float x=9.72f+1.37f*u+.31f*a,z=2.79f-3.41f*u+.209f*a;
           V p=foundation(x,z,-.008f);
           if(!g.visible(p,.32f))continue;
           float r=rand(.023f,.166f);
           float rise=ss(17.17f+.833f*u,17.54f+.728f*u,g.s);
           float height=r*rise*(.45f+rand()*.39f)*sq(a);
           M m(limestone(rand(.07f,1.f),rand())*.629f,SAND,i,.601f,.632f);
           grain(g,p,horizon(rand()*TAU),r,r*rand(.32f,.8f),height,m,rand,5,true);
        }
    }
}
}
#include "jetsam.h"
#include "landing.h"
#include "sandhopper.h"
namespace coast{
inline void setDress(Stage&g,StageFloor&floor,const Blocking&b){
    floor.pressure.history(g.s);
    ejecta(g,floor);
    displacedGrains(g);
    clasts::scatter(g);
    amphipod(g);
}
}
