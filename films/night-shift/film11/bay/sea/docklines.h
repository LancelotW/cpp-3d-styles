#pragma once
#include "hull.h"

namespace littoral {

// These things are fastened to the vessel. The two hanging loops respond
// to the roll of the hull, with a small lag where their ends are free.
struct Gear:Hull{
    using Hull::Hull;
    void coilByCleat(float along,int side,int seed){
        RNG rnd(key(seed,72,b.id));
        V tie=shell(along,1,side)-X*(side*.082f)+Y*.159f;
        V lip=shell(along,1,side)+X*(side*.077f)+Y*.041f;
        V tail=mix(tie,lip,.1f)+Z*.068f;
        cord(tail,lip,.024f,-.011f,line,0,5);
        float height=rnd(.227f,.298f);
        for(int i=0;i<6;i++){
            float roll=.021f*sinf(s*2.19f+b.id+i*.086f);
            float len=height+rnd(-.039f,.041f);
            float bias=rnd(-.041f,.026f),hang=(i-3)*.013f;
            float spread=rnd(.063f,.105f);
            V base=lip+X*(side*hang);
            auto loop=[&](float t){
                float a=TAU*t;
                float fall=.5f-.5f*cosf(a);
                float y=fall*len;
                float sway=roll-.044f*sinf(a)*fall;
                float dx=(.034f+.63f*fall)*sway+(i*.0027f);
                return base+X*(dx*side)+Z*((.37f+.73f*fall)*spread*sinf(a)
                        +fall*bias+.019f*roll)+V(0,-y,.026f*fall);
            };
            twine(loop,17,.0162f,i%3?hemp:line);
        }
        for(int i=-1;i<=1;i++)eye(lip-Y*(.034f+i*.014f),X,Z*.761f,.071f,.014f,hemp,11);
        cord(lip-Y*.049f,lip-Y*.203f+Z*.076f,.014f,.0f,line,
                    X*(side*(.045f+.029f*sinf(s*2.39f))),7);
    }
    void basket(V base){
        // A dark wicker lining with a broken-up alternating warp and
        // several brighter bound courses, leaning on the thwart.
        RNG random(key(2122,b.id));
        V up=un(Y+X*.129f+Z*.032f),along=un(cross(Z,up)),across=cross(up,along);
        auto point=[&](float t,float v,float inc=0.f){
            float a=TAU*t;
            float r=.172f+.083f*v+.012f*sinf(a*3.0f+.94f*v)+inc;
            return base+up*(v*(.332f+.014f*sinf(2*a+1.14f)))+
                        along*(r*cosf(a))+across*(r*.887f*sinf(a));
        };
        M shadow(rgb(83,54,34),REED,316);
        M pale(rgb(176,128,72),REED,114);
        M wicker(rgb(138,93,49),REED,811);
        M wet(rgb(93,59,34),ROPE,4934);
        for(int i=0;i<23;i++){
            float t=i/23.f,u=(i+1.f)/23;
            g.quad(P(point(t,0)),P(point(u,0)),P(point(u,1)),P(point(t,1)),shadow);
            g.tri(P(point(t,.68f)),P(point(u,.68f)),P(base+up*.218f),tar);
            auto rib=[&](float v){
                return point(t,v,.009f+.0046f*cosf(v*PI*9+i*PI));
            };
            twine(rib,10,.014f,random()<.62f?hemp:pale);
        }
        for(int j=0;j<13;j++){
            auto weft=[&](float u){
                float height=(j+.5f)/13;
                return point(u,height,.009f+.0051f*sinf(u*TAU*11.f+j*PI));
            };
            twine(weft,47,j==12||j==0?.024f:.018f,j==9||j==2?wet:j%3?pale:wicker);
        }
        // The ends of the handle hook back under the last three courses.
        for(float dx:{-.009f,.009f}){
            twine([&](float a){
                float r=PI*a;
                return base+along*(.244f*cosf(r))+up*(.282f+.217f*sinf(r))+
                         across*(dx+.132f*sin(r));
            },13,.0222f,wicker);
        }
    }
    void castnet(){
        // A few folds of a net remain caught between the two forward
        // belaying pins. Knots draw the diamonds at the ends almost shut.
        float a=.568f,d=.756f;
        float drop=.297f;
        auto knot=[&](float u,float v){
            float hollow=4*u*(1-u);
            float dip=.030f*hollow+.026f*sin(8*u)*hollow;
            float t=mix(a,d,u)+.0103f*sinf(12.3f*u+2.04f*v)*v;
            float slack=drop*v*(.644f+.527f*hollow+.071f*sinf(21*u));
            float w=1.f-.839f*(slack+dip);
            V at=shell(t,w,1);
            float air=.018f*sinf(3.16f*s+u*6.28f+.33f*v);
            return at+V(.046f+.021f*sinf(26*u+v*3.f)+air*v,
                       .071f+.041f*sq(1-v)-.04f*v,
                       .018f*v*cosf(14.31f*u+.18f*s));
        };
        M web(rgb(132,103,64),ROPE,272);
        M knotline(rgb(88,70,42),ROPE,378);
        for(int side:{-1,1}){
            for(int j=-8;j<=23;j++){
                float lo=0,hi=1;
                float offset=j/19.f;
                float shift=.214f*side;
                float low=(0-offset)/shift,high=(1-offset)/shift;
                lo=max(lo,min(low,high));hi=min(hi,max(low,high));
                if(lo+.001f>=hi)continue;
                twine([&](float t){
                    float v=mix(lo,hi,t);
                    return knot(offset+shift*v,v);
                },8,.0071f,j%4?web:knotline);
            }
        }
        twine([&](float u){return knot(u,0);},29,.024f,hemp);
        twine([&](float u){return knot(u,1);},29,.012f,knotline);
        for(float v:{.27f,.48f,.74f})
            twine([&](float u){return knot(u,v)+X*.013f;},22,.0105f,web);
        for(int j=0;j<6;j++){
            float x=(j+.52f+.36f*h(71,j))/6.f;
            V a=knot(x,.009f)+Y*.012f;
            V rot=un(knot(x+.014f,0)-knot(x-.014f,0));
            M cork(mix(rgb(143,87,48),rgb(222,182,105),.19f+.67f*h(j,92)),REED,82+j);
            rod(a-rot*.032f,a+rot*.032f,.033f,cork,7,.029f);
            rod(a-rot*.009f,a+rot*.007f,.035f,line,7);
            lump(knot(x,1)-Y*.013f,{.018f,.031f,.018f},iron,6);
        }
        for(float u:{0.f,1.f}){
            V pin=shell(mix(a,d,u),1,1)-X*.082f+Y*.151f;
            cord(pin,knot(u,0),.021f,-.026f,hemp,0,4);
        }
    }
    void dockLines(){
        if(b.id==20){
            float z=.5f*L*(.534f-.022f)+.124f;
            basket({-.13f,.485f,z});
            castnet();
            coilByCleat(-.623f,1,716);
            V h=helm();
            V pin=shell(-.682f,.98f,1)+X*.086f;
            V cross=un(h-pin);
            bind(h-cross*.156f,h-cross*.055f,.052f,.018f,hemp,6);
            bind(pin-cross*.096f,pin+cross*.098f,.064f,.032f,line,6);
            // The stock is made fast amidships, between the paired
            // after bitts. Nothing holds it artificially upright.
            V grip=h-X*.714f;
            bind(h-X*.797f,h-X*.633f,.039f,.021f,line,8);
            for(int side:{-1,1}){
                V cleat=shell(-.62f,1,side)+V(-.082f*side,.157f,0);
                cord(grip,cleat,.019f,.037f,hemp,0,7);
                eye(cleat+.044f*Z,X,Y,.042f,.019f,line,9);
            }
            cord(grip,grip+V(.014f,.003f,-.182f)-Y*.331f,.016f,.015f,
                            hemp,V(-.06f,.046f,.041f*sinf(3.12f*s)),7);
        }else if(b.id==21){
            coilByCleat(-.62f,1,374);coilByCleat(.57f,1,863);
            V a=shell(.759f,1,1)+V(-.081f,.147f,0);
            V d=shell(.57f,1,1)+V(-.081f,.147f,0);
            V bow(0,b.gun(1)+.139f,L*.5f);
            cord(a,d,.031f,.123f,hemp,0,8);
            cord(a,bow,.028f,.103f,line,0,11);
            cord(bow,shell(.57f,1,-1)+Y*.106f,.026f,.091f,hemp,0,13);
        }
    }
};
}
