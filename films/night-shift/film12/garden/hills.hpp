#pragma once
#include "terraces_of_gold.hpp"
namespace album {
// The silhouette of a mountain is laid in with the same lapis wash as
// the sky. The smaller facets are nested inside it like a seam of agate.
inline void rockFloret(P foot,double size,C hue,int seed){
    if(!visible(foot,size*1.4))return;
    Dice g(seed);
    Place on(foot,size);
    C sepia=tint(0x26364a,hue,.43),crown=tint(hue,0xcfb675,.43);
    double turn=.13*sin(seed*3.1+timeL*2.3);
    C green=tint(hue,jade,.62);
    for(int j=0;j<8;j++){
       double a=g.f(-2.78,-.24)+turn,l=g.f(.43,1.06);
       P tip=vec(a)*l,mid=mix(P{},tip,.57)+P{g.f(-.1,.11),-.18};
       blade({},mid,tip,g.f(.094,.18),j%2?green:crown,sepia,.022);
    }
    for(int i=0;i<3;i++){
       P tip=vec(-2.16+i*.55+turn)*g.f(.60,1.23);
       pen(Stroke({0,0}).Q(tip*.7+P{-.14,.08},tip,7),sepia,.033);
       if((i+seed)%2)floret(tip,.13,shade(pink,1.19),carmine,5,sepia);
       else ellipse(tip,.085,.11,glint,sepia,.028,turn+i-1.);
    }
}
inline void crag(P p,double r,double h,int seed,C hue,int level){
    if(!bounds(p.x-r*1.42,p.y-h*1.31,p.x+r*1.42,p.y+h*.69))return;
    Place region(p,{r,0},{0,h});
    Dice g(seed);
    C inkline=tint(hue,0x392940,.59),lit=tint(hue,0xfcd6ab,.46);
    C veil=tint(hue,0xa7c9c5,level==0?.29:.14);
    Stroke ridge({-1.15,.08});
    struct Cleft{P peak;double width;int id;};
    vector<Cleft> fissures;
    int n=g.pick(5)+8;
    double spatial=g.f(-.26,.17),lean=g.f(-.19,.15);
    double law=g.f(.76,1.24);
    for(int i=0;i<n;i++){
        double t=(i+1.)/n,dx=2.22/n;
        double x=-1.13+2.22*t+dx*g.f(-.23,.20);
        double u=x-spatial;
        double v=-pow(max(.02,1.-1.31*u*u),law)*g.f(.757,1.008)+g.f(-.041,.066);
        if(i==n-1)v=.04;
        P a=ridge.p.back(),b={x+v*.28*lean,v};
        P middle=mix(a,b,g.f(.28,.69));
        double sign=(b.y<a.y)?1.:-1.;
        double distance=length(a-b);
        P q=middle+P{g.f(-.15,.15)*distance,g.f(-.12,.07)*distance};
        P peak=mix(a,q,g.f(.29,.79))+P{sign*g.f(.016,.063),-g.f(.008,.054)};
        if(g.p(.71)){
            ridge.Q({peak.x-g.f(.018,.055),a.y},peak,5);
            ridge.Q({q.x,q.y-g.f(.013,.039)},q,4);
        }else ridge.B(a+P{.047,-.038},q+P{-.02,.003},q,7);
        ridge.B(q+P{g.f(.01,.07),-.008},b+P{-g.f(.007,.06),-g.f(.004,.092)},b,9);
        fissures.push_back({b,dx,seed+i*633});
    }
    Stroke rock=ridge;
    rock.L({1.24,.68}).L({-1.23,.68});
    paint(rock,veil,inkline,.0048);
    {
       Clip clip(rock);
       // Three layers of mineral colour. Each follows the outer contour but
       // descends into a broader and warmer tongue toward the valley floor.
       for(int i=2;i>=0;i--){
           Stroke swell;
           double width=.016+.018*i;
           double ht=i==2?.94:i==1?.91:.836;
           for(auto v:ridge.p){
              P c={v.x+width*sin(8.4*v.y+i+seed),v.y*ht+.076+i*.21+width*.51*cos(19.27*v.x)};
              swell.L(c);
           }
           swell.L({1.41,.66}).L({-1.41,.66});
           C a=tint(hue,lit,(2-i)*.116);
           paint(swell,shade(a,.94-.031*i),tint(hue,inkline,.34),.0028);
       }
       for(auto [a,w,s]:fissures){
           Dice ink(s);double sign=ink.p(.5)?1.:-1.;
           double l=ink.f(.25,.75);
           double ty=ink.f(.086,.23);
           P b=a+P{w*ink.f(-.32,.44),ty};
           P b1=b+P{-sign*.048,.027};
           P b2=b+P{-sign*.011,.062};
           P c=b2+P{ink.f(-.14,.09),l*.54};
           P d=c+P{ink.f(-.047,.019),l*.40};
           Stroke vein(a);
           vein.B(a+P{sign*ink.f(.003,.043),.03},b+P{-.026,-.051},b,10)
               .Q(b+P{-.018*sign,.031},b1,5).Q(b1+P{.013*sign,.022},b2,5)
               .B(b2+P{.013,.126},c+P{.087,-.031},c,12)
               .Q(c+P{-.036,.068},d,7);
           Stroke glow=vein;
           glow.B(c+P{sign*ink.f(.03,.094),-.07},b+P{sign*.136,.028},b+P{sign*.042,.066})
               .Q(b+P{sign*.016,.044},b+P{sign*.025,-.01})
               .Q(a+P{sign*.057,.031},a);
           C strip=ink.p(.5)?shade(hue,ink.f(.77,.92)):tint(hue,lit,ink.f(.26,.77));
           paint(glow,strip);
           pointLine(vein,.00465,tint(inkline,hue,.19),.85,.14);
           for(int i=0;i<2;i++){
               Stroke echo;
               double dy=ink.f(.006,.019);
               for(int j=0;j<21+3*i;j++){
                   P p=vein.p[j];
                   echo.L(p+P{(.007+.013*i)*sign+.004*sin(18*p.y+s),dy});
               }
               pointLine(echo,i?.00284:.00461,i?shade(strip,.89):lit,.0,.02);
           }
           // The ledge of the outcrop is picked out in a pair of dry strokes.
           int n=ink.pick(3)+2;
           for(int i=0;i<n;i++){
               P root=i==1?b:mix(b1,b2,i*.38);
               double r=ink.f(.024,.095);P q=root+P{sign*r,ink.f(-.013,.019)};
               Stroke shelf(root);
               shelf.Q(mix(root,q,.54)+P{0,ink.f(-.034,.009)},q,5)
                    .Q(q+P{.021*sign,.006},q+P{.012*sign,.026},6);
               pointLine(shelf,.00481,tint(inkline,hue,.24));
           }
           // Short runs of hatch and veins taper back to blank colour.
           for(int i=0;i<(level>0?14:9);i++){
               P origin=i%2?a:b;
               P v=origin+P{ink.f(-.06,.05),ink.f(.005,.089)};
               double k=ink.f(.004,.023);
               P e=v+P{ink.f(-.011,.016),k};
               if(i%3)line(v,e,i%2?inkline:lit,ink.f(.0011,.0046));
               else ellipse(e,ink.f(.002,.0079),ink.f(.002,.0047),ink.p(.5)?inkline:lit);
           }
       }
       Stroke highlight;
       for(auto a:ridge.p)highlight.L(a+P{.002,.011});
       pen(highlight,lit,.0032);
       for(int i=0;i<43;i++){
          auto a=ridge.p[g.pick(int(ridge.p.size()))];
          a.y+=g.f(.019,.163);
          double x=g.f(.006,.093);
          Stroke cut(a);
          cut.Q(a+P{x*.47,-g.f(.0,.012)},a+P{x,.001});
          pointLine(cut,g.f(.0024,.0055),g.p(.6)?shade(veil,.81):lit);
       }
    }
    pen(ridge,inkline,.0043);
    if(level){
       for(auto [a,w,id]:fissures){
          if(rnd(id,572)<.38)rockFloret(a,.030+.037*rnd(id),hue,id);
       }
    }
}
}
