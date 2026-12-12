#pragma once
#include "likeness.h"
namespace wire::artist {

// The mark of vermilion visible when everything else is in half-tone.
// A crown in three depths. The ragged hairline, broad shapes swept up
// and wayward little flicks of red, each blown slightly out of time.
inline constexpr double hairline[][3]={
 {0., .067, .003},{.19,.073,.006},{.43,.066,.003},{.66,.064,.002},
 {.814,.052,.003},{.971,.043,.001},{1.011,.027,0.},{1.104,.014,.001},
 {1.176,-.004,-.003},{1.273,-.012,-.004},{1.331,.009,-.005},
 {1.418,.022,-.003},{1.571,.027,.000},{1.724,.015,.002},
 {1.90,-.024,.006},{2.08,-.043,.004},{2.39,-.057,.003},
 {2.86,-.069,.001},{pi,-.065,.004}
};
struct Copper {
 Brush& b;
 const Actor& a;
 const Basis& ax;
 V centre,Vgust,air;
 double size,detail,finished,wind,t;
 Copper(Brush& brush):b(brush),a(b.a),ax(a.skull),centre(a.ear),
          size(brush.khead),detail(smooth(53.,162.,size)),finished(smooth(146.,394.,size)),
          wind(a.wind),t(a.t){
    Vgust=ax.local(norm(-X*.592+Y*.227-Z*.811));
    air=Vgust*(.0197*wind+.0034*drift(t*1.017))+.0024*Y*sin(5.8*t);
 }
 V world(V p)const{return centre+ax.rot(p);}
 V world(double x,double y,double z)const{return centre+ax.at(x,y,z);}
 V radial(V p)const{
   V n={(p.x+.006)*.82,(p.y-.009)*.744,p.z*1.051};return norm(n);
 }
 V surface(double phi,double u,double extra=0.)const{
    double x=std::remainder(phi,tau),f=std::abs(x);
    double s=spline(hairline,f,1)+.0022*cos(14.*x)-.0027*sin(7.*x)
             +.0024*sn(x)*press(.49,.01,f);
    double polar=acos(sat((s+.111)/.265)*2.-1.)*u;
    // The scalp is asymmetric. A little higher over the left temple,
    // full behind either ear and oblique to the neck behind.
    double c=cos(polar),r=sin(polar),co=cos(x),si=sin(x);
    double tangle=.00176*sin(11.*phi-3.14*u)+.00127*cos(19.*phi+5.4*u);
    double q=spline(hairline,f,2)+r*tangle;
    double radius=.1008-.013*co+.00141*u;
    double top=.1284+.008*co*r+.0041*sin(x-.2)*r;
    double side=.0784+q+.0038*press(.33,.207,u);
    V l={-.0058+r*co*(radius+q)+.011*co*r*r,c*top+.0109+r*tangle,
           si*r*side-.0063*c*c};
    double aft=smooth(.36,-.53,co);
    l.x+=.0117*u*std::max(0.,-c);
    l.z*=.95+.061*smooth(.0,.457,u);
    double back=press(.98,.32,u)*aft;
    V w=air*(.24+.61*back)+Y*(.0026*wind*press(.25,.289,u));
    w+=Y*(.0024*wind*sin(7.1*t+4.*x+u*4.3)*back);
    // Clip the roots against the temples before lofting; the lock
    // cannot suddenly dive into the head as the wind changes direction.
    l+=w;
    if(l.y<.108){
       FaceRing g(l.y);
       double plane=co>.0?co*(1.228-.228*co*co):co;
       V skull={.5*(g.front+g.back+(g.front-g.back)*plane),l.y,g.w*Likeness::breadth(si)};
       auto out=norm(V{co,0.,si});
       double reveal=dot(l-skull,out);
       double margin=.0053+.0037*press(.648,.269,u);
       double add=std::max(0.,margin-reveal);
       l+=out*(add*smooth(.108,.087,l.y)*smooth(.54,.97,r));
    }
    return l+radial(l)*extra;
 }
 C colour(V p,V n,double salt,double strand,double appliedLight=1.)const{
    V e=b.eye(p);
    double glow=sat(dot(b.sun,n)),blue=sat(dot(b.sky,n));
    double wet=sat(.29+.48*glow+.31*n.y+.087*salt);
    C base=mix(C(0x422123),C(0x953d22),sat(.09+wet+.183*strand));
    base=mix(base,C(0xca5826),.619*smooth(.21,.96,glow+.31*n.y+.082*salt));
    base=mix(base,C(0xf18740),.461*smooth(.69,.99,glow+.12*salt));
    base=mix(base,C(0x79504a),.217*blue);
    double edge=sq(1.-sat(dot(n,e)));
    base=mix(base,C(0xffac59),edge*sat(.149+.456*glow+.171*n.y)*appliedLight);
    V local=ax.local(p-centre);
    double nape=smooth(.012,-.061,local.y)*smooth(.011,-.075,local.x);
    base=mix(base,C(0x432327),nape*(.443-.283*edge));
    return base*(.956+.061*salt+.091*strand);
 }
 void mass(){
    b.cloth(25,81,[&](double u,double v){return world(surface(tau*v,u));},
       [&](double u,double v,V p,V n){
          double salt=grain(7.38*u,77.21*v)+.25*grain(22.6*u,141.71*v);
          return colour(p,n,salt,.19)*(.91-.253*smooth(.74,1.,u));
       },-1.,true);
    // Close the edge towards the skull. Only little gaps behind the ears
    // may show this dark red wash beneath the locks.
    b.cloth(3,83,[&](double u,double v){
       auto q=surface(tau*v,1.);
       return world(q-(q-V{.003,.014,0})*(u*.29)+Y*(.011*u));
    },[&](double u,double,V,V){return mix(C(0x6b2b21),C(0x321a21),u);},1.,true);
 }
 struct Curl {
    V p,q,r,s;
    double w,thick,wave,dye;
    V at(double u)const{return bez(p,q,r,s,u);}
    V deriv(double u)const{return norm(bez(q-p,r-q,s-r,u));}
 };
 void curl(const Curl& z,Seed& seed,int n=10){
    // Shape the leading few red edges by hand. A radius falling to zero
    // at the tip lets the last curve trail out like the tip of a brush.
    V face=radial(z.at(.45));
    auto hair=[&](double u,double v){
       V pt=z.at(u),normal=radial(pt);
       V tangent=z.deriv(u);
       V sw=norm(cross(normal,tangent));
       V crossup=cross(tangent,sw);
       double w=(.08+.92*smooth(-.041,.32,u))*sqrt(sat(1.-u*u))*(1.-.274*u);
       double r=z.w*w,xi=v*2.-1.;
       double lift=z.thick*w*(1.-xi*xi);
       return world(pt+sw*(r*xi+.18*r*sin(5.58*u+z.wave))+crossup*lift);
    };
    double hue=seed(-.61,.436);
    b.cloth(n,4,hair,[&](double u,double v,V p,V n){
       V local=z.at(u);
       V n0=ax.rot(radial(local));
       if(dot(n,n0)<0.)n=-n;
       double light=(.818+.196*press(.481,.36,v));
       V dr=norm(n*.44+n0*.56);
       return colour(p,dr,z.dye+.38*sin(9.1*v+z.wave),.36*hue+.56*sat(u+.26),.67)*light;
    },1.,false,.004);
    double c=dot(ax.rot(face),b.sun);
    C hi=mix(C(0xad4724),C(0xf6b061),sat(.14+.74*c+.17*z.dye));
    C low=mix(C(0x321a1c),C(0x813017),sat(c*.7+.27));
    double line=seed(.18,.76);
    b.brush([&](double u){return hair(u,.143+.067*sin(5.2*u+z.wave));},n,.00159,low.alpha(.842),.128,.916);
    b.brush([&](double u){return hair(u*.839+.05,line+.12*u);},n,.00117,hi.alpha(seed(.58,.934)),.166,.959);
    // Keep the lock family and outline independent of projection scale.
    if(seed()>.31){
       double v=seed(.19,.74);
       if(finished>.02)b.trace([&](double u){return hair(u*.923+.031,v-.063*u);},n,.648,low.alpha(finished*.862),.29,.957);
    }
 }
 void locks(){
    Seed seed{0x4c7b23a};
    // Parallel strokes are swept away from the face. Divide the mass into
    // a few distinct, overlapping families, like curls in a reporter's pen.
    for(int layer=0;layer<3;layer++){
       int count=layer==0?38:layer==1?30:18;
       for(int j=0;j<count;j++){
          double phi=-pi+tau*(j+seed(-.26,.26))/count;
          double s=sn(phi),lng=std::abs(phi),front=smooth(1.646,.713,lng);
          double back=smooth(1.317,2.431,lng);
          double wisp=seed(-1.,1.);
          double tip=layer==0?seed(.958,1.042):layer==1?seed(.758,.962):seed(.479,.73);
          double root=tip*(layer==0?seed(.453,.671):seed(.157,.398));
          double turn=s*(.246+.229*front+seed(-.1,.18));
          double sweep=turn*tip;
          double twist=phi*4.96+2.79*layer;
          double shake=sin(5.621*t+.59*twist)+.43*sin(9.27*t-twist);
          double vim=(.8+wind)*(.47+.63*back);
          V p=surface(phi-sweep*1.31,root,-.005);
          V q=surface(phi-sweep*.71,mix(root,tip,.34),.009+seed(.0,.008));
          V r=surface(phi-sweep*.39,mix(root,tip,.79),.008+seed(.0,.016));
          V e=surface(phi,tip,seed(.0006,.0094));
          double flit=layer==0?.81:.444;
          V loose=air*(.33+flit+back*.27)+Vgust*(.00378*shake*vim);
          loose+=V{-.0037*wind*front,.00481*(shake*vim+back*(.41+wind)),.00248*wisp};
          e+=loose;r+=loose*.59;q+=loose*.153;
          double spread=(.0117+.0041*front)*seed(.78,1.213)*(layer==0?.867:1.113);
          double thickness=seed(.0026,.00554);
          curl({p,q,r,e,spread,thickness,twist,wisp},seed,9);
       }
    }
    // The forelock rolls up off his brow. Five strokes over the part catch
    // the very first salmon colour of the morning before the rest of him.
    for(int i=0;i<16;i++){
       double y=(i/15.-.5)*2.,bend=sin(i*2.13);
       double z=y*.061,ht=sq(y),sx=seed(-.005,.005);
       double flutter=wind*(.75+.27*sin(t*5.63+i*.74));
       V p{.067-.039*ht,.068-.012*ht+.0033*bend,z*.886};
       V q{.103-.034*ht+sx,.100-.012*ht-.005*bend,z*1.06+.008*bend};
       V r{.046-.026*ht+sx,.151-.049*ht+.013*bend,z*1.16+.011+.007*sin(i*.583)};
       V end{-.024+seed(-.018,.059),.128-.047*ht+.009*sin(i*1.23),z*1.22+.002};
       r+=air*(.67+.23*y)+Y*(.005*flutter);
       end+=air+V{-.008*flutter,.011*flutter,.004*bend};
       curl({p,q,r,end,.0095+seed(-.0024,.00085),.00378,5.331*i,seed(-.31,1.16)},seed,13);
    }
 }
 void nape(){
    // Back to us for the ascent, he gives the audience a different
    // portrait. The wind combs a single whorl sideways above his collar.
    Seed seed{0x0c759fd1};
    for(int j=0;j<18;j++){
       double v=(j+seed(-.27,.31))/17.;
       double phi=pi+(v-.5)*2.32;
       double co=sin(phi),beat=sin(j*2.761+.61);
       double curlBack=.081*sin(2.3*phi+1.71)-.234*co;
       double f=seed(.957,1.044);
       double swing=wind*(.74+.32*cos(t*4.061+.717*j));
       V root=surface(phi+curlBack,seed(.513,.75),-.0031);
       V q=surface(phi+curlBack*.76,f*.765,.0074+.0047*beat);
       V r=surface(phi+curlBack*.13,f*.945,seed(.014,.027));
       V tip=surface(phi+.062*beat,f,.004);
       V billow=air*(.48+.64*swing)+V{-.003*(1.+beat),.004*swing+.0017*beat,-.0027*beat};
       r+=billow*.83;
       double h=seed(.004,.020);
       tip+=billow+V{-.0014+.0021*co,-h,.0052*sin(phi+.73)};
       double wide=seed(.0048,.0104),hue=seed(-.79,.27);
       curl({root,q,r,tip,wide,.00283,beat*5.31,hue},seed,9);
    }
    // The cowlick forks a brush-width off centre, on the shady side.
    for(int j=0;j<20;j++){
       double u=(j+.13)/20.;
       double lobe=u<.432?-1.:1.;
       double f=std::abs((u-.432)*2.);
       double s=pi+.177+f*lobe*.909;
       double m=.773+.113*sin(.87*j);
       double angle=1.68*u+.954;
       V root=surface(pi+.175+lobe*.177*f,seed(.147,.28),-.001);
       V q=surface(s+.12*cos(angle),.321,seed(.009,.019));
       V r=surface(s-lobe*.066,m*.857,seed(.012,.029));
       V end=surface(s,m,seed(.004,.011));
       V movement=air*(.31+.783*sin(j*1.361))+Y*(wind*.0034*sin(t*4.14+angle));
       r+=movement*.726;end+=movement;
       double w=seed(.0041,.01);
       curl({root,q,r,end,w,.00301,j*1.73,seed(-.62,.61)},seed,8);
    }
 }
 void forelock(){
    // Four loose hooks of hair over the drawn edge of his forehead.
    // Two sit still. The outer pair lift in the brief wake of the bird.
    Seed seed{0x424DA4};
    constexpr double locks[][5]={{-.829,-.55,.0105,.00283,.14},
        {-.641,-.38,.0051,.0032,1.18},{-.34,-.23,.0029,.0033,2.1},
        {.51,.314,.0058,.0045,4.15},{.66,.41,.0096,.0041,.73},{1.07,.804,.0103,.00375,3.2}};
    for(const auto&l:locks){
       double phi=l[0],root=l[1],delay=l[4];
       V p=surface(root,.573,-.0057);
       V q=surface(root,.81,.0144),r=surface(mix(phi,root,.333),.975,.0163);
       V tip=surface(phi,.997,.00075);
       double flutter=wind*sin(6.9*t+delay);
       V motion=air*(.38+.21*flutter)+V{.00251*flutter,-l[2]*1.34+.00135*flutter,.0017*cos(delay)};
       r+=motion*.68;
       tip+=motion;
       curl({p,q,r,tip,l[3],.00196,2.223*delay,-.411},seed,11);
    }
 }
 void wisps(){
   if(detail<.001)return;
   Seed seed{0x65793};
   for(int j=0;j<84;j++){
      double phi=seed(-pi,pi);
      double back=smooth(1.36,2.42,std::abs(phi));
      double hi=seed(.38,1.);
      double arc=seed(.162,.473);
      double u=std::max(.061,hi-.39);
      double s=sn(phi);
      double twist=sin(3.42*phi+7.216*j);
      V p=surface(phi-s*arc,u,.0027);
      V q=surface(phi-.46*s*arc,mix(u,hi,.47),seed(.004,.029));
      V r=surface(phi-.18*s*arc,hi,seed(.014,.025));
      V e=surface(phi+.17*s*arc,hi+seed(.007,.089),seed(.002,.015));
      V flutter=air*(.53+.62*back)+V{.003*twist,.00672*wind*sin(6.78*t+j*.816),.004*twist};
      e+=flutter*1.34;r+=flutter;
      double warmth=dot(ax.rot(radial(r)),b.sun);
      C tint=mix(C(0x79311e),C(0xffb353),sat(warmth+.19));
      b.brush([&](double v){return world(bez(p,q,r,e,v));},8,seed(.00093,.00241),
           tint.alpha(seed(.64,.991)*detail),.117,.936);
   }
 }
 void draw(){mass();locks();nape();forelock();wisps();}
};
inline void portrait(Brush& b){
   if(!b.c.visible(b.a.ear,.214))return;
   Likeness face(b);face.face();
   Copper hair(b);hair.draw();
}
}
