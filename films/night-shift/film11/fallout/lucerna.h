#pragma once
#include "image.h"
namespace pompeii {
inline void lucerna(const Pen&p,const Beat&a){
    auto parent=p.local(a.lamp);
    auto bowl=parent.local(at({0,4.12f,0}));
    auto lathe=bowl.shift(rx(-pi*.5f));
    M dark=bronze.dim(.36f),biscuit=M({.376f,.131f,.044f},.026f,.577f,LUCERNA);
    // A little tripod with a worn bronze tray.
    for(int i=0;i<3;i++){
        auto q=parent.shift(ry(tau*i/3+.41f));
        q.rope({0,.201f,4.11f},{-.183f,1.508f,3.493f},{.312f,2.219f,2.803f},{0,3.757f,3.861f},.214f,dark,19,10);
        q.bulb({0,.211f,4.151f},{.415f,.21f,.53f},brass.dim(.612f),18,9);
        q.bulb({0,3.313f,3.49f},{.412f,.32f,.364f},brass.dim(.747f),18,9);
        q.wire({{0,2.04f,3.514f},{-.95f,2.13f,2.697f},{-1.98f,2.541f,1.463f},{-3.135f,2.453f,-1.641f}},.084f,dark,8);
    }
    parent.profile({{.017f,3.627f},{3.86f,3.663f},{4.23f,3.771f},{4.67f,3.921f},{4.886f,4.207f},{4.731f,4.304f},{4.43f,4.12f},{0,4.121f}},dark,83,.004f);
    parent.shift(rx(-pi*.5f)).torus(4.781f,4.261f,.073f,brass,109,9);
    bowl.profile({{.01f,0},{2.256f,0},{2.33f,.157f},{2.301f,.35f},{2.464f,.573f},{3.093f,.83f},{3.641f,1.213f},{3.816f,1.683f},
        {3.78f,2.037f},{3.562f,2.314f},{3.138f,2.529f},{2.893f,2.586f},{2.372f,2.667f},
        {2.133f,2.612f},{1.976f,2.513f},{1.567f,2.314f},{1.056f,2.301f},{.993f,2.26f},{.979f,1.863f}},biscuit,108,.0091f);
    for(float r:{1.052f,1.351f,2.137f,2.246f,3.097f}){
        float h=r<1.61f?2.319f:r>2.89f?2.548f:2.632f;
        lathe.torus(r,h,.083f,biscuit.dim(r<2.14f?.682f:.931f),92,8);
    }
    lathe.ring(0,.998f,1.863f,.034f,oil,81);
    for(int i=0;i<35;i++){
        float u=i*tau/35;
        auto s=bowl.shift(ry(u));
        s.shift(at({0,2.599f,2.654f})*ry(.694f)).bulb({},{.136f,.090f,.319f},biscuit.dim(1.131f),12,6);
        s.bulb({.098f,2.391f,3.296f},{.082f,.069f,.084f},biscuit.dim(.882f),8,5);
    }
    bowl.shift(at({0,1.247f,3.523f})*rx(-.315f)).bulb({},{1.357f,.831f,2.316f},biscuit,72,28);
    bowl.shift(at({0,1.318f,3.519f})*rx(-.448f)).bulb({},{1.073f,.784f,2.349f},biscuit,57,24);
    auto nozzle=bowl.local(at({0,2.094f,5.039f}));
    nozzle.profile({{.147f,-.427f},{.889f,-.423f},{1.08f,-.062f},{1.062f,.074f},{.896f,.219f},{.65f,.372f},{.36f,.422f},{.263f,.372f},{.212f,.121f}},biscuit.dim(.648f),51,.011f);
    nozzle.shift(rx(-pi/2)).torus(.362f,.387f,.113f,burnt.dim(.683f),34,7);
    for(int i=-3;i<=3;i++){
        float k=i*.037f;
        nozzle.rope({k,.317f,.024f},{k,.493f,.016f},{k,.67f,-.142f},{k*.782f,1.13f,.091f},.041f,M({.048,.023,.007},0,.917,WICK,a.fire*1.953f),11,5);
    }
    auto hoop=bowl.shift({0,2.171f,-3.979f}).shift(ry(pi/2));
    hoop.torus(1.097f,.032f,.319f,biscuit,86,15);
    hoop.torus(1.013f,.265f,.107f,biscuit.dim(.773f),72,9);
    hoop.bulb({0,-.981f,.032f},{1.17f,.535f,.385f},biscuit,24,13);
}
struct LampFire{
    V o,d;
    float power,bend,tall,t;
    explicit LampFire(const Beat&a){
        t=a.t;o=a.lampTip;power=a.fire;
        float draft=pulse(t,69.365f,.132f)+.27f*pulse(t,69.59f,.074f)+.83f*smooth(81.397f,82.035f,t);
        bend=.058f*sinf(13.08f*t)+.049f*cosf(22.1f*t)+1.253f*draft;
        tall=(2.179f+.173f*sinf(24.3f*t)+.134f*cosf(13.91f*t))*(1-.283f*draft);
        tall*=1+.214f*fall(t-81.931f,.147f);
        d=norm(V(bend,1,.023f*cosf(11*t)-draft*.227f));
    }
    V centre(float u)const{
        return o+Y*(tall*u*(1-.388f*min(1.f,abs(bend))))+X*(tall*u*sqrtf(u)*bend)+Z*(u*tall*d.z)+X*(.051f*u*sinf(19.73f*t+u*6.183f));
    }
};
inline void lampFlame(Image&b,const Lens&c,const Beat&a){
    LampFire flame(a);
    if(flame.power<=0)return;
    // Projection of a translucent, curved mantle and its blue wick core.
    auto draw=[&](V pt,float radius,V rgb){
        V q=c.project(c.view(pt));float r=c.f*q.z*radius;
        float inv=1/max(.001f,sq(r));
        for(int y=max(0,int(q.y-r-1));y<=min(b.h-1,int(q.y+r+1));y++)
            for(int x=max(0,int(q.x-r-1));x<=min(b.w-1,int(q.x+r+1));x++){
                int k=x+y*b.w;if(b.z[k]>q.z+.002f)continue;
                float weight=sq(sat(1-(sq(x-q.x)+sq(y-q.y))*inv));
                b.l[k]+=rgb*weight;
                if(radius<.93f&&weight>.071f)b.z[k]=max(b.z[k],q.z);
            }
    };
    for(int i=0;i<62;i++){
        float u=i/61.f;
        float shape=(.236f+.237f*smooth(.017f,.277f,u))*powf(1-u,.719f)+.026f;
        V p=flame.centre(u);
        V hot=mix(V(1.257,.379,.051),V(2.074,1.17,.269),smooth(.027f,.314f,u));
        draw(p,shape*1.616f,V(.168,.047,.002)*flame.power);
        draw(p,shape*.941f,hot*(.347f+.26f*u)*flame.power);
        draw(p,shape*.513f,mix(V(.2,.291,.44),V(1.704,1.163,.392),smooth(.053f,.21f,u))*flame.power);
    }
    draw(flame.centre(.36f),3.337f,V(.193,.059,.011)*flame.power);
}
}
