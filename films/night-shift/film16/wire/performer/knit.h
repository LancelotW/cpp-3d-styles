#pragma once
#include "garment.h"

namespace wire::artist {
// Slim arms under a slightly loose woollen sleeve. Distances from wrist;
// ease at the shoulder head covers the clavicle, then runs out into the
// shoulder seam. The radius varies all the way around and along the arm.
inline constexpr double armCut[][5]={
 {-.021,.029,.029,.000,.01},{.013,.032,.033,.000,.013},
 {.019,.035,.034,.001,.031},{.051,.036,.035,.000,.056},
 {.063,.038,.037,-.001,.069},{.067,.042,.041,-.002,.071},
 {.088,.046,.044,-.003,.076},{.129,.049,.046,-.004,.086},
 {.165,.051,.048,-.004,.114},{.199,.051,.049,-.006,.141},
 {.226,.050,.049,-.004,.131},{.247,.047,.047,.000,.111},
 {.267,.049,.046,.003,.087},{.304,.053,.050,.004,.053},
 {.331,.056,.052,.006,.042},{.393,.061,.056,.011,.041},
 {.448,.064,.058,.007,.050},{.485,.069,.061,.003,.044},
 {.518,.072,.063,.001,.027},{.548,.068,.062,.000,.021},
 {.572,.057,.051,-.003,.014},{.589,.039,.034,-.007,.008},
 {.605,.004,.004,-.011,0.}
};
struct Sleeve {
 Brush& b;
 const Actor& a;
 int id,sign;
 V wrist,elbow,shoulder;
 Basis lower,upper;
 double swing,load,opening,raise,puff;
 double size,detail;
 Sleeve(Brush& p,int which):b(p),a(p.a),id(which),sign(which?1:-1){
   wrist=a.wrist[id];elbow=a.elbow[id];shoulder=a.shoulder[id];
   V axis=bisect(a.pole.axis.r,a.torso.r);
   lower=bone(wrist,elbow,axis);
   upper=bone(elbow,shoulder,a.torso.r);
   opening=std::acos(clamp(dot(lower.u,upper.u),-1.,1.));
   raise=dot(elbow-a.hips,a.torso.u)-.128;
   load=.012*raise+.013*a.clock.stride*sign+.004*a.breath;
   swing=a.wind+.057*sin(b.t*4.05+sign);
   puff=.83+.41*swing-.13*raise;
   size=b.scale(shoulder);
   detail=smooth(104.,207.,size);
 }
 Binder ring(double h)const{
    double x=h-forearm,k=.051+.015*opening;
    double p=weight(-k,k,x);
    Basis r=bone(V{},mix(lower.u,upper.u,p),mix(lower.r,upper.r,p));
    V centre=elbow+mix(lower.u,upper.u,p)*x;
    centre+=r.at(.0027*cos(h*13.6+4.32*swing),0.,.00133*sign*sin(12.4*h+2.09*swing));
    centre-=Z*((.0068*swing+.0023*sign)*press(.196,.178,h));
    centre-=a.torso.r*(sign*.0313*smooth(.498,.606,h));
    centre-=r.u*(.0071*sign*smooth(.569,.606,h)*a.torso.r.y);
    return {h,spline(armCut,h,1),spline(armCut,h,2),spline(armCut,h,3),
           .00027*sign,spline(armCut,h,4),centre,r};
 }
 double ym(double u)const{return .011+.593*u;}
 V at(const Binder& z,double phi,double extra=0.)const{
   double c=cos(phi),s=sin(phi)*sign,h=z.h;
   double q=h-forearm;
   double d=.00172*cos(4.*phi+.078*h)+.00169*sin(7.*phi+11.*h+sign);
   double e=q-load+.032*s;
   double creases=(
      .0058*gather(e-.033*c-.062,.018)
     -.0053*gather(q+.021*c+.036*s+.033+.043*raise,.012)
     -.0042*gather(q-.024*s-.058*c-.041,.016)
     +.0066*gather(q+.024*c+.015*s+load,.014)
     +.0051*gather(q+.023*c-.03*s+.067,.013))*(.73+.31*c);
   d+=puff*creases*press(.25,.189,h);
   d+=.0046*gather(h-.41+.051*s-.029*c+.014*raise,.027);
   d+=.0032*gather(h-.449-.051*s-.056*c+.018*raise,.025);
   d-=.0023*gather(h-.486+.013*s-.067*c,.018);
   d+=.0041*gather(h-.132-.032*s-.017*c,.022);
   double hem=1.-smooth(.044,.109,h);
   d+=.0024*press(.064,.007,h)-.00177*press(.058,.005,h)+.0017*press(.014,.003,h);
   d+=.00041*detail*sin(44*phi+.33*swing)*hem;
   d*=.376+.624*push(.036,.075,.551,.599,h);
   double radius=z.w+d+extra;
   double underarm=-.0048*bell((s+.97)/.419)*press(.442,.077,h);
   double bend=.00248*sin(3.*phi+.7)*hem+.00466*c*press(.024,.065,h);
   return z.centre+z.ax.at(cord(c)*(z.r+d+extra)+z.dx,bend,sign*(cord(s)*(radius+underarm)+z.dz));
 }
 V at(double h,double phi,double extra=0.)const{return at(ring(h),phi,extra);}
 void draw(){
   if(!b.c.visible(elbow,.435))return;
   Binder row{};double prev=-1.;
   auto col=[&](double h,double v,V p,V n){
      double s=sin(v*tau)*sign,c=cos(v*tau);
      double high=.57*sat(.83-s)*smooth(.21,.51,h)+.21*press(.059,.007,h)
                +.24*press(.245,.094,h)*sat(c);
      double scraps=.72*grain(h*73.,v*31.)+.28*grain(h*16.,v*18.);
      C color=b.wool(p,n,scraps,.926,high);
      color=mix(color,C(0x181921),.39*smooth(.075,.062,h));
      color=mix(color,C(0x172132),.393*sat(c)*smooth(.096,.21,h));
      return color;
   };
   b.cloth(55,29,[&](double u,double v){
      if(u!=prev)row=ring(ym(u)),prev=u;return at(row,tau*v);
   },[&](double u,double v,V p,V n){return col(ym(u),v,p,n);},1.,true);
   b.cloth(3,30,[&](double u,double v){return mix(at(ym(0),tau*v),wrist+lower.u*.014,u);},
         [](double,double,V,V){return ink;},-1.,true);
   for(double h:{.011,.061,.071}){
      b.brush([&](double u){return at(h,u*tau);},25,.0042,ink,.29,0.);
      b.brush([&](double u){return at(h+.003,u*tau,.00027);},25,.0023,slate.alpha(.78),.32,.26);
   }
   if(detail<.002)return;
   for(int i=0;i<20;i++){
      double v=(i+.143)*tau/20.;
      b.trace([&](double u){return at(.014+u*.04,v+.083*u,.0012);},6,.62,C(0x81786e,detail*.641),.44,.56);
   }
   Seed seed{uint32_t(839+id*173)};
   for(int i=0;i<86;i++){
      double h=seed(.079,.512),phi=seed(-1.118,4.402),stretch=seed(.009,.064),dh=seed(-.09,.085);
      C co=seed()>.55?C(0x0f1020):C(0x9897a2);
      b.trace([&](double u){return at(h+stretch*u,phi+dh*u+.21*u*(1.-u),.00073);},
             4,seed(.28,.778),co.alpha(seed(.17,.47)*detail),.47,.98);
   }
   // An irregular diagonal knitted-in armhole.
   for(double h:{.506,.51}){
      auto yoke=[&](double u){double phi=tau*u;return at(h+.027*sin(phi)*sign+.017*cos(phi),
                                                               phi,.0004);};
      b.brush(yoke,37,.0031,h<.509?C(0x15141e):C(0x635c60,.66),.31,.11);
   }
 }
};

inline constexpr double torsoCut[][5]={
 {-.115,.029,.053, .007,.002}, {-.091,.054,.091, .002,.004},
 {-.071,.077,.122,-.005,.005},{-.031,.110,.151,-.011,.007},
 { .008,.122,.158,-.015,.006},{ .037,.115,.157,-.013,.005},
 { .064,.109,.151,-.005,.003},{ .096,.108,.146,-.002,.002},
 { .129,.109,.142, .000,.001},{ .158,.107,.143, .000,.002},
 { .190,.105,.147, .001,.006},{ .243,.108,.153, .001,.008},
 { .304,.113,.162, .001,.012},{ .365,.117,.17,  .001,.014},
 { .417,.116,.177, .001,.013},{ .451,.109,.180, .002,.011},
 { .479,.103,.183, .002,.006},{ .498,.096,.184, .001,.003},
 { .516,.085,.168, .002,.002},{ .532,.078,.139, .006,.003},
 { .544,.069,.096, .011,.002},{ .551,.063,.071, .015,.001},
 { .556,.053,.062, .015,.001}
};
struct Jersey {
 Brush& b;
 const Actor& a;
 double detail,wind,breath,t;
 Jersey(Brush& p):b(p),a(b.a),detail(smooth(74.,211.,p.kbody)),wind(a.wind),breath(a.breath),t(a.t){}
 Binder ring(double h)const{
   Basis frame=tween(a.pelvis,a.torso,weight(.004,.491,h));
   V centre=a.hips+a.pelvis.u*h;
   if(h>0.){
      V low=norm(a.lumbar-a.hips);
      V middle=bisect(low,a.torso.u);
      if(h<.167)centre=hermite(a.hips,a.pelvis.u*.167,a.lumbar,low*.167,h/.167);
      else if(h<.351)centre=hermite(a.lumbar,low*.184,a.sternum,middle*.184,(h-.167)/.184);
      else if(h<.505)centre=hermite(a.sternum,middle*.154,a.upperChest,a.torso.u*.154,(h-.351)/.154);
      else centre=a.upperChest+a.torso.u*(h-.505);
   }
   return {h,spline(torsoCut,h,1),spline(torsoCut,h,2),spline(torsoCut,h,3),0,
           spline(torsoCut,h,4),centre,frame};
 }
 double hem(double phi)const{
   return .069+.011*cos(phi)-.009*sin(phi)*a.clock.osc+.0052*sin(3.*phi+.361)
       +.0061*wind*cos(2.*phi+1.01)+.00232*sin(t*4.51+phi*3.01);
 }
 V at(const Binder& r,double phi,double e=0.,int fabric=1)const{
   double c=cos(phi),s=sin(phi),h=r.h;
   double windLean=wind*(.83-.59*c);
   double ripple=sin(t*3.819+phi*2.+h*5.369);
   double tone=.00078*sin(phi*6.+1.53*h)+.00127*sin(3.*phi+h*4.71);
   double depth=0.,width=0.,sc=0.,rise=0.;
   if(fabric==0){
      double u=h-.057*sin(phi)*a.shiftTwist();
      depth=.0041*gather(u-.043+.009*c,.012)*sat(c)+.00267*sin(3.62*phi+.21);
      width=.0026*press(.045,.082,h);
      sc=-.0021*sat(-c+.46);
   }else{
      double edge=h-hem(phi);
      double watch=a.stoop+.037*a.clock.lilt+.013*breath;
      double foldHeight=h+.012*watch+.012*a.clock.stride*s;
      double p=foldHeight+.028*s-.019*c+.012*wind*ripple;
      double q=foldHeight-.039*s-.026*c+.004*wind*cos(3.*phi+10.8*h+t*3.);
      double flutter=press(.146,.206,h)*windLean;
      double ease=.0051+.0068*press(.158,.069,h);
      double crease= .0085*gather(p-.178,.019)+.006*gather(q-.149,.012)
                     -.0052*gather(p-.216,.022)-.0039*gather(p+.051*s-.288,.024)
                     +.0046*gather(q-.236-.067*c,.033);
      crease+=.0078*gather(q+.084*s-.387,.035)*sq(s);
      crease+=.0047*gather(p-.416+.045*s,.012)*press(.438,.081,h);
      double rib=press(.016,.033,edge);
      double low=press(.185,.109,h);
      double shape=(.43+.72*sat(.64-c))*(.74+.31*a.clock.kneel+.41*sat(windLean));
      double chord=smooth(.004,.055,edge)*smooth(.521,.414,h);
      depth= ease+crease*shape*chord+.0053*flutter+.0016*low*ripple;
      depth+=.0024*breath*press(.343,.137,h);
      depth+=.0045*press(.415,.072,h)*sat(c)*bell((std::abs(s)-.611)/.426);
      depth-=.0024*press(.36,.129,h)*press(1.,.043,c);
      depth+=.0051*press(.412,.10,h)*sat(-c);
      depth+=.0016*press(.005,.003,edge)+.0026*press(.051,.004,edge)-.0031*press(.045,.006,edge);
      width=depth*.86+.00112*rib*sin(77.*phi);
      rise=.0077*sat(-c)*flutter+.00135*sin(7.*phi+3.*h);
      sc=-.0098*flutter+.0016*sin(7.*h+phi*3.7)*chord;
   }
   return r.centre+r.ax.at(cord(c)*(r.r+depth+tone+e)+r.dx,rise,
                       cord(s)*(r.w+width+tone+e)+sc);
 }
 V at(double h,double phi,double e=0.,int fabric=1)const{return at(ring(h),phi,e,fabric);}
 double rim(double v)const{
    // A neckline cut into the chest, then rounded in a small arc across
    // his back. Shoulder and clavicle meet under a single strip of ribbing.
    static constexpr double shape[][2]={
       {0.,.424},{.087,.453},{.161,.482},{.216,.503},{.264,.516},
       {.345,.531},{.435,.539},{.654,.5465},{.891,.551},{1.223,.554},
       {1.84,.554},{pi,.551}};
    return spline(shape,std::abs(std::remainder(v,tau)),1)+.00068*cos(5.*v);
 }
 void front(){
   // No seam across the throat. Trace two tendons up from the breastbone
   // and take a little breath in before bowing, then let out the tension.
   double swallow=.0043*beat(60.916,.162,t)-.0028*beat(61.214,.147,t);
   V root=a.ear-a.skull.u*.018-a.skull.d*.011;
   auto flesh=[&](double u,double v){
       double phi=std::remainder(v*tau,tau),angle=phi+.49*sin(phi);
       double c=cos(angle),s=sin(angle);
       double f=sat((u-.38)/.62),h=std::abs(angle);
       double band=press(.51+.49*f,.245,h);
       V foot=a.throat+a.torso.u*.013;
       V yc=mix(foot,root+.018*a.skull.u,f);
       Basis r=tween(a.torso,a.skull,f);
       double shape=.0504+.0045*press(.0,.151,f)+.0082*press(.896,.205,f);
       double sinew=.00367*press(.51,.39,f)*band+.00178*press(.19,.219,f)*sin(2.*phi);
       double adam=(.0045+swallow)*press(.351,.228,f)*press(.0,.359,h);
       V upper=yc+r.at(c*(shape+.002+sinew)+adam,.00271*band,s*(shape+sinew-.0011));
       if(u>=.38)return upper;
       double q=u/.38;
       V edge=at(rim(phi)-.0014,phi,-.00221);
       V tang=upper-edge;
       double ys=std::max(.01,dot(tang,a.torso.u));
       V end=a.torso.u*std::min(.034,ys*.67)-a.torso.d*(.011*smooth(.94,.19,h));
       V start=a.torso.u*ys+off(tang,a.torso.u)*.64;
       V collar=hermite(edge,start,upper,end,q);
       double clavicle=.00471*press(.746,.223,q)*smooth(1.23,.54,h);
       double tendon=.00416*press(.412,.207,h);
       double dip=.00457*press(.0,.141,phi);
       return collar+a.torso.d*((clavicle+tendon-dip)*sin(q*pi));
   };
   b.cloth(33,80,flesh,[&](double u,double v,V p,V n){
      double angle=std::abs(std::remainder(v*tau,tau));
      double throat=.13+.29*smooth(.47,.9,u)+.39*smooth(.84,2.2,angle)
              +.23*press(.019,.18,u)+.23*press(.061,.157,t)*press(.39,.114,u);
      C skin=b.bare(p,n,.12,throat);
      return mix(skin,C(0xa3553e),.28*press(.11,.26,u));
   },1.,true,-.059);
   for(int side:{-1,1}){
      b.brush([&](double u){return flesh(.21+.47*u,side*(.032+.042*u));},12,
          .00276,C(0x8b483b,.56*detail),.213,.948);
      b.brush([&](double u){return flesh(.24+.41*u,side*(.045+.044*u));},12,
          .00226,C(0xf69e61,.61*detail),.233,.939);
      b.brush([&](double u){return flesh(.197+.027*sin(pi*u),side*(.009+.031*u));},10,
          .0027,C(0x894936,.514*detail),.241,.86);
   }
   for(int side:{-1,1}){
     auto keel=[&](double v,double drop){
       double th=v*.73*side;
       return at(rim(th)-drop,th,.00051);
     };
     b.brush([&](double v){return keel(v,.0);},19,.012,ink,.12,.27);
     b.brush([&](double v){return keel(v,.005);},19,.0103,C(0x35303a),.22,.24);
     b.brush([&](double v){return keel(v,.012);},19,.00281,C(0x67606b,.88),.24,.27);
     b.brush([&](double v){return keel(v,-.001);},19,.00271,C(0x0e0d13),.34,.37);
     for(int k=0;k<18;k++){
       double th=k/18.;
       b.c.pen(keel(th+.01,.013),keel(th,.00081),.58,C(k%3==0?0x807477:0x15141e,.77),.31);
     }
   }
 }
 void waist(){
   b.cloth(21,38,[&](double u,double v){return at(mix(-.113,.135,u),v*tau,0.,0);},
      [&](double u,double v,V p,V n){return b.wool(p,n,grain(u*11.34,v*22.),.924,.37*press(.678,.297,u));},
      1.,true);
   for(int side:{-1,1}){
      b.brush([&](double u){return at(-.058+.087*u,(1.176+.341*u)*side,.0012,0);},
              13,.00313,C(0x120f1c,.85),.43,.82);
   }
   for(double h:{.001,.038,.054}){
      b.brush([&](double v){return at(h+hem(tau*v),tau*v,.00061);},
           48,h==.038?.0028:.0044,h==.038?C(0x48434f):ink,.4,.04);
   }
   if(detail>.02){
     for(int i=0;i<85;i++){
       double th=tau*i/85.;
       b.trace([&](double u){return at(hem(th)+.002+.033*u,th-.013*u,.00041);},
         4,.64,C(i%3?0x141526:0x867d75,.49*detail),.31,.621);
     }
   }
 }
 void draw(){
   if(!b.c.visible(a.sternum,.535))return;
   waist();
   auto atHeight=[&](double u,double v){
     double phi=tau*v;
     double h=mix(hem(phi),rim(phi),u);
     return at(h,phi);
   };
   b.cloth(50,72,atHeight,[&](double u,double v,V p,V n){
      double phi=v*tau,s=sin(phi),c=cos(phi);
      double sc=.11+.21*smooth(.68,.09,u)*sat(.34-c)+.13*press(.013,.131,u);
      double arm=press(.941,.193,std::abs(s))*press(.623,.41,u);
      double fold=grain(18.*u,27.*v)+.4*grain(62.*u,73.*v);
      C w=b.wool(p,n,fold,.916,sc+.591*arm);
      double light=smooth(.12,1.,dot(n,b.sun));
      return mix(w,C(0x171621),.13+.14*light);
   },1.,true);
   // A folded dark edge closes back into the same continuous shoulder
   // surface. The chest, neck and jaw describe one uninterrupted turn.
   b.cloth(3,93,[&](double u,double v){
       double phi=v*tau;return at(rim(phi)-.00141*u,phi,-.00226*u);
   },[&](double u,double,V,V){return mix(C(0x332833),C(0x130f19),u);},1.,true,.08);
   front();
   if(detail>.001){
     Seed s{0x7fd0321};
     for(int i=0;i<215;i++){
        double h=s(.121,.492),v=s(-pi,pi);
        double length=std::min(.528-h,s(.014,.10)),step=s(-.087,.091);
        C co=s()>.64?C(0x82757b):C(0x0d0d19);
        b.trace([&](double x){
             double p=v+step*x+.031*sin(pi*x);
             return at(std::min(h+length*x,rim(p)-.012),p,.00072);
        },5,s(.42,.86),co.alpha(detail*s(.16,.46)),.31,.929);
     }
   }
   for(int id:{0,1})Sleeve(b,id).draw();
 }
};
}
