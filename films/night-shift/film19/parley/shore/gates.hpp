#pragma once
#include "haveli.hpp"
#include "road.hpp"
namespace shore::courtArt {
using namespace ford;
// The masonry of the blue court is a chain of high, slightly tapering
// cylinders. The two at the water gate still have their tiled kiosks.
struct Bastion {
   P p; double w,h;int seed;Paint g;
   P at(double a,double v,double ledge=0.)const{
      double r=(1.-.058*v+ledge);
      return p+P{sin(a)*.5*w*r,-v*h+.093*w*r*cos(a)};
   }
   void band(double v,double thickness,double lip,C fill,C edge)const{
       Stroke path;
       for(int k=0;k<=22;k++)path.L(at(mix(-pi*.5,pi*.5,k/22.),v,lip));
       for(int k=22;k>=0;k--)path.L(at(mix(-pi*.5,pi*.5,k/22.),v+thickness,lip));
       paint(path,fill,edge,w*.0067);
   }
   void paintStone(int crown=1)const{
       if(!bounds(p.x-.67*w,p.y-h*1.41-w,p.x+.697*w,p.y+.213*w))return;
       int n=24;
       double detail=screen(w);
       auto color=[&](double angle,double v){
          double q=sat(.5-.45*sin(angle)+.122*cos(2.*angle)+.087*v);
          return col3(g.earth,g.wall,g.light,q,.591);
       };
       for(int i=0;i<n;i++){
          double a=mix(-pi*.5,pi*.5,i/double(n)),b=a+pi/n;
          C a0=tint(color(a,0.),g.earth,.32),b0=tint(color(b,0.),g.earth,.32);
          swatch(at(a,0.),at(b,0.),at(b,1.),at(a,1.),a0,b0,color(b,1.),color(a,1.));
       }
       for(int side:{-1,1})line(at(side*pi*.5,0.),at(side*pi*.5,1.),g.ink,w*.0131);
       band(0.,.067,.051,g.earth,g.ink);
       band(.061,.024,.061,g.wall,g.ink);
       band(.098,.019,.015,g.light,g.earth);
       band(.124,.013,.007,g.base,g.earth);
       band(.612,.017,.024,g.wall,g.ink);
       band(.641,.027,.024,g.base,g.earth);
       band(.68,.006,.024,g.light,g.earth);
       if(detail>13.){
           Dice D(seed+4446);
           // Joints of carefully dressed stone, with their irregular fields of iron stain.
           for(int row=0;row<=11;row++){
              double f=.144+.041*row;
              double a=D.f(-1.408,-1.);
              while(a<1.4){
                 double b=min(1.514,a+D.f(.12,.49));
                 P q=at(a,f);
                 if(D.p(.579)){
                    Opacity stain(.16+.17*D.f());
                    pen(Stroke(q).L(at((a+b)*.5,f)).L(at(b,f)),g.earth,w*.007);
                    line(q,at(a,f+.041),g.earth,w*.0044);
                 }
                 a=b;
              }
           }
           for(int j=0;j<20;j++){
               double t=D.f(-1.39,1.34),v=D.f(.18,.91);
               P a=at(t,v);double l=D.f(.013,.14);
               Opacity stain(D.f(.19,.51));
               blade(a,at(t+.018,v-.023),at(t+.039,max(.087,v-l)),w*.017,g.base);
           }
           for(int j=0;j<7;j++){
               double a=-1.32+j*.447;
               P q=at(a,.482);
               double ww=w*(.022+.038*cos(a));
               line(q,q-P{0.,h*.091},g.earth,ww);
               line(q-P{ww*.17,0.},q-P{ww*.17,h*.089},g.deep,ww*.431);
               line(q+P{ww*.492,.013*h},q+P{ww*.491,-.116*h},g.light,w*.009);
           }
       }
       for(int j=0;j<6;j++){
          double a=-1.29+j*.526;
          P center=at(a,.74);
          double width=(.029+.095*cos(a))*w;
          onyx(center,width,.128*h,g,j+4);
       }
       band(.91,.044,.024,g.earth,g.ink);
       if(detail>14.){
           for(int j=0;j<=10;j++){
               double a=-1.48+.294*j;
               P x=at(a,.927,.049),y=at(a,.88,.013);
               line(x,y,g.ink,w*.036);line(x-P{w*.007,0.},y,g.wall,w*.024);
           }
       }
       band(.962,.047,.081,g.wall,g.ink);band(.991,.013,.092,g.plaster,g.base);
       ellipse(p-P{0.,h*1.004},w*.515,w*.091,g.light,g.ink,w*.009);
       if(crown>0){
           // Crenels travel round the curvature, wider at the front.
           for(int j=0;j<11;j++){
               double a=-1.47+.294*j;
               P e=at(a,1.,.077);
               merlon(e,w*(.027+.046*cos(a)),.097*h,g,1);
           }
       }
       if(crown==2||crown==3){
          auto ivory=g.milk(.649);
          if(crown==2)pavilion(p-P{0.,h*1.038},.7*w,.429*w,seed,ivory,0,2,false);
          else pavilion(p-P{0.,h*1.032},.717*w,.39*w,seed,ivory,1,2,false);
       }
    }
};
// Piers and portal are a single physical opening. No paint is ever
// placed across it after the advancing column has been drawn.
struct Gate {
    P origin;
    double scale;
    int side,id;
    Paint g;
    bool visibleGate()const{return bounds(origin.x-1210.*scale,origin.y-2010.*scale,origin.x+1320.*scale,origin.y+191.*scale);}
    void under()const{
       if(!visibleGate())return;
       Place archway(origin,scale);
       C shade=tint(g.ink,g.earth,.41);
       // Depth of the vault. The moving column is brightest as it
       // steps out of this pool of shadow. The further edge is broken.
       for(int i=0;i<9;i++){
           double u=double(i)/8.;
           double bottom=116.-76.*u,high=-726.+278.*u;
           Stroke shadow({-1026.,-297.});
           shadow.L({-938.+71.*u,bottom*.741}).Q({-161.,bottom*.872},{437.,bottom},8)
              .L({1213.-113.*u,bottom*.764}).L({1031.,-266.})
              .L({381.,high}).Q({-131.,high-107.},{-617.,high+17.},5);
           Opacity form(.071+.042*(1.-u));
           paint(shadow,i%2?g.deep:shade);
       }
       double radius=side==RED?426.:375.;
       double apex=(id==1?961.:1017.)-164.;
       Stroke passage=arch({0.,0.},radius+13.,apex+9.,2);
       Stroke vault=arch({0.,-106.},radius-57.,apex-257.,2);
       for(auto j=vault.p.rbegin();j!=vault.p.rend();++j)passage.L(*j);
       paint(passage,tint(g.ink,g.earth,.281),g.ink,6.1);
       pen(vault,g.earth,10.2);
       // The inside of the portal is darker, with a brass-studded door folded to each side.
       for(int s:{-1,1}){
          double x=s*(side==RED?423.:374.);
          P inner={x-s*51.,-97.};
          paint({{x,0},inner,inner-P{0,498.},{x,-451.}},shade,g.ink,4.);
          paint({{x,0},{x-s*33.,-13.},{x-s*33.,-416.},{x,-457.}},g.deep,g.ink,3.5);
          for(int j=0;j<8;j++){
             P p={x-17.*s,-48.-j*45.};
             disk(p,6.,g.fillet,g.ink,1.31);
          }
       }
    }
    void draw()const{
       if(!visibleGate())return;
       Place archway(origin,scale);
       const double w=id==1?916.:979.;
       const double r=side==RED?426.:375.;
       double ht=id==1?961.:1017.,top=ht-164.;
       // Two flat piers, shaded spandrel and the protective crest.
       Stroke mouth=arch({0.,0.},r,top,2);
       Stroke surround=mouth;
       surround.L({w,0.}).L({w,-ht}).L({-w,-ht}).L({-w,0.});
       paint(surround,g.wall,g.ink,9.);
       {
           Clip clear(surround);
           swatch({-w,0},{w,0},{w,-ht},{-w,-ht},g.base,g.earth,g.wall,g.light);
           for(int k:{-1,1}){
               P corner={k*w*.779,0.};
               wall(corner,w*.379,ht,id*27+k,g);
           }
           double pad=r*.35;
           Stroke panel=arch({0.,0.},r+pad,top+72.,2);
           paint(panel,g.light,g.earth,11.);
           Stroke fold=arch({0.,0.},r+pad*.743,top+61.,2);
           paint(fold,g.base,g.trim,11.);
           Stroke crown=arch({0.,0.},r+pad*.57,top+41.,2);
           paint(crown,g.wall,g.light,8.16);
           pen(arch({0.,0.},r+pad*.226,top+19.,2),g.plaster,14.1);
           pen(arch({0.,0.},r+pad*.091,top+5.,2),g.earth,16.3);
           pen(mouth,g.deep,22.7);
           if(screen(154.)>3.){
              Dice D(id*121+418);
              for(int j=0;j<89;j++){
                 double x=D.f(-w*.826,w*.861),y=D.f(-ht*.97,-.18*ht);
                 double width=D.f(5.,67.);
                 {Opacity p(.273);line({x,y},{x+width,y+D.f(-3.,3.)},D.p(.56)?g.light:g.base,D.f(.56,8.24));}
              }
           }
       }
       pen(mouth,g.ink,4.);
       for(int k:{-1,1}){
          double x=k*(r+131.);
          seal({k*(r-.026*w),-top+65.},68.3,g,g.trim);
          pillar({x,1.},464.,46.,g);
          onyx({x,-551.},91.,157.,g,id);
          plinth({k*(w+r)*.5,5.},(w-r)*.99,81.,g);
          Stroke edge({k*(r+147.),-267.});
          edge.L({k*(r+147.),-top-86.}).L({k*64.,-top-86.});
          pen(edge,g.ink,13.7);pen(offset(edge,{-3.4*k,6.43}),g.plaster,6.9);
       }
       // The central balcony projects from the flat gate.
       eave({0.,-ht+43.},1.478*w,74.,g,21);
       battlement({0.,-ht-32.},1.353*w,81.,19,g);
       if(side==RED){
           for(int s:{-1,1}){
              P p={s*811.,0.};
              corner(p,406.,918.,76.,.421,id*181+s,g);
              plinth(p,449.,97.,g);
              plinth(p-P{0.,381.},421.,51.,g);
              onyx(p-P{0.,154.},97.,163.,g,0);
              oriel(p-P{0.,544.},246.,264.,g,s+6,true);
              battlement(p-P{0.,918.},410.,71.,6,g);
              pavilion(p-P{0.,993.},349.,213.,id+32*s,g.milk(.64),3,2,s<0);
           }
           pavilion({0.,-ht-74.},706.,316.,id*217,g.milk(.47),4,3,true);
       }else{
           for(int s:{-1,1}){
               Bastion{{s*822.,-11.},490.,1017.+51.*(id%2),61+id+s,g}.paintStone(id==2?3:2);
           }
           if(id==2){
               portico({0.,-ht-91.},761.,213.,5,g.milk(.47),7,true);
               battlement({0.,-ht-321.},798.,86.,12,g.milk(.3));
               pennon({0.,-ht-348.},399.,331.,id,g,false);
           }else{
               pavilion({0.,-ht-76.},527.,281.,id+431,g.milk(.689),1,3,true);
               for(int s:{-1,1})pavilion({s*396.,-ht-67.},202.,165.,id+479+s,g.milk(.27),0,1,false);
           }
       }
    }
};
inline Gate west(const View&v){return {v.ground(-6360.,2210.),v.scale(2210.),RED,0,fired(v,RED,2210.,.197)};}
inline Gate east(const View&v,int id){
    auto h=post(v,id==1?gateA():gateB());
    return {h.foot,h.scale,BLUE,id,fired(v,BLUE,h.z,.106,.036*id)};
}
inline void gates(const View&v,bool top){
    if(v.calf)return;
    for(auto gateway:{east(v,2),east(v,1),west(v)}){
        if(top)gateway.draw();else gateway.under();
    }
}
}
