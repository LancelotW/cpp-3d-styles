#pragma once
#include "terrace.h"
#include "garth.h"
namespace capua {
inline void applique(Stage&g,Plane L,V ang,float bottom,float H,int id){
    V p=L.at(0,bottom),out=un(ang);
    M sandstone(rgb(227,207,171),PLASTER,id);
    M bronze(rgb(162,115,61),BRONZE,id,0,0,oxidized);
    for(float z:{.01f,.066f,.122f}){
        V v=p+Y*z;
        g.cyl(v,v+Y*.018f,.267f,sandstone,23,.264f);
    }
    V high=p+Y*H;
    g.cyl(high-Y*.12f,high-Y*.089f,.263f,bronze,29,.255f);
    g.cyl(high-Y*.088f,high-Y*.059f,.258f,sandstone,29,.261f);
    auto rim=[&](V center,float radius,float edge){
        for(int i=0;i<37;i++){
            V u=horizon(TAU*i/37),v=horizon(TAU*(i+1)/37);
            g.cyl(center+u*radius,center+v*radius,edge,bronze,7,-1,false);
        }
    };
    V pos=p+out*.27f+Y*.626f;
    g.cyl(pos-out*.086f,pos+out*.031f,.034f,bronze,12,.041f);
    rim(p+Y*.194f,.261f,.008f);
    rim(p+Y*(H-.176f),.266f,.009f);
}
inline void arbor(Stage&g){
    M limeStone(rgb(184,131,85),ASHLAR,91,1);
    M terraCotta(rgb(157,57,38),PAINT,92);
    M slab(rgb(192,176,145),MARBLE,74);
    M wood(timber(771),WOOD,562),line(rgb(131,106,69),ROPE,96);
    Plane court(V(-5.667f,18.126f,27.263f));
    court.block(g,0,-.13f,.081f,11.18f,.331f,8.38f,limeStone);
    court.block(g,-1.416f,.621f,2.017f,8.719f,1.314f,.349f,terraCotta);
    coping(g,court);
    for(int i=0;i<4;i++){
        float x=-4.82f+i*2.245f;
        court.block(g,x,.671f,2.021f,.33f,1.329f,.426f,slab);
    }
    V post(-7.153f,18.183f,26.277f);
    column(g,post,4.137f,.299f,137,true,2);
    applique(g,Plane(post),-Z,.98f,2.113f,808);
    V end=post+X*5.261f+Z*.003f;
    column(g,end,4.137f,.298f,141,false,2);
    V a=post+Y*4.168f-X*.318f,b=end+Y*4.151f+X*.314f;
    beam(g,a,b,.223f,.208f,wood);
    V cross0(-9.126f,22.366f,25.224f),cross1(-2.41f,22.538f,25.274f);
    V pull=Z*.883f-Y*.153f;
    Sailcloth veil(g,cross0,cross1,pull,379);
    veil.spread(rgb(216,188,129),.571f,2,false,true);
    for(V p:{cross0,cross1}){
        g.cyl(p,p+pull,.046f,wood,7);g.cyl(p-Y*.39f,p,.031f,wood,7);
        V e=p+pull;
        g.cable(e,p-Y*.611f,.073f,.017f,line,8);
    }
    V cloth0=V(-8.69f,21.588f,28.674f),cloth1=V(-6.45f,21.633f,28.621f);
    g.cyl(cloth0-X*.358f,cloth1+X*.123f,.041f,wood,12);
    for(V p:{cloth0,cloth1}){
        for(int k=0;k<4;k++)g.rim(p+X*(.013f*(k-1)),Y,Z,.052f,.0151f,line,13);
        V q=p+X*.042f-Y*.048f;
        g.cable(q,q+X*.032f-Y*.21f,.024f,.0083f,line);
    }
    g.cable(cloth1,post+Y*3.279f,.069f,.0134f,line);
    g.cyl(cloth0-X*.29f,cloth0-X*.281f-Y*3.627f,.064f,wood,7);
    g.cable(cloth0-X*.176f,cross0+Y*.112f,.102f,.0173f,line);
    g.cable(cloth1-X*.027f,cross0+X*1.97f-.021f*Y,.056f,.0132f,line);
    Sailcloth(g,cloth0,cloth1,-Y*1.612f+V(-.09f,0,.113f),765).spread(rgb(202,159,86),.77f,2,true,true);
    V A=V(-8.773f,19.47f,29.86f);
    olive(g,A,4.214f,467,2);
    V B=V(1.911f,18.066f,29.611f);
    olive(g,B,5.157f,313,2);
    Plane split(V(-6.116f,grade(-6,33),32.7f));
    home(g,split,10.83f,6.673f,2,313,3);
    V c=V(-14.12f,19.431f,40.91f),d=V(-1.286f,18.71f,42.081f);
    g.cyl(c-Y*4.636f,c+Y*.15f,.057f,wood,8);
    g.cyl(d-Y*4.931f,d+Y*.15f,.057f,wood,8);
    washline(g,c,d,834,7,2);
    // A narrow flight of hanging tunics runs down the lane below.
    washline(g,V(-1.831f,18.283f,47.871f),V(8.852f,17.65f,47.53f),31,6,1);
    olive(g,V(5.412f,grade(5.4f,43.f),42.84f),7.51f,22177,2);
    olive(g,V(-16.311f,grade(-16,39),39.671f),11.02f,3776,2);
    cypress(g,V(-13.11f,grade(-13,39),39.11f),11.27f,16332,2);
    cypress(g,V(9.28f,grade(9,42),42.54f),12.637f,1763,2);
}
}
