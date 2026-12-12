#pragma once
#include "base.h"
// All distances are centimetres. Y is up, +X right, +Z away across the beach towards sea.
inline float ground(float x,float z){
    return .058f*(fb(x*.328f,z*.306f,537)-.5f)+.021f*(noise(x*2.619f,z*2.441f,981)-.5f)-.022f*max(0.f,z-4.f);
}
inline V facing(float yaw){return {sinf(yaw),0,-cosf(yaw)};}
struct Pose{
    V p=0;float yaw=0,pitch=0,roll=0;
    V f()const{return facing(yaw)*cosf(pitch)+Y*sinf(pitch);}
    V r()const{V a=un(cross(f(),Y));return a*cosf(roll)+cross(a,f())*sinf(roll);}
    V u()const{return cross(r(),f());}
    V rot(V local)const{return r()*local.x+u()*local.y+f()*local.z;}
    V at(V local)const{return p+rot(local);}
    V to(V world)const{V q=world-p;return {dot(q,r()),dot(q,u()),dot(q,f())};}
};
struct CrabPose:Pose{
    int id=0,home=0;
    bool visible=false;
    float scale=1,emerge=1,feelers=1,eyes=1,legs=1,walk=0,phase=0,reach=0,claw=0;
    V aim=0,velocity=0;
    float D=2.45f,withdrawal=0,extension=1,twist=0,gait=0;
    V attachment=0,axis=0,tipBig=0,tipSmall=0;
    float bigWeight=0,smallWeight=0;
    Pose aperture;
    V majorTarget=0,smallTarget=0;
    float majorWeight=0;
};
struct ShellPose:Pose{
    int id=0,owner=-1;
    bool visible=false;
    float scale=1,wet=0,D=2.45f;
};
struct Blocking{std::array<CrabPose,5> crabs;std::array<ShellPose,6> shells;};
enum Kind:int{MATTE,CHITIN,EYE,HAIR,SHELL,NACRE,PLASTIC,SAND,CORAL,ROCK,WOOD,LEAF,DROP,FOAM,WATER,LUMINOUS};
struct Texel;
using Paint=void(*)(Texel&);
struct M{
    V c;Kind k;int seed;float rough,wet;Paint paint;float a=0,b=0;V e=0;
    M(V color=V(.4f),Kind kind=MATTE,int id=0,float roughness=-1.f,float wetness=0.f,Paint fn=nullptr):c(color),k(kind),seed(id),rough(roughness),wet(wetness),paint(fn){}
};
struct Texel{
    V p,n,view,c;float u,v,pixel,s;M m;
};
struct PN{V p,n;float u=0,v=0;};
struct Stage;
struct Frame;
struct Camera;
Blocking block(float seconds);
void hermit(Stage&g,const CrabPose& c);
void spiral(Stage&g,const ShellPose& shell);
void surfGeometry(Stage&g,const Blocking& b);
void surfLayer(Frame& frame,const Camera& cam,float seconds,const Blocking& b);
V surfSky(V dir,float seconds);
float surfShade(V p,float seconds);
float surfWet(V p,float seconds);
