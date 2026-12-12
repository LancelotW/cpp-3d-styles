#pragma once
#include "dsp.hpp"
#include "../dark/reef/settling.h"

// Keep the water local. Air is heard at the surface and in the trail of
// the old fluke. The deep shots carry contact and moving water only. The
// sounds at the combs follow the current, not the individual animals.
enum class WorldKind{Pressure,Bubbles,Load,Grains,Breath,Passage,Rib,Turn,Kick,Silt};
struct WorldCue{
 const char*name;WorldKind kind;double at,length,peak,pan0,pan1,colour;int count;
};
inline const char*kindName(WorldKind k){
 using K=WorldKind;
 switch(k){
  case K::Pressure:return "fluid pressure";
  case K::Bubbles:return "air pockets";
  case K::Load:return "loaded contact";
  case K::Grains:return "small contact";
  case K::Breath:return "living exhalation";
  case K::Passage:return "near wake";
  case K::Rib:return "bone into clay";
  case K::Turn:return "reversing current";
  case K::Kick:return "tail flexion";
  case K::Silt:return "sediment shear";
 }
 return "";
}
inline uint64_t cueSeed(const char*s){
 uint64_t h=1469598103934665603ULL;
 while(*s){h^=uint8_t(*s++);h*=1099511628211ULL;}
 return h;
}
inline std::vector<WorldCue>worldCues(){
 using K=WorldKind;
 constexpr auto forward=settling::forward,aft=settling::aft;
 return {
  {"surface beyond the fin",K::Bubbles,.51,5.31,.0036,-.42,.22,.74,39},
  {"near fin displaced water",K::Pressure,0.,6.92,.0125,.28,-.22,.93,0},
  {"the wing clears the housing",K::Passage,4.18,3.39,.0101,-.37,.31,.97,0},
  {"broken ceiling farther away",K::Bubbles,7.96,4.68,.0021,.40,-.08,.66,20},
  {"water at the closed eye",K::Pressure,8.30,6.38,.0049,-.13,.05,.71,0},
  {"passive roll under the sun",K::Pressure,18.12,6.6,.0084,-.16,.23,.81,0},
  {"the shoal opens",K::Passage,19.66,2.54,.0049,.21,-.31,1.54,0},
  {"air leaves the old tail",K::Bubbles,23.84,2.91,.0046,.35,-.23,.97,75},
  {"closest tail bubble cluster",K::Bubbles,25.16,.74,.0043,.12,-.16,1.28,32},
  {"water behind the passing tail",K::Pressure,24.36,3.74,.0127,.24,-.27,.89,0},
  {"weight across the blue gulf",K::Pressure,29.52,6.04,.0097,-.22,.16,.62,0},
  {"a fleeting fin in deepening water",K::Passage,32.65,3.68,.0104,.42,-.34,1.293,0},
  {"last lobe beyond the jelly",K::Pressure,40.69,3.49,.0083,.14,-.06,.65,0},
  {"notched tail leaves the light",K::Pressure,44.29,2.97,.0048,.11,-.15,.74,0},
  {"the mass arrives over the floor",K::Pressure,50.81,3.53,.0102,-.17,.04,.54,0},
  {"trunk takes the sediment",K::Load,54.600,4.15,.0951,-.12,-.06,1.,0},
  {"loaded silt moves past the lens",K::Pressure,54.81,4.6,.0183,-.18,.28,.80,0},
  {"a few grains settle after the trunk",K::Silt,54.91,4.5,.0057,-.31,.27,.76,24},
  {"first pectoral rests",K::Load,56.115,2.15,.0356,.34,.30,1.42,0},
  {"far tail comes down",K::Load,56.38,2.78,.0209,.24,.18,.83,0},
  {"first guest displaces water",K::Pressure,65.13,2.48,.0059,.34,.08,1.08,0},
  {"sixgill passes the housing",K::Passage,74.19,2.54,.0223,.47,-.34,.84,0},
  {"first jaw disturbance at the flank",K::Silt,78.27,.59,.0077,-.12,-.22,.69,6},
  {"sixgill dips beneath the body",K::Pressure,78.48,.99,.0085,-.20,-.36,.92,0},
  {"small grains in the living cleft",K::Silt,80.22,5.59,.0051,-.08,.17,.61,17},
  {"a visitor beyond the ribs",K::Passage,93.35,2.23,.0054,.29,-.19,.83,0},
  {"leading tip cuts a channel",K::Silt,forward.release+.23,forward.contact-forward.release-.22,.0076,-.02,.25,.52,14},
  {"first arch rests",K::Rib,forward.contact,1.13,.0345,-.09,.05,.91,0},
  {"aft tip pushes past",K::Silt,aft.release+.145,aft.contact-aft.release-.17,.0069,.167,.32,.63,17},
  {"second arch rests",K::Rib,aft.contact,1.42,.0319,.26,.17,1.11,0},
  {"silt rolls in the light",K::Pressure,aft.contact-.073,1.78,.0091,.28,.09,1.12,0},
  {"drifting through the arches",K::Pressure,103.05,4.24,.0059,.24,-.14,.742,0},
  {"the current before its turn",K::Turn,123.26,3.47,.0084,.31,-.03,.85,0},
  {"the current returns the other way",K::Turn,127.65,3.46,.0109,-.14,.34,1.09,0},
  {"shrimp enters the bone garden",K::Grains,134.34,1.39,.0036,.18,-.07,1.17,7},
  {"claw tests the calcite",K::Grains,136.424,.093,.0044,-.08,-.12,1.48,2},
  {"second test",K::Grains,137.406,.104,.0039,-.09,-.12,1.27,2},
  {"shrimp folds its tail",K::Kick,138.478,.553,.0114,-.113,.225,1.11,0},
  {"grains lifted by the backward kick",K::Silt,138.595,.525,.0037,-.03,.17,.94,6},
  {"feet find the bone again",K::Grains,139.557,.199,.0028,.14,.11,.82,4},
  {"small feet in the near parish",K::Grains,142.38,2.73,.0059,-.22,.11,.91,8},
  {"life on a farther arch",K::Grains,146.57,3.16,.0031,.23,.09,.72,8},
  {"a last near shell as we rise",K::Grains,152.14,2.22,.0026,-.16,-.04,.86,5},
  {"living fin opens the upper ocean",K::Passage,161.,4.87,.0143,.28,-.13,1.02,0},
  {"surface returns above us",K::Bubbles,161.12,6.81,.0031,-.32,.28,.66,43},
  {"mother's first visible tail lift",K::Pressure,166.94,2.22,.0123,-.13,.16,.984,0},
  {"calf slips out beside her",K::Passage,169.36,1.62,.0096,.26,-.12,1.61,0},
  {"mother's second visible tail lift",K::Pressure,171.10,1.98,.0089,-.10,.11,.95,0},
  {"the surface lifts above the two bodies",K::Pressure,173.89,2.22,.0097,-.12,-.29,.82,0},
  {"mother breathes overhead",K::Breath,174.520,1.65,.0385,-.221,-.317,1.,0},
  {"small air pockets beneath mother's breath",K::Bubbles,174.58,1.04,.0045,-.202,-.25,1.08,24},
  {"calf breathes overhead",K::Breath,175.410,1.16,.0229,-.126,-.210,1.39,0},
  {"small air pockets beneath calf's breath",K::Bubbles,175.455,.52,.0025,-.15,-.225,.73,19},
  {"the last living tail lifts",K::Pressure,176.12,1.69,.0092,-.02,.14,.91,0},
  {"torn surface light and water",K::Bubbles,178.06,5.18,.0020,.23,-.22,.57,28},
  {"water remains after the music",K::Pressure,182.65,3.35,.0048,-.05,.12,.82,0},
  {"three distant pockets in the last water",K::Bubbles,184.02,1.37,.00103,.26,.13,.55,3}
 };
}
// Each event has an individual trajectory and one calibrated peak. A
// short, darker copy reaches the far channel. Delays stay small enough
// for the direct sound to carry the event in a mono fold.
inline Track position(const std::vector<float>&raw,const WorldCue&q){
 Track out(raw.size());Low farL(3660.),farR(3450.);
 for(int i=0;i<int(raw.size());i++){
  double x=i/double(std::max(1,int(raw.size())-1));
  double p=clamp(q.pan0+(q.pan1-q.pan0)*smooth(x),-1.,1.);
  double delay=std::abs(p)*23.,f=delay-int(delay);
  int j=i-int(delay);
  double lagged=(j>=0?(1-f)*raw[j]:0.)+(j>0?f*raw[j-1]:0.);
  double opposite=.84*raw[i]+.16*lagged;
  double l=raw[i]+(farL(opposite)-raw[i])*smooth(p/.38);
  double r=raw[i]+(farR(opposite)-raw[i])*smooth(-p/.38);
  out[i]={float(l*sqrt(1-.82*p)),float(r*sqrt(1+.82*p))};
 }
 return out;
}
inline void depositWorld(Mix&m,const WorldCue&q,const Track&raw){
 double peak=0;
 for(auto v:raw)peak=std::max(peak,std::max(double(std::abs(v.l)),double(std::abs(v.r))));
 double level=q.peak/std::max(peak,1e-20);
 using K=WorldKind;
 Bus bus=q.kind==K::Load||q.kind==K::Rib?Bus::Weight:
         q.kind==K::Grains||q.kind==K::Silt||q.kind==K::Kick?Bus::Life:Bus::Water;
 Track&out=m.track(bus);int first=frames(m.at(q.at));
 // A few close returns from the bottom soften the edges of contact.
 // Moving water in the open ocean has no hard surface behind it.
 bool close=bus!=Bus::Water,air=q.kind==K::Breath||q.kind==K::Bubbles;
 bool reflect=close||air;
 double tail=air?.161:.213;
 int a=frames(m.at(air?.0047:.0029)),b=frames(m.at(air?.023:.0117));
 int d=frames(m.at(air?.0371:.0443));
 Low left(air?1280.:1120.),right(air?1390.:1040.);
 for(int j=0;j<int(raw.size())&&first+j<m.count;j++)if(first+j>=0){
  int i=first+j;
  out[i].add(raw[j].l*level,raw[j].r*level);
  if(reflect){
   double l=left(raw[j].l)*level*tail,r=right(raw[j].r)*level*tail;
   if(i+a<m.count)out[i+a].add(-.85*r,-.66*l);
   if(i+b<m.count)out[i+b].add(.66*l,.74*r);
   if(i+d<m.count)out[i+d].add(-.48*r,.31*l);
  }
 }
}

