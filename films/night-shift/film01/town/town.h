#pragma once
#include "render.h"
#include "rover.h"
enum Take {OUTAGE,FOLLOW,STREAM};
inline Take take=OUTAGE;
inline bool wide=false;
inline int frameNo=0,totalFrames=1;
inline float curT=0,stepT=.041667f;
inline float gg(float x){return expf(-x*x);}
inline float signedNoise(float x,float y){return noise(x,y)*2.f-1;}
inline float rzroad(float z){return wide?28.5f*sinf(.023f*z+.712f)+17.2f*sinf(.039f*z-.786f)+.11f*z:0;}
inline float backroad(float z){return -26.72f+2.029f*sinf(.054f*z-.613f)+.777f*sinf(z*.132f);}
inline float highroad(float z){return -59.112f-4.7f*sinf(z*.053f-.178f)-1.836f*cosf(z*.067f);}
inline float laneLink(float u,float z){
    float k=1.8f+u*.281f+1.778f*sinf(.088f*u);
    float d=abs(z-87.1f*roundf((z-k+11.31f)/87.1f)-k+11.31f);
    return max(d,max(u,-75-u));
}
inline float drift(float z){return wide?.009f*z+1.66f*sinf(z*.021f)+1.94f:0;}
inline float gate(float z){return max({gg((z-2.8f)*.283f),gg((z-9.62f)*.321f),gg((z-27.4f)*.291f),gg((z-41.f)*.395f),gg((z+13.6f)*.294f)});}
inline float coast(float z){return wide?rzroad(z)+17.4f+9.f*noise(z*.039f,42)+2.4f*noise(z*.163f,721):33+7.1f*sinf(.117f*z)+3.6f*noise(z*.157f,672);}
inline float ripples(float x,float z){
    float q=.036f*signedNoise(x*.393f+3.17f,z*.389f)+.019f*signedNoise(x*.793f,z*1.618f);
    return q+.033f*gg((z-14.39f)*2.79f)-.059f*gg((z-23.51f)*2.378f)+.047f*gg((z-31.07f)*1.845f);
}
inline float ground(float x,float z){
    float u=x-rzroad(z),a=abs(u),y=drift(z);
    if(wide){
        float height=y+.132f*noise(x*.123f,z*.393f)+ss(2.97,6.8,a)*(.293f+.771f*noise(x*.089f,z*.074f));
        height+=ss(9,37,-u)*(.077f*(-u-8)+1.61f*noise(x*.041f,z*.027f));
        height+=ss(24,117,-u)*(.143f*(-u-9)+6.131f*noise(x*.024f,z*.031f));
        height-=ss(-3.61,2.78,x-coast(z))*(height+3.64f);
        return height;
    }
    float rough=ripples(x,z);
    float r=ss(2.3,4.61,a);
    float bank=gg((a-3.93f+.43f*signedNoise(z*.371,4))*.939f);
    float y0=rough+bank*(.24f+.497f*fb(x*.43f,z*.637f))*(1-.936f*gate(z));
    y0+=r*(.106f+ .252f*noise(x*.38f,z*.31f)+.041f*signedNoise(4.1*x,4.12*z));
    y0+=ss(6.1,19.6,a)*(.457f+2.294f*noise(x*.076f,z*.084f));
    y0+=ss(13,33,-u)*(1.4f+.224f*(-u-9));
    y0-=ss(-1.86,2.67,x-coast(z))*(y0+3.97f);
    return y0;
}
inline V localWorld(V o,V u,V v,V w,V p){return o+u*p.x+v*p.y+w*p.z;}
struct Vehicle{
    V p,right,up,front;
    V yellow;
    float power=0,velocity=0,dir=0,spin=0,steer=0;
    float pitch=0,roll=0,lift=0;
    float tyre[4]={};int id=-1,lod=0;
    V world(V q)const{return localWorld(p,right,up,front,q);}
    V dirW(V q)const{return right*q.x+up*q.y+front*q.z;}
    V local(V q)const{q-=p;return {dot(q,right),dot(q,up),dot(q,front)};}
    V lamp(int side)const{return world({.639f*side,.878f+lift-pitch*1.759f,1.788f});}
};
struct World{
    Set set,glass;
    vector<Vehicle> cars,next;
    vector<vector<int>> lanes;
    World(){set.ts.reserve(wide?540000:380000);glass.ts.reserve(128);lanes.resize(550);}
    const vector<int>& nearby(float z)const{return lanes[clamp(int(z)+270,0,549)];}
};
Vehicle vehicle(float t,int id);
void populate(World&);
void landscape(World&);
void architecture(World&);
V sky(V d);
Lens camera(float t);
void expose(World&,const Lens&,const Lens&,Bytes&);
inline M rusty{V(.178,.083,.034),METAL},snowpack{V(.683,.745,.788),SNOW},weathered{V(.249,.164,.094),TIMBER},ash{V(.083,.085,.079),TIMBER};
inline V direction(float a){return {sinf(a),0,cosf(a)};}
