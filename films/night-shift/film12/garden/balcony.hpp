#pragma once
#include "manor.hpp"
namespace album {
// A pair of faded curtains is caught up in cords around the poles.
inline void silkHouse(double w,double h,int seed){
    const double sill=2.29*h;
    rect(-w*.49,sill,w*.98,h*.47,0xc08f69,ink,1.37);
    band({-w*.49,sill+.114*h},{w*.49,sill+.114*h},.21*h,indigo,leaf,pale,2);
    band({-w*.49,sill+.274*h},{w*.49,sill+.274*h},.068*h,0xad5043,leaf,turquoise,1);
    Stroke shadow({-w*.467,.857*h});
    shadow.Q({0,1.16*h},{w*.467,.857*h},25).L({w*.423,1.074*h})
           .Q({0,1.307*h},{-w*.423,1.074*h},25);
    paint(shadow,0x802e3c,ink,1.02);
    for(int i=0;i<3;i++){
        Stroke seam({-w*.443,h*(1.015+i*.024)});
        seam.Q({0,h*(1.313+i*.024)},{w*.443,h*(1.015+i*.024)},27);
        pen(seam,i?gold:ink,i==1?2.33:1.03);
    }
    for(int i:{-1,1}){
       Place pink({i*w*.409,h*.84},1.,0,i>0);
       double k=h*1.45;
       double air=sin(timeL*2.84+seed+i);
       buttress({0,k},26.52,k,primrose,2);
       for(int j=0;j<2;j++){
          double x=6.32+j*2.73;
          line({x,37.8},{x,k-22.},j?glint:gold,1.03);
       }
       double a=14.3+3.71*air;
       double thread=4.+air*4.;
       auto edge=[&](double u,double t){
           P p={mix(-15.,117.,u),7.5*std::sin(u*pi)};
           P q={mix(-10.,9.,u),k*.623+u*5.4};
           if(t<=1.){
              return bez(p,{mix(-21.6,106.,u)+air*5.,k*.418},{mix(-17.,52.,u)+u*a,k*.56},q,t);
           }
           double v=t-1.;
           P end={mix(-29.,35.,u)+a-8.*sin(t*11.),k*.91+15.*sin(u*6.2+air*.7)};
           return bez(q,{mix(-12.,24.,u),k*.694},{-16.4+u*33.+a,k*.849},end,v);
       };
       for(int j=0;j<8;j++){
           double u=j*.125;Stroke piece;
           for(int l=0;l<=35;l++)piece.L(edge(u,l/25.));
           for(int l=36;l<=50;l++)piece.L(edge(u,l/25.));
           for(int l=50;l>=0;l--)piece.L(edge(u+.125,l/25.));
           C c=j%2?0x9d3852:0xbd5462;
           paint(piece,c,0x67253c,.87);
           Stroke trim;
           for(int l=0;l<=24;l++)trim.L(edge(u+.087,l/24.));
           for(int l=1;l<=12;l++)trim.L(edge(u+.087,1+l/12.));
           pen(trim,j==7?leaf:0xe88980,j==7?3.17:.86);
           if(j%2==0)for(int l=0;l<6;l++){
              double t=.18+.108*l;auto o=edge(u+.056,t);
              diamond(o,2.16*(1.-.71*t),3.37,leaf);
           }
       }
       for(int i=0;i<4;i++){
          P p0={-12.,k*.611+i*2.6},p1={13.2,k*.64+i*2.18};
          pen(Stroke(p0).Q({-.6,k*.612+i*2.42},p1),i%2?old:leaf,2.31);
       }
       P clasp={.34,k*.64};
       floret(clasp,8.13,leaf,claret,7,ink);
       for(int j=0;j<2;j++){
           P p=clasp+P{15.+thread+j*6.,39.+11.*j+air};
           Stroke loop(clasp);loop.Q(clasp+P{18.,10.},p);
           pen(loop,ink,2.28);pen(loop,gold,1.54);
           for(int u=-3;u<=3;u++)line(p,p+P{u*1.6+3.*air,14.1-abs(u)},u%2?leaf:old,1.54);
           disk(p,3.45,gold,ink,.77);
       }
    }
}
}