// Two unequally long, moving rolls of water. Fast movement sends the
// boundary layer past the lens after the low leading displacement.
inline void displacedWater(Mix&m,const WorldCue&q){
 Random r(cueSeed(q.name));double c=q.colour;
 bool pass=q.kind==WorldKind::Passage;
 Band mass(37.3*c,.79),roll(77.2*c,1.08),slip(158.4*c,.77),shear(313.*c,1.19);
 Low floor(15.),drift(2.41),speed(21.9),top((pass?1130.:475.)*c);
 std::vector<float>raw(frames(m.at(q.length)));
 double crest=pass?.356:r.between(.30,.56),second=crest+r.between(.153,.267);
 double width=pass?.153:r.between(.187,.319),tail=pass?.199:r.between(.114,.267);
 for(int i=0;i<int(raw.size());i++){
  double t=m.nominal(i*DT),u=t/q.length;
  double n=r.noise(),flow=clamp(.78+8.6*drift(r.noise()),.43,1.19);
  double lead=1./(1.+sq((u-crest)/width)),trailing=exp(-sq((u-second)/tail));
  double jet=clamp(.69+5.6*speed(r.noise()),.28,1.14);
  double base=.773*mass(n)+.689*roll(n);
  double front=base*(lead+.24*trailing)*flow;
  double back=(.375*slip(r.noise())+(pass?.187:.083)*shear(n))*jet;
  double field=front+back*((pass?.51:.27)*lead+.71*trailing);
  field-=floor(field);
  double support=window(u,1.,.191,.316);
  raw[i]=float(top(field)*support);
 }
 depositWorld(m,q,position(raw,q));
}

