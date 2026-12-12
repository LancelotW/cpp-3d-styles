#pragma once
#include "silks.hpp"
namespace crowns::atelier {
// The golden jutti is painted over an actual foot. The slipper has an
// open heel. When the elephant tosses up its head, the last of the vamp
// hooks over the great toe. Its weight is then below and ahead of the toe.
inline void bareFoot(P ankle,double incline,const Skin& k,double flex,bool noble){
   if(!visible(ankle,26.))return;
   Place foot(ankle,1.,incline);
   double point=1.41*flex;
   Stroke h({-3.168,-5.651});
   h.B({-3.447,-1.843},{-5.263,2.311},{-4.883,6.151})
     .Q({-4.705,9.005},{-1.662,9.291})
     .B({1.612,9.624},{3.291,8.577},{6.839,8.658})
     .Q({10.122,8.794},{12.941,9.037})
     .Q({15.773,9.416},{18.709,8.974+point*.081})
     .Q({19.171,8.49},{18.106,7.118})
     .Q({17.729,5.964},{13.049,5.339-point*.127})
     .B({11.394,4.955},{6.618,2.079},{5.041,-.469})
     .Q({4.39,-2.457},{3.87,-5.71});
   paint(h,k.body,k.ink,width(.322));
   {
     Clip shape(h);
     paint(Stroke({-4.876,.733}).Q({-3.614,6.994},{-.042,7.278})
          .B({2.892,7.813},{5.057,6.112},{13.167,7.982})
          .Q({17.521,9.158},{19.051,7.32}).L({18.891,11.133}).L({-6.131,9.933}),k.umber);
     blade({-2.91,1.21},{-1.36,3.93},{-1.139,6.997},.61,k.rose);
     vein({4.231,1.315},{8.225,3.112},{10.785,5.272},{14.736,5.976},k.cream,.527);
     thread({1.257,3.062},{2.283,3.913},{2.669,2.666},k.shadow,.218,.082);
     hair({5.441,2.404},{8.342,4.213},{10.567,5.438},{13.979,5.666},k.umber,.161,.033);
     for(int i=0;i<3;i++){
        double x=13.717+i*1.243;
        hair({x,6.032+i*.237},{x-.711,6.553},{x-1.664,8.021},{x-1.174,8.556},k.shadow,.163,.037);
     }
     slanted({16.613,6.468},1.147,.493,.246,nail,k.umber,.107);
   }
   if(!noble&&hairline()){
      for(int i=0;i<4;i++){
         P q={14.176-.903*i,7.798+.057*i};
         slanted(q,1.295-.114*i,.673,.713,k.body,k.shadow,.133);
         slanted(q+P{.45,.233},.343,.255,.691,k.cream);
      }
   }
}
inline void slipper(const Act& p){
   if(!visible(p.shoe,26.))return;
   Place shoe(p.shoe,1.,p.shoeAngle);
   bool r=p.red;
   C ink0=0x66351b,sole0=0x9d5324;
   // Inner lining at the heel. Its gold-stamped stitches turn the corner
   // into the crimson velvet beneath the instep.
   Stroke rim0({-12.381,-3.522});
   rim0.Q({-9.624,-1.326},{-4.672,-1.763})
       .Q({-.846,-1.974},{3.186,-4.697})
       .L({14.893,-3.933})
       .Q({15.334,-1.228},{8.299,-.647})
       .Q({1.134,-.429},{-11.593,-.513}).L({-12.381,-3.522});
   paint(rim0,0x823022,ink0,.227);
   blade({-11.86,-2.977},{-7.811,-.848},{-2.413,-2.405},.647,r?0xa42d24:0x725239);
   // Silhouette | upturned, with a single rolled end of soft metallic
   // thread which seems to float when the slipper spins.
   Stroke toe({-11.994,-1.263});
   toe.B({-7.743,-.798},{-2.892,-1.846},{-2.021,-5.123})
       .Q({-1.351,-6.811},{-.474,-7.714})
       .B({1.061,-9.094},{1.26,-10.112},{1.674,-10.449})
       .Q({4.213,-8.769},{7.799,-6.741})
       .Q({11.784,-3.338},{14.848,-4.357})
       .Q({17.443,-5.104},{16.391,-6.891})
       .Q({15.073,-8.059},{14.917,-6.193})
       .Q({14.187,-5.589},{13.776,-6.576})
       .B({14.109,-9.219},{17.816,-9.172},{18.142,-6.371})
       .B({18.647,-1.893},{14.261,-.718},{9.682,-.411})
       .Q({-1.811,.287},{-11.974,-.627});
   paint(toe,r?0xda8b32:gold,ink0,width(.284,.66));
   {
      Clip velvet(toe);
      paint(Stroke({-5.648,-.187}).Q({-2.826,-2.41},{1.532,-10.388})
          .Q({2.98,-8.161},{5.143,-6.44}).B({1.606,-3.229},{1.966,-2.667},{6.01,-.78}),old);
      blade({-1.34,-2.341},{5.041,-8.018},{13.369,-2.993},1.621,r?0xefac49:leaf);
      blade({2.187,-7.923},{7.612,-6.14},{11.541,-3.126},.714,glint);
      ribbon({-2.568,-6.633},{.164,-5.346},{4.363,-4.225},{4.312,-1.213},trace,.773);
      ribbon({-2.568,-6.633},{.164,-5.346},{4.363,-4.225},{4.312,-1.213},leaf,.431);
      for(int i=0;i<3;++i)roselet({4.716+2.942*i,-5.264+1.264*i},.629,trace,glint,6,.26);
      vein({16.614,-8.453},{19.578,-5.13},{14.938,-1.364},{11.953,-1.116},paleGold,.419);
   }
   Stroke sole({-12.081,-1.541});
   sole.Q({-2.416,-.944},{8.543,-1.387})
       .Q({13.914,-1.197},{17.147,-3.981})
       .Q({15.804,-.467},{9.916,-.087})
       .Q({1.617,.151},{-11.953,-.117});
   paint(sole,sole0,ink0,.23);
   ribbon({-11.64,-.883},{1.43,-.642},{12.072,-.406},{15.427,-2.191},leaf,.23);
   if(hairline())for(int i=0;i<26;i++){
       double u=(i+.216)/26.;
       P a=bez({-11.493,-1.147},{-2.613,-1.005},{11.088,-.891},{14.217,-2.12},u);
       line(a,a+P{.129,.27},glint,.094);
   }
   embroidery({{-3.627,-3.691},{-1.128,-7.288},{.195,-8.022},{1.687,-10.022}},1.119,r,7);
   gem({2.772,-5.033},.943,r?greenGem:sapphire1,greenFlare,.12,.753);
   seed({14.632,-6.323},.423);
   if(p.wet>.34){
       sap({3.729,-2.844},.281,.113,p.wet);
       sap({9.179,-1.376},.247,.104,p.wet);
   }
}
inline void trouser(P knee,P ankle,bool redSide,bool noble,bool front=true){
    if(!visible(mix(knee,ankle,.5),32.))return;
    P v=(ankle-knee).unit(),l=v.perp();
    Place leg(knee,-l,v);
    double x=(ankle-knee).len();
    C main=redSide?0xb92725:0xffe7b3,shadow=redSide?0x741729:0xc78245;
    C light=redSide?0xe65b34:0xffefd1,trim=redSide?redInk:0x74412b;
    if(!front){main=shade(main,.787);light=shade(light,.82);}
    if(!noble){main=redSide?0xf1d6a1:0xc7612a;shadow=redSide?0xb97d51:0x8c3323;trim=0x5f271b;light=redSide?0xffefce:0xea8947;}
    Stroke legshape({-6.4,-4.984});
    legshape.B({-7.471,3.812},{-9.241,7.734},{-8.143,13.18})
         .Q({-5.182,x*.634},{-4.291,x-7.151})
         .Q({-5.756,x-5.476},{-4.66,x-4.167})
         .Q({-5.268,x-3.32},{-4.509,x-2.137})
         .Q({-5.319,x-.968},{-4.089,x+.796})
         .Q({.777,x+1.951},{5.131,x-.31})
         .Q({5.596,x-1.688},{4.636,x-2.246})
         .Q({5.916,x-4.314},{4.652,x-5.262})
         .Q({5.827,x-6.896},{4.224,x-8.026})
         .B({4.519,x*.65},{8.402,7.063},{7.424,-.129}).Q({6.134,-8.213},{-6.4,-4.984});
    paint(legshape,main,trim,width(.385,.68));
    {
       Clip mask(legshape);
       paint(Stroke({-8.861,2.211}).Q({-3.442,5.067},{-3.263,13.434}).Q({-4.266,21.624},{-.644,x+1.104})
             .L({-9.884,x+3.632}).L({-12.334,-1.362}),shadow);
       blade({6.778,6.819},{2.244,18.88},{3.103,x-4.292},1.45,light);
       thread({4.029,4.374},{1.152,24.351},{2.188,x-.453},light,.366,.031);
       for(int j=0;j<4;j++) {
          double a=x-j*2.243;
          vein({-4.43,a-.061},{-2.161,a+.144},{3.777,a-.791},{4.921,a-2.483},shadow,1.196);
          thread({-4.33,a+.343},{2.791,a+.614},{5.256,a-2.151},trim,.277,.087);
          thread({4.433,a-.461},{1.821,a+1.613},{-4.113,a+1.271},light,.276,.075);
       }
       for(int j=0;j<4;j++){
          double q=18.46+4.113*j;
          vein({5.791,q},{4.36,q+1.713},{-3.169,q-4.992},{-7.817,q-1.933},shadow,.559,.092);
       }
       if(noble){
         rim(Stroke({-5.11,x-1.674}).Q({-.131,x-.595},{5.204,x-2.917}),trace,leaf,paleGold,.704);
         for(int j=0;j<10;j++){
            P o={-4.102+j*.921,x-1.547-.011*j*j};
            seed(o,.244,trace,j%2?leaf:pearlE);
         }
       }
    }
}
inline void folded(const Act& p,const Cloth& m){
    // Eleven gathered pleats share a waist, with different widths, and a
    // loose swaying edge low on the knee. The middle ones open first.
    P knee=p.knee;
    P waist=p.chest({-9.211,-10.13});
    P far=p.chest({15.911,-10.988});
    P heel=p.ankle;
    double drift=p.fabric*.721+p.skew*.22+1.195*p.kick;
    auto edge=[&](double u){
       P a={-13.471+.087*drift,14.671+.681*drift};
       P b=knee+P{-42.342,17.471+drift*.236};
       P c=knee+P{-1.247+drift,20.261};
       P d=mix(knee,heel,.129)+P{9.277,4.23};
       return bez(a,b,c,d,u)+P{1.154*sin(u*7.22),.638*sin(u*10.4)+.696*sin(u*29.4)};
    };
    auto fold=[&](double u){
       P z=edge(u);
       P at=mix(waist,far,u);
       P top=mix(mix(waist,far,u),knee+P{8.517,-8.546},.293+.571*u);
       top.y=mix(-5.548,knee.y-9.343,.165+.864*u)+.389*sin(7.*u)+1.274*p.kick;
       P b=mix(mix(z,at,.284),knee+P{8.776,4.182},pow(u,4.27)*.849);
       P c=mix(mix(z,at,.781),top,u);
       return Cadence{at,c,b,z};
    };
    Stroke panel(waist);
    panel.Q(p.chest({3.893,-12.36}),far);
    Cadence rib=fold(1.);
    panel.B(knee+P{11.086,-13.938},knee+P{11.775,3.081},rib.d);
    for(int j=47;j>=0;j--)panel.L(edge(j/47.));
    panel.B({-16.927,5.186},{-15.223,1.736},waist);
    paint(panel,m.ground,m.edge,width(.381));
    {
        Clip spell(panel);
        for(int j=0;j<13;j++){
           double u=(j+.107)/13.,v=(j+.74)/13.;
           Cadence a=fold(u),b=fold(v);
           Stroke gather(a.a);
           gather.B(a.b,a.c,a.d).L(b.d).B(b.c,b.b,b.a);
           paint(gather,j%3==0?m.shadow:m.fold);
           vein(a.a,a.b,a.c,a.d,j%4?m.tuck:m.shadow,.287,.047);
           vein(b.a,b.b,b.c,b.d,m.high,j%3?.638:.494,.158);
        }
        sprigs(panel,p,-12.,-5.,39.,29.,5.014,5.646);
        if(p.wet>.001){
           C soaked=p.red?0x695344:0x061134;
           inkblot(p,{17.32,-9.129},edge(.688),2.776,soaked,85,.646);
           inkblot(p,{9.09,-8.467},edge(.53),4.498,soaked,51,.863);
           inkblot(p,{-6.092,-9.142},edge(.211),1.798,soaked,72,.781);
           inkblot(p,{24.646,.31},edge(.884),3.757,soaked,32,.923);
           inkblot(p,{5.18,-3.837},edge(.44),1.388,soaked,45,.711);
        }
        for(int j=0;j<3;j++){
           Stroke h;
           for(int i=0;i<59;i++){
              double u=i/58.;P p=edge(u),d=(edge(u+.013)-edge(u-.013)).unit();
              h.L(p+d.perp()*(-.621-j*1.529));
           }
           if(j==1)rim(h,m.trim,m.silk,old,2.75);
           else rim(h,trace,leaf,glint,.686);
        }
        for(int i=0;i<26;i++){
            double u=(i+.741)/26.;P p=edge(u),d=(edge(u+.013)-edge(u-.013)).unit();
            P o=p-d.perp()*2.191;
            if(i%3==1)roselet(o,.731,m.high,gold,6,.247);
            else seed(o,.316,trace,i%2?pearlE:leaf);
        }
    }
}
inline void sword(const Act& p){
    // A jewelled, sheathed katar. The weapon is never drawn. Even at the
    // brake the hand remains on the seat rail and the sash is fastened.
    P centre=p.chest({-6.539,-12.637});
    Place wear(centre,1.,-.141+.214*p.lean+.021*p.fabric-.022*p.skew);
    if(!visible({4.,8.113},32.))return;
    Stroke body({-1.213,-2.962});
    body.Q({3.21,-1.734},{7.741,3.114}).Q({19.57,16.917},{21.877,21.113})
        .Q({16.623,19.751},{3.845,6.293}).Q({-.216,1.444},{-2.362,.286});
    paint(body,p.red?0x36574c:0x8e302d,trace,width(.244,.58));
    hair({-1.208,-1.921},{5.339,1.397},{16.026,14.032},{21.742,21.063},leaf,.49,.027);
    hair({-1.57,.271},{3.267,4.723},{12.287,16.07},{19.979,19.431},old,.457,.091);
    for(int j=0;j<4;j++){
        P a={3.362+j*3.61,2.261+j*3.704};
        roselet(a,.776,leaf,p.red?ruby:greenGem,6,.33*j);
    }
    Place grip({0,0},1.,.793);
    paint({{-7.451,-2.322},{1.27,-3.221},{1.849,3.034},{-7.597,2.228}},old,trace,.212);
    rect(-6.873,-1.862,6.199,3.661,0x42231a,trace,.168);
    for(double j:{-5.484,-3.263}){
       rect(j,-1.953,.961,3.908,gold,trace,.161);
       line({j+.19,-1.434},{j+.19,1.59},glint,.194);
    }
    for(int s:{-1,1}){
        line({-8.116,2.227*s},{1.611,2.841*s},trace,1.141);
        line({-8.116,2.227*s},{1.611,2.841*s},gold,.739);
        gem({-7.796,2.208*s},.669,p.red?ruby:greenGem);
    }
    jewelledBuckle({.713,-.043},2.244,p.red);
}
inline void leg(const Act& p){
    if(!bounds(-21.,-29.,101.,109.))return;
    Cloth m(p);
    if((p.shoe-P{18.,72.}).len()<4.){
       double ready=step(4.,0.,(p.shoe-P{18.,72.}).len());
       Opacity shadeRest(.51*ready);
       ellipse({17.38,72.344},14.78,.691,0x502718);
    }
    // As the jutti swings, the heel piece peeps out on the far side of
    // the instep. The rolled line by the toes stays in front of the foot.
    double overlap=step(.321,.997,p.slip);
    if(overlap>.0001)slipper(p);
    bareFoot(p.ankle,p.footAngle,skinFor(p.red),p.slip,true);
    trouser(p.knee,p.ankle,p.red,true);
    if(overlap>.0001){
       auto a=[&](P x){return p.shoe+spin(x,p.shoeAngle);};
       double aperture=mix(-13.968,-3.623,overlap);
       Stroke lip(a({aperture,-16.42}));
       lip.B(a({aperture+.48,-5.85}),a({aperture-1.567,-1.327}),a({aperture-1.788,3.3}))
          .L(a({22.,4.87})).L(a({22.,-17.161}));
       Clip turn(lip);
       slipper(p);
    }else slipper(p);
    folded(p,m);
    {
       P dx=vec(p.lean);
       Place posture({},dx,dx.perp()*(1.-p.heave/55.));
       sash(p,m);
    }
    sword(p);
}
}
