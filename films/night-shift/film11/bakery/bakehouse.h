#pragma once
#include "loaf.h"
namespace pompeii {
inline void billet(const Pen&p, V start,float len,float r,Rand&g){
    auto q=p.shift(at(start)*ry(g(-.126f,.137f))*rx(g(-.067f,.042f)));
    float seed=g(0,tau);
    constexpr int sides=15;
    V ends[sides];
    float ell=g(.633f,1.087f);
    M wood=oak.dim(g(.56f,1.37f)), bark=burnt.dim(g(.73f,2.73f));
    for(int i=0;i<sides;i++){
        float a=i*tau/sides+seed;
        float radius=r*g(.873f,1.126f);
        ends[i]=radial(a)*radius*V(1,ell,1)+Z*g(-.296f,.397f);
    }
    auto point=[&](int i,int j){
        V a=ends[i%sides];float f=j*.2f;
        return a*(1-.181f*f)+V(.229f*sinf(f*4.37f),.217f*sinf(4.129f*f+seed),-len*f);
    };
    auto cut=[&](int i,int j){
        V a=ends[i%sides];float f=j*.2f;
        return mix(V(.141f*ell,-.217f,0),a,f)+Z*(.086f*sinf(8.796f*f+seed));
    };
    for(int i=0;i<sides;i++){
        for(int j=0;j<5;j++){
            q.quad(point(i,j),point(i,j+1),point(i+1,j+1),point(i+1,j),bark.dim(g(.534f,1.764f)));
            q.quad(cut(i,j),cut(i,j+1),cut(i+1,j+1),cut(i+1,j),wood.dim(g(.717f,1.123f)));
        }
        if(i%5==0)q.tri(cut(i,1)+Z*.071f,cut(i,5)+Z*.042f,mix(cut(i,5),cut(i+1,5),.27f)+Z*.051f,bark);
    }
}
inline void earOfWheat(const Pen&p,float k,Rand&g){
    V a{0,0,0},b{g(-3.181f,3.097f),k*.433f,g(-2.077f,2.136f)},c{g(-3.267f,3.763f),k*.804f,g(-2.39f,2.696f)};
    V d=c+V(g(-2.31f,2.19f),.194f*k,g(-.729f,.983f));
    M straw=M({.393,.241,.082},.011,.643,STEM).dim(g(.482f,1.416f));
    p.rope(a,b,c,d,.087f,straw,8,4);
    for(int i=0;i<11;i++){
        float h=.751f+i*.023f;
        V centre=bezier(a,b,c,d,h);
        float angle=float(i)*2.83f;
        float size=g(.289f,.394f);
        V grain=centre+ground(angle)*size;
        p.shift(at(grain)*ry(-angle)*rz(-.629f)).bulb({},{size*.57f,size*1.31f,size*.528f},straw.dim(1.3f),5,4);
        p.rod(grain,grain+Y*.991f+ground(angle)*.537f,.021f,straw,4);
    }
}
inline void grist(const Pen&p){
    Rand g{582419};
    M stucco({.408,.297,.178},.01,.87,STUCCO),clayMark({.386,.07,.032},.016,.78,FRESCO);
    // Repaired bands of limewash. They continue behind the fuel store.
    for(int sign:{-1,1}){
        p.box({sign*54.95f,-20.29f,32.271f},{56.76f,56.911f,.67f},stucco);
        p.box({sign*57.36f,-22.04f,32.746f},{58.68f,29.756f,.31f},clayMark.dim(.673f));
        p.box({sign*57.36f,-6.411f,32.753f},{58.61f,.89f,.264f},clayMark);
        p.box({sign*57.36f,-4.731f,32.794f},{58.61f,.31f,.27f},clayMark.dim(.721f));
    }
    p.box({0,-19.634f,32.931f},{94.527f,30.617f,1.321f},clayMark.dim(.613f));
    // Low ash niche and several courses of rough, split fuel.
    p.box({2.5f,-19.714f,33.624f},{38.823f,31.083f,2.641f},burnt.dim(.153f));
    for(int j=0;j<6;j++)for(int i=0;i<7;i++){
        float r=g(1.719f,2.664f);
        billet(p,{-12.484f+4.963f*i+g(-.086f,.857f),-29.248f+j*4.412f+g(-.346f,.582f),g(36.78f,39.924f)},g(13.426f,20.69f),r,g);
    }
    auto store=p.shift(at({41.581f,-10.381f,44.267f})*ry(-.189f));
    for(int j=0;j<4;j++)for(int i=0;i<6-j/2;i++){
        float r=g(1.597f,2.174f);
        billet(store,{-9.684f+4.108f*i+j*1.08f,-5.689f+j*3.41f+g(-.378f,.16f),g(4.196f,7.948f)},g(12.47f,14.71f),r,g);
    }
    for(int k:{-1,1}){
        store.box({12.139f*k,-21.248f,6.715f},{1.684f,43.19f,1.687f},oak.dim(.563f));
        store.box({12.12f*k,-21.248f,-6.611f},{1.803f,43.19f,2.384f},oak.dim(.453f));
    }
    store.box({0,-8.41f,0},{26.492f,1.748f,16.74f},oak.dim(.413f));
    store.box({0,7.528f,0},{28.332f,2.293f,18.11f},oak.dim(.482f));
    store.box({0,6.771f,8.426f},{27.899f,.429f,.892f},oak.dim(.346f));
    // The lip of a bronze measure catches the same rectangle of light
    // that travels over the bread as it clears the opening.
    auto measure=store.shift({-5.281f,8.682f,1.12f});
    measure.profile({{0,0},{2.721f,0},{2.862f,.23f},{3.241f,.346f},{4.928f,1.93f},{5.271f,3.913f},
        {5.741f,4.422f},{5.804f,4.772f},{5.64f,4.819f},{5.082f,4.177f},{4.72f,2.143f},{2.867f,.492f},{0,.31f}},bronze.dim(.453f),61,.014f);
    measure.shift(rx(-pi*.5f)).torus(5.72f,4.791f,.113f,brass,52,6);
    measure.bulb({0,2.167f,0},{4.691f,2.371f,4.852f},wheat.dim(.817f),29,11);
    auto jar=store.shift({5.836f,8.682f,-1.681f});
    jar.profile({{0,0},{2.137f,0},{2.182f,.342f},{2.769f,1.407f},{4.014f,4.193f},{4.39f,7.875f},
       {4.16f,9.873f},{2.5f,12.17f},{2.117f,12.826f},{2.046f,13.41f},{2.493f,13.672f},
       {2.543f,14.072f},{1.914f,14.179f},{1.776f,13.426f}},clay.dim(.649f),63,.018f);
    jar.shift(rx(-pi*.5f)).torus(4.277f,9.071f,.136f,clay.dim(.31f),48,7);
    jar.rope({3.689f,10.417f,0},{7.61f,11.624f,.7f},{3.271f,14.383f,0},{1.817f,13.327f,.31f},.327f,clay.dim(.539f),17,7);
    auto ears=jar.shift({0,10.192f,0});
    for(int j=0;j<27;j++)earOfWheat(ears.shift(ry(j*2.749f)*rz(g(-.28f,.334f))),g(16.332f,24.147f),g);
    // One black rake and the pale wood of the last peel point diagonally
    // up the plaster, at rest against the wall.
    for(int j=0;j<3;j++){
        V start{29.614f+j*1.836f,-33.78f,45.416f+j*3.81f};
        V end{29.71f-j*.786f,44.31f,34.403f+j*.972f};
        p.rod(start,end,j==0?.791f:.621f,j==1?oak.dim(.587f):burnt,13);
        p.rod(mix(start,end,.78f),mix(start,end,.869f),.878f,bronze.dim(.41f),9);
    }
}
}
