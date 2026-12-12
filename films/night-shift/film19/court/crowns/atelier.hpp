#pragma once
// The painter's box. Angular kohl and warm madder ink for skin, mineral
// borders for cloth, a gilding mask with a darker body underneath the leaf.
namespace crowns::atelier {
using namespace ford;
using mime::Act;
using mime::Look;
using mime::Fingers;
using mime::lobe;
using mime::phrase;
constexpr C
   contours=0x49231c, kohl=0x24151b, nail=0xffe4b9,
   paleHair=0xbda481, soot=0x26191a, soot2=0x372321, soot3=0x4d3026,
   deepRed=0x731327, groundRed=0xc32525, glazeRed=0xec4b29, scarlet=0xcd2823,
   lacquer=0x972028, redInk=0x51182a, redSilk=0xb01621, dustRed=0x913534,
   pomegranate=0x80a51a32, purpleStone=0xa24d1756,
   blueInk=0x171834, groundBlue=0x153267, skyBlue=0x255597, bluePearl=0x3076afc4,
   sapphire1=0xa0184e8b, sapphire2=0x30195e9c, burnished=0xba894722, trace=0x692f23,
   greenGem=0x9907644b, greenFlare=0x5078e2b2, goldBand=0xe6dca146, goldLow=0x95934d26,
   honey=0xc0d6812d, steel=0x86859fa6, bone=0xf3dfbd, frost=0xbabbc5,
   satin=0xfff0d2, silk=0xf6ddb8, silkShadow=0xc88f62, pearlLo=0x2aa4886b,
   pearlHi=0x75fffce8, pearlE=0x42fdeecc, paleGold=0xf6fee593,
   ruby=0xae931f29, redGlint=0xbde34536, amber=0xe1bd6b24;
struct Skin{
   C cream,body,rose,umber,lip,ink,shadow,hair,grey;
};
constexpr Skin sun={
   0xffdeb0,0xebb079,0xe4895b,0xb76842,0xb04132,0x542a20,0x8b3e2d,0x2a1919,0x7f624e};
constexpr Skin shadeFace={
   0xf0b678,0xd0804d,0xcc603c,0x99442d,0xa8352a,0x49201d,0x762e21,0x20171b,0x604841};
constexpr Skin younger={
   0xe8a05e,0xb86037,0xb74c32,0x83371e,0x922e27,0x411b18,0x6b291d,0x24191a,0x4a3025};
constexpr Skin elder={
   0xffbd80,0xd3864a,0xc4653a,0xa04e2d,0x913426,0x542a1c,0x793224,0x291719,0x73564a};
inline Skin skinFor(bool r,bool driver=false){return driver?(r?younger:elder):(r?sun:shadeFace);}
inline bool hairline(){return screen(1)>5.;}
inline bool faceScale(){return screen(1)>10.;}
inline bool jewelScale(){return screen(1)>17.;}
inline double width(double w,double minPx=.74){return max(w,minPx/screen(1.));}
inline double pulse(double A,double B){return sin(pi*sat((timeL-A)/(B-A)));}
inline void bow(P a,P b,P c,C color,double w=.1,int n=9){pen(Stroke(a).Q(b,c,n),color,w);}
inline void slanted(P c,double x,double y,double a,C body,C edge=0,double weight=.18){ellipse(c,x,y,body,edge,weight,a);}
inline void thread(P a,P b,P c,C m,double start=.14,double end=.04){taper(Stroke(a).Q(b,c,9),m,start,end);}
inline void hair(P a,P b,P c,P d,C m,double start=.15,double end=.036){
    taper(Stroke(a).B(b,c,d,11),m,start,end);
}
inline void vein(P a,P b,P c,P d,C m,double w=.14,double tip=.016){
    // A thick mark at the wrist of the brush, fine at both ends.
    P ab=mix(a,b,.5),cd=mix(c,d,.5),bc=mix(b,c,.5),s=mix(ab,bc,.5),e=mix(bc,cd,.5),q=mix(s,e,.5);
    taper(Stroke(a).B(ab,s,q,6),m,tip,w);
    taper(Stroke(q).B(e,cd,d,6),m,w,tip);
}
inline void wash(P c,double h,double v,C color,double density=.19,double turn=0){
    // Small overlapping puddles of pigment for the cheek and eye socket.
    int n=faceScale()?10:5;
    double alpha=1.-pow(max(.001,1.-density),1./n);
    Opacity inkWash(alpha);
    for(int i=n;i>0;--i)slanted(c,h*(i+.5)/n,v*(i+.5)/n,turn,color);
}
inline void rim(const Stroke& path,C shadow,C body,C edge,double w){
    pen(path,shadow,w*1.48);pen(path,body,w);if(screen(w)>1.6)pen(path,edge,w*.29);
}
inline void gem(P p,double r,C ground,C fire=0,double axis=0,double vertical=1.){
    if(!visible(p,1.8*r))return;
    if(screen(r)<1.4){disk(p,r,leaf);disk(p,.64*r,ground);return;}
    Place set(p,{vec(axis)*r},{vec(axis).perp()*(r*vertical)});
    disk({},1.21,old,trace,.138);
    disk({-.027,-.04},1.11,leaf);
    disk({},.847,shade(ground,.62),trace,.075);
    disk({.029,.133},.687,ground);
    if(!fire)fire=tint(ground,glint,.61);
    if(screen(1.)>4.){
      blade({-.59,.25},{.19,.88},{.609,.23},.22,fire);
      blade({-.47,-.41},{-.04,-.66},{.4,-.45},.16,shade(ground,.68));
      line({-.76,-.693},{-.443,-.877},glint,.092);
      disk({.33,.387},.105,tint(fire,satin,.5));
      arc({}, {1.051,0},{0,1.074},.47,1.37,goldLow,.087,6);
    }
    disk({-.286,-.354},.147,pearlHi);
}
inline void seed(P p,double r,C edge=goldink,C centre=pearlE){
    if(!visible(p,r*1.4))return;
    double n=screen(r);
    if(n<1.37){disk(p,r,centre);return;}
    disk(p,r,pearlLo,edge,.145*r);
    disk(p+P{-.064,-.135}*r,.784*r,centre);
    if(n>3.0){
      disk(p+P{-.23,-.32}*r,.35*r,pearlHi);
      if(n>5.2)arc(p,{r*.595,0},{0,.628*r},.149,1.32,bone,.125*r,5);
    }
}
inline void rope(P a,P b,P c,P d,double r,int count,C wire=goldLow,C colour=pearlE,double modulation=.082){
    ribbon(a,b,c,d,wire,r*.52,18);
    for(int i=0;i<=count;i++){
      double u=double(i)/count;
      seed(bez(a,b,c,d,u),r*(1.+modulation*sin(4.74*i)),trace,colour);
    }
}
inline void roselet(P p,double size,C pale,C heart,int count=7,double rot=0,C edge=0){
    if(!visible(p,size))return;
    if(screen(size)<1.74){disk(p,size*.76,pale);return;}
    for(int j=0;j<count;j++){
         double a=rot+j*tau/count;
         slanted(p+vec(a)*(.632*size),size*.397,size*.206,a,pale,edge,.064*size);
    }
    disk(p,.303*size,heart,edge,.057*size);
}
inline void tag(P from,P to,double r,double n=0.){
    line(from,to,trace,.31*r);line(from,to,gold,.19*r);
    seed(mix(from,to,.39),r*.51);seed(mix(from,to,.68),r*.44);
    auto d=(to-from).unit();if(!d.len())d={0,1};
    double a=atan2(d.y,d.x)-pi*.5;
    Place sc(to,r,a+n);
    paint(Stroke({0,-.34}).B({.31,.34},{.83,.63},{.79,1.21}).B({.73,2.47},{-.83,2.42},{-.794,1.2}).Q({-.78,.63},{0,-.34}),pearlE,trace,.106);
    blade({.23,1.9},{.66,1.54},{.412,.77},.214,pearlLo);slanted({-.24,1.08},.183,.411,.31,pearlHi);
    disk({0,-.057},.41,gold,trace,.094);
    line({-.21,-.136},{.06,-.223},glint,.105);
}
// The terminal glint of a drop of water. Only sits on the wet fabric.
// The actual running water is painted in a separate pass by the camera.
inline void sap(P p,double r,double angle=0,double k=1.){
   if(!visible(p,r*2.4)||screen(r)<.98||k<.01)return;
   Place b(p,r*k,angle);
   Opacity opacity(.72);
   paint(Stroke({0,-1.28}).B({.46,-.56},{.883,.24},{.549,.76}).B({.22,1.24},{-.648,1.01},{-.649,.337}).Q({-.659,-.1},{0,-1.28}),0x839191);
   slanted({-.174,-.11},.188,.427,.199,0xfff8d9);blade({-.28,.61},{.17,.99},{.48,.228},.319,0xdeecdb);
}
}
