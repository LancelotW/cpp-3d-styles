#pragma once
#include "stage.h"
#ifdef SHORE_SPIRAL
#include "spiral.h"
#endif
#ifdef SHORE_BLOCK
#include "block.h"
#endif
#ifdef SHORE_HERMIT
#include "hermit.h"
#endif
#ifdef SHORE_SURF
#include "surf.h"
#else
V surfSky(V dir,float s){return mix(V(.72f,1.01f,.89f),V(.091f,.37f,.641f),ss(0,.56f,dir.y));}
float surfShade(V p,float s){return 1.f;}
float surfWet(V p,float s){return ss(-2.8f,6.8f,p.z);}
void surfGeometry(Stage&,const Blocking&){}
void surfLayer(Frame&,const Camera&,float,const Blocking&){}
#endif
namespace coast {
inline V center(const ShellPose& p){
#ifdef SHORE_SPIRAL
    return shellCenter(p);
#else
    return p.at(V(.146f,.142f,-.257f)*p.D);
#endif
}
}
#ifndef SHORE_BLOCK
// Stand-in blocking is only used while rehearsing the sets in isolation.
Blocking block(float s){
    float D[]={2.45f,2.75f,3.43f,4.32f,5.34f,6.7f};
    float x[]={-13.12f,-9.79f,-6.11f,-1.56f,3.97f,10.55f};
    float z[]={.19f,-.4f,-.36f,.23f,1.05f,1.75f};
    Blocking b;
    for(int i=0;i<6;i++){
        auto&sh=b.shells[i];sh.id=i;sh.D=D[i];sh.visible=(i==0||i==5||s>30);
        sh.pitch=-.56f;sh.yaw=i==5?-1.08f:.81f;
        V center{x[i],D[i]*.401f,z[i]};
        if(i==0&&s<28)center=V(-10+16.5f*ss(3.f,24.f,s),.96f,2.85f-3.8f*ss(3.f,8.f,s));
        sh.p=center-sh.rot(V(i?.13f:0.f,.113f,-.244f)*sh.D);
        if(i<5){
            auto&c=b.crabs[i];c.id=i;c.home=i;c.visible=sh.visible;c.D=D[i];c.yaw=sh.yaw;
            c.p=sh.p+c.f()*(.072f*c.D);c.p.y=ground(c.p.x,c.p.z);c.axis=sh.f();c.attachment=sh.p;
            c.aperture=sh;
        }
    }
    return b;
}
#endif
#ifndef SHORE_HERMIT
void hermit(Stage&g,const CrabPose&c){
    V p=c.p+c.f()*(c.D*.115f)+Y*(c.D*.212f);
    g.ell(p,V(.195f,.151f,.17f)*c.D,M(rgb(131,29,23),CHITIN));
    for(float d:{-1,1}){
        V q=p+c.r()*(c.D*.091f*d)+Y*(.211f*c.D)+c.f()*(.136f*c.D);
        g.cyl(p,q,.021f*c.D,M(rgb(157,75,23),CHITIN));g.ell(q,V(.045f*c.D),M(rgb(9,8,5),EYE));
        V tip=c.p+c.f()*(.245f*c.D)+c.r()*(.157f*c.D*d)+Y*.121f*c.D;
        g.ell(tip,V(.13f,.108f,.115f)*(c.D*(d>0?1:.69f)),M(rgb(173,51,31),CHITIN));
    }
}
#endif
#ifndef SHORE_SPIRAL
void spiral(Stage&g,const ShellPose&sh){
    g.ell(coast::center(sh),V(.49f,.41f,.44f)*sh.D,M(sh.id?rgb(198,146,89):rgb(23,87,189),SHELL),28);
}
#endif
