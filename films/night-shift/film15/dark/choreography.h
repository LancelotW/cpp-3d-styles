#pragma once
#include "abyss.h"
namespace dark {
// Interpolation in seconds and metres. No retiming between the two
// sixgill cameras. The tip of the snout is the registration point.
struct Mark{float s;V p;};
template<size_t N>inline V track(const Mark (&k)[N],float s){
    int b=0;while(b+2<int(N)&&k[b+1].s<s)b++;
    auto slope=[&](int j){
        auto a=k[max(0,j-1)],c=k[min(int(N)-1,j+1)];return (c.p-a.p)/(c.s-a.s);
    };
    float d=k[b+1].s-k[b].s,u=(s-k[b].s)/d,v=1-u;
    return k[b].p*(v*v*(1+2*u))+k[b+1].p*(u*u*(1+2*v))+
           (slope(b)*(u*v*v)-slope(b+1)*(u*u*v))*d;
}
inline V snout(float s){
    static constexpr Mark route[]={
        {53,{5.21f,1.74f,-19.35f}},{58,{4.47f,1.51f,-15.44f}},
        {61,{3.98f,1.39f,-12.46f}},{64,{3.04f,1.46f,-9.55f}},
        {66,{2.59f,1.355f,-7.73f}},{68,{2.13f,1.29f,-5.86f}},
        {70,{1.44f,1.271f,-4.01f}},{71,{.84f,1.17f,-3.32f}},
        {72,{.01f,1.11f,-2.77f}},{73,{-.96f,1.13f,-2.40f}},
        {74,{-1.96f,1.34f,-2.37f}},{75,{-3.15f,1.45f,-2.58f}},
        {76,{-4.23f,1.27f,-2.24f}},{77,{-4.93f,.95f,-1.52f}},
        {78,{-5.23f,.66f,-.92f}},{79,{-5.38f,.57f,-.742f}},
        {80,{-5.51f,.55f,-.762f}},{81,{-5.77f,.56f,-.736f}},
        {82,{-6.19f,.58f,-.69f}}
    };
    return track(route,s);
}
inline V swimDir(float s){return un(snout(s+.015f)-snout(s-.015f));}
// Stream pours from the leading-edge cleft of the near flipper.
inline V refuge(const cetus::Pose& p,float span=.536f,float chord=.095f){
    V t=p.fin(-1,span,chord,-1);
    t.y=mix(bed(t.x,t.z),t.y,.42f);
    return t;
}
}
