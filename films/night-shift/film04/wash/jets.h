#pragma once
#include "spray.h"
namespace littoral {
// Work in the moving volume, not a screen-aligned source. The thin leading
// lip catches on the sand ahead of the sloping crest. A drop can descend
// into the same front, or land ahead and leave the next one behind it.
struct Jet {
    float s;
    Beads &air;
    void splash(float t,RNG&r,V p,V velocity,float rise,float bunch,float size,float white)const{
        float dt=(s-t)/Sheet::rate;
        if(dt<0||dt>.16f||bunch<.02f)return;
        int n=1+int(sq(r())*4.28f);
        float spread=r(1.73f,7.15f);
        V crosswind=un(cross(velocity,Y));
        for(int k=0;k<n;k++){
            V a=p+crosswind*r(-.096f,.113f);
            V v=velocity*r(.79f,1.22f)+Y*rise*r(.65f,1.21f)+crosswind*r(-spread,spread);
            float radius=size*(.36f+.81f*sq(r()));
            air.toss(a,v,radius,dt,white,r,r()<.25f?2:0,bunch);
        }
    }
    void throwCrest(int row)const{
        for(int i=0;i<95;i++){
            RNG r(key(i,row,6617));
            float t=8+(row+r())/24.f;
            if(t>s||t<11.42f||t>14.51f)continue;
            Swash sh;sh.clock(t);
            float sweep=ss(11.46f,12.107f,t)*ss(14.51f,13.89f,t);
            float a=r(-16.44f,24.5f);
            float x=a-sh.slide;
            float crest=14.76f+.163f*(a-11.36f)+.809f*sinf(.487f*a);
            float z=crest+sh.offset+r(-.94f,.378f);
            V p(x,0,z);
            float knots=noise(.631f*a,.781f*t,442);
            float density=sweep*ss(.329f,.75f,knots)*(.27f+.73f*sh.breakup);
            if(density<.032f)continue;
            auto q=water.sample(14.f,p+V(sh.slide,0,-sh.offset));
            auto blur=gaussian((z-sh.offset-14.324f-.179f*(a-9))/4.7f);
            p.y=ground(x,z)+q.h+.022f*sh.offset+1.21f*sh.breakup*blur-.019f;
            float lift=7.72f+sq(r())*32.8f;
            V v=V(r(-7.f,9.f)+8.7f,0,-(7.31f+2.18f*max(0.f,14.f-t))*Sheet::rate)*r(.68f,1.133f);
            splash(t,r,p,v,lift,density,r(.017f,.068f),r(.45f,.89f));
        }
    }
    void toe(int row)const{
        for(int i=0;i<66;i++){
            RNG r(key(i,row,1114));
            float t=8+(row+r())/24.f;
            if(t>s||t<14.f||t>16.46f)continue;
            float x=r(-5.f,23.5f);
            V p(x,0,-7.31f);
            float z=0,big=0;
            float weight=noise(x*.651f+.183f*t,1.37f*t,183);
            if(weight<.311f)continue;
            for(float a=-7.31f;a<13.f;a+=.391f){
                p.z=a;auto q=water.sample(t,p);
                if(q.h>.204f){z=a;big=q.h;break;}
            }
            if(big==0)continue;
            p.z=z+r(-.18f,.56f);
            auto q=water.sample(t,p);
            float travel=ss(5.4f,26.7f,-q.v);
            float flash=ss(14.01f,14.74f,t)*ss(16.41f,15.51f,t);
            float density=flash*ss(.327f,.81f,weight)*travel*ss(.057f,.33f,q.h);
            if(density<.024f)continue;
            p.y=ground(x,p.z)+q.h+r(-.034f,.057f);
            V v(q.u*r(.64f,1.41f),0,q.v*r(1.067f,1.77f));
            float height=(4.9f+sq(r())*28.f)*(.53f+.47f*travel);
            splash(t,r,p,v,height,density*.92f,r(.013f,.054f),r(.28f,.9f));
        }
    }
    void snap(float impact,float x,float z,float angle,float strength)const{
        if(s<impact||s>impact+.935f)return;
        for(int i=0;i<137;i++){
            RNG r(key(i,int(371*impact),681));
            float time=impact+.026f+sq(r())*.184f;
            if(s<time)continue;
            float theta=angle+r(-1.15f,1.07f);
            V away=horizon(theta);
            V p=V(x,0,z)+away*r(.56f,1.843f);
            Swash sh;sh.clock(time);
            auto q=water.sample(time,p);
            float depth=ss(.017f,.389f,q.h);
            if(depth<.01f)continue;
            p.y=ground(p.x,p.z)+q.h+sh.roller(p.x,p.z).h+r(-.041f,.078f);
            float spray=ss(.13f,.58f,noise(theta*3.21f,time*.67f,642));
            float rise=(.53f+.47f*depth)*(12.73f+sq(r())*43.86f)*strength;
            V v=V(q.u,0,q.v)*.52f+away*(r(13.7f,36.21f)*strength);
            splash(time,r,p,v,rise,spray*(.224f+.776f*depth),r(.018f,.063f),r(.17f,.743f));
        }
    }
    void emit()const{
        if(s<11.41f||s>19.09f)return;
        if(s<17.34f){
            int row=int((s-8)*24+.001f);
            for(int j=row-19;j<=row;j++){
                if(s<15.44f)throwCrest(j);
                if(s>14.f)toe(j);
            }
        }
        snap(16.4455f,12.65f,7.53f,-1.923f,1.061f);
        snap(17.391f,10.38f,2.55f,-.93f,.89f);
        snap(18.1498f,8.041f,1.862f,-2.539f,.749f);
        snap(18.1501f,10.202f,.483f,-1.761f,.633f);
    }
};
}