// The returning flow stirs several nearby filaments at slightly different
// times. Only water excites these broad resonances. All three die at slack.
inline void reversingCurrent(Mix&m,const WorldCue&q){
 Random r(cueSeed(q.name));bool out=q.pan1>q.pan0;
 double c=q.colour;
 Band bass(73.5,.94),open(193.,2.1),line(297.*c,1.52),colour(511.*c,1.74),fine(1137.*c,.87);
 Low edge(1290.),drift(4.2),soft(49.);
 std::vector<float>raw(frames(m.at(q.length)));
 for(int i=0;i<int(raw.size());i++){
  double t=m.nominal(i*DT),x=t/q.length,u=out?x:1.-x;
  double a=smooth(u/.341)*smooth((1-u)/.575);
  double b=.72*exp(-sq((u-.28)/.132))+.41*exp(-sq((u-.624)/.21));
  double v=clamp(.72+8.4*drift(r.noise()),.32,1.);
  double w=r.noise();
  double through=bass(w)+.939*open(w)+.392*line(w);
  double teeth=.327*colour(r.noise())+.091*fine(w);
  double z=edge(through*a*v+teeth*b*sqrt(a));
  raw[i]=float(z-.61*soft(z));
 }
 depositWorld(m,q,position(raw,q));
}

