#pragma once
#include "wash.h"
namespace wire::artist {

// A wrinkle is not a wave around a tube. Like a little fault in the cut
// of the cloth it has a brighter crest, a very narrow dark bed and a short,
// soft end. Positive tilt pulls the fold towards the front of the figure.
inline double gather(double x,double width){
   x/=width;
   return bell(x-.56)-.79*bell(x+.56)-.085*bell(.49*x+.56);
}
inline double fold(double h,double zero,double w,double length,double d){
   return gather(h-zero,w)*bell(d/length);
}
struct Binder {
 double h=0,r=0,w=0,dx=0,dz=0,knot=0;
 V centre;
 Basis ax;
};
// A hand-cut black trouser. Distances above the ankle, in metres, along
// the two axes of the folded leg. Front rise, half-width, centre, seam.
inline constexpr double legCut[][5]={
  {-.06,.054,.050,  .000,-.08}, { .000,.057,.051,   .002,-.06},
  { .018,.0575,.051, .002,-.05}, { .030,.056,.050,    .002,-.044},
  { .040,.059,.053,  .003,-.048},{ .061,.056,.051,   .002,-.031},
  { .099,.053,.050,  .001,-.057},{ .145,.055,.050,  -.002,-.092},
  { .186,.058,.051, -.005,-.076},{ .237,.064,.055,   -.009,-.096},
  { .282,.067,.057, -.011,-.105},{ .319,.066,.056,  -.009,-.119},
  { .361,.061,.054, -.006,-.141},{ .384,.059,.054,  -.003,-.117},
  { .401,.058,.055,  .002,-.081},{ .422,.058,.056,   .004,-.073},
  { .447,.059,.056,  .005,-.059},{ .501,.064,.061,   .006,-.055},
  { .553,.073,.066,  .006,-.034},{ .623,.081,.072,   .004,-.021},
  { .698,.091,.081,  .001, .011},{ .783,.098,.086,  -.004, .019},
  { .824,.104,.089, -.009, .044},{ .852,.105,.087,  -.014, .081},
  { .899,.097,.079, -.014, .109},{ .947,.077,.067,  -.013, .143}
};

struct Trouser {
 Brush& b;
 const Actor& a;
 int id,sign;
 const Foot& shoe;
 V ankle,knee,hip;
 Basis lower,higher;
 double reach,stretch,load,angle,side,puff,breaks,hbase,magnification;
 double detail,macro,wind,clock;
 Trouser(Brush& p,int leg):b(p),a(p.a),id(leg),sign(leg?1:-1),shoe(a.foot[leg]){
   ankle=shoe.ankle;knee=a.knee[id];hip=a.hip[id];
   angle=a.legPhase[id];
   V sg=norm(knee-ankle),tg=norm(hip-knee);
   lower=bone(ankle,knee,bisect(shoe.frame.r,a.pelvis.r));
   higher=bone(knee,hip,a.pelvis.r);
   stretch=dot(sg,shoe.frame.d);
   reach=dot(tg,shoe.frame.d);
   load=shoe.phase.weight;
   side=(a.clock.osc+.562*a.clock.stride)*sign;
   puff=1.14-sat(load)*.33+angle*.155;
   clock=a.t*(3.289+.173*sign)+.731*sign;
   wind=a.wind+.044*sin(clock)+.073*drift(a.t+.41*id);
   breaks=clamp(.85+.65*stretch-.16*reach+.083*wind,.69,1.32);
   hbase=.0295+.0027*sign+.0078*angle-.0067*load+.0048*wind;
   magnification=b.scale(ankle);
   detail=smooth(157.,387.,magnification);macro=smooth(625.,1611.,magnification);
 }
 Binder ring(double h)const{
   // A radius in a bend must turn through its arc. Stations just inside
   // the knee share one shortened centre line, the front stays unbroken.
   double gap=h-shank;
   double bend=.053+.023*angle;
   double phase=weight(-bend,bend,gap);
   V from=knee+lower.u*gap,to=knee+higher.u*gap;
   Basis ax=bone(V{},mix(lower.u,higher.u,phase),mix(lower.r,higher.r,phase));
   V centre=mix(from,to,phase);
   if(h>.576){
       double tr=weight(.676,.939,h);
       V near=hip+a.pelvis.u*(h-.846);
       centre=mix(centre,near,tr*.784);
       ax=tween(ax,a.pelvis,.844*tr);
   }
   double osc=wind*.0091;
   centre-=Z*(osc*press(.088,.192,h));
   centre+=ax.d*(.0021*sin(13.1*h+clock)*puff*press(.121,.212,h));
   double r=spline(legCut,h,1),w=spline(legCut,h,2),dx=spline(legCut,h,3);
   double cut=press(.371,.071,h);
   return {h,r,w,dx,.0016*sign*cut,spline(legCut,h,4),centre,ax};
 }
 // Natural and non-dimensional coordinates. A regular stitch turning up
 // toward the outseam is the first thing visible above the leather.
 double ymap(double u)const{
    // Front-load the sampling into the opening close view, and never
    // change the position of the creases because the lens has moved.
    double e=u*(.34+.66*u);
    return hbase+(.949-hbase)*e;
 }
 double hem(double phi)const{
    double c=cos(phi),s=sin(phi);
    return (.0074+.0074*stretch)*c-.0023*s*sign+.00171*sin(3.*phi-.147*sign)
       +.00121*sin(5.*phi+1.16)+wind*(.0028*c-.0021*s)+.00092*sin(clock+phi*2.);
 }
 V at(const Binder&r,double phi,double extra=0.,double up=0.)const{
    double c=cos(phi),s=sin(phi);
    double h=r.h,sv=sign*s;
    double flap=(1.-smooth(hbase,.198,h));
    double newHem=hem(phi);
    double dy=newHem*flap+up;
    double delta=.0031*sin(3.*phi+8.4*h+.52*sign)
                     +.0015*sin(phi*5-11.9*h+.42+.061*side);
    // The long crease over the shin is pressed into the hip by the
    // steep bend. The soft ridge beside it is caught by the morning.
    double seam=s+r.knot*.39*c+.023*sin(6.3*h);
    double front=push(.047,.139,.664,.817,h);
    delta+=front*(.0048*bell(seam/.199)-.00191*bell((seam-.228)/.13));
    delta+=.0027*bell((c-.013-sign*r.knot)/.123);
    double low=press(.044,.23,h),fall=std::max(0.,1.-.68*angle);
    double d=h-hbase;
    double gathered=.031*stretch;
    double p1=d-.018*c+.012*sv-.007*sv*c-.00183*sin(.78*clock+phi);
    double p2=d+.013*c-.006*sv+.007*s*c+.0017*cos(clock+phi);
    delta+=low*(
          .00314*gather(p1-.028-.0047*puff,.0077)*(1.-.51*sv)
        -.0028*gather(p1-.0375-gathered*.263,.0064)*(.61-.32*c)
        -.0058*gather(p2-.063-gathered*.593,.0121)*(.56+.36*c)
        +.0046*gather(p2-.091+gathered*.22,.0127)*(.64-.38*sv)
        +.0028*gather(p2+.068*c-.163,.018)*(.57-.23*c))*breaks;
    delta+=.00236*gather(h-.296+.085*s-.027*c,.025)*sin(2.11+phi)*fall;
    delta+=.00161*wind*flap*cos(4.*phi-.81*sin(clock)+4.1*h);
    // At the flexion the front unfolds, leaving a pair of small eyes in
    // the cloth behind the knee. They travel against the rise of the cuff.
    double kn=h-shank,exc=press(.386,.126,h);
    double g1=kn+.0197*c+.022*s*sign-.023*stretch;
    double g2=kn-.037*c-.012*sv-.014*stretch;
    double tension=1.16-.68*sat(1.2*angle)*sat(c+.13);
    double crimp=(.83+.48*angle)*(.92-.41*c);
    delta+=exc*tension*crimp*(
        .0061*gather(g1+.036,.0124)-.0077*gather(g2+.014,.0113)
        +.0049*gather(g1-.017,.0098)+.0065*gather(g2-.042,.0133));
    delta+=.0059*gather(h-.671-.097*sv+.074*c-.048*stretch,.026)*(.43-.38*c);
    delta+=.0087*gather(h-.754+.036*sv-.068*c-.029*angle,.018)*(.66+.36*c);
    // A narrow turned hem with weight of its own.
    delta+=.00126*press(.0026,.0024,d)+.0018*press(.0178,.0033,d);
    delta-=.00126*press(.0221,.0024,d);
    double ww=r.w+delta+extra+.0023*flap;
    double dd=r.r+delta+extra+.0031*flap;
    double dc=dd*cord(c)+r.dx;
    double sc=ww*cord(s)+r.dz;
    dc-=.0122*(1.-smooth(.02,.157,h))*(1.-stretch)*.147;
    double drop=press(-.997,.359,sv)*push(.583,.759,.813,.891,h);
    dc-=.0048*drop;
    V point=r.centre+r.ax.at(dc,dy,sc);
    if(id==left&&a.clock.knee>0.&&std::abs(kn)<.118){
      // The cable indents the wool at the tip of the kneecap. At full
      // weight the supporting fibres lie exactly on the crown of the wire.
      V axis=cable(point.x,b.f);
      double width=point.z-axis.z;
      double k=a.clock.knee*press(.0,.051,width)*press(.0,.067,point.x-knee.x);
      double error=axis.y+cableRadius-point.y;
      if(error>-.024)point.y+=k*std::max(error,-.016*sat((error+.024)/.024));
    }
    return point;
 }
 V at(double h,double phi,double extra=0.,double up=0.)const{
    return at(ring(h),phi,extra,up);
 }
 C tone(double h,double phi,V p,V n)const{
    double d=h-hbase,cosine=cos(phi),sv=sin(phi)*sign;
    double gl=dot(b.sun,n);
    double crease=smooth(.42,.12,std::abs(cosine-spline(legCut,h,4)));
    double facing=sv*.47+.53;
    double mottling=.452*grain(h*49.+.23*side,phi*4.7+1.21*h)+.267*grain(h*189.,phi*6.9);
    double die=.033+.45*sat(-.021-sv)*smooth(.36,.84,h)+.29*press(.001,.020,d)
             +.21*press(.023,.004,d)+.11*crease;
    C w=b.wool(p,n,mottling,1.-.09*(id==left)+.058*facing,die);
    w=mix(w,C(0x17151e),.19*press(-.36,.264,gl));
    w=mix(w,C(0x62616a),.24*press(.747,.24,gl)*smooth(-.431,.276,n.y));
    w=mix(w,C(0x151319),.35*press(.785,.111,h));
    double high=bell((gl-.873)/.016)*.16*smooth(.04,.24,n.y);
    return mix(w,C(0xc3a583),high);
 }
 void tailoring(){
    double show=detail;
    for(int face:{-1,1}){
       auto stitch=[&](double h,double shove=0.,double extra=.0004){
          double v=spline(legCut,h,4)*sign;
          return at(h,(pi*.5-v+shove)*face,extra);
       };
       b.brush([&](double u){return stitch(ymap(u));},79,.00286,C(0x0f0e19,.745),.42,.19);
       b.brush([&](double u){return stitch(ymap(u),.029);},79,.00155,C(0x756f76,.56),.44,.62);
       if(show<.001)continue;
       for(int k=0;k<72;k++){
          double h=ymap((k+.119)/79.),y=ymap((k+.846)/79.);
          b.brush([&](double q){return stitch(mix(h,y,q),-.04,.00069);},
               2,.00075,C(0x938675,(.273+.08*cos(k*6.021))*show),.68,.48);
       }
    }
    auto drop=[&](double u,double h,double offset=0.){
       return at(hbase+h,tau*u,offset);
    };
    for(auto set:{std::array<double,5>{.00012,.00218,.00041,1.,.58},
                  std::array<double,5>{.00304,.00086,.00029,.27,.2},
                  std::array<double,5>{.0189,.00087,.00028,.57,.28},
                  std::array<double,5>{.02197,.00057,.00063,.76,.16}}){
       C c=set[0]<.002?ink:set[0]>.02?C(0x13111c):C(0x7e787b);
       b.brush([&](double v){return drop(v,set[0],set[2]);},92,set[1],c.alpha(set[3]),set[4],0.);
    }
    if(macro<.002)return;
    Seed seed{uint32_t(4579+387*id)};
    for(int k=0;k<96;k++){
       double u=k/96.,end=(k+seed(.56,.88))/96.,height=.01481+seed(-.000271,.00031);
       double dev=seed(-.00036,.00036);
       b.brush([&](double q){return drop(mix(u,end,q),height+q*dev,.00031);},3,.00061,C(0x12101c,seed(.39,.76)*macro),.46,.46);
       b.brush([&](double q){return drop(mix(u,end,q),height+.00021+q*dev,.00056);},3,.00028,C(0xb8ac96,seed(.32,.69)*macro),.51,.58);
    }
    for(int k=0;k<103;k++){
       double u=seed(),delta=seed(-.0027,.0037),h=seed(.00046,.0023);
       V p=drop(u,.0008,.00035),q=drop(u+delta,-h,.00082),r=drop(u+2.4*delta,-h+.00029,.0016);
       b.arte(p,q,r,seed(.46,1.7),C(k%5?0x201921:0x948471,seed(.43,.81)*macro),.46);
    }
 }
 void etched(){
    if(detail<.002)return;
    Seed s{uint32_t(9839+117*id)};
    // Tonal engraving broken off before the contour, drawn into the
    // crevice of each fold, warm in the sunlight, elsewhere barely blue.
    for(int i=0;i<210;i++){
      double h=mix(hbase,.884,s()),p=tau*s();
      double length=std::min(.927-h,s(.009,.105)),bump=s(-.018,.066);
      bool light=s()>.535;
      double r=std::max(.16,0.5+.48*grain(h*31.,p*4.5));
      C col=light?C(0xa4a3a1):C(0x0d0b16);
      b.trace([&](double q){
         return at(h+q*length,p+q*bump+.021*q*(1.-q),.00048);
      },6,s(.49,1.21),col.alpha(s(.12,.47)*detail*r),.41,.97);
    }
    if(macro<.003)return;
    // Two opposing flurries of hatching pick out the diagonal tension
    // either side of the seam. These are specific folds in the trouser,
    // and the pen moves with the edge of the fold as the calf contracts.
    constexpr double accents[][5]={
      {.61,.167, .044, .013, 18.},{.843,.319, .031, .005, 26.},
      {1.05,.411, .023, .019, 31.},{1.29,.31, .036, .011, 21.},
      {1.66,.454,.034, .019, 39.},{1.812,.61,.055, .009, 44.},
      {2.034,.43,.09,-.023, 27.},{2.288,.45,.098, -.015, 31.},
      {.492,.621,.09,.018,45.},{1.27,.24,.148, .023,23.}
    };
    for(int cluster=0;cluster<int(std::size(accents));cluster++){
       const auto& group=accents[cluster];
       double flip=cluster%3==0?-1.:1.;
       for(int j=0;j<group[4];j++){
          double u=(j+s(-.58,.58))/group[4];
          double sky=group[0]+u*group[1];
          double h=hbase+group[2]+group[3]*u+.004*stretch+.0013*sin(3.*u+clock);
          double amount=sin(sat(u)*pi);
          double height=s(.0031,.0121)*(.41+.923*amount);
          double l=s(.041,.191)*(1.-.318*amount);
          double push=s(-.00112,.00133)+.0018*flip;
          auto curve=[&](double t){
             double x=t-.5;
             return at(h+push+height*x,sky+flip*l*x+.023*x*x,.00076);
          };
          C coat=flip>0.?C(0x8b8f9b):C(0x898b91);
          bool warm=cluster==1||cluster==3||cluster==4||cluster==7;
          if(warm)coat=C(0xb9a380);
          if(j%5==0)coat=C(0x191420);
          b.trace(curve,4,s(.67,1.211),coat.alpha(s(.24,.616)*macro*sat(.16+amount)),.68,.96);
       }
    }
    for(int pass=0;pass<3;pass++){
       double start=.184+pass*.93;
       for(int j=0;j<63;j++){
          double u=(j+s(.02,.84))/63.;
          double theta=start+u*.555;
          double e=s(.0021,.0046),v=s(.036,.117);
          b.trace([&](double q){return at(hbase+.012+e*q,theta+q*v,.00071);},
             3,s(.58,.82),C(0xc1a88d,s(.09,.38)*macro),.53,.96);
       }
    }
    for(int j=0;j<8;j++){
       double start=s(hbase,.171),az=s(0.,pi),turn=s(-.177,.183);
       double sz=s(.0036,.0126);
       for(int i=0;i<85;i++){
         double h=start+i*.00071+s(-.00051,.0005),p=az+.022*sin(.273*i+az);
         double amp=s(.39,1.13);
         b.trace([&](double q){return at(h+q*sz,p+q*turn,.00023);},4,amp,
             C(j%3?0x100f1a:0x9a9889,s(.13,.51)*macro),.37,.961);
       }
    }
    for(int i=0;i<381;i++){
      double h=s(hbase+.0016,.173),p=s(-.748,3.896);
      double length=s(.0019,.0326);
      b.trace([&](double q){return at(h+q*length,p+.017*q,.00032);},3,
          s(.41,1.26),C(i%4?0x151223:0x939190,s(.16,.54)*macro),.32,.95);
    }
 }
 void draw(){
   if(!b.c.visible(knee,.551))return;
   int m=magnification>134?153:85,n=magnification>134?61:34;
   Binder row{};double current=-1.;
   b.cloth(m,n,[&](double u,double v){
      if(u!=current)row=ring(ymap(u)),current=u;
      return at(row,v*tau);
   },[&](double u,double v,V p,V n){return tone(ymap(u),v*tau,p,n);},1.,true);
   // The flannel turns under, darkening through to the sock.
   b.cloth(5,n,[&](double u,double v){
      return mix(at(hbase,tau*v),ankle+lower.u*(hbase+.008),u);
   },[&](double u,double,V,V){return mix(C(0x21202e),C(0x100e17),u);},-1.,true);
   tailoring();etched();
 }
};
}
