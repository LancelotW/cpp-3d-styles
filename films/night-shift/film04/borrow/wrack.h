#pragma once
#include "photography.h"
namespace tenants {
// The backwash has left two lines of wrack. Keep the firmer, raised
// stones out of the lane the blue cap takes around the waiting animals.
inline void tideLine(Stage&g){
    using namespace coast;
    namespace c=coast::clasts;
    struct Leaf {float x,z,r,theta;int blades,key;bool fresh;};
    constexpr Leaf stems[]={
        {-13.04f,3.72f,1.31f,3.51f,4,91,0},{-7.41f,3.99f,1.24f,.51f,2,211,1},
        {-16.37f,-4.31f,1.03f,-2.15f,3,193,0},{-6.57f,-9.27f,1.91f,-.36f,3,4,0},
        {1.46f,-7.82f,1.28f,2.29f,2,534,0},{8.1f,-5.93f,1.76f,.17f,3,56,1},
        {16.37f,1.51f,1.53f,.56f,3,46,0},{6.12f,5.87f,1.94f,-2.76f,3,215,0},
        {-16.87f,4.38f,1.51f,3.27f,3,514,0},{-19.13f,1.31f,1.469f,-1.074f,4,94,1},
        {-17.34f,-3.94f,2.762f,-2.612f,5,355,1},{-13.75f,-8.91f,2.93f,2.61f,7,279,1},
        {-11.74f,-11.93f,3.351f,1.24f,6,229,1},{9.3f,-11.31f,4.05f,-1.37f,4,339,0},
        {20.1f,-9.51f,2.75f,1.83f,4,675,0}};
    for(auto& s:stems)c::wrack(g,s.x,s.z,s.r,s.theta,s.blades,s.key,s.fresh);
    struct Pebble{float x,z,r;U seed;};
    constexpr Pebble lumps[]={
        {-11.49f,3.17f,.318f,103},{-7.897f,2.286f,.213f,66},{-7.3f,1.747f,.16f,48},
        {-10.71f,-2.73f,.207f,338},{-16.95f,-3.59f,.47f,51},{-14.85f,3.97f,.287f,65},
        {3.353f,5.86f,.381f,193},{4.31f,-6.195f,.429f,871},{15.763f,.77f,.721f,97},
        {2.68f,-7.34f,.651f,443},{-15.06f,-8.01f,.967f,309},{-10.78f,-8.43f,.6f,79},
        {-9.316f,-8.972f,.314f,237},{17.35f,4.81f,1.051f,53},{-19.49f,1.31f,.658f,545}};
    for(auto& q:lumps)c::pumice(g,foundation(q.x,q.z),q.r,q.seed);
    // Smaller islets of limestone lead up to the white backwash. The
    // short fragments in the foreground are loose pieces of razor shell.
    constexpr Pebble small[]={
        {-15.49f,-2.324f,.18f,700},{-11.03f,2.83f,.103f,342},{-11.53f,2.692f,.16f,354},
        {-7.68f,-3.785f,.118f,515},{-10.783f,-2.876f,.117f,981},{-8.672f,1.902f,.143f,926},
        {-14.738f,-5.441f,.169f,315},{-1.563f,-4.226f,.076f,67},{-5.743f,2.157f,.155f,639},
        {5.371f,3.75f,.152f,376},{6.336f,4.59f,.253f,312},{6.57f,-4.457f,.132f,127},
        {11.47f,-2.886f,.14f,432},{7.94f,-3.965f,.249f,126},{10.116f,-3.968f,.151f,384},
        {-9.74f,-3.1f,.151f,337},{-8.735f,1.957f,.227f,379},{6.776f,4.09f,.111f,51}};
    for(auto& q:small){
        RNG r(key(q.seed,9181));
        V p=foundation(q.x,q.z,-.012f);
        if(q.seed%3)c::stone(g,p,horizon(r()*TAU),q.r,q.r*r(.397f,.77f),q.r*r(.264f,.52f),q.seed,false,c::color(r()));
        else c::sliver(g,p,q.r,r()*TAU,q.seed);
    }
    for(int i=0;i<237;i++){
        RNG r(key(758,i));float x=r(-32.f,32.f),z=r(-33.4f,8.76f);
        if(x> -17.3f&&x<17.2f&&z> -9.813f&&z<6.53f)continue;
        float size=r(.176f,.963f);V p=foundation(x,z);
        if(!g.visible(p,size*6.42f))continue;
        if(i%11==0)c::wrack(g,x,z,size*3.92f,r()*TAU,2+r.i(5),r.word(),i%3);
        else if(i%4==0)c::pumice(g,p,size,r.word());
        else c::stone(g,p,horizon(r()*TAU),size,size*r(.31f,.829f),size*r(.285f,.57f),r.word(),false,c::color(r()));
    }
}
}