// Material dragged across the floor. The long, soft part is displaced
// sediment. Tiny clusters of grains ride that same acceleration curve,
// with a few dull reflections travelling back through the contact patch.
inline void slippingBed(Mix&m,const WorldCue&q){
 Random r(cueSeed(q.name));
 double c=q.colour;
 Band body(184.*c,.96),near(452.*c,1.26),small(978.*c,.68);
 Low slow(11.3),burst(41.),bottom(36.),top(1388.*c);
 std::vector<float>raw(frames(m.at(q.length+.15)));
 bool leading=q.length<1.67;
 double crest=leading?.71:.28,spread=leading?.39:.58;
 for(int i=0;i<frames(m.at(q.length));i++){
  double t=m.nominal(i*DT),u=t/q.length,n=r.noise();
  double flow=clamp(.64+6.5*slow(r.noise()),.22,1.1);
  double lumps=clamp(.53+4.81*burst(r.noise()),.07,1.1);
  double support=window(u,1.,.19,.18)*(.31+.69*exp(-sq((u-crest)/spread)));
  double x=body(n)+.411*near(n)+.139*small(r.noise())*lumps;
  x=top(x);x-=bottom(x);
  raw[i]=float(x*support*flow*(.51+.94*lumps));
 }
 for(int j=0;j<q.count;j++){
  double u=r.between(.04,.93),level=r.between(.014,.051)*(.32+.68*exp(-sq((u-crest)/spread)));
  double duration=r.between(.029,.105);
  int first=frames(m.at(u*q.length));
  Band slip(r.between(341.,823.)*c,r.between(.68,1.42));Low soft(928.*c);
  for(int z=0;z<frames(m.at(duration))&&first+z<int(raw.size());z++){
   double t=m.nominal(z*DT);
   raw[first+z]+=float(soft(slip(r.noise()))*level*window(t,duration,.006,duration*.87));
  }
 }
 depositWorld(m,q,position(raw,q));
}

inline void loadedContact(Mix&m,const WorldCue&q){
 Random r(cueSeed(q.name));double c=q.colour;
 Mode body(32.7*c,.79,.47),load(49.1*c,.47,.31,.23),flex(76.3*c,.28,.18,.71);
 Mode floorMode(117.7*c,.16,.13,.13),near(183.1*c,.075,.055,.44);
 Low mud(283.*c),slow(39.*c),top(720.*c);
 Band seam(132.*c,1.34),fold(252.*c,.86);
 std::vector<float>raw(frames(m.at(q.length)));
 for(int i=0;i<int(raw.size());i++){
  double t=m.nominal(i*DT),n=r.noise();
  double solids=body()+load()+flex()+floorMode()+near();
  double sediment=(.78*mud(n)+.44*slow(n))*exp(-t/.51);
  double set=(.176*seam(n)+.077*fold(n))*(exp(-sq((t-.106)/.063))+.54*exp(-sq((t-.297)/.154)));
  double support=smooth(t/.083)*(1-rise(q.length-.43,q.length,t));
  raw[i]=float(top(solids+.73*sediment+set)*support);
 }
 depositWorld(m,q,position(raw,q));
}

// Two loose arches with different lengths. The first low touch travels
// along the damp shaft. A much smaller, softer response follows as the
// last of its weight sinks into the displaced patch of sediment.
inline void boneContact(Mix&m,const WorldCue&q){
 Random r(cueSeed(q.name));double c=q.colour;
 Mode shaft(127.1*c,.078,.266),low(67.1*c,.109,.274,.18),hinge(301.4*c,.028,.131,.13);
 Mode flank(491.3*c,.015,.041,.21),give(92.7*c,.122,.112),second(233.9*c,.052,.067,.16);
 Band mud(164.*c,.94),grit(476.*c,.96);
 Low shade(1294.),base(43.);
 double lag=(c<1?.114:.147);
 std::vector<float>raw(frames(m.at(q.length)));
 for(int i=0;i<int(raw.size());i++){
  double t=m.nominal(i*DT),n=r.noise();
  double front=(shaft()+low()+hinge()+flank())*smooth(t/.017);
  double back=t>lag?(give()+second())*smooth((t-lag)/.018):0.;
  double hiss=(.881*mud(n)+.174*grit(n))*smooth(t/.019)*
               (exp(-t/.085)+.32*exp(-sq((t-lag-.066)/.149)));
  double x=shade(front+back+hiss);
  raw[i]=float((x-.31*base(x))*smooth((q.length-t)/.064));
 }
 depositWorld(m,q,position(raw,q));
}

