#pragma once
#include "palace.hpp"

namespace shore::courtArt {
using namespace ford;
// Chalk, red earth, washed ochre, old verdigris and the palest blue.
// No two adjacent houses have quite the same sun on the front.
inline Paint lime(const Paint&base,int seed,double tinting=.8){
    static constexpr C samples[]={
        0xe1b676,0xd79261,0xefca8b,0xecaa72,0xf6d9aa,0xf2cf9a,0xd28f57,0xbf855b,
        0xd2c78a,0xb6b991,0xf5dda6,0xd09f6b,0xebad75,0xd59261,0xe8c587,0xf5d48a,
        0xe6c780,0xc4d6ae,0x91b7b0,0xbacbb7,0x7ca69e,0xa9c6bd,0xd4d3ae,0xf7edbd};
    auto g=base;
    uint32_t n=hash(uint32_t(seed)*72477u+1763u);
    int k=(base.side==RED?int(n%17):int(n%24));
    if(g.side==BLUE&&n%5==1)k=18+n%6;
    C c=samples[k];
    double t=.66+.29*rnd(seed,187);
    auto daylight=[&](C old,double l){return tint(old,shade(c,l),t*tinting);};
    g.earth=daylight(g.earth,.583);
    g.base=daylight(g.base,.811);
    g.wall=daylight(g.wall,.987);
    g.light=daylight(g.light,1.349);
    g.plaster=daylight(g.plaster,1.917);
    if(n%17==4){g.silk=0x8f311d;g.silkLit=0xeb8832;}
    if(n%17==1){g.silk=0x976421;g.silkLit=0xf4b72e;}
    return g;
}
inline void longShadow(P p,double w,double h,int seed,C shade){
   if(!bounds(p.x-.9*w,p.y-.4*h,p.x+w+1.7*h,p.y+.9*h))return;
   double q=.113+.063*rnd(seed,97);
   P a=p-P{.509*w,0},b=p+P{.49*w,0};
   P dir={h*(.72+.11*rnd(seed,74)),h*q};
   {Opacity dim(.176);paint({a,b+P{0.,-.22*h},b+dir+P{.13*h,-.03*h},b+dir+P{.03*h,.05*h},a+dir+P{-.12*h,.031*h},a+P{-.04*h,.008*h}},shade);}
   {Opacity dim(.229);paint({a,b-P{0.,.19*h},b+dir+P{0.,-.06*h},b+dir,a+dir},shade);}
   {Opacity dim(.273);blade(p-P{w*.63,.007*h},p+P{w*.233,h*.066},p+P{w*.777,0.},h*.123,shade);}
}
// A door left ajar, one leaf of a shutter, or a square dark opening.
inline void littleDoor(P p,double w,double h,int seed,const Paint&g,bool shutter){
    if(!bounds(p.x-w,p.y-h*1.42,p.x+w,p.y+h*.17))return;
    double s=screen(w);
    if(s<2.05){rect(p.x-w*.47,p.y-h,w*.94,h,tint(g.deep,g.earth,.27));return;}
    bool arc=seed%4!=0;
    C shade=tint(g.ink,g.deep,.48+.16*cos(1.71*seed));
    if(arc)onyx(p,w,h,g,seed,shade);
    else {
        rect(p.x-w*.572,p.y-h,w*1.144,h,g.base,g.earth,.04*w);
        rect(p.x-w*.448,p.y-h*.917,w*.896,h*.917,shade);
        line(p+P{-.54*w,-h},p+P{.51*w,-h},g.light,.096*w);
        line(p+P{-.448*w,0.},p+P{-.448*w,-.93*h},g.earth,.059*w);
        line(p+P{.39*w,0.},p+P{.39*w,-.879*h},g.base,.086*w);
    }
    if(shutter&&s>4.1){
       P hinge=p+P{-.411*w,-.014*h},edge=hinge+P{-.313*w,-.121*h};
       paint({hinge,edge,edge-P{0.,.597*h},hinge-P{0.,.662*h}},g.trim,g.ink,.033*w);
       line(hinge-P{0.,.156*h},edge-P{0.,.157*h},g.silkLit,w*.063);
       disk(hinge-P{.083*w,.341*h},w*.034,g.shine);
    }
    if(s>6.5){
       P a=p+P{-.633*w,-.02*h},b=p+P{.66*w,-.02*h};
       line(a,b,g.earth,h*.099);
       line(a,b,g.light,h*.047);
       for(int s:{-1,1})disk(p+P{s*.577*w,-.887*h},w*.063,g.plaster);
    }
}
inline void silkLine(P a,P b,const Paint&g,int seed){
   if(screen((b-a).len())<7.8)return;
   Dice D(7436+seed);
   auto string=[&](double x){
       return mix(a,b,x)+P{0.,(b-a).len()*.042*sin(pi*x)};
   };
   double d=(b-a).len();
   pen(Stroke(a).Q(string(.5)+P{0.,.032*d},b,9),g.ink,.006*d);
   for(int i=0;i<4;i++){
      double x=(.21+i+D.f(.07,.29))*.199,w=D.f(.089,.136),h=D.f(.086,.241)*d;
      P p=string(x),q=string(x+w);
      double phi=timeL*1.48+seed*2.374+i*1.8;
      P offset={h*(.132+.16*cos(phi)),h};
      P l=p+offset,r=q+offset*.93,mid=(l+r)*.5;
      C c=(i+seed)%3==0?g.plaster:((i+seed)%3==1?g.trim:g.light);
      Stroke cloth(p);
      cloth.L(q).Q((q+r)*.5+P{.13*h,.0},r,4)
           .Q(mid+P{.017*h,.131*h*sin(phi)},l,4)
           .Q((l+p)*.5+P{.092*h,.0},p,4);
      paint(cloth,c,g.earth,.0039*d);
      line(mix(l,p,.173),mix(r,q,.169),tint(c,g.shine,.62),h*.066);
   }
}
struct Dwelling {
    int id;
    double w,h,d,tilt;
    Paint g;
    void upper(P p,double height,int n,int floor)const{
       int seed=id+floor*57;
       double cell=w/n;
       int picked=(seed*17)%n;
       for(int j=0;j<n;j++){
          double s=screen(cell);
          P q=p+P{(-.5+(j+.5)/n)*w,-height*.168};
          if(!visible(q,max(cell,height)*1.23))continue;
          int k=seed+j;
          double width=min(.537*cell,.396*height);
          bool bay=(j==picked)&&(seed%3==2||seed%5==0);
          if(bay&&s>7.1){
              oriel(q-P{0.,.059*height},.687*cell,.563*height,g,k,k%3!=0);
          }else if((k%5==1)&&s>5.4){
             for(int i:{-1,1}){
                littleDoor(q+P{i*width*.412,-.081*height},width*.613,height*.454,k+i*9,g,false);
             }
             plinth(q-P{0.,height*.037},width*1.78,height*.07,g);
             line(q-P{width*.72,height*.696},q+P{width*.74,-height*.696},g.plaster,height*.061);
          }else if(k%7==3&&s>8.){
             jaali(q-P{0.,.119*height},cell*.576,height*.377,g,4);
             line(q-P{cell*.367,.573*height},q+P{cell*.367,-.573*height},g.light,height*.061);
          }else{
             littleDoor(q-P{0.,.03*height},width,height*.502,k,g,(k%4==0));
          }
          if(j>0&&seed%4!=0&&s>10.){
             P f=q+P{-.471*cell,.057*height};
             line(f,f-P{0.,.76*height},g.earth,height*.03);
             line(f+P{.02*cell,.006*height},f+P{.02*cell,-.766*height},g.light,height*.027);
          }
       }
       plinth(p,w*1.034,height*.087,g);
    }
    void rooftop(double top,int n)const{
       P p={0.,top},dir={d,-tilt*d};
       bool roof=(id%7==2||id%11==7);
       double H=min(w*.42,h*.369);
       if(roof){
          P a=p-P{.535*w,0},b=p+P{.535*w,0},f=dir*.5-P{0.,H*.743};
          C roof=tint(g.earth,g.roof,.44);
          paint({a,b,b+f,a+f},roof,g.ink,H*.034);
          paint({b,b+f,b+dir},g.earth,g.ink,H*.034);
          line(a+f,b+f,g.light,H*.069);
          if(screen(w)>24.)for(int i=0;i<16;i++){
              P m=mix(a,b,(i+.37)/16.);
              line(m,m+f,tint(roof,g.light,i%3?.236:.416),w*.0091);
          }
          line(a,b,g.ink,H*.063);
       }else {
          P r=p+P{.501*w,0.};
          P a=r-P{1.003*w,0.},b=r+dir;
          double rise=H*.281;
          paint({r,r-P{0.,rise},b-P{0.,rise},b},g.earth,g.ink,H*.034);
          line(r-P{0.,rise},b-P{0.,rise},g.light,H*.061);
          paint({a,a+dir,a+dir-P{0.,rise},a-P{0.,rise}},g.wall,g.ink,H*.021);
          rect(a.x+d,a.y+dir.y-rise,w,rise,g.base,g.earth,H*.029);
          line(a+dir-P{0.,rise},b-P{0.,rise},g.light,.041*H);
          if(id%6==1){
             P q=p+P{-.132*w,-.179*H};
             corner(q,.57*w,H*.693,d*.38,tilt,id+66,g);
             for(int j:{-1,1})littleDoor(q+P{j*w*.129,-.083*H},w*.117,H*.451,id*2+j,g,false);
             plinth(q-P{0.,H*.631},w*.612,H*.167,g);
          }else if(id%4==1&&w>240.){
             P q=p+P{.12*w,-.293*H};
             pavilion(q,.543*w,.437*w,id+38,g,1,2,false);
          }else if(id%5==4&&screen(w)>5.1){
             P a=p+P{-.453*w,-.816*H},b=p+P{.423*w,-.752*H};
             line(a,p-P{.45*w,0.},g.earth,H*.037);line(b,p+P{.423*w,.0},g.ink,H*.043);
             silkLine(a,b,g,id);
          }
          if(id%3==0)battlement(p-P{0.,H*.119},w,H*.413,n*3+1,g,id%2);
          else {
             rect(a.x,p.y-rise,w,rise,g.wall,g.earth,H*.026);
             line(a-P{0.,rise},r-P{0.,rise},g.plaster,.052*H);
             if(screen(w)>16.1){
                for(int i=1;i<n*2;i++){
                    double x=-w*.5+i*w/(n*2);
                    line({x,p.y-.21*H},{x,p.y-.147*H},g.earth,.061*H);
                }
             }
          }
       }
       eave(p+P{0.,.094*H},w*1.07,.16*H,g,n*3);
    }
    void draw()const{
       if(!bounds(-w*.87,-h*1.8-d,w*.612+d,h*.317))return;
       longShadow({},w,h,id,g.ink);
       int floors=h>603.?3:(h>349.?2:1);
       double level=h/floors;
       int n=std::clamp(int(w/(level*.534)),1,5);
       corner({},w,h,d,tilt,id,g);
       for(int i=0;i<floors;i++){
          P west={w*.5,-i*level};
          P far=west+P{d,-d*tilt};
          if(screen(d)>3.8){
             for(int j=0;j<2;j++){
               P p=mix(west,far,.227+.473*j)-P{0.,.267*level};
               P b=p+P{.17*d,-.17*tilt*d};
               paint({p,b,b-P{0.,level*.399},p-P{0.,level*.399}},g.ink);
               line(p,b,g.base,.037*level);
             }
          }
          if(i)line(west,far,g.ink,level*.061);
       }
       int enter=(id*23+3)%n;
       plinth({},w*1.038,level*.083,g);
       for(int j=0;j<n;j++){
          P p={w*((j+.5)/n-.5),-level*.061};
          double span=w/n;
          if(j==enter){
             double r=min(level*.466,span*.735),height=level*.733;
             littleDoor(p,r,height,id+91,g,true);
             if(screen(w)>16.){
                P a=p-P{.61*r,.0},b=p+P{.613*r,.0};
                P d={-.078*r,.098*level};
                paint({a,b,b+d,a+d},g.light,g.earth,level*.017);
                line(a+d,b+d,g.base,level*.053);
             }
          }else{
             littleDoor(p-P{0.,.204*level},min(level*.349,span*.453),level*.391,id+j+771,g,false);
          }
       }
       for(int i=1;i<floors;i++)upper({0.,-level*i},level,n,i);
       if(id%4==2||id%8==3){
           P q={w*((enter+.5)/n-.5),-.515*level};
           awning(q,min(.982*w,w/n*1.193),level*.411,id,g,id%8!=3);
       }
       rooftop(-h,n);
    }
};
inline void house(P p,double w,double h,int id,const Paint&base,double angle=0.,bool reverse=false,double saturation=.76){
    if(!bounds(p.x-w,p.y-h*1.588-w*.36,p.x+w*1.02,p.y+h*.433))return;
    Place lot(p,P{reverse?-1.:1.,angle},P{0.,1.});
    Paint g=lime(base,id,saturation);
    double d=w*(.17+.204*rnd(id,58));
    Dwelling{id,w,h,d,.291+.257*rnd(id,433),g}.draw();
}
}
