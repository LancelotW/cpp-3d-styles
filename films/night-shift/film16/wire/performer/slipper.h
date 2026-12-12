#pragma once
#include "wash.h"

namespace wire::artist {
// The upper is cut in a single piece. Each half sees the same silhouette of
// the opposing last, but the welts, cuts and repairs are particular to it.
struct Leather {
 Brush& b;
 const Foot& s;
 const Actor& a;
 int leg;
 V shin;
 double magnification,close,near,squeeze,stretch,plant;
 Leather(Brush& brush,int side):b(brush),s(brush.a.foot[side]),a(brush.a),leg(side){
   shin=norm(a.knee[leg]-s.ankle);
   magnification=b.scale(s.ankle);
   close=smooth(840.,2230.,magnification);
   near=smooth(457.,965.,magnification);
   squeeze=s.phase.weight;plant=1.-smooth(0.,.024,s.phase.air);
   stretch=dot(shin,s.frame.d);
 }
 static double station(double q){return toe*sin((q-.5)*pi);}
 static double space(double x){return asin(clamp(x/toe,-1.,1.))/pi+.5;}
 static double width(double h){
    double z=std::max(0.,(h-.267)/(1.-.267));
    return (1.-.118*sq(sat((.267-h)/.267)))*ellipse(z*(.61+.39*z));
 }
 static double lift(double q){return sin(q*pi*.5);}
 // x in metres. h from the seam at sole to crown of last. '+side' is
 // geographic camera right in the opening, never a back–front reflection.
 V pos(const Last&l,double h,int side,double offset=0.,double nib=0.)const{
   double x=l.x,w=width(h),up=sat((h-.24)/.76);
   double z=l.zc+l.hw*side*w;
   double rim=l.bottom(l.zc+.882*l.hw)+.00329;
   double y=mix(rim,l.ridge,h);
   double pre=x+.0012*l.zc;
   double sideNorm=side*(z-l.zc)*.99;
   double t=std::min(1.,w*11.);
   // Pressure on the cable pushes soft kid up into a shallow wave at
   // the outer edge. Three irregular folds fan out below the instep.
   double pinch=.0012*press(.065,.044,x)*squeeze*(1.-up);
   double wr=0;
   if(near>0){
     double arch=(x-.0011)*1000,zm=z*1000;
     double yb=arch+8.6*h-3.81*side-6.*stretch;
     wr=.31*grain(arch*.375+h*2.45,h*6.1+zm*.059)+.19*grain(arch*.113,h*9.42-zm*.080);
     wr+=.66*press(3.8,5.1,yb)-.88*press(8.1,2.92,yb)+.82*press(12.23,3.45,yb);
     double heelFold=arch+92.+14.*h+9.*stretch;
     wr+=(1.21*bell(heelFold/3.5)-.94*bell((heelFold-5.2)/3.2))*(1.-.69*h);
     double inner=sin(49.*x+.42*h)*1.46;
     double zf=arch+6.15*h+(.238+stretch*.05)*zm+inner;
     double flex=.77+.83*clamp(s.curl*3.36,0.,1.);
     wr+=(1.13*press(42.26,3.06,zf)-1.27*press(45.4,2.74,zf)
        +.8*press(53.26,4.12,zf)-1.38*press(58.68,3.31,zf)+1.17*press(62.4,3.22,zf)
        -.73*press(68.4,2.15,zf))*flex*smooth(.045,.37,h);
     double fans=arch-109.5+9.56*h+3.1*sin(h*4.136);
     wr+=.54*(bell(fans/1.44)-.9*bell((fans-2.36)/2.22));
     wr*=near*.00112*smooth(0.,.167,h)*smooth(.1344,.1156,std::abs(pre));
   }
   // Tension along the throat changes before the heel can leave the line.
   y+=.0016*stretch*press(-.024,.039,x)+pinch*up;
   double blip=std::max(0.,sin(pi*sat(h)))*(.43*up+.51);
   double change=wr+pinch*blip+.00018*sin(214.*sideNorm+x*132.)*blip;
   double sz=mix(1.,w,up);
   z+=side*t*(change+offset)*sz;
   y+=up*up*(change+offset)+nib;
   return s.at(l.x,y,z);
 }
 V pos(double x,double h,int side,double offset=0.,double nib=0.)const{
    return pos(Last(x,s.sign),h,side,offset,nib);
 }
 V rim(double x,int side,double over=.5e-3,double down=0.)const{
   Last l(x,s.sign);
   double h=l.mouth*std::max(0.,1.-down/std::max(.007,l.ridge-l.base-.005));
   return pos(l,h,side,over,-down*.41);
 }
 V sole(const Last&l,double a0,double zside)const{
   double z=l.zc+(a0>=0.?.882+.027*sin(pi*a0):.882)*l.hw*zside;
   double y=l.bottom(z)+.00329*std::max(a0,0.);
   return s.at(l.x,y,z);
 }
 V sole(double x,double h,double side)const{return sole(Last(x,s.sign),h,side);}
 C dye(V p,V n,double x,double h,int side)const{
   V e=b.eye(p);
   double gl=std::max(0.,dot(bisect(b.sun,e),n)),coat=dot(n,b.sun),cosine=dot(e,n);
   double beat=grain(x*248.+h*1.41,11.7*h)+.27*grain(131.96*x-h*16.3,h*3.44);
   double patina=grain(x*71.-h*2.43,h*7.23+.23*leg);
   double burnish=press(.094,.067,x)+.85*press(-.11,.034,x);
   // A dry, bluish reflected sky above a line of black from the street.
   C g=mix(C(0x171520),C(0x373644),sat(.318+.53*coat+.35*n.y+.06*beat));
   double skyline=dot(n,b.sky)+.134*patina;
   g=mix(g,C(0x556175),.34*smooth(-.067,.34,skyline)+.31*smooth(.52,.83,skyline));
   double sea=sat(.41+n.y-.28*coat+.036*patina);
   g=mix(g,C(0x303646),.53*sea);
   g=mix(g,C(0x191621),.58*smooth(.23,.02,h));
   double slick=gl+.013*beat+.0045*patina;
   double shimmer=.17*smooth(.48,.905,slick)+.31*smooth(.916,.991,slick)+.26*smooth(.979,1.,slick);
   double broken=(.4+.53*burnish)*(.71+.18*patina+.09*beat);
   g=mix(g,mix(C(0x9599a5),C(0xffdb98),smooth(.928,1.,gl)*.55),shimmer*broken);
   double sheen=.24*sq(sat(1.-cosine))*(.5+sat(n.y));
   g=mix(g,C(0xabbbc7),sheen);
   double blaze=.16*sat(.5+dot(n,b.sun))*(.33+burnish*.57)*smooth(.43,.8,h);
   g=mix(g,C(0x8a7670),blaze);
   g=mix(g,C(0x171522),.49*press(-.044,.071,x)*smooth(.024,.487,h));
   g=mix(g,C(0x1c1720),.52*smooth(.224,.048,h));
   return g*(1.+.062*patina+.033*beat+(side==s.sign?.014:-.014));
 }
 void bed(int m){
    // Under the arch there is no heel block. The thin hide bends almost
    // exactly with the toe. A steel wire has burnished one much darker line.
    b.cloth(m,std::max(6,m/11),[&](double u,double v){
       return sole(station(u),-.2,2.*v-1.);
    },[&](double u,double v,V,V n){
       double d=std::abs(v-.46),st=grain(u*47.,v*6.11);
       C col=mix(C(0x352329),C(0x8e6249),sat(.43+.38*dot(n,b.sun)+.13*st));
       return mix(col,C(0x211e29),.69*smooth(.232,.007,d));
    },1.);
    for(int side:{-1,1}){
       b.cloth(m,4,[&](double u,double v){return sole(station(u),v,side);},
       [&](double u,double v,V,V n){
          C cl=mix(C(0x36232a),C(0x946348),sat(.25+.53*dot(n,b.sun)+.22*grain(134.*u,2.*v)));
          cl=mix(cl,C(0x291e24),smooth(.58,.96,v)*.66);return mix(cl,C(0xb68258),.18*bell(5.*(v-.25)));
       },side);
       auto welt=[&](double u){return sole(station(u),.84,side);};
       auto bottom=[&](double u){return sole(station(u),.11,side);};
       b.brush(welt,m,.00117,C(0x13121a,.88),.15,.149);
       b.brush(bottom,m,.00062,C(0x211923,.86),.17,.24);
       if(near>.002){
          auto shine=[&](double u){return sole(station(u),.51,side);};
          b.brush(shine,m,.00061,C(0xdb9f63,.57*near),.27,.149);
       }
    }
 }
 void upper(int side,int m,int n){
    double sample=-1.;Last row(0.,s.sign);
    b.cloth(m,n,[&](double u,double v){
       if(sample!=u)row=Last(station(u),s.sign),sample=u;
       return pos(row,row.mouth*lift(v),side);
    },[&](double u,double v,V p,V normal){return dye(p,normal,station(u),lift(v),side);},side);
 }
 void ankle(int n){
    // One knitted form from the elliptical lip into the shin. The wales
    // on the inner arch stretch and flatten as he puts weight onto it.
    Basis column=vertical(shin,s.frame.d);
    auto point=[&](double u,double v){
       double phi=tau*v,cosPhi=cos(phi);
       double x=.07585*cosPhi-.04915;
       Last l(x,s.sign);
       auto start=pos(l,l.mouth,(v<.5?1:-1),-.00046,-.00032);
       double twist=.126*(1.-u)*stretch+.12*u;
       double sv=sin(phi+twist),cv=cos(phi+twist);
       auto ring=column.at(cv*.0412-.0021,0,sv*.03316);
       V end=s.ankle+shin*.119+ring;
       double h=std::max(0.,dot(end-start,shin));
       V toe=off(end-start,shin);
       double fromFront=sat(cosPhi);
       V arc=hermite(start,shin*(h*(1.26-.49*fromFront))+toe*(.33+1.17*fromFront),
                     end,shin*(h*1.149),u);
       double m=smooth(.002,.17,u);
       V radial=norm(ring);
       double bulge=.00229*sin(4.52*phi+.26*(1.-u))*.61+.00041*sin(11*phi+u*2.6);
       double ankle=.00313*press(.28+.092*cosPhi,.139,u);
       double fold=.00159*cos(22.*u+5.13*cv+1.29*sv-2.144*stretch)*press(.46,.308,u);
       double weave=.00019*near*cos(132.*phi+u*1.21);
       arc+=radial*(m*(bulge+ankle+fold+weave));
       V local=column.local(arc-s.ankle);
       double rad=std::hypot(local.x/.0468,local.z/.04027);
       double fall=smooth(-.022,.015,local.y)*smooth(.019,.441,u);
       if(rad>1.-.09){
         double k=mix(1.,blendLow(1.,1./rad,.065),fall);
         arc+=column.at(local.x*(k-1.),0.,local.z*(k-1.));
       }
       return arc;
    };
    b.cloth(28,n*2,point,[&](double u,double v,V p,V normal){
       double shade=.19+.75*press(.44,.313,u)+.29*press(.002,.089,u);
       C g=b.wool(p,normal,.83*grain(4.81*u,18.6*v+1.3*s.sign),.887,.23*shade);
       return mix(g,C(0x232331),sat(shade*.4));
    },1.,true);
    if(near>.01){
       Seed seed{uint32_t(0xcd1+leg)};
       for(int i=0;i<142;i++){
        double v=i/142.,sag=seed(-.0014,.0006);
        double q=seed(.435,.917);
        auto at=[&](double u){return point(.015+q*u,clamp(v+sag*sin(4.2*u+7.*v),0.,1.));};
        b.trace(at,14,seed(.66,1.28),C(i%3?0x62617b:0x100f18,seed(.22,.46)*near),.62,.844);
       }
    }
 }
 void binding(int side,int m){
    // Rolled black grosgrain at the throat of the slipper. Two lines of
    // stitching. One of them was repaired by hand, a little unevenly.
    struct Return { V edge,n,up; };
    auto roll=[&](double q){
       auto border=[&](double x){
          double f=.07585*sin((x-.5)*pi)-.04915;
          return rim(f,side,0.,0.);
       };
       double station=.07585*sin((q-.5)*pi)-.04915;
       Last l(station,s.sign);
       V pt=pos(l,l.mouth,side);
       V tangent=norm(border(std::min(1.,q+.0017))-border(std::max(0.,q-.0017)));
       V rise=norm(pt-pos(l,.986*l.mouth,side));
       V normal=norm(cross(tangent,rise))*side;
       if(len2(normal)<.001)normal=s.frame.u;
       V axis=norm(cross(normal,tangent))*side;
       return Return{pt,normal,axis};
    };
    // A half-round section around the lip rather than a ribbon seen on
    // the flat. At grazing angles it gives the folded return a lost edge.
    auto r=[&](double u,double z=.00194,double h=0.){
       auto [p,n,k]=roll(u);return p+z*n-k*h;
    };
    Return seam{};double was=-1;
    b.cloth(2*m,12,[&](double u,double v){
       if(u!=was)seam=roll(u),was=u;
       double phi=mix(-1.792,2.39,v);
       return seam.edge+seam.n*(.00219*cos(phi)+.000061)
                   +seam.up*(.00263*sin(phi)-.00103);
    },[&](double u,double v,V,V){
       double gleam=.22+.56*smooth(.21,.65,v)+.12*cos(33.*u)+.13*sin(169.*u);
       C band=mix(C(0x17131b),C(0x54464a),sat(gleam));
       band=mix(band,C(0x170f1a),.84*press(.861,.133,v));
       band=mix(band,C(0xbd9770),.373*press(.557,.031,v));
       return band;
    },side,false,.19);
    b.brush([&](double u){return r(u,.00064,.0034);},m*2,.00089,ink,.53,.22);
    b.brush([&](double u){return r(u,.00211,.00012);},m*2,.00071,C(0x847579,.72),.54,.11);
    b.brush([&](double u){return r(u,.00114,-.00121);},m*2,.00081,C(0x170f19),.21,.06);
    if(near>.005){
       Seed seed{uint32_t(0xadfce + side + 121*leg)};
       auto rimAt=[&](double f,double h,double z){return r(mix(.04,.235,f),z,h);};
       b.brush([&](double u){return rimAt(u,.00291,.00169);},31,.00082,C(0x8a5f43,.86*near),.72,.74);
       b.brush([&](double u){return rimAt(.07+.49*u,.002545+.0003*sin(pi*u),.00201);},
                  18,.00056,C(0xd4b37d,.84*near),.89,.81);
       b.brush([&](double u){return rimAt(.28+.49*u,.00289,.00171);},22,.00059,C(0x4f3232,near),.84,.67);
       double previous=0.,since=0.,next=.0033;V pad=r(0.);
       // Sample by arclength, including around the rolled corners.
       for(int i=1;i<=370;i++){
          double u=i/370.;V p=r(u);
          since+=len(p-pad);pad=p;
          if(since<next)continue;
          double cross=seed(-.00016,.00016);
          double q=previous+(u-previous)*.852;
          double over=seed(.0007,.00084);
          C co=mix(C(0x73635b),C(0xd5be91),seed(0.,.684));
          auto puncture=r(previous,.00183,.00213);
          b.c.dot(puncture,.000425,C(0x0d0e15,.78*near),.92);
          b.brush([&](double v){return r(mix(previous,q,v),.00194+.00019*sin(v*pi),.00219+cross*v);},
                  3,over,C(0x1a141c,.85*near),.87,.14);
          b.brush([&](double v){return r(mix(previous,q,v),.00211+.00032*sin(v*pi),.00215+cross*v);},
                  3,over*.39,co.alpha(.86*near),1.18,.29);
          if((i%7)!=4){
             double skip=seed(.08,.49),stop=seed(.73,.967);
             b.brush([&](double v){
               return r(mix(previous,u,mix(skip,stop,v)),.00212,.00053+.00013*v);
             },4,.00039,C(0xc8b799,seed(.21,.7)*near),.89,.81);
          }
          next=seed(.00299,.00385);
          previous=u;since=0;
       }
    }
 }
 void hand(int side){
   if(near<.002)return;
   Seed seed{uint32_t(0xabcdef+side+71*leg)};
   double i=.029;
   // Waxed, dull linen in the very thin join between vamp and sole.
   while(i<.977){
      auto l=Last(station(i),s.sign);double x=l.x;
      double ux=std::min(.994,i+.0004);
      double arc=std::max(.01,len(pos(station(ux),.016,side)-pos(l,.016,side))/(ux-i));
      double span=std::min(.045,seed(.0032,.00415)/arc);
      double ending=std::min(.997,i+.858*span);
      auto pt=[&](double u,double o,double j){
          Last shoe(station(mix(i,ending,u)),s.sign);
          return pos(shoe,std::min(.19,(.00235+j+.00012*sin(81.*x+u*.35))/(shoe.ridge-shoe.base-.004)),
                 side,o);
      };
      b.c.dot(pt(0.,.00011,0.),.00058,C(0x17131b,.96*near),.48);
      b.brush([&](double u){return pt(u,.00031*sin(u*pi),-.00021*u);},3,.00078,C(0x24191c,.84*near),.49,.25);
      b.brush([&](double u){return pt(u,.00045*sin(u*pi),.00012-.00014*u);},3,.00041,C(0xd7bd87,near*seed(.26,.62)),.59,.44);
      i+=span;
   }
   // Upper cut in one piece. The return at the heel has two seams tucked
   // into a narrow backstay. Pointed pen marks follow the give in the foot.
   auto heelBand=[&](double q,double shim=0.){
      double x=-.11948+.00458*sin(pi*q*.897)-.0046*q+shim;
      Last l(x,s.sign);return pos(l,(.051+q*.901)*l.mouth,side,.00016);
   };
   b.brush([&](double u){return heelBand(u);},21,.00139,C(0x1a131a,.97*near),.41,.27);
   b.brush([&](double u){return heelBand(u,.0008);},21,.00082,C(0x887465,.78*near),.48,.46);
   for(int j=0;j<17;j++){
     double q=j/17.,r=seed(.035,.049);
     b.brush([&](double u){return heelBand(q+u*r,.0022+.00017*u);},2,.00044,C(0xb89e80,seed(.37,.79)*near),.49,.27);
   }
   // Colored pencil, dragged from the throat and dry in the toe.
   auto flick=[&](double x,double h,double dx,double dh,double bend,double w,C co,double over=0.){
      b.trace([&](double q){
          Last l(x+q*dx,s.sign);
          return pos(l,sat(h+dh*q+bend*q*(1.-q))*l.mouth,side,.00008+over);
      },5,w,co,.48,.968);
   };
   if(close>.002){
      Seed sub=seed;
      auto& scratch=sub;
      for(int j=0;j<807;j++){
         double x=scratch(-.132,.1338),h=scratch(.063,.986);
         bool shade=scratch()>.517;
         double dx=scratch(.0016,.0094)*(1.-.33*h),dh=scratch(.026,.186);
         double start=std::max(.006,h-dh);
         double r=sat(.43+.72*grain(x*39.,h*10.));
         C co=shade?C(0x0e0b14,r*scratch(.37,.72)):C(0xb6b3a6,r*scratch(.16,.411));
         flick(x,start,std::min(.1344-x,dx),std::min(h-start,dh),scratch(-.114,.051),
               scratch(.52,1.33),co.alpha(close));
      }
      for(int j=0;j<330;j++){
         double x=scratch(-.13,.125),h=scratch(.069,.987);
         double h0=scratch(.009,.039);
         double dx=scratch(.0011,.0126),r=grain(x*63.,h*7.6);
         C co=mix(C(0x05091a),C(0x95999d),sat(1.381*r+.34));
         flick(x,h,std::min(.1344-x,dx),h0*scratch(-1.,1.),scratch(-.017,.018),scratch(.37,.94),co.alpha(close*scratch(.11,.54)));
      }
      for(int j=0;j<270;j++){
         double x=scratch(-.129,.133),h=scratch(.063,.89);
         Last ll(x,s.sign);
         b.c.dot(pos(ll,h*ll.mouth,side,.00019),scratch(.000068,.00027),
             C(j%6?0x100d1a:0xa2957d,scratch(.14,.61)*close),.26);
      }
   }
   for(int j=0;j<37;j++){
      double x=seed(-.1,.107),h=seed(.067,.41);
      double cut=seed(.013,.048);
      double dx=std::min(.1334-x,seed(.008,.053));
      C co=(j%4)?C(0x0d0e1d):C(0x968c81);
      flick(x,h,dx,cut*seed(-1.,1.),seed(-.022,.076),seed(.48,1.63),co.alpha(near*seed(.176,.58)));
   }
   // Broken strokes across creases in the leather.
   for(double x:{-.103,-.095,.006,.014,.043,.049,.061,.069,.111}){
       double h=seed(.089,.53);
       double tangent=seed(-.0077,-.0023);
       flick(x,h,tangent,.31,.24,seed(.82,1.78),C(0x171522,near*.68));
       flick(x+.0011,h+.02,tangent,.29,.24,seed(.59,1.46),C(0xccbea1,near*seed(.42,.69)));
   }
   if(side==s.sign){
      for(int j=0;j<8;j++){
         double f=seed(.023,.088);
         flick(.096+seed(-.0018,.011),.56+f,seed(.009,.018),seed(.014,.049),.046,
             seed(.61,1.36),C(0xb6ad95,near*seed(.31,.76)));
      }
      for(int j=0;j<13;j++){
         double x=seed(-.121,-.108);
         flick(x,seed(.33,.55),seed(.005,.015),-.05,.051,seed(.35,1.57),C(0xe0b578,near*seed(.23,.62)));
      }
   }
 }
 void contact(){
   if(plant<.0001||std::abs(s.frame.d.x)<.78||magnification<78.)return;
   // Only the little pool of ink where leather meets wire. The longer
   // shadows cast on the rope, plate and wood belong to the riggers.
   const int n=79;
   const double visibility=plant*smooth(78.,136.,magnification)*smooth(.78,.923,std::abs(s.frame.d.x));
   for(int i=0;i<n;i++){
      double q0=i/double(n),q1=(i+1)/double(n);
      auto at=[&](double q){
          Last l(mix(-.129,.130,q),s.sign);
          V bottom=s.at(l.x,l.bottom(0.)),wire=cable(bottom.x,a.f);
          double distance=bottom.y-wire.y-cableRadius;
          double cover=std::max(0.,1.-std::abs(wire.z-bottom.z)/l.hw);
          double softness=smooth(.0,.0115,std::min(.259*q,.259*(1.-q)));
          return std::make_pair(wire,cover*visibility*softness*smooth(.020,-.001,distance));
      };
      auto [p0,a0]=at(q0);auto [p1,a1]=at(q1);
      double strength=(a0+a1)*.5;
      if(strength<.005)continue;
      constexpr int strip=9;
      for(int j=0;j<strip;j++){
        auto edge=[&](int side,int k){
          double angle=(-.86+2.285*k/strip);
          return (side?p1:p0)+V{0.,cos(angle)*.011218,sin(angle)*.011218};
        };
        V d=edge(0,j),e=edge(1,j),r=edge(1,j+1),q=edge(0,j+1);
        auto contactInk=[](int i,double level){
          double f=i/double(strip);
          double fade=smooth(.0,.2,f)*smooth(1.,.678,f);
          return C(0x150f1d,(1.-.62*f)*fade*level*.861);
        };
        b.c.quad(d,e,r,q,contactInk(j,a0),contactInk(j,a1),contactInk(j+1,a1),contactInk(j+1,a0),.28);
      }
   }
 }
 void draw(){
   if(!b.c.visible(s.at(0,.056),.202))return;
   // Keep the same stations all the way through both human-scale views.
   // Reduce only when the full length of a shoe is below 36 design pixels.
   const bool ant=magnification<134.;
   int m=ant?48:142,n=ant?13:35;
   bed(m);contact();
   for(int side:{-1,1}){
      upper(side,m,n);
      binding(side,std::max(24,m/2));hand(side);
   }
   ankle(ant?22:42);
 }
};
}