inline void tailKick(Mix&m,const WorldCue&q){
 Random r(cueSeed(q.name));
 Band fold(437.,1.1),spray(1239.,1.01),wash(183.,1.17);
 Mode joint(793.,.011,.137),plate(359.,.019,.123,.16),relax(466.,.015,.079);
 Low shade(2184.);
 std::vector<float>raw(frames(m.at(q.length)));
 for(int i=0;i<int(raw.size());i++){
  double t=m.nominal(i*DT),n=r.noise();
  double a=(joint()+plate())*smooth(t/.0033);
  double b=t>.06?relax()*smooth((t-.06)/.0074):0;
  double wake=.571*wash(n)*exp(-sq((t-.118)/.098));
  double c=(.427*fold(n)+.172*spray(r.noise()))*exp(-t/.047);
  raw[i]=float(shade(a+b+wake+c)*window(t,q.length,.0038,.094));
 }
 depositWorld(m,q,position(raw,q));
}
// Air pockets at the surface. Size sets both the resonance and its
// damping. A small satellite may pinch free on the first oscillations.
inline void airPockets(Mix&m,const WorldCue&q){
 Random r(cueSeed(q.name));Track raw(frames(m.at(q.length+.24)));
 for(int j=0;j<q.count;j++){
  double when=q.length*pow(r.unit(),.92);
  double radius=q.colour*exp(r.between(log(.00092),log(.0058)));
  double depth=.55+1.8*r.unit(),pressure=101325.+1025.*9.81*depth;
  double frequency=sqrt(3.*1.4*pressure/1025.)/(TAU*radius);
  double decay=(.0031+1.44*radius)*r.between(.74,1.19);
  double duration=std::min(.237,decay*7.5),phase=r.between(-.058,.058);
  double level=pow(radius/.003,1.08)*r.between(.45,1.0);
  double p=clamp(q.pan0+(q.pan1-q.pan0)*(when/q.length)+r.between(-.20,.20),-.75,.75);
  double L=sqrt(1-.82*p),R=sqrt(1+.82*p);
  double pickup=r.between(.011,.048),spread=r.between(1.23,1.93);
  Low shade(4330.);Band foam(frequency*1.31,.95);
  int first=frames(m.at(when)),reflection=frames(r.between(.0010,.0046));
  for(int k=0;k<frames(m.at(duration))&&first+k<int(raw.size());k++){
   double t=m.nominal(k*DT);
   phase+=frequency*(1.+pickup*(1-exp(-t/.008))-.017*(1.-exp(-t/.025)))*DT;
   double wavelet=wave(phase)+.116*wave(phase*spread+.17)*exp(-t/.006)+.399*foam(r.noise());
   double y=shade(wavelet*exp(-t/decay)*window(t,duration,.00067,.0013))*level;
   raw[first+k].add(y*L,y*R);
   if(first+k+reflection<int(raw.size()))raw[first+k+reflection].add(-.142*y*R,-.131*y*L);
  }
 }
 depositWorld(m,q,raw);
}

