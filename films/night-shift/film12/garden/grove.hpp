#pragma once
#include "illumination.hpp"
namespace album {
inline double breeze(P p,double phase=0){
   return .48*sin(3.73*timeL+p.x*.018+p.y*.014+phase)+.34*sin(1.72*timeL-p.x*.009+phase*.81)+.18*sin(5.1*timeL+.021*p.y-phase);
}
inline double backdraft(double dist,double scale=174){
   return step(-1.23,-.22,dist/scale)*step(1.68,0,dist/scale);
}
inline void leaflets(P p,double scale,double phase,C a,C b,int n=7){
    if(!visible(p,scale*1.55))return;
    Place local(p,scale);
    double wind=.12*breeze(p,phase);
    for(int k=0;k<n;k++){
        double t=-1.42-(k*.976)*1.68;
        t=-1.62+1.3*sin(k*2.41+phase)+.07*sin(timeL*3+k+.04*p.x)+wind;
        P b0=vec(t)*(.68+.55*rnd(k,int(phase*50),123));
        P c={b0.x*.29-.14*sin(phase+k),b0.y*.8};
        blade({0,0},c,b0,(k%2?.105:.155),k%3?a:b,hunter,.018);
        if(screen(1)>14&&k%2==0)pen(Stroke({0,0}).Q(c,b0*.89,5),tint(a,ivory,.43),.021);
    }
}
inline void tuft(P p,double r,int kind,int seed,C colour=0){
   if(!visible(p,2*r))return;
   Dice g(seed);
   double wind=breeze(p,seed)*.16;
   Place at(p,r,wind);
   C greens[]={grass,olive,jade,sage,0x517754,0x38815f};
   C a=greens[g.pick(6)],e=tint(a,hunter,.61),hi=tint(a,white,.39);
   if(screen(1)<2.8){pen({{-.54,-.37},{0,0},{.44,-.6}},e,.10);return;}
   for(int i=0;i<5;i++){
      double an=g.f(-2.95,-.27),j=g.f(.35,.72);
      P t=vec(an)*j;blade({0,0},{t.x*.22,t.y*.92},t,g.f(.08,.145),i%2?a:e);
   }
   if(kind<1)return;
   int count=kind==4?1:g.pick(3)+1;
   for(int j=0;j<count;j++){
      P t={g.f(-.54,.54),g.f(-1.43,-.65)};
      P u={g.f(-.09,.09),-.5};C cols[]={ivory,peach,leaf,tulip,lilac,0x6b5499,rose,white};
      C c=colour?colour:cols[(kind+seed%8+8)%8];
      pen(Stroke({0,0}).Q(u,t,5),e,g.f(.031,.056));
      if(screen(1)>10)blade(t*.51,{t.x*.49+.25,t.y*.73},t*.67+P{.32,-.02},.114,hi,e,.021);
      if(kind==1||kind==5)floret(t,g.f(.17,.28),c,kind==5?goldink:ochre,5,screen(1)>17?umber:0,g.f());
      else if(kind==2){
         Place b(t,1,atan2(t.x,-t.y));
         paint(Stroke({0,.15}).Q({-.22,.14},{-.20,-.25},5).Q({-.09,-.12},{0,-.32},5).Q({.12,-.09},{.17,-.27},4).Q({.26,.09},{0,.15},5),c,shade(c,.58),.032);
         blade({0,.09},{-.17,-.14},{.06,-.24},.12,shade(c,1.35));
      }else if(kind==3){
         for(int i=0;i<4;i++)blade(t,t+vec(i*.81-2.91)*.34,t+vec(i*.71-2.63)*.34,.15,shade(c,.75+i*.13));
         disk(t,.072,leaf);
      }else{
          disk(t,.11,c,umber,.029);
          for(int i:{-1,1})blade(t,t+P{.25*i,.08},t+P{.27*i,-.05},.091,hi,e,.035);
      }
   }
}
inline void meadow(double x,double y,double w,double h,double stepSize,int seed,C tintC,C lineC,int kind=0){
   if(!bounds(x-35,y-35,x+w+35,y+h+35))return;
   if(tintC)rect(x,y,w,h,tintC,lineC,.93);
   int n=std::ceil(w/stepSize),m=std::ceil(h/stepSize);double dx=w/n,dy=h/m;
   for(int j=0;j<m;j++){
       if(!bounds(x-30,y+j*dy-stepSize,x+w+30,y+(j+1)*dy+12))continue;
       for(int i=0;i<n;i++){
          Dice g(seed+499*i+j*4812);P p={x+(i+g.f(.12,.94))*dx,y+(j+g.f(.14,.97))*dy};
          if(!visible(p,dx*1.22))continue;
          double s=g.f(.17,.42)*min(dx,dy);
          int k=g.pick(9);
          if(k>5)k=0;
          if(kind>0&&g.p(.43))k=kind;
          tuft(p,s,k,seed+j*317+i*3191);
          P q=p+P{dx*g.f(-.53,.52),dy*g.f(-.6,.59)};
          for(int l=0;l<g.pick(4)+1;l++){
              P v=q+P{g.f(-4,4),g.f(-2.4,2.4)};
              line(v,v+P{g.f(1.4,3.1),g.f(-.8,.1)},g.p(.5)?lineC:shade(lineC,1.29),g.f(.36,.67));
          }
       }
   }
}
inline void roseBloom(P c,double r,int seed,C base=carmine){
    if(!visible(c,1.36*r))return;
    Dice g(seed);
    Place b(c,r,g.f(-1.9,1.9));
    C out=tint(ink,base,.26);
    for(int layer=2;layer>=0;layer--){
       int n=4+layer;
       double phase=layer*1.63;
       double l=layer==2?.95:layer==1?.672:.408;
       for(int i=0;i<n;i++){
          double a=i*tau/n+phase+g.f(-.17,.19);
          P u=vec(a)*l*g.f(.88,1.14),v=u.perp()*g.f(.85,1.12);
          Stroke h(u*.12-v*.1);
          h.B(u*.31-v*.34,u*.68-v*.68,u*.93-v*.48,6).Q(u*1.1-v*.28,u*.96-v*.11,4).Q(u*1.13+v*.32,u*.85+v*.43,5).B(u*.58+v*.61,u*.43+v*.19,u*.12-v*.1,5);
          C e=tint(base,white,g.f(.02,.4)+.105*(2-layer));
          paint(h,e,out,.034);
          if(screen(1)>12){
             ribbon(u*.66-v*.43,u*.88-v*.29,u*.96-v*.03,u*.835+v*.14,tint(e,ivory,.42),.035,5);
             ribbon(u*.25,u*.61-v*.07,u*.5+v*.08,u*.73+v*.27,shade(e,.7),.028,5);
          }
       }
    }
    scroll({0,0},.217,-1.,5.89,claret,.066,14);
    disk({-.03,.03},.051,gold);
}
inline void eglantine(P base,double h,int seed,C bloom=carmine){
    if(!visible(base+P{0,-.53*h},h*.86))return;
    Dice g(seed);double wave=breeze(base,seed),pass=backdraft(cam.center.x-base.x);
    Place at(base,h/100);
    int n=5+g.pick(4);
    for(int i=0;i<n;i++){
       double a=(i+g.f(.0,1.))/n;
       P p={mix(-53,53,a)+4.6*wave+pass*8.,-g.f(51,105)+sq(a-.5)*68.};
       P first={g.f(-5,5),-23},ctr={p.x*.99-g.f(-23,23),p.y*.36-27};
       Stroke v({0,0});v.B(first,ctr,p);
       pen(v,hunter,1.39);pen(v,sage,.74);
       for(int j=1;j<=6;j++){
          double s=j/7.5;
          P q=bez({0,0},first,ctr,p,s);int l=j%2?1:-1;
          P u=vec(g.f(-1.36,.58)-.4)*g.f(7.,15.);
          u.x*=l;
          P c=q+u*.52+P{1.1,-4.7};C a=shade(jade,g.f(.71,1.31));
          blade(q,c,q+u,.43*length(u),a,pine,.52);
          pen(Stroke(q).Q(c,q+u*.89,6),shade(a,1.37),.42);
          if(j%3==0)line(q+P{0,.6},q+P{-2.5*l,-1.2},pine,.64);
       }
       P t=p+P{2.4*sin(timeL*4.75+seed+i)+2.,g.f(-5.,.4)};
       line(p,t,hunter,.9);
       if(g.p(.74))roseBloom(t,g.f(6.1,11.9),seed+i*273,shade(bloom,g.f(.89,1.15)));
       else{
           almond(t,5.4,2.95,-1.67,bloom,claret,.55);
           for(int j:{-1,1})blade(t+P{0,8},t+P{j*3.,3},t+P{j*4.,-1},3.,jade,pine,.47);
       }
    }
    leaflets({0,0},21.,seed,sage,grass);
}
inline void iris(P base,double h,int seed,C petals=0x65518c){
    if(!visible(base+P{0,-.5*h},h*.83))return;
    Place b(base,h/105);Dice g(seed);double wind=4*breeze(base,seed)+8*backdraft(cam.center.x-base.x);
    for(int j=0;j<10;j++){
       double f=g.f(-49,49);P q={f+wind,-g.f(44,79)+.43*abs(f)};P c={f*.2+g.f(-4,4),q.y*.91};
       blade({g.f(-4,4),0},c,q,g.f(4.1,9.8),shade(jade,g.f(.88,1.4)),pine,.63);
       pen(Stroke({0,0}).Q(c,q,7),pistachio,.41);
    }
    for(int j=0;j<3;j++){
       P top={-31.+j*29.+g.f(-6.,6)+wind,-g.f(65,91)-(j==1?13:0)};
       pen(Stroke({0,-3}).Q({top.x*.36,-57},top),pine,1.76);
       Place r(top,g.f(.67,1.08),g.f(-.39,.36));
       for(int i:{-1,1}){
          Place q({0,0},1,0,i<0);
          Stroke h({0,0});h.B({0,-8},{-4,-17},{2,-18}).Q({8,-22},{8,-14}).Q({9,-7},{0,0});
          paint(h,shade(petals,g.f(1.,1.38)),night,.64);
          h=Stroke({0,-.5});h.B({8,-11},{18,-6},{16,.3}).Q({17,6},{10,6}).Q({10,2},{0,-.5});
          paint(h,shade(petals,g.f(.89,1.23)),night,.68);
          pen(Stroke({0,0}).Q({11,-4},{13,2}),leaf,1.08);
          line({.7,-3},{4,-13},ivory,.63);disk({10.7,1.2},.64,white);
       }
       disk({0,-1},2.,gold,umber,.57);
    }
}
// Layered leaves follow the calligraphic axis of a flame cypress.
inline void cypress(P foot,double height,double width,int seed,C cone=pine){
   if(!bounds(foot.x-width*.71,foot.y-height*1.06,foot.x+width*.71,foot.y+3))return;
   Dice g(seed);
   double phase=g.f(-pi,pi);
   double tilt=g.f(-.09,.09),osc=breeze(foot,phase);
   double tip=width*(tilt+.044*osc),skew=g.f(-.23,.19);
   auto core=[&](double t){
      return P{foot.x+tip*t*t+width*(.013*sin(4*pi*t+phase)+skew*sq(t)*sq(t)*sq(t)),foot.y-height*(.055+.945*t)};
   };
   auto span=[&](double t){
      t=sat(t);return width*(.539*sqrt(max(0.,sin(pow(t,.72)*pi)))*(1.-.24*t)+.09*step(.96,.76,t)*step(.64,.81,t))*(.97+.03*sin(48*t+phase));
   };
   P trunk=core(.19);
   // The cut under the dark foliage is often only a brush-width high.
   // A few flutes and a flared pair of roots catch the side light.
   Stroke bark(foot+P{-.145*width,.81});
   bark.Q(foot+P{-.076*width,-height*.003},foot+P{-.062*width,-height*.031},6)
       .Q(foot+P{-.033*width,-height*.063},trunk).L(trunk+P{.087*width,0})
       .Q(foot+P{.049*width,-height*.041},foot+P{.086*width,-height*.013},6)
       .Q(foot+P{.104*width,-height*.004},foot+P{.152*width,.21},5)
       .Q(foot+P{.033*width,-1.4},foot+P{-.023*width,1.25},7)
       .Q(foot+P{-.049*width,-1.06},foot+P{-.145*width,.81},5);
   paint(bark,0x9b5934,ink,.87);
   {
       Clip shadeBark(bark);
       paint(Stroke(foot+P{.004*width,3.}).Q(foot+P{.051*width,-height*.018},trunk).L(trunk+P{width*.36,0}).L(foot+P{.34*width,4.}),0x75402e);
       for(int j=0;j<7;j++){
          double d=(j-3.)*.035*width;
          P q=foot+P{d,3.21};
          Stroke cut(q);
          cut.B(foot+P{d*.54,-height*.009},foot+P{d*.32+1.7*sin(phase+j),-height*.042},foot+P{d*.47,-height*.084},11);
          pen(cut,j%3==0?0x64382e:(j==2?peach:0xc57a47),j==2?.84:.47);
       }
   }
   for(int j:{-1,1}){
       tuft(foot+P{j*.134*width,1.27},width*(.071+.032*rnd(seed,j)),0,seed*43+j);
   }
   Stroke h;
   for(int i=0;i<=85;i++){double t=i/85.;h.L(core(t)+P{span(t)*(1.+.016*sin(129*t+phase)),0});}
   for(int j=84;j>=0;j--){double t=j/85.;h.L(core(t)-P{span(t)*(1.+.021*cos(117*t+phase)),0});}
   C e=tint(cone,deep,.58);paint(h,shade(cone,.88),e,1.57);
   if(screen(width)<6)return;
   Clip limit(h);
   for(int sign:{-1,1}){
       Stroke cut(core(.0));for(int i=1;i<61;i++){
            double t=i/60.;cut.L(core(t)+P{span(t)*(.52+.14*sin(t*9+phase))*sign,0});
       }for(int i=60;i>=0;i--){double t=i/60.;cut.L(core(t)+P{span(t)*sign,0});}
       paint(cut,shade(cone,sign<0?1.115:.79));
   }
   int scaleN=std::clamp(int(height/10.),17,68);
   double h0=height/scaleN;
   for(int j=0;j<scaleN;j++){
      double t=(j+g.f(.21,.61))/scaleN;
      P p=core(t);
      int m=std::clamp(int(span(t)/(h0*.67)),2,15);
      for(int k=-m;k<=m;k++){
         double u=(k+g.f(-.4,.41))/m;
         P a=p+P{span(t)*u,g.f(-.4,.4)*h0};
         P up={h0*(-u*g.f(.17,.82)+.02*osc),-h0*g.f(.66,1.71)};
         P across=up.perp()*.27;
         C hue=tint(shade(cone,g.f(.81,1.09)),u<-.5?pistachio:jadite,g.f(.04,.32)*(1.-.22*u));
         Stroke v(a);v.Q(a+up*.34+across, a+up,4).Q(a+up*.44-across,a,4);
         paint(v,hue,e,.35);
         if((k+j)%3==0){
            line(a+up*.13,a+up*.77,tint(hue,leaf,.19),.425);
            if(g.p(.29))disk(a+up*.38,.093*h0,shade(leaf,.74));
         }
         if(g.p(.25)){
            P z=a+P{.56*h0,-.41*h0};
            pen(Stroke(z).Q(z+P{-.03*h0,-.54*h0},z+up,4),shade(cone,.75),.6);
         }
      }
   }
   Stroke spine;for(int i=1;i<42;i++)spine.L(core(i/43.));pen(spine,tint(cone,olive,.47),.58);
   for(int sign:{-1,1}){
      Stroke k;
      for(int i=1;i<90;i++){double t=i/90.;k.L(core(t)+P{span(t)*.93*sign,0});}
      pen(k,tint(cone,leaf,.27),.8);
   }
}
struct Sprig{
   P point;double r;int seed;double bend;int colour;
};
inline void barkStroke(P a,P b,P c,P d,double r,double end,C wood,C outline,int n,bool grain){
    if(!visible((a+d)*.5,length(d-a)+r*2+5))return;
    Stroke silhouette,edge,vein;
    vector<P> side;side.reserve(n+1);
    for(int i=0;i<=n;i++){
       double u=i/double(n);P v=norm(bez(a,b,c,d,u+.006)-bez(a,b,c,d,u-.006)).perp();
       double s=mix(r,end,u)*(1.+.11*sin(11.45*u+a.x));
       P p=bez(a,b,c,d,u);
       silhouette.L(p+v*s);side.push_back(p-v*s);
       edge.L(p-v*(s*.62));vein.L(p-v*(s*.20));
    }
    for(auto i=side.rbegin();i!=side.rend();i++)silhouette.L(*i);
    paint(silhouette,wood,outline,r>.84?.49:.33);
    if(grain){
       pen(edge,tint(wood,peach,.57),max(.42,.11*r));
       pen(vein,tint(wood,ink,.46),max(.36,.08*r));
    }
}
inline void blossom(P p,double r,int seed,C tint1,C tint2){
   if(!visible(p,2*r))return;
   Dice g(seed);
   P center=p;
   if(screen(r)<1.12){disk(p,1.4*r,tint1);return;}
   int count=3+g.pick(6);
   for(int i=0;i<count;i++){
      P q=center+vec(i*2.4+seed)*g.f(.17*r,1.76*r);
      double s=g.f(.46,.96)*r;
      if(i%2==0){
          P u=vec(g.f(-pi,pi))*s*2.05;
          blade(q,q+u*.52+P{0,-.29*s},q+u,.79*s,shade(jade,g.f(.84,1.45)),pine,.32);
      }
   }
   for(int i=0;i<count;i++){
      P q=center+vec(i*2.4+seed)*g.f(.08*r,1.69*r);
      double s=g.f(.49,1.1)*r;
      floret(q,s,g.p(.78)?tint1:tint2,i&1?ochre:rose,5,screen(s)>3?tint(tint2,claret,.49):0,g.f());
      if(screen(s)>5.4){
         for(int j=0;j<5;j++){
             P u=vec(j*tau/5+.2)*s;
             line(q+u*.18,q+u*.47,tint(tint2,carmine,.44),.31);
         }
         disk(q,.12*s,leaf);
      }
   }
}
inline P barkAnchor(P foot,double h,double span,int seed,double u){
    Dice g(seed);g.f();
    double u0=g.f(.23,.37);
    P fork=foot+P{g.f(-.09,.09)*span,-h*u0};
    P a=foot+P{g.f(-.17,.17)*span,-h*g.f(.1,.2)};
    P b=fork+P{g.f(-.08,.08)*span,h*.16};
    return bez(foot,a,b,fork,u);
}
inline void fruitTree(P foot,double h,double span,int seed,C bloom1=ivory,C bloom2=pink,int type=0){
    if(!bounds(foot.x-span*.88,foot.y-h*1.25,foot.x+span*.88,foot.y+h*.06))return;
    Dice g(seed);vector<Sprig> buds;buds.reserve(500);
    C wood=type?0x885239:0x71443a,out=0x432e33;
    double sway=breeze(foot,seed),wake=backdraft(cam.center.x-foot.x,span*.44)*step(520.,180.,abs(cam.center.y-foot.y));
    double tilt=g.f(-.18,.16)*span;
    double u0=g.f(.23,.37);
    P fork=foot+P{g.f(-.09,.09)*span,-h*u0};
    P a=foot+P{g.f(-.17,.17)*span,-h*g.f(.1,.2)};
    P b=fork+P{g.f(-.08,.08)*span,h*.16};
    double thick=h*.022;
    barkStroke(foot,a,b,fork,thick,thick*.66,wood,out,20,true);
    for(int s:{-1,1}){
       P e=foot+P{g.f(.049,.091)*h*s,g.f(-.006,.007)*h};
       barkStroke(foot+P{0,-.045*h},foot+P{.014*h*s,-.015*h},e+P{-.037*h*s,-.027*h},e,thick*.57,.25,wood,out,10,true);
    }
    int m=6+g.pick(4);
    for(int j=0;j<m;j++){
       double u=(j+g.f(-.31,.28))/(m-1);
       double extent=mix(-.444,.444,u);
       P reach={foot.x+span*extent+tilt,foot.y-h*(1.0-1.31*sq(u-.5)+g.f(-.084,.084))};
       reach.x+=h*(.014*sway+.014*wake);
       P elbow=fork+(reach-fork)*g.f(.40,.56)+P{span*g.f(-.079,.082),g.f(-.013,.05)*h};
       P start=fork+P{g.f(-.003,.003)*span,g.f(-.005,.003)*h};
       P guide=start+P{(elbow.x-start.x)*g.f(.0,1.),(elbow.y-start.y)*g.f(.26,1.12)};
       P hook=elbow+P{g.f(-.053,.053)*span,g.f(-.003,.068)*h};
       barkStroke(start,guide,hook,elbow,thick*g.f(.28,.59),thick*.19,shade(wood,g.f(.91,1.21)),out,12,true);
       P mid=elbow+P{g.f(-.08,.08)*span,(reach.y-elbow.y)*.52};
       P last=reach+P{g.f(-.079,.077)*span,h*g.f(.01,.12)};
       barkStroke(elbow,mid,last,reach,thick*.243,.36,wood,out,14,true);
       int n=5+g.pick(6);
       for(int k=0;k<n;k++){
          double v=(k+g.f(.15,1.))/n;
          P u=bez(elbow,mid,last,reach,v);double side=k%2?1:-1;
          P q=u+P{span*side*g.f(.026,.16),-h*g.f(.026,.146)};
          q.x+=h*(.011*breeze(q,j)+.017*wake);P c=u+(q-u)*.69+P{span*g.f(-.05,.05),h*g.f(.0,.065)};
          P d=q+P{span*g.f(-.017,.017),h*g.f(.01,.05)};
          barkStroke(u,c,d,q,.78+thick*.04,.16,wood,out,8,false);
          buds.push_back({q,h*g.f(.008,.017),int(g.pick(200000)),side,0});
          int tips=2+g.pick(4);
          for(int l=0;l<tips;l++){
              P t=bez(u,c,d,q,g.f(.14,.97));
              P e=t+P{span*g.f(-.038,.038),-h*g.f(.007,.053)};
              pen(Stroke(t).Q(t+P{.4*(e.x-t.x),.09*(e.y-t.y)},e,5),wood,.56);
              buds.push_back({e,h*g.f(.006,.013),int(g.pick(300000)),side,int(g.pick(5))});
          }
       }
    }
    for(auto& s:buds){
       if(!visible(s.point,s.r*3))continue;
       if(type==1&&s.colour!=0){
           for(int i=0;i<5;i++){
              P v=vec(tau/5*i+s.seed)*s.r*mix(1.07,2.6,rnd(s.seed,i,308));
              blade(s.point,s.point+v*.42+P{0,-.6*s.r},s.point+v,s.r*.82,shade(jade,.92+.39*rnd(s.seed,i)),hunter,.47);
           }
           if(s.colour==1){
               disk(s.point,s.r*.94,ochre,umber,.49);disk(s.point+P{-.28*s.r,-.37*s.r},s.r*.33,peach);
           }
       }else blossom(s.point,s.r,s.seed,bloom1,bloom2);
    }
    for(int i=0;i<39;i++){
       auto&sp=buds[(i*113)%buds.size()];
       double u=fract(timeL*(.27+.10*rnd(i,seed))+rnd(seed,i,345));
       P p=sp.point+P{h*(.14*u+.041*sin(u*14+i)+.12*wake)*u,h*(.57*u+.32*u*u)};
       if(p.y>foot.y-1||!visible(p,8))continue;
       P v=vec(10.9*u+i)*sp.r*.49;
       blade(p-v,p+v.perp()*.77,p+v,sp.r*(.22+.51*abs(sin(13*u+seed+i))),rnd(i,seed)<.6?bloom1:bloom2,tint(bloom2,rose,.32),.35);
    }
    for(int j=-3;j<4;j++)tuft(foot+P{j*h*.018,h*(.007+.004*sin(j))},g.f(.032,.061)*h,j&1?1:0,seed+j*117);
}
}
