#pragma once
#include "score.h"
namespace lowtide {
// Only a chip of the old cockle remains, not nearly large enough to live
// in. It has been wedging up the edge of the cap. When the lip lifts its
// weight off the chip the last supporting grains let go and it rolls flat.
inline void calcite(Texel&t){
    float u=t.u,v=t.v;
    float fiber=noise(u*151.37f,v*45.9f,940);
    float line=sinf(42.31f*u+1.21f*v+.51f*sinf(2*TAU*v));
    float stripe=ss(.68f,1.f,line+.091f*(fiber-.5f));
    float blush=ss(.37f,.71f,noise(u*2.7f+.301f*v,v*8.85f,941));
    float pit=ss(.774f,.901f,noise(u*43.f,v*33.f,562));
    float lustre=.73f+.21f*noise(21.f*u,v*9.14f,115)+.16f*fiber;
    t.c=mix(rgb(197,146,101),rgb(237,206,157),.93f*blush);
    t.c*=lustre*(1-.134f*stripe);
    t.c=mix(t.c,rgb(99,57,32),pit*.68f);
    t.m.rough=.395f+.119f*fiber;
}
inline void prop(Stage&g,float f){
    auto cap=lid(264);
    float theta=.417f;
    auto shore=cap.at(shellwork::capPoint(theta,{.486f,.001f,0},4)*cap.D);
    V radial=un(flat(shore-nest)),side=cross(Y,radial);
    float lift=ss(294.79f,300.62f,f);
    float after=f-300.65f;
    float rebound=.164f*ss(.0f,.64f,after)*ss(3.72f,.688f,after);
    float a=1.492f*lift-rebound;
    float slip=ss(293.81f,302.7f,f);
    float baseHeight=ground(shore.x,shore.z);
    float high=shore.y-baseHeight+.0042f;
    float round=.057f;

    V center=flat(shore)+radial*(.025f+.262f*slip)+side*(-.118f*slip);
    center=bed(center,-.016f*ss(295,304,f)+.012f*rebound);
    V h=Y*cosf(a)+radial*sinf(a),b=radial*cosf(a)-Y*sinf(a);
    V u=un(side+.101f*radial*slip);
    auto shape=[&](float t,float v){
        float phi=TAU*t,co=cosf(phi),si=sinf(phi);
        float angle=PI*(v-.5f);
        float r=cosf(angle),fa=sinf(angle);
        float rough=noise(co*3.91f+fa*2.01f,si*4.13f-fa*2.85f,2887)-.5f;
        float fit=1+.063f*sinf(7*phi+3.08f*fa)+.105f*rough-.045f*cosf(3*phi);
        float x=co*r*.176f*fit*(1+.113f*fa);
        float y=fa*high+.008f*rough;
        float z=si*r*round*fit*(1-.23f*fa);
        V v0=center+u*x+h*y+b*z;
        V n=un(u*(co*r/.176f)+h*(fa/high)+b*(si*r/round));
        return PN{v0,n,t,v};
    };
    M bone(rgb(211,176,134),SHELL,23,.417f,.28f,calcite);
    int count=g.w>1250?52:28,rows=g.w>1250?21:13;

    for(int j=0;j<rows;j++){
        PN p=shape(0,j/float(rows)),q=shape(0,(j+1)/float(rows));
        for(int i=1;i<=count;i++){
            float t=i/float(count);
            auto pp=shape(t,j/float(rows)),qq=shape(t,(j+1)/float(rows));
            g.facet(p,q,pp,bone);g.facet(q,qq,pp,bone);
            p=pp;q=qq;
        }
    }
    V flank=un(radial+side*.87f);
    thief::scatter(g,center,flank,299.83f/24.f,.167f,10,1684);
}
}