inline void smallContact(Mix&m,const WorldCue&q){
 Random r(cueSeed(q.name));Track raw(frames(m.at(q.length+.17)));
 for(int j=0;j<q.count;j++){
  double at=j?pow(r.unit(),.86)*q.length:.002,c=q.colour;
  double phase=r.between(.035,.294),rate=r.between(340.,971.)*c;
  double p=clamp(q.pan0+(q.pan1-q.pan0)*(at/q.length)+r.between(-.074,.074),-.7,.7);
  double L=sqrt(1-.82*p),R=sqrt(1+.82*p),level=r.between(.29,1.);
  int n=2+int(r.unit()*4.);
  for(int k=0;k<n;k++){
   double lag=k?.0026*pow(1.78,k)*r.between(.69,1.37):0;
   double size=level*r.between(.647,1.23)*pow(.681,k);
   double duration=r.between(.046,.089);
   Mode a(rate*r.between(.81,1.27),r.between(.006,.014),.37,phase);
   Mode b(rate*r.between(2.09,3.14),r.between(.0028,.0064),.18,.14);
   Band scrape(rate*1.18,.92);Low top(2620.*c);
   int first=frames(m.at(at+lag));
   for(int z=0;z<frames(m.at(duration))&&first+z<int(raw.size());z++){
    double t=m.nominal(z*DT),body=a()+b();
    double v=top(body+.587*scrape(r.noise())*exp(-t/.018))*window(t,duration,.0021,.011)*size;
    raw[first+z].add(v*L,v*R);
   }
  }
 }
 depositWorld(m,q,raw);
}

// A broad, changing throat resonance. Flow through the blowhole opens
// quickly, then subsides as the jet narrows. At the hydrophone below, the
// body and the returning water are clearer than the top of the spray.
struct Throat{
 double a=0,b=0;
 double tick(double x,double f,double width){
  double g=tan(PI*f*DT);
  double v=(a+g*(x-b))/(1.+g*(g+width)),w=b+g*v;
  a=2.*v-a;b=2.*w-b;
  return v*width;
 }
};
inline void livingBreath(Mix&m,const WorldCue&q){
 Random r(cueSeed(q.name));double c=q.colour;
 bool calf=c>1.1;
 Band chest(76.*c,.78),wall(119.*c,1.46),surface(975.*c,.73),air(1903.*c,.86);
 Low water(721.*c),drift(14.),pulse(35.),soft(51.),nose(924.*c),ground(27.);
 Mode opening(64.*c,.086,.065),edge(129.*c,.058,.028),weight(42.*c,.149,.056);
 Throat throat,lip,hollow,channel;
 double mouth=0;
 std::vector<float>raw(frames(m.at(q.length)));
 for(int i=0;i<int(raw.size());i++){
  double t=m.nominal(i*DT),x=t/q.length,n=r.noise();
  double flow=clamp(.89+3.41*drift(r.noise()),.54,1.22);
  double gust=clamp(.91+2.13*pulse(r.noise()),.55,1.18);
  double parted=rise(.025,calf?.156:.219,t);
  double pulse1=parted*(1.-rise(.135,.697,x));
  double pulse2=(calf?.157:.217)*exp(-sq((x-(calf?.46:.412))/.118));
  double tail=.183*exp(-sq((x-.683)/.169));
  double first=(opening()+edge()+weight())*smooth(t/(.052/c));
  double pressure=(2.34*chest(n)+.673*wall(n)+1.48*soft(n));
  double breath=nose(.73*r.noise()+.73*n);
  double openingHz=c*(131.+62.*parted-98.*rise(.151,.664,x)+18.*flow);
  mouth+=(breath-mouth)*.11;
  double column=channel.tick(mouth,openingHz*.77,.184);
  double shaped=1.73*throat.tick(breath,openingHz,.174)+
                .93*lip.tick(breath,openingHz*1.662,.261)+
                .46*hollow.tick(breath,openingHz*2.992,.374);
  double spray=(.261*surface(r.noise())+.065*air(n))*gust;
  double launch=smooth(t/(.138/c))*exp(-x*4.11);
  double y=.21*first+pressure*(launch*flow+.39*pulse2);
  y+=column*rise(.044,.194,x)*(1.-rise(.23,.76,x))*2.97;
  y+=water((shaped*flow+spray)*(pulse1+pulse2)+tail*(.51*pressure+.38*spray));
  y-=.86*ground(y);
  raw[i]=float(y*window(x,1.,.019,.27));
 }
 depositWorld(m,q,position(raw,q));
}
inline void filmWorld(Mix&m){
 using K=WorldKind;
 for(const auto&q:worldCues()){
  switch(q.kind){
   case K::Pressure:case K::Passage:displacedWater(m,q);break;
   case K::Bubbles:airPockets(m,q);break;
   case K::Load:loadedContact(m,q);break;
   case K::Grains:smallContact(m,q);break;
   case K::Breath:livingBreath(m,q);break;
   case K::Rib:boneContact(m,q);break;
   case K::Kick:tailKick(m,q);break;
   case K::Silt:slippingBed(m,q);break;
   case K::Turn:reversingCurrent(m,q);break;
  }
 }
}
