#pragma once
#include "crag.hpp"
namespace shore::courtArt {
using namespace ford;
inline void rampart(P a,P b,double h,int bays,int id,const Paint&g,bool walk=true){
   if(a.x>b.x)std::swap(a,b);
   if(!bounds(a.x-h*.1,min(a.y,b.y)-h*1.21,b.x+h*.1,max(a.y,b.y)+h*.157))return;
   double w=b.x-a.x;
   if(w<.01)return;
   P step=(b-a)/w;
   Place run(a,step,{0.,1.});
   C l=tint(g.wall,g.light,.214),d=tint(g.base,g.earth,.447);
   swatch({0.,0.},{w,0.},{w,-h},{0.,-h},g.base,d,l,g.wall);
   line({0.,-.024*h},{w,-.024*h},g.earth,h*.054);
   line({0.,-.133*h},{w,-.133*h},g.earth,h*.023);
   line({0.,-.149*h},{w,-.149*h},g.light,h*.018);
   plinth({w*.5,-h*.801},w*1.007,h*.132,g);
   battlement({w*.5,-h*.943},w,walk?h*.174:h*.107,max(2,bays*3),g,id%2);
   double size=screen(w);
   if(size<15.)return;
   Dice D(6382*id+10845);
   for(int j=0;j<bays;j++){
       double x=(j+.51)*w/bays;
       if(walk){
           onyx({x,-h*.499},min(.211*h,.463*w/bays),h*.21,g,j%4+2);
           line({x-.037*h,-h*.343},{x+.037*h,-h*.343},g.earth,h*.03);
       }else {
           line({x,-.627*h},{x,-.415*h},g.earth,h*.046);
           line({x+.021*h,-.586*h},{x+.021*h,-.414*h},g.light,h*.019);
       }
       if(j&&j%3==0){
          double x0=j*w/bays;
          paint({{x0-h*.101,0.},{x0-h*.051,-h*.693},{x0+h*.087,-h*.723},{x0+.11*h,0.}},g.base,g.ink,.009*h);
          line({x0-h*.055,-.018*h},{x0-h*.011,-.71*h},g.light,.043*h);
       }
       if(size>54.){
          for(int i=0;i<9;i++){
              double u=(j+D.f(.11,.89))*w/bays,d=D.f(.073,.774);
              double span=D.f(.043,.233)*w/bays;
              Opacity o(.23);
              line({u-span,-d*h},{u,-d*h},D.p(.36)?g.light:g.earth,D.f(.003,.014)*h);
          }
       }
   }
}
inline void footing(P p,double w,double h,int bays,const Paint&g,bool tunnels=true){
    if(!bounds(p.x-w*.54,p.y-h*1.42,p.x+w*.54,p.y+h*.1))return;
    wall(p,w,h,bays*23,g,false);
    plinth(p+P{0.,1.},w*1.02,h*.157,g);
    plinth(p-P{0.,h*.788},w*1.008,h*.141,g);
    for(int j=0;j<bays;j++){
        double gap=w/bays;
        P a=p+P{(-.5+(j+.5)/bays)*w,-.157*h};
        if(tunnels)onyx(a,.647*gap,.556*h,g,j%4+3,tint(g.deep,g.base,.226));
        else{
           double width=min(.21*gap,.103*h);
           pen(Stroke(a-P{-.07*gap,.14*h}).L(a-P{-.07*gap,.512*h}),g.earth,width);
           line(a-P{-.07*gap+.5*width,.149*h},a-P{-.07*gap+.5*width,.518*h},g.light,width*.243);
        }
    }
    eave(p-P{0.,h*.974},w*1.068,.141*h,g,3*bays);
}
inline void hall(P p,double w,double h,int bays,int id,const Paint&g,int style,bool roofline=true){
    if(!bounds(p.x-w*.71,p.y-h*1.76,p.x+w*.866,p.y+h*.16))return;
    double span=w/bays;
    corner(p,w,h,min(.37*h,.167*w),.364,id,g);
    plinth(p,w*1.013,h*.107,g);
    if(style==0){
       for(int i=0;i<bays;i++){
           P q=p+P{(i+.5)*span-w*.5,-.197*h};
           if((i+id)%4==0)oriel(q,.781*span,.676*h,g,i+id,false);
           else onyx(q,.54*span,.525*h,g,i+id);
           if(i>0&&screen(span)>8.)pillar(q-P{.5*span,-.077*h},.704*h,.09*span,g);
       }
    }else if(style==1){
       portico(p-P{0,.127*h},w*.906,h*.821,bays,g,id,true);
    }else if(style==2){
       if(bays>=3)for(int i=0;i<bays;i++){
          P a=p+P{(i+.5)*span-w*.5,-.3*h};
          if(i%2==0)oriel(a,span*.797,h*.529,g,id-i,true);
          else onyx(a,.39*span,h*.424,g,id-i);
       }
       else oriel(p-P{0,.27*h},w*.588,.577*h,g,id,true);
    }else{
        double half=h*.42;
        for(int row:{0,1})for(int i=0;i<bays;i++){
           P a=p+P{(i+.5)*span-w*.5,-.119*h-half*row};
           double width=min(.463*span,.188*h);
           onyx(a,width,h*.26,g,id+i+4*row);
           if(row==1&&i==0)line(a+P{-width,-.03*h},a+P{width,-.03*h},g.wall,h*.019);
        }
        eave(p-P{0.,h*.478},w*1.037,.061*h,g,bays*3);
    }
    eave(p-P{0.,h*.92},1.064*w,h*.139,g,bays*5);
    if(roofline)battlement(p-P{0.,h*1.044},1.012*w,h*.108,2*bays+1,g,id%3);
}
inline void highHouse(P p,double w,double h,int id,const Paint&g,int mode,bool flag){
    if(!bounds(p.x-w*.942,p.y-h*1.741,p.x+w*1.31,p.y+h*.28))return;
    corner(p,w,h,w*.27,.41,id,g);
    double a=w*.449;
    plinth(p,w*1.043,h*.056,g);
    for(int j:{-1,1})pillar(p+P{j*a,-.074*h},h*.884,w*.054,g);
    onyx(p-P{0.,.102*h},w*.242,h*.253,g,id);
    if(mode>1)oriel(p-P{0.,.41*h},.72*w,.362*h,g,id+13,true);
    else {
       for(int j:{-1,1})onyx(p+P{.211*w*j,-.469*h},.244*w,h*.196,g,id+j);
       jaali(p+P{0.,-.349*h},w*.69,.081*h,g,9);
    }
    plinth(p-P{0.,h*.772},w*1.069,h*.061,g);
    eave(p-P{0.,h*.89},w*1.21,h*.123,g,7);
    pavilion(p-P{0.,h*1.017},w*.824,w*.648,id,g.milk(.49),mode,2,flag);
}
inline void parapet(P p,double width,double h,int n,const Paint&g){
    if(!bounds(p.x-.62*width,p.y-h*1.37,p.x+.62*width,p.y+h*.58))return;
    jaali(p,width,h,g,n*3);
    for(int i=0;i<=n;i++){
       double x=p.x+width*(i/double(n)-.5);
       rect(x-h*.14,p.y-h*1.127,.28*h,h*1.17,g.wall,g.earth,.041*h);
       disk({x,p.y-1.176*h},h*.163,g.plaster,g.ink,.023*h);
    }
}
inline void stairs(P a,P b,double width,int steps,const Paint&g,bool rail=true){
    if(!bounds(min(a.x,b.x)-width*.62,min(a.y,b.y)-width*.67,max(a.x,b.x)+width*.67,max(a.y,b.y)+width*.29))return;
    auto mark=[&](int i,double q){return mix(a,b,i/double(steps))+P{q*width,0};};
    double h=(a.y-b.y)/steps;
    for(int i=steps-1;i>=0;i--){
        P l=mark(i,-.5),r=mark(i,.5),a=mark(i+1,-.5),b=mark(i+1,.5);
        P x=l-P{0.,h*.57},y=r-P{0.,h*.57};
        paint({l,r,y,x},g.earth);
        paint({x,y,b,a},g.light);
        line(x,y,g.wall,h*.132);
        line(l,r,g.ink,h*.106);
    }
    if(rail)for(int s:{-1,1}){
       P x=mark(0,s*.553),y=mark(steps,s*.553);
       P dz={0.,width*.26};
       paint({x,x-dz,y-dz,y},g.base,g.ink,width*.014);
       line(x-dz,y-dz,g.light,width*.064);
       if(width>30.)for(int i:{0,steps}){
          P p=mark(i,s*.553);
          plinth(p,.144*width,.093*width,g);
          pillar(p,.401*width,.097*width,g);
          disk(p-P{0.,.418*width},width*.067,g.plaster,g.ink,.012*width);
       }
    }
}
}
