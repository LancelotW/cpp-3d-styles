#pragma once
#include "base.h"
#include "skin/pose.h"

// Shared by Blue and Dark. Metres, Y up, +Z forward, +X right.
// Lens is focal length / gate width. Positive roll lifts the right shoulder.
// A ray is unnormalised so that p + z*ray is the visible world point.
// Pixel samples are at (column+.5, row+.5). Row 0 is the top.
constexpr float FAR=1e6f;
struct Camera{
    V p=0,r=X,u=Y,f=Z;
    int w=0,h=0;float F=1,cx=0,cy=0;
    float focus=6.f,iris=.009f;
    Camera()=default;
    Camera(int w,int h,V eye,V target,float lens,float roll=0,float vertical=.5f,V up=Y):
            p(eye),f(un(target-eye)),w(w),h(h),F(lens*w),cx(w*.5f),cy(h*vertical),focus(len(target-eye)){
        V ar=cross(up,f);if(len2(ar)<1.e-10f)ar=cross(-Z,f);
        ar=un(ar);V au=un(cross(f,ar));
        r=ar*cosf(roll)+au*sinf(roll);u=au*cosf(roll)-ar*sinf(roll);
    }
    Camera(int w,int h,V eye,float yaw,float pitch,float roll,float lens,float vertical=.5f):
            Camera(w,h,eye,eye+V(sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)),lens,roll,vertical){}
    Camera scaled(int scale)const{auto t=*this;t.w*=scale;t.h*=scale;t.F*=scale;t.cx*=scale;t.cy*=scale;return t;}
    V ray(float x,float y)const{return f+r*((x-cx)/F)+u*((cy-y)/F);}
    V project(V v)const{v-=p;float z=dot(v,f);return {cx+F*dot(v,r)/z,cy-F*dot(v,u)/z,z};}
};
struct Frame{
    int w,h;
    Pic color,n;  // linear RGB albedo including material AO, and outward world normal
    Mask z,sheen; // camera-forward depth and surface reflectance (.5 skin, .1 chalk, 1 eye)
    Frame(int w,int h):w(w),h(h),color(w,h),n(w,h),z(w,h),sheen(w,h){std::fill(z.a.begin(),z.a.end(),FAR);}
};
struct ShadowTri{V a,b,c;V albedo=V(.067f,.083f,.088f);};
namespace blue{enum Shot:int{MARKINGS,STILL,BELOW,WEIGHT,VEIL,BREATH};}
struct Stage{
    Camera cam;
    float s;     // seconds into film
    int w,h,shot;
    float t;     // shot progress, 0..1 inclusive
    vector<cetus::Pose> whales;
    Stage(const Camera& c,float s=0,int shot=0,float t=0):cam(c),s(s),w(c.w),h(c.h),shot(shot),t(t){}
    float projected(V p)const{return cam.F/max(.001f,dot(p-cam.p,cam.f));}
    bool visible(V p,float radius)const{
        p-=cam.p;float z=dot(p,cam.f);if(z+radius<.001f)return false;
        float x=dot(p,cam.r),y=dot(p,cam.u);
        return abs(x)*cam.F<z*cam.cx+radius*sqrtf(sq(cam.F)+sq(cam.cx)) &&
               y*cam.F<z*cam.cy+radius*sqrtf(sq(cam.F)+sq(cam.cy)) &&
              -y*cam.F<z*(h-cam.cy)+radius*sqrtf(sq(cam.F)+sq(h-cam.cy));
    }
};
// skin/skin.h implements these. Shadow faces are two-sided.
void drawWhale(Frame&,const Stage&);
void whaleShadow(const Stage&,vector<ShadowTri>&);
