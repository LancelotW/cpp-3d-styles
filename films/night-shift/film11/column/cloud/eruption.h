#pragma once
#include "bank.h"

namespace vesuvio {
// Each advancing roll carries smaller eddies from its sheltered underside
// over the crown. Their angular velocity depends on the roll's own size.
inline void knot(Bank& v,V p,V r,int id,float angle,float ax,float az,int branches=5,float power=1.f){
    v.ball(p,r,ax,az,power);
    RNG rand(1532477u+U(id)*319123u);
    for(int j=0;j<branches;j++){
        float a=(j+rand(-.29f,.29f))*(TAU/branches)+angle;
        float b=rand(-.78f,.91f);
        float v0=sqrtf(1.f-b*b);
        V n(v0*cosf(a),b,v0*sinf(a));
        float phi=angle*.637f+rand(-.5f,.5f);
        float c=cosf(phi),s=sinf(phi);
        n=V(n.x,c*n.y+s*n.z,c*n.z-s*n.y);
        V u=n*r*rand(.711f,.972f);u.x+=ax*u.y;u.z+=az*u.y;
        V d=r*(rand(.37f,.661f));
        V q=p+u;
        v.ball(q,d,ax+rand(-.36f,.36f),az+rand(-.26f,.26f),power*.95f);
        if(rand.test(.76f)){
            V a(n.y,-n.z,n.x);
            v.ball(q+(a*.64f+n*.47f)*d,d*rand(.466f,.67f),ax,az,power*.843f);
        }
    }
}
#include "vent.h"
// By the time of the second cut the same material has spread kilometres
// downwind. Over the boats we see its shaded ceiling and its eroding edge.
inline void downwind(Bank& v){
    float s=v.clock;
    for(int i=0;i<12;i++)for(int j=0;j<6;j++){
        int id=i*15+j;
        RNG g(33613+id*3329);
        float z=14280.f-i*1774.f-.5f*j*782.f+g(-600,600)-s*(733.f+g(-72,92));
        float dx=9600+j*1980.f+g(-370,370)+511*s;
        float lip=ss(1300.f,-6200.f,z+590.f*s);
        float droop=2.f*h(i,j,4841)-1.f;
        float y=5580.f+g(-411,510)-128.f*s+122.f*j+lip*(248.f+197.f*j);
        y+=384.f*cosf(i*.92f-.36f*s)+327.f*sinf(j+1.214f*i+s*.73f);
        V r(2304.f,1828.f+343.f*droop,2371.f);
        r*=g(.86f,1.28f);
        knot(v,V(dx,y,z),r,6300+id,.35f*s+id,-.162f,-.31f,3);
        if(i<7&&j<4&&g.test(.628f)){
            V q(dx+g(-780,780),y-1451.f,z+g(-670,670));
            v.ball(q,r*V(.478f,.846f,.361f),.36f,-.24f,.788f);
        }
    }
}
inline float groundHeight(float z){
    return .098f*max(z-12.f,0.f)+8.4f*ss(-7.f,21.f,z);
}
#include "volte.h"
}
