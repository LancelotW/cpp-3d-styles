#pragma once
#include "bower.hpp"
namespace shore::wild {
// The old riverside fig has grown its own colonnade of stilt roots.
// The trunk and its longer branches remain still as a shiver passes
// through the long hanging roots in separate waves.
inline void buttressRoot(P start,P base,double diameter,int id,const Grove&g){
   double lean=sin(id*2.138);
   P mid=mix(start,base,.53);
   Bough b={start,mix(start,mid,.45)+P{diameter*2.32*lean,0},mid-P{diameter*.33,0},base};
   Stroke core;
   for(int i=0;i<=32;i++){
      double u=i/32.;
      P q=b.at(u);
      double wave=.13*sin(47.*u+id)+.31*cos(19.*u-id);
      q.x+=wave*diameter*sin(pi*u);
      core.L(q);
   }
   woods::twig(core,diameter,g,.463,true,id,1);
   auto below=core;
   std::reverse(below.p.begin(),below.p.end());
   woods::twig(below,diameter*.71,g,.26,true,id+11);
   for(int s:{-1,1}){
      P a=core.p[19];
      P tip=base+P{(s+.37*lean)*diameter*1.61,diameter*.21};
      P c=core.p[30]+P{diameter*.19*s,0.};
      woods::twig(Stroke(a).Q(c,tip,12),diameter*.471,g,.107,true,id+s);
      {Opacity contact(.64);ellipse(tip-P{diameter*.71*s,0},diameter*1.34,.084*diameter,g.line);}
   }
   for(int j=0;j<4;j++){
      P a=core.p[13+2*j];
      P b=core.p[27-j]+P{.32*diameter,0};
      P c=mix(a,b,.31)+P{diameter*.87*cos(j*3.81),0};
      taper(Stroke(a).Q(c,b,11),j%2?g.line:tint(g.light,g.bark,.39),diameter*.093,.029);
   }
}
inline void figTree(P base,double k){
   if(!bounds(base.x-657.*k,base.y-815.*k,base.x+353.*k,base.y+56.*k))return;
   Place tree(base,P{-k,0},P{0,k});
   const Grove&g=cool;
   auto air=[&](P p,int phase=871){return wind(p,-.017*p.y,phase);};
   Bough bole{{.0,0.},{-18.,-94.},{39.,-173.},{-21.,-286.}};
   Bough old{bole.at(.31),{66.,-147.},{63.,-239.},{156.,-262.}};
   Bough side{old.d,{244.,-276.},{339.,-233.},air({405.,-339.})};
   Bough upper{bole.at(.79),{-46.,-338.},{121.,-443.},air({16.,-715.})};
   Bough elbow{side.at(.339),{223.,-337.},{357.,-341.},air({397.,-418.})};
   Bough open{old.at(.77),{147.,-281.},{111.,-408.},air({239.,-573.})};
   for(int j=0;j<12;j++){
       Dice d(4981u+2317u*j);
       double x=-186.+j*46.+d.f(-27.,29.);
       double top=-d.f(372.,542.)-31.*sin(j*1.174);
       woods::crown(air({x,top}),d.f(136.,197.),.217*sin(j*1.73),3916+j,
          j%3?jadeShade:cool,.711,d.f(.051,.367));
   }
   for(auto [b,w,id]:{std::tuple{open,38.,991},std::tuple{elbow,19.,127}})
      woods::twig(b.stroke(23),w,g,.136,true,id,1);
   for(int j=0;j<17;j++){
      Dice d(j*231u+8256u);
      P p={d.f(-32.,169.),d.f(-347.,-246.)};
      P r={d.f(-62.,156.),d.f(-44.,4.)};
      buttressRoot(p,r,d.f(3.,17.),7187+j,g);
   }
   for(int j=0;j<6;j++){
      double f=.147+j*.134;
      P o=side.at(f);
      int id=7184+j*61;
      tassel(o,-o.y*(.44+.387*cos(j*2.174)),id,4.+6.*rnd(j),g);
      P tip=air(o+P{83.+18.*sin(j*3.255),-163.+53.*cos(j*2.45)});
      woods::twig(Stroke(o).Q(mix(o,tip,.43)+P{-47.,0.},tip,15),6.+13.*rnd(j,971),g,.091,true,id);
      const Grove& species=j%3?cool:jadeShade;
      woods::crown(tip,79.+43.*rnd(j,178),.31*cos(4.*j),id+13,species,.93,.3+.37*rnd(j,816));
   }
   for(int j=0;j<5;j++){
      double f=.093+.166*j;
      P o=elbow.at(f);
      P end=o+P{12.+33.*sin(2.81*j),-13.+13.*cos(3.41*j)};
      tassel(end,84.+46.*sin(1.48*j),441+j,7.+3.*cos(j),g);
   }
   P x=side.at(.79);
   P y=side.at(.2);
   creeper({y,y+P{14.,124.},air(x+P{-47.,131.}),x},2.91,734,jadeShade);
   creeper({{69.,-375.}, {155.,-115.}, {226.,-186.}, {309.,-262.}},1.96,385,sap,.71);
   P r=side.at(.271),t=side.at(.418);
   buttressRoot(r,{207.,-18.},15.,1312,g);
   buttressRoot(t,{238.,-22.},8.,3791,g);
   tassel(t,211.,7135,6.,g,true);
   tassel(old.at(.461),136.,1391,4.,g,true);
   Stroke overhang=old.stroke(27);overhang.B(side.b,side.c,side.d,29);
   woods::twig(overhang,69.,g,.066,true,1395,1);
   Stroke great=bole.stroke(27);great.B(upper.b,upper.c,upper.d,39);
   {
      Clip ground(Stroke({{-520.,-1200.},{1210.,-1200.},{1210.,41.},{126.,9.},{-116.,6.},{-520.,24.}}));
      woods::twig(great,96.,g,.117,true,416,1);
   }
   buttress({},147.,496,g);
   whorl(old.at(.521),14.,.643,177,g);
   whorl(bole.at(.691),11.,.074,432,g);
   epiphyte(old.at(.354)+P{36.,6.},42.,1379,fern);
   epiphyte(side.at(.221)-P{0.,11.},29.,1371,fern);
   for(int j=0;j<5;j++){
       P p=old.at(.306+j*.154);
       P t=air(p+P{19.+17.*cos(1.31*j),-31.+23.*sin(2.896*j)});
       golden::spray(t,47.+21.*rnd(j,871),-.16+cos(2.91*j),331+j,sap,.41);
   }
   // The thinnest branch hangs its burden over the opening in the leaves.
   Bough thread{side.at(.688),side.at(.703)+P{81.,-6.},air({412.,-253.}),air({487.,-296.})};
   woods::twig(thread.stroke(22),10.,g,.079,true,8143);
   P e=thread.at(.802);
   tassel(e,81.,5873,3.7,g);
   for(int j=0;j<7;j++){
       int id=3721+j;
       double f=.129*j+.111;
       P p=thread.at(f);
       P q=air(p+P{23.*sin(j*1.91),-21.+13.*cos(j*4.43)});
       woods::crown(q,24.+23.*rnd(j,134),.24*cos(j),id,j%3?cool:star,.77,.476);
       if(j%2==1)golden::spray(q,35.+21.*rnd(j,171),1.196,id,jadeShade,.566);
   }
   for(int j=0;j<26;j++){
       Dice d(372u+j*161u);
       P p={-81.+j*19.1+d.f(-27.,27.),d.f(-379.,-252.)-.0007*j*j*j*j*.141};
       const Grove& species=j%3?cool:j%2?jadeShade:iron;
       woods::crown(air(p),d.f(42.,86.),d.f(-.533,.273),1372+j,species,.867,d.f(.21,.622));
   }
}
// The broken blades of a river plantain. Every split in the lamina stops
// at the midrib. The detached ends take the wind a little later than it.
inline void oar(P base,P elbow,P tip,double width,int id,const Grove&g,double light){
   if(!visible(mix(base,tip,.5),length(base-tip)+width*1.63))return;
   auto rib=[&](double t){return quad(base,elbow,tip,t);};
   auto dy=[&](double t){return (mix(elbow-base,tip-elbow,t)).unit().perp();};
   auto shape=[&](double t){
       return width*pow(max(0.,4.*t*(1.-t)),.56)*(.731+.461*t);
   };
   auto edge=[&](double t,int side,double deep=1.){
       double wave=gust(timeL*1.41,id+17.4*t);
       double reach=.954+.079*sin(t*12.+4.61*id)+.046*cos(23.*t+id*.491)+.043*wave;
       return rib(t)+dy(t)*(side*shape(t)*deep*reach);
   };
   C low=col3(g.deep,g.green,g.sun,light,.599);
   C high=tint(low,g.light,.147+.234*light);
   for(int side:{-1,1}){
      Dice d(uint32_t(id)*97u+uint32_t(side)*131u);
      int n=11+d.pick(10);
      for(int j=0;j<n;j++){
          double a=j/double(n),b=(j+1.)/n;
          P rootA=rib(max(.0,a-.088)),rootB=rib(max(.0,b-.088));
          double slit=d.p(.29)?.017*d.f(.37,1.063):.0;
          P margin=edge(a,side),curl=edge(min(1.,b-slit),side);
          P m=edge((a+b)*.5,side,d.f(.914,1.036));
          C face=side>0?tint(g.shade,low,.817):tint(low,high,.333);
          face=tint(face,d.p(.57)?g.sun:g.deep,d.f(.016,.147));
          Stroke segment(rootA);
          P crease=mix(margin,rootA,.61)-dy(a)*(.03*width*side);
          segment.Q(crease,margin,4).Q(m,curl,5).Q(mix(curl,rootB,.41),rootB,4);
          paint(segment,face);
          taper(Stroke(rootA).Q(crease,margin,4),tint(high,face,.43),width*.052,width*.016);
          if(side<0)line(margin,m,tint(high,face,.13),width*.036);
       }
   }
   Stroke ribbone(base);ribbone.Q(elbow,tip,21);
   taper(ribbone,g.line,.16*width,.013*width);
   taper(offset(ribbone,{-.061*width,0.}),tint(g.light,g.green,.531),.127*width,.011*width);
}
inline void plantain(P base,double h,int id,const Grove&g){
   if(!bounds(base.x-1.37*h,base.y-1.55*h,base.x+1.37*h,base.y+.16*h))return;
   Place tree(base,h);
   Dice d(uint32_t(id)*1987u+43u);
   P heart={d.f(-.11,.12),-.36};
   woods::twig(Stroke({0.,0.}).Q({.019,-.21},heart,17),.065,g,.751,true,id);
   for(int j=0;j<13;j++){
      double u=(j+d.f(.04,.947))/13.;
      double x=(2.*u-1.);
      double dx=gust(timeL,id+.21*j)*.054;
      P a=heart+P{x*.091,.041*x*x};
      P b=wind(heart+P{x*d.f(.45,.627),-d.f(.364,.777)},.023,id);
      P end={x*d.f(.771,1.12)+dx,-d.f(.843,1.21)+.781*x*x};
      double l=d.f(.237,.837);
      C c=col3(g.shade,g.green,g.sun,d.f(.22,.76));
      P from={a.x*.543,-.116};
      taper(Stroke(from).Q(a- P{0.,.112},mix(a,b,.38),8),c,.046,.011);
      oar(a,b,end,d.f(.061,.136),id+j*149,g,l);
   }
   for(int j=0;j<9;j++){
      P p={.041*d.f(-1.,1.),d.f(-.327,-.161)};
      P q={d.f(-.113,.271),d.f(-.061,.041)};
      taper(Stroke(p).Q(mix(p,q,.5)+P{d.f(-.047,.062),.0},q,7),tint(g.bark,g.green,d.f(.023,.313)),.039,.003);
   }
}
// Bamboo culms bend as a group. Their fine branchlets take the wind
// independently, with a short unpainted interval between the nodes.
inline void canes(P p,double h,int seed,const Grove&g,int count=11){
   if(!bounds(p.x-h,p.y-1.58*h,p.x+h,p.y+.141*h))return;
   Place tuft(p,h);
   Dice d(uint32_t(seed)*171u+187u);
   for(int j=0;j<count;j++){
      int id=seed+31*j;
      double s=d.f(-.437,.439);
      double wake=gust(timeL*.871,id*.041);
      double w=d.f(.009,.024);
      double r=d.f(.671,1.28);
      P foot={s*.247,d.f(-.014,.011)};
      P head={s+.064*wake,-r};
      P bow={s*.246,-r*.62};
      auto at=[&](double f){return quad(foot,bow,head,f);};
      auto tone=tint(g.deep,g.green,d.f(.193,.781));
      int n=8+d.pick(6);
      for(int i=0;i<n;i++){
         double u=i/double(n),part=(i+.98)/n;
         P a=at(u),b=at(part);
         double width=w*(1.-u*.71);
         line(a,b,g.line,width);
         line(a-P{.131*width,.0},b-P{.131*width,.0},tone,width*.729);
         line(a-P{.271*width,.0},b-P{.271*width,.0},tint(g.sun,g.light,.11),width*.22);
         P x=(b-a).unit().perp()*(width*.651);
         line(a-x,a+x,tint(g.bark,g.green,.617),width*.338);
         line(a-x-P{0.,.313*width},a+x-P{0.,.313*width},g.sun,width*.132);
         if(u>.32&&d.p(.58)){
            double angle=d.f(-2.93,-.211);
            P tip=b+vec(angle)*d.f(.041,.117);
            line(a,tip,tone,.003);
            int leaves=4+d.pick(4);
            for(int v=0;v<leaves;v++){
               double f=v/double(leaves);
               P n=mix(a,tip,.264+.736*f);
               double lift=angle+d.f(-1.66,1.996)+.173*woods::breath(timeL*1.178,id+.321*v);
               P end=n+vec(lift)*d.f(.087,.247);
               P mid=mix(n,end,.48)-P{0.,d.f(.021,.078)};
               auto c=col3(g.shade,g.green,g.sun,d.f(.17,.86));
               woods::lance(n,mid,end,d.f(.017,.046),c,tint(c,g.light,.347),g.deep);
            }
         }
      }
   }
}
}
