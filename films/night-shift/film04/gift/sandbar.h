#pragma once
#include "prints.h"
namespace gift {
// Preserve the landmarks behind the previous camera. The two long strands
// at the near foot of the lens lie flat across the freshly trodden trail.
inline void dress(Stage&g,coast::StageFloor&floor,const Blocking& b){
    using namespace coast;
    using namespace coast::clasts;
    impressions(g,floor.pressure);
    ejecta(g,floor);
    displacedGrains(g);
    // A broken piece of coralline rubble catches a darker crescent of
    // backwash below the tamper ring. It belongs to the sand in all views.
    V bank=mark(-4.21f,2.366f);
    pumice(g,bed(bank+across*.338f),.73f,7392);
    stone(g,bed(bank-across*.561f),un(across+away*.45f),.835f,.316f,.342f,
          14829,true,rgb(142,113,71));
    stone(g,bed(bank-across*1.68f-away*.391f),un(across-away*.15f),.743f,.292f,.24f,
          14831,true,rgb(156,103,67));
    stone(g,bed(bank+across*1.039f+away*.44f),un(across+away*.47f),.688f,.241f,.213f,
          14835,true,rgb(158,123,67));
    for(int n=0;n<18;n++){
        RNG salt(key(n,2717));
        V p=bank+across*salt(-2.7f,2.12f)+away*salt(-.59f,.99f);
        float size=salt(.073f,.284f);
        stone(g,bed(p),horizon(.74f*salt()),size,size*salt(.39f,.94f),size*salt(.17f,.73f),
              89191+n,true,color(salt(.1f,.61f)));
    }
    struct W{float x,z,size,angle;int count,seed,fresh;};
    constexpr W crop[]={
        {-11.96f,1.56f,1.67f,3.56f,4,91,0},
        {-7.41f,3.99f,1.24f,.51f,2,211,1},
        {-12.98f,-3.31f,.87f,-2.15f,3,193,0},
        {-5.95f,-4.67f,1.94f,-.36f,3,4,0},
        {1.96f,-3.92f,1.27f,2.29f,2,534,0},
        {-16.87f,4.38f,1.51f,3.27f,3,514,0},
        {-19.13f,1.31f,1.469f,-1.074f,4,94,1},
        {-19.59f,-3.94f,2.12f,-2.612f,5,355,1},
        {-19.68f,-8.85f,2.91f,2.41f,6,279,1},
        {-9.98f,-10.76f,.736f,1.61f,3,229,0},
        {-8.011f,-3.12f,1.76f,.44f,3,702,1},
        {-6.185f,-10.24f,1.711f,.31f,3,214,1},
        {-8.472f,-16.93f,1.80f,.21f,4,28,1}};
    for(auto&n:crop)wrack(g,n.x,n.z,n.size,n.angle,n.count,n.seed,n.fresh);
    struct L{float x,z,r;int seed;};
    constexpr L lumps[]={
       {-12.13f,1.86f,.351f,103},{-7.897f,2.286f,.213f,66},{-7.3f,1.747f,.16f,48},
       {-10.29f,-3.45f,.31f,338},{-18.95f,-3.59f,.47f,51},{-14.85f,3.97f,.287f,65},
       {-17.11f,-8.01f,.347f,309},{-11.88f,-9.91f,.44f,79},
       {-8.22f,-9.679f,.255f,237},{-19.49f,1.31f,.658f,545}};
    for(auto& l:lumps)pumice(g,foundation(l.x,l.z),l.r,l.seed);
    for(int i=0;i<147;i++){
        RNG r(key(758,i));
        float x=r(-29,32),z=r(-23.4f,5.92f);
        bool clear=x> -16.f&&x<15.f&&z> -6.21f&&z<3.75f;
        if(x< -7.08f&&x> -19.27f&&z> -18.01f&&z<2.91f)continue;
        V p=foundation(x,z);float size=r(.174f,clear?.344f:.795f);
        if(!g.visible(p,size*1.63f))continue;
        if(i%9==0&&!clear)pumice(g,p,size,r.word());
        else if(i%3==0)sliver(g,p,size,r()*TAU,r.word());
        else stone(g,p,horizon(r()*TAU),size,size*r(.32f,.91f),size*r(.212f,.6f),r.word(),false,color(r()));
    }
    for(int i=0;i<85;i++){
        RNG r(key(771,i,14));float x=r(-18.28f,-6.86f),z=r(-10.f,3.61f);
        V p=foundation(x,z,-.02f);float R=r(.037f,.157f);
        if(!g.visible(p,R*2.1f))continue;
        if(i%4==0)sliver(g,p,R,r()*TAU,r.word());
        else stone(g,p,horizon(r()*TAU),R,R*r(.42f,.91f),R*r(.21f,.51f),r.word(),false,color(r()));
    }
    amphipod(g);
}
}
