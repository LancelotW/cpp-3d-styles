#pragma once
#include "color.hpp"
namespace shore::nymphaea {
using namespace ford;
// A bead of river water. The lower lip borrows the colour of what it rests on.
inline void tear(P p,double size,C ground,double roll=0.){
    if(screen(size)<.43||!visible(p,size*2))return;
    Place lens(p,size,roll);
    C dim=tint(ground,0x153b3d,.6),deep=tint(ground,0x243027,.47);
    ellipse({.31,.27},1.07,.632,dim);
    ellipse({0,0},.939,.697,tint(ground,0x669b84,.37),deep,.085);
    paint(Stroke({-.923,-.13}).B({-.23,-.22},{-.27,-.49},{.453,-.39}).Q({.96,-.15},{.87,.21}).Q({.99,-.58},{.09,-.674}).Q({-.78,-.733},{-.923,-.13}),tint(deep,0x3d857a,.4));
    paint(Stroke({-.69,.348}).Q({-.28,.779},{.28,.578}).Q({.81,.43},{.86,.05}).Q({.37,.49},{-.69,.348}),tint(ground,sugar,.81));
    ellipse({-.4,-.288},.24,.115,0x88fffde2,0,.1,-.48);
    disk({.59,.12},.082,white);
}
struct Petal {
    P a,b,c,d;
    double half,lean=0,curl=0;
    int seed;
    P center(double t)const{return bez(a,b,c,d,t);}
    P normAt(double t)const{
       P drift=mix((d-a).unit(),bezder(a,b,c,d,t).unit(),.43);
       return drift.unit().perp();
    }
    P at(double s,double t)const{
        double arc=4.*t*(1.-t);
        double w=pow(max(0.,arc),.94)*(.70+.59*t)*(1.+.063*sin(t*6.+seed*.54));
        w*=half*(1.+lean*s*(.73-.34*t));
        P n=normAt(t);
        return center(t)+n*(w*s)+n.perp()*(w*curl*s*s*(.76+.31*sin(t*4.2)));
    }
};
// The following two families of wash are deliberately narrow at the tip.
// Distinct layers prevent the pink and yellow from mixing to orange.
inline void valva(const Petal& g,double lit,double roseStrength,double ribs,C sugarBase=0xffefda,C root=0xc16869,C edge=0x902f43){
    double len=(g.a-g.d).len();
    if(!visible((g.a+g.d)*.5,len*1.1+g.half))return;
    double detail=fadeDetail(g.half,5.,19.),fine=fadeDetail(g.half,18.,58.);
    int N=screen(g.half)>12?22:10;
    Stroke rim;
    for(int j=0;j<=N;j++)rim.L(g.at(-1,j/double(N)));
    for(int j=N-1;j>0;j--)rim.L(g.at(1,j/double(N)));
    C tip=tint(0xe5627a,0xaa173d,roseStrength);
    C skin=tint(sugarBase,shade(0xe3a3a1,lit),.15+.29*roseStrength);
    C low=tint(root,0x6b1237,.19+.39*roseStrength);
    C base=col3(low,skin,tip,.58,.52);
    C lineCol=tint(edge,0x6f3636,.31);
    paint(rim,base,lineCol,.047);
    if(screen(g.half)<3)return;
    {
        Clip inner(rim);
        // Folded, loaded brush. The shadow is asymmetrical about each central vein.
        int m=7+int(detail*10),n=5+int(detail*8);
        auto glaze=[&](double s,double u){
            double x=(s+1.)*.5;
            double ridge=.048*cos(s*6.8+.66*g.seed)+.019*sin(16.6*s+u*2.);
            C middle=tint(skin,0xf2b293,.14);
            C tintBase=col3(low,tint(low,middle,.53),middle,step(-.05,.70,u+.035*s),.37);
            double pinch=.07*sin(g.seed*1.29-.2)+.079*cos(s*1.78);
            C c=tint(tintBase,tip,step(.501+pinch,1.096,u)*(.8+.19*roseStrength));
            double fold=step(.06,.965,s*.805+.18*sin(u*5.+.7*g.seed));
            double shadeGap=.137*(1.-lit)+.19*fold+.064*sin(g.seed*.639)+.07*step(.32,1.,-s);
            c=tint(c,edge,sat(shadeGap*step(1.,.35,u)+.147*step(.73,1.,s*s)));
            c=shade(c,.937+.2*lit-.143*x+ridge*(1.-u*.56));
            return c;
        };
        P prev[15];C before[15];
        for(int k=0;k<=n;k++) {
           double v=-1.+2.*k/n;prev[k]=g.at(v,0.);before[k]=glaze(v,0.);
        }
        for(int j=1;j<=m;j++){
            double e=j/double(m);
            P first=g.at(-1.,e);C left=glaze(-1,e);
            for(int k=1;k<=n;k++){
                double r=-1.+2.*k/n;
                P next=g.at(r,e);C right=glaze(r,e);
                swatch(prev[k-1],prev[k],next,first,before[k-1],before[k],right,left);
                prev[k-1]=first;first=next;before[k-1]=left;left=right;
            }
            prev[n]=first;before[n]=left;
        }
        // A bloom of red pigment comes down between the fine, convergent veins.
        Dice die(g.seed*167+19293);
        for(int k=0;k<7;k++){
           double s=die.f(-.91,.91),v=die.f(.52,.9);
           P a=g.at(s+.02,.993),b=g.at(s-.04,(1.+v)*.5),q=g.at(s+.012,v);
           double w=die.f(.012,.056);
           blade(a,b,q,w,tint(tip,skin,die.f(.23,.57)));
        }
        if(detail>0){
           Opacity veil(detail);
           int lines=11+int(6*ribs);
           for(int k=0;k<lines;k++){
              double s=mix(-.96,.96,(k+die.f(.04,.95))/lines);
              double bend=die.f(-.12,.09),a=die.f(.045,.33),z=die.f(.67,.995);
              double phase=die.f(-2,2);
              Stroke vein;
              for(int j=0;j<=12;j++){
                double t=mix(a,z,j/12.);
                double r=s+bend*sin(pi*t)+.014*sin(t*11.+phase);
                vein.L(g.at(r,t));
              }
              C tinting=die.p(.47)?tint(root,skin,die.f(.29,.73)):tint(sugarBase,0xfff5d9,die.f(.15,.9));
              taper(vein,tinting,die.f(.009,.024),.006);
           }
        }
        // The back rolls over into the light. A little split in the keel appears at its tip.
        Stroke fold;
        for(int i=0;i<=N;i++){double u=i/double(N);fold.L(g.at(.18*cos(.54*g.seed)*sin(pi*u),u));}
        taper(fold,tint(sugarBase,0xfff7d2,.42),.053,.008);
        if(fine>0.){
           Opacity veil(fine);
           for(int k=0;k<23;k++){
               double u=die.f(.442,.988),s=die.f(-.9,.97);
               P a=g.at(s,u),b=g.at(s+.004,min(.995,u+die.f(.001,.021)));
               line(a,b,die.p(.5)?tint(edge,skin,die.f(.39,.88)):sugarBase,.0085);
           }
        }
    }
    // Edge left ragged where petal presses petal.
    Stroke l,r;
    for(int j=0;j<=N;j++){double t=j/double(N);l.L(g.at(-1,t));r.L(g.at(1,t));}
    taper(l,lineCol,.038,.017);
    taper(r,edge,.042,.018);
    Stroke border;
    for(int j=2;j<N;j++)border.L(g.at(-.949-.025*sin(4.*j/N),j/double(N)));
    taper(border,tint(white,sugarBase,.33),.019,.027);
}
inline void pistil(P p,double side){
    Place shell(p,side,-.06);
    ellipse({-.08,.32},1.26,.622,0x9e5120,0x712d21,.047);
    paint(Stroke({-.74,.266}).Q({-.336,-.23},{-.604,-.71}).Q({.053,-.938},{.71,-.744}).Q({.459,-.14},{.76,.287}).Q({-.06,.669},{-.74,.266}),0xe09427,0xa0461c,.027);
    ellipse({0,-.717},.727,.277,0xeeb833,0x954221,.035);
    Dice grain(47);
    for(int k=0;k<20;k++){
        double u=k/20.,a=k*2.3999,r=.58*sqrt(u);
        P v=el(a,r,.383)+P{.029,-.722};
        double w=grain.f(.056,.093);
        ellipse(v,w,w*.73,0x925420);ellipse(v+P{-.013,-.036},w*.74,w*.442,0xf4dd68);
    }
    for(int i=0;i<=11;i++){
        double f=i/11.;
        P a={mix(-.658,.654,f),-.574+.085*sin(f*pi)},d={a.x*.72,.095};
        ribbon(a,a+P{0,.169},d+P{-.061,-.17},d,i%4?0xf7d050:0x98451c,.021);
    }
}
inline void stamens(P c,double radius,int count,int layer){
   Place cluster(c,radius,0.);
   Dice dice(layer*21+6732);
   for(int k=0;k<count;k++){
      double t=mix(layer==0?pi:0.,layer==0?tau:pi,(k+.44)/count)+dice.f(-.12,.12);
      double s=dice.f(.87,1.04);
      P root=el(t,.7,.33)+P{0,.37},tip=el(t,1.63*s,.42)+P{.035,-dice.f(.43,1.07)};
      P b=root+P{(tip.x-root.x)*.5,-.56}+P{dice.f(-.32,.24),-.29};
      double w=dice.f(.018,.051);
      pen(Stroke(root).Q(b,tip,8),0x8c341c,w*1.72);
      pen(Stroke(root+P{-.01,0}).Q(b+P{-.011,0},tip,8),dice.p(.48)?0xf2bd31:0xfddd6d,w);
      P a=tip-(b-tip).unit()*dice.f(.089,.225);
      double r=dice.f(.036,.069);
      line(a,tip,0x9a441d,r*2.43);
      line(a,tip,dice.p(.43)?0xffd958:0xf3a82c,r*1.63);
      line(a,a+P{-.017,-.024},dice.p(.27)?glisterGold:0xffed89,r*1.2);
   }
}
inline void bloom(const View&,P calyx,double size,double angle,int seedno=0){
   if(!visible(calyx,size*9.1))return;
   Place stalk(calyx,size,angle);
   int i=seedno;
   // Each petal grows from a different side of the same calyx.
   auto petal=[&](P a,P b,P c,P d,double half,double lean,double curl,double lit,double blush) {
       ++i;
       valva({a,b,c,d,half,lean,curl,97+i*17},lit,blush,.97,0xffedd1,0xc16d6c,0x883045);
   };
   auto bract=[&](P a,P b,P c,P d,double half,double lean,double curl,double lit) {
       ++i;
       valva({a,b,c,d,half,lean,curl,20+i*21},lit,.06,.81,0xb8bd70,0x325d3a,0x443d28);
   };
   bract({-.35,.04},{-2.7,-1.65},{-5.54,-1.29},{-7.45,-2.14},.59,.16,.11,.58);
   bract({.29,.05},{2.68,-.7},{5.27,-1.42},{6.85,-2.97},.72,.19,.24,.79);
   petal({-.53,-.51},{-2.45,-1.75},{-3.73,-4.58},{-5.10,-5.33},1.05,-.04,.14,.87,.67);
   petal({.09,-.27},{-.48,-2.35},{-1.63,-5.23},{-.98,-7.49},1.36,.05,.17,.94,.55);
   petal({.32,-.66},{2.67,-2.51},{3.18,-5.33},{4.67,-5.95},1.32,.26,-.14,.61,.81);
   petal({-.27,-.76},{-2.27,-2.72},{-2.73,-5.46},{-3.38,-6.97},1.12,.11,.19,.93,.37);
   petal({.12,-.51},{1.66,-2.05},{1.65,-5.47},{2.06,-7.38},1.43,.09,.16,.64,.49);
   petal({-.24,-.28},{-.62,-2.29},{.22,-4.63},{.35,-6.51},1.13,.12,.13,1.,.26);
   petal({-.82,-.39},{-3.98,-1.43},{-4.69,-3.53},{-6.79,-4.52},1.03,-.06,-.18,.95,.33);
   petal({.63,-.75},{2.81,-1.39},{4.25,-4.92},{6.49,-4.83},1.24,.07,-.2,.7,.67);
   petal({-.44,-.46},{-2.22,-1.67},{-3.28,-3.98},{-3.72,-5.88},1.18,-.07,.14,.74,.51);
   petal({.43,-.46},{2.11,-1.96},{2.45,-3.95},{3.14,-5.99},1.18,-.03,.12,.76,.57);
   petal({-.29,-.83},{-1.48,-2.97},{-1.37,-4.29},{-1.31,-5.62},1.02,.18,.26,1.,.24);
   petal({.34,-.86},{1.03,-2.37},{1.09,-4.4},{1.09,-5.94},1.08,.05,.24,1.,.21);
   P heart={-.07,-3.47};
   ellipse(heart+P{.09,.28},2.14,.87,0xc37620,0x783c22,.037);
   stamens(heart,1.21,47,0);pistil(heart,.997);stamens(heart,1.14,39,1);
   petal({-.4,-.31},{-2.76,-1.76},{-4.84,-1.91},{-7.17,-2.76},.89,-.23,-.16,.91,.42);
   petal({.22,-.85},{3.64,-2.04},{4.54,-2.64},{6.81,-3.22},.95,.13,.11,.74,.59);
   petal({-.37,-.45},{-2.59,-2.23},{-2.22,-3.64},{-3.23,-4.77},1.02,.13,.15,.99,.24);
   petal({.18,-.67},{2.47,-1.83},{2.64,-3.31},{3.35,-5.03},1.06,.09,.06,.81,.31);
   petal({-.27,-.14},{-2.62,-1.49},{-4.37,-1.69},{-5.67,-3.65},.99,.16,-.13,.91,.34);
   petal({.29,-.08},{2.11,-.94},{4.16,-2.65},{5.434,-3.879},1.01,-.1,-.21,.66,.55);
   petal({-.09,.06},{-1.36,-1.15},{-.94,-2.48},{-1.66,-3.92},1.15,-.11,.13,.91,.32);
   petal({.22,.15},{1.37,-1.26},{1.31,-2.94},{2.14,-3.85},1.21,-.03,.26,.75,.55);
   petal({.13,.07},{-.57,-1.33},{-.78,-2.28},{-.47,-3.47},1.13,-.19,.16,.88,.28);
   petal({.13,.21},{-2.76,.53},{-4.43,-.32},{-5.97,-1.25},.548,.15,-.23,.76,.65);
   petal({-.14,.19},{2.12,.37},{4.13,-.95},{5.18,-1.92},.78,-.23,.09,.63,.69);
   petal({-.04,.29},{-1.47,.37},{-2.16,-.62},{-3.28,-2.25},.876,-.12,.17,.69,.33);
   petal({.08,.24},{1.53,.08},{2.35,-1.24},{3.14,-2.41},.898,.21,.1,.7,.78);
   petal({-.09,.31},{-.14,-.52},{.58,-1.58},{.61,-2.28},.934,.05,.15,.76,.73);
   bract({-.06,.38},{-.83,.39},{-2.3,.22},{-3.71,-.67},.32,.21,.16,.63);
   bract({-.12,.4},{1.31,.61},{2.19,.21},{2.65,-.28},.21,-.09,.23,.47);
   tear({-4.83,-2.07},.139,0xefafa2,-.05);
   tear({-4.48,-1.88},.071,0xfdbba3,.21);
   tear({2.73,-2.82},.105,0xf5c3b6,-.07);
   tear({-.83,-2.39},.058,0xf6ccba,-.12);
}
}
