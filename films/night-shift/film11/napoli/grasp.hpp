#pragma once
#include "likeness.hpp"
namespace salone::visitors {
// Fingertips on a narrow strip of canvas have a small arc through the
// metacarpals. Each column bends around the *same moving webbing*.
// A reader carries the folded guide much more loosely on the two thumbs.
inline V hermite(V a,V b,V c,V d,float s){
    V t0=(c-a)*.5f,t1=(d-b)*.5f;
    return mix(b,c,s*s*(3-2*s))+(t0*(1-s)-t1*s)*s*(1-s);
}
inline void digit(const Brush& b,V base,V knuckle,V second,V distal,V tip,float radius,Mat skin){
    V points[]={base,base,knuckle,second,distal,tip,tip};
    auto path=[&](float f){
        float u=std::min(f*4.f,3.9999f);int i=int(u);
        return hermite(points[i],points[i+1],points[i+2],points[i+3],u-i);
    };
    auto thick=[&](float u){
        float r=radius*(1-.306f*u+.033f*cosf(4*PI*u));
        float tip=smooth(.756f,.996f,u);
        return r*sqrtf(sat(1-tip*tip));
    };
    b.tube(path,thick,skin,7,13,ortho(norm(knuckle-base)));
}
inline void joining(const Brush& w,V fore,V wrist,V palm,float width,Mat skin){
    auto centre=[&](float v){return bezier(wrist-fore*35,wrist-fore*7,wrist*1.33f-fore*2-palm*.33f,palm,v);};
    auto size=[&](float v){return width*(.995f+.104f*sq(sinf(PI*v))+.175f*smooth(.711f,.973f,v));};
    w.tube(centre,size,skin,13,9,ortho(fore));
}
inline void purchase(const Brush& w,const Acting& a,const Suit& s){
    auto g=grip(a);auto h=w.over(g);
    V palm(12,-4,19);
    auto m=s.skin;
    V fore=norm(a.hand[1].p-a.elbow[1]);
    joining(w,fore,a.hand[1].p,g.point(palm),22.5f,m);
    h.at(palm).over(roll(.33f)).ball({},{28,39,18.8f},m,15);
    h.ball({23,4,9},{18.2f,26.9f,18.5f},m,13);
    for(int j=0;j<4;j++){
        float y=23-j*15.1f,stretch=j==3?-4:j==0?-1:0;
        float tip=6.8f-j*1.7f;
        V end(-4.4f+tip,y-2.6f,-11.8f);
        digit(h,{6,y-2,23},{-13.8f,y+.4f,19.6f},{-27-stretch,y+1.62f,9.61f},
            {-23-stretch,y+2.61f,-7.4f},end,j==3?8.2f:9.67f,m);
    }
    digit(h,{30,-17,16},{34,1,0},{26,21,-7.1f},{11,26,-10.93f},{2,30.6f,-9.1f},11.71f,m.dim(.987f));
}
inline void browse(const Brush& w,const Acting& a,const Suit& s,int which){
    float side=which?1.f:-1.f;
    auto base=leaf(a,side);
    auto h=w.over(base);
    V palm(side*49,-27,-16);
    V fore=norm(a.hand[which].p-a.elbow[which]);
    auto m=s.skin;
    joining(w,fore,a.hand[which].p,base.point(palm),24.73f,m);
    h.at(palm).over(roll(side*.187f)).ball({},{26,36.6f,18.5f},m,15);
    h.ball({side*58,-18,-9},{14.7f,34.3f,16.1f},m,12);
    for(int j=0;j<4;j++){
        float y=-1.32f-j*15.73f;
        digit(h,{54*side,y-7.4f,-19.7f},{34*side,y+1.4f,-19.4f},{12.f*side,y+3.3f,-14.2f},
            {(1.41f*j-4)*side,y+3.8f,-9.f},{(3.1f*j-17)*side,y+1.93f,-8.5f},j==3?8.12f:9.4f,m);
    }
    digit(h,{63*side,-39,-11},{63*side,-21,3.61f},{55*side,-9,11.91f},{33*side,3.1f,11.11f},
        {16*side,9.77f,8.4f},11.43f,m.dim(1.003f));
}
}
