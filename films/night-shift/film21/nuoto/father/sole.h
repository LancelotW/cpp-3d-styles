#pragma once
#include "axis.h"
namespace father {
// A longitudinal last, separate pads on the sole and five articulated
// toes. A right foot has its instep on the negative side of this last.
struct SoleForm {
    Axis q;float s;
    struct Section {float z,x,w,low,high,arch;};
    inline static constexpr Section cast[]={
        {-70,0,1,35,39,0},{-67,0,14,17,56,0},{-61,0,23,5,66,0},
        {-53,0,29,1,78,0},{-44,0,32,0,84,0},{-34,0,33,0,91,0},
        {-19,0,35,0,99,1},{-5,0,37,.5f,99,3},{13,2,39,1.5f,91,8},
        {36,4,39,2,81,15},{58,5,40,1.5f,70,19},{76,4,43,1,62,14},
        {93,1,48,0,54,6},{112,-2,51,0,48,2},{128,-4,52,0,43,0},
        {143,-5,50,0,36,0},{154,-9,44,1,31,0},{163,-12,31,4,25,0},
        {169,-17,17,7,20,0},{172,-21,1,12,14,0}};
    static Section at(float z){
        constexpr int n=sizeof(cast)/sizeof(Section);
        int i=0;while(i<n-2&&cast[i+1].z<z)++i;
        auto a=cast[max(0,i-1)],b=cast[i],c=cast[i+1],d=cast[min(n-1,i+2)];
        float k=clamp((z-b.z)/(c.z-b.z));
        return {z,spline(a.x,b.x,c.x,d.x,k),spline(a.w,b.w,c.w,d.w,k),
            spline(a.low,b.low,c.low,d.low,k),spline(a.high,b.high,c.high,d.high,k),
            spline(a.arch,b.arch,c.arch,d.arch,k)};
    }
    V point(float a,float z,float off=0)const{
        auto r=at(z);float x=cosf(a),y=sinf(a);
        float h=lerp(r.low,r.high,.5f+.5f*signedPow(y,.857f));
        float inner=step(.63f,-.79f,x);
        h+=r.arch*inner*step(.73f,-.34f,y);
        h+=2.74f*g(x,-.21f,.329f)*g(z,66,39)*step(.21f,1,y);
        h+=1.41f*sin(14.31f*x+.031f*z)*g(z,114,28)*step(.53f,1,y);
        float spread=1+.066f*g(y,-.51f,.521f);
        return q(.001f*s*(r.x+x*r.w*spread)+s*x*off,max(0.f,.001f*h+off*y),.001f*z);
    }
    V top(float x,float z,float off=0)const{
        auto r=at(z);return point(acosf(clamp((x-r.x)/r.w,-.99f,.99f)),z,off);
    }
    struct Toe {
        float root,tip,from,to,wide,tall,base;
    };
    inline static constexpr Toe toes[]={
        {134,205,-33.9f,-32.8f,15.27f,14.7f,1.33f},
        {134,201,-9.32f,-7.2f,10.96f,12.86f,.48f},
        {131,192,10.6f,12.2f,10.12f,11.43f,.28f},
        {125,182,27.1f,29.1f,9.57f,10.41f,.35f},
        {118,168,39.3f,43.2f,8.67f,9.48f,.47f}};
    V digit(int k,float a,float v,float out=0)const{
        auto toe=toes[k];
        float u=v;
        float z=lerp(toe.root,toe.tip,u);
        float width=1.063f-.191f*step(.191f,.624f,u)+.051f*g(u,.709f,.083f);
        float tip=sqrtf(max(.00043f,1-sq(clamp((u-.762f)/.238f))));
        float x=lerp(toe.from,toe.to,ease(u))-.74f*g(u,.81f,.33f);
        float r=toe.wide*width*tip;
        float low=toe.base*step(.719f,.938f,u)+.61f*g(u,.476f,.11f);
        float high=toe.tall*(1.03f-.34f*u+.199f*g(u,.458f,.11f)+.196f*g(u,.829f,.149f));
        float Y=low+high+high*tip*signedPow(sinf(a),.843f);
        return q(.001f*s*(x+r*cosf(a))+out*s*cosf(a),max(0.f,.001f*Y+out*sinf(a)),.001f*z);
    }

    // The rolling contact is a support plane, evaluated on the same
    // long heel, metatarsals and toes that go in front of the camera.
    float support()const {
        float a=pi+atan2f(q.y.y,.803f*s*q.x.y);
        float low=2.f;
        for(float z:{-67.f,-61.f,-58.f,-55.f,-52.f,-49.f,-47.f,-44.f,-38.f,-30.f,-16.f,103.f,116.f,134.f,141.f})
            low=min(low,point(a,z).y);
        for(int k:{0,1}){
            for(int j=0;j<=18;j++){
                float angle=(pi*.5f)*(j/18.f);
                low=min(low,digit(k,a,.671f+.329f*sinf(angle)).y);
            }
        }
        return low;
    }
};
} // namespace father
