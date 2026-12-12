#pragma once
#include "spring.hpp"
namespace album {
struct VapourPaint{C body,rim,eye,lit,fold;};
constexpr VapourPaint aureate={0xffe7b858,0x965426,0xbb945127,0xfffae297,0xe0c98737},
    icecloud={0xd3e1d2,0x477a91,0x568594,0xf8eccb,0x8fc0bc},
    saffron={0xffedca73,0x9c6d36,0xe4b57a35,0xfff8e6a1,0xf6d4a14c},
    pearlcloud={0xdfdac3,0x597f89,0x7ba1a3,0xffedbe,0xb1c6ba};
inline void pointLine(const Stroke& line,double w,C hue,double first=0.,double end=0.,double power=.69){
   // Pressure along a single brush gesture. Both margins end in a point.
   int n=line.p.size();if(n<2)return;
   vector<P> other;other.reserve(n);Stroke up;
   for(int j=0;j<n;j++){
      double u=j/(n-1.);
      double k=pow(max(0.,4.*u*(1-u)),power);
      double radius=.5*w*mix(mix(first,end,u),1.,k);
      P d=norm(line.p[min(j+1,n-1)]-line.p[max(j-1,0)]).perp()*radius;
      up.L(line.p[j]+d);other.push_back(line.p[j]-d);
   }
   for(auto j=other.rbegin();j!=other.rend();j++)up.L(*j);
   paint(up,hue);
}
inline void silkCloudThread(const Stroke& line,double w,VapourPaint c,double start=.69,double end=.0){
   pointLine(line,w*1.26,c.rim,start,end,.64);
   pointLine(line,w,c.body,start,end,.53);
   if(screen(w)>1.2){
      Stroke q;
      for(int j=0;j<int(line.p.size());j++){
         P d=norm(line.p[min(j+1,int(line.p.size())-1)]-line.p[max(j-1,0)]).perp();
         double u=j/(line.p.size()-1.);
         q.L(line.p[j]+d*(w*.25*sqrt(4.*u*(1.-u))));
      }
      pointLine(q,w*.17,c.lit,start*.56,0.);
   }
}
inline void knuckle(P p,double rx,double ry,double angle,bool flip,VapourPaint c,int type){
    if(!visible(p,std::max(rx,ry)*1.54))return;
    P d=vec(angle);Place ob(p,d*rx*(flip?-1.:1.),d.perp()*ry);
    Stroke b({-1.12,.24});
    if(type%2){
       b.B({-.912,-.093},{-.85,-.644},{-.52,-.498},12)
        .B({-.65,-1.07},{.125,-1.38},{.21,-.661},12)
        .B({.47,-1.1},{.96,-.82},{.79,-.23},12)
        .B({1.25,-.18},{.92,.631},{.401,.355},11)
        .B({.31,1.13},{-.63,.96},{-.585,.353},12)
        .Q({-.767,.122},{-1.12,.24},9);
       paint(b,c.body,c.rim,.025);
       Stroke line({-.872,.075});line.B({-.714,-.411},{-.31,-.516},{-.37,.055})
          .B({-.46,.58},{.063,.833},{.111,.287})
          .B({.199,-.089},{-.087,-.126},{-.12,.04});
       pen(line,c.eye,.027);
       Stroke h({-.52,-.498});h.B({-.496,-1.13},{.212,-.994},{.078,-.56})
         .B({-.025,-.231},{-.347,-.391},{-.235,-.513});
       pen(h,c.lit,.051);
       h=Stroke({-.01,.596});h.B({.52,.43},{.171,-.352},{.548,-.48}).Q({.788,-.505},{.61,-.211});
       pen(h,c.eye,.031);
       h=Stroke({.34,.24});h.B({.63,-.18},{.74,.45},{.91,.056});
       pen(h,c.lit,.053);
    }else{
       b.B({-.601,.122},{-.81,-.283},{-.66,-.56},9)
        .B({-.477,-.91},{-.234,-.71},{-.181,-.48},9)
        .B({.27,-1.61},{.83,-1.03},{.67,-.46},13)
        .B({1.26,-.76},{1.12,.36},{.60,.163},12)
        .Q({.691,.664},{.20,.456},8)
        .B({-.16,1.07},{-.42,.47},{-.52,.401},12)
        .Q({-.807,.144},{-1.12,.24},8);
       paint(b,c.body,c.rim,.023);
       Stroke h({-.852,.164});h.B({-.495,.127},{-.596,-.391},{-.459,-.417})
         .B({-.183,-.514},{-.374,.497},{.036,.288},12)
         .B({.505,-.037},{-.007,-.562},{-.017,-.088},11);
       pen(h,c.lit,.048);
       h=Stroke({-.15,-.474});h.B({.184,-.967},{.49,-.962},{.49,-.518})
         .B({.49,-.281},{.259,-.361},{.349,-.552},9);
       pen(h,c.eye,.023);
       h=Stroke({-.373,.34});h.B({.13,.87},{.237,.055},{.426,-.03})
         .B({.77,-.239},{.807,.297},{.925,-.117},12);
       pen(h,c.eye,.023);
       pointLine(Stroke({.16,.396}).Q({.643,.138},{.82,.235}),.069,c.lit);
    }
}
inline void cloudSpray(P p,double scale,double skew,bool flip,VapourPaint c,int seed,int style=-1){
    if(!visible(p,scale*1.96))return;
    Place here(p,scale,skew,flip);
    double t=timeL*.83+seed*.1174;
    double u=sin(t),v=.82*sin(1.63*t+.43);
    int form=style<0?((seed%5+5)%5):style;
    if(form==0||form==2){
       // A long cloud like a drawn-out scarf, double folded at the head.
       for(int i=0;i<3;i++){
          double r=i*.5;
          Stroke f({.419,.0});
          f.B({.00,.24-.087*r},{-.13,-.146-.1*r},{-.492,.018+.027*u-.105*r},18)
           .B({-.75,.157+.049*u-r*.121},{-.88,.22-r*.136},{-1.153,.069+.071*v-.089*r},17)
           .B({-1.31,-.012+.075*v-.072*r},{-1.53,-.006-.099*r},{-1.777+.268*r,.056+.087*u-.104*r},14);
          silkCloudThread(f,.026-.003*r,c,.55);
       }
       Stroke k({-.69,-.03});k.B({-.49,.115},{-.237,-.102},{-.144,-.124})
          .B({-.012,-.185},{-.047,-.027},{-.111,-.011})
          .B({-.242,.018},{-.143,-.106},{-.105,-.056});
       silkCloudThread(k,.021,c,.0,.053);
       knuckle({.222,-.008},.346,.155,-.072,false,c,seed);
       knuckle({.581,-.042},.224,.12,.075,true,c,seed+1);
       if(form==2){
          Stroke end({.58,.023});end.B({.87,.108},{1.038,-.012},{1.16,-.1}).Q({1.281,-.179},{1.36,-.109});
          silkCloudThread(end,.018,c);
          knuckle({-.038,.042},.179,.074,-.26,false,c,seed+2);
       }
    }else if(form==1){
       // A high, solitary knot of vapour opening towards a second small coil.
       for(int i=0;i<2;i++){
          Stroke f({.29,-.011});f.B({.19,.223-i*.082},{-.254,.31-i*.044},{-.39,.031-i*.043},19)
            .B({-.572,-.30-i*.012},{-.747,-.195-i*.063+.067*v},{-.89,-.079+.06*u-i*.082},15)
            .B({-1.02,.02-i*.05},{-1.22,.081-i*.06},{-1.48+.12*i,.061+.029*u-i*.126},15);
          silkCloudThread(f,.045-.025*i,c,.65);
       }
       knuckle({.26,-.014},.458,.28,.062,true,c,seed);
       knuckle({-.26,.044},.24,.112,.27,false,c,seed+1);
       knuckle({-.586,-.156},.156,.084,-.03,false,c,seed);
       Stroke head({.528,-.098});head.B({.741,-.04},{.79,.044},{.933,.009}).B({1.05,-.05},{1.229,-.045},{1.29,-.004+.051*v});
       silkCloudThread(head,.035,c,.41);
    }else if(form==3){
       // The slightest strokes have no denser head, only a hook of cloud.
       Stroke trail({.667,-.023});
       trail.B({.41,-.171},{.15,.137},{-.241,.079},21)
         .B({-.41,.058},{-.48,-.028},{-.394,-.084})
         .B({-.277,-.158},{-.165,.029},{-.364,.019});
       silkCloudThread(trail,.037,c,.08,.207);
       Stroke y({-.169,.111});y.B({-.713,.219},{-.546,-.411},{-1.21,-.08+.103*v},23);
       silkCloudThread(y,.016,c,.0);
       knuckle({.147,-.016},.233,.127,-.256,false,c,seed);
    }else{
       for(int i=0;i<2;i++){
          Stroke veil({.33,-.04});
          veil.B({.16,-.23-.073*i},{-.3,-.018-.033*i},{-.616,-.101+.064*u-.041*i},18)
              .B({-.79,-.15-.045*i+.053*u},{-.926,.008-.072*i},{-1.25-.22*i,.026+.077*v-.054*i},17);
          silkCloudThread(veil,.039-i*.016,c);
       }
       knuckle({.113,-.127},.276,.116,.014,true,c,seed);
       knuckle({.563,-.049},.323,.209,.19,false,c,seed+1);
       Stroke y({.626,.017});y.B({.354,.061},{.354,.294},{-.041,.236},16).B({-.37,.21},{-.43,.021},{-.21,.013},11).B({-.062,.041},{-.19,.118},{-.217,.094},10);
       silkCloudThread(y,.037,c,.17,.019);
       Stroke y2({.443,.12});y2.B({.318,.231},{.018,.392},{-.368,.218+.044*v},23);
       silkCloudThread(y2,.013,c,.0);
    }
}
inline void highSilks(){
    // The star-strewn upper air opens up around the leaping dog. The celadon
    // in this part of the page was left more thinly washed by the painter.
    struct Stream{double x,y,size,skew,drift;int form,style;bool direction;};
    constexpr Stream v[]={
      {2970,-2758,396,-.09,42,0,0,false},{4198,-3263,533,.09,12,4,1,true},
      {4824,-2706,301,.18,57,3,3,false},{5621,-3016,479,.08,63,2,0,true},
      {6568,-3496,512,-.19,17,4,2,true},{7074,-2693,423,-.24,31,3,1,false},
      {7650,-3197,559,.14,87,1,0,false},{8740,-3166,513,-.21,33,0,3,true},
      {9439,-3044,374,-.12,59,3,2,true},{10514,-2907,458,.07,71,4,0,true},
      {11447,-2817,429,-.14,97,1,2,false},{12118,-3003,352,-.089,35,0,1,false},
      {13620,-3056,516,-.155,17,4,0,true},
      {2640,-3656,544,-.131,36,2,3,true},{3871,-3928,677,.147,28,1,2,true},
      {5356,-4136,722,.21,17,2,0,false},{5743,-3638,361,-.131,24,3,1,true},
      {7050,-3948,512,.08,18,4,3,false},{8539,-3712,397,.11,33,3,2,true},
      {9274,-4276,487,.19,15,0,3,false},{9836,-3391,521,-.17,32,1,2,true}
    };
    constexpr VapourPaint tints[]={aureate,icecloud,saffron,pearlcloud};
    int id=0;
    for(auto&q:v){
       double t=timeL*.35+id*27.;
       P p={q.x+q.drift*sin(t),q.y+q.drift*.38*cos(t*1.16)};
       cloudSpray(p,q.size,q.skew+.039*cos(t),q.direction,tints[q.style],id*331+7,q.form);id++;
    }
}
}
