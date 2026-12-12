#pragma once
#include "finials.hpp"
namespace crowns::atelier {
// Cotton over a red undercoat at the western court. Shot blue silk in
// the east. The dark silhouettes are woven from several distinct hues.
struct Cloth {
    C ground,shadow,fold,high,tuck,edge,print,silk,trim;
    explicit Cloth(const Act& p,bool rear=false){
        double q=p.wet;bool r=p.red;
        if(r){
          ground=tint(0xffedd2,0xd6bea0,.77*q);
          shadow=tint(0xd4a375,0xb56e59,.52*q);
          fold=tint(0xefc491,0xc18164,.47*q);
          high=tint(0xfff6e5,0xf2daa8,.58*q);
          tuck=tint(0x8d4a36,0x853434,.61*q);
          edge=0x6a291f;
          print=0xb0402d;silk=tint(scarlet,deepRed,.65*q);trim=redInk;
        }else{
          ground=tint(0x1e4280,0x172e65,.93*q);
          shadow=tint(0x122353,0x151439,.82*q);
          fold=tint(0x1d3372,0x2b2653,.56*q);
          high=tint(0x386aaa,0x254982,.67*q);
          tuck=0x15183e;edge=0x130f29;
          print=0x8eb7bb;silk=tint(0x168685,0x16555e,.75*q);trim=0x0b2a37;
        }
        if(rear){ground=shade(ground,.804);shadow=shade(shadow,.838);high=shade(high,.817);print=shade(print,.832);}
    }
};
inline void bud(P c,double k,double tilt,bool r,bool simple=false){
  if(!visible(c,k*2.16))return;
  Place stem(c,k,tilt);
  C leafPaint=r?0x9c9751:0x88c49c,husk=r?0xc78331:0xe3b55f,petal=r?0xbd3824:0xe8976d;
  if(screen(1.)<1.09){disk({},.52,husk);return;}
  if(simple){
     roselet({},.714,husk,r?lac:sapphire,5,.23);
     return;
  }
  vein({-.24,.994},{-.026,.607},{.274,.212},{.023,-.578},husk,.113,.031);
  blade({.015,.564},{-.361,.554},{-.833,-.016},.317,leafPaint);
  blade({.102,.258},{.484,-.047},{.788,-.103},.334,leafPaint);
  if(screen(1.)<3.71){disk({.054,-.436},.387,petal);return;}
  blade({-.097,-.233},{-.539,-.475},{-.519,-.835},.292,petal);
  blade({.021,-.261},{.113,-.73},{.229,-.965},.451,petal);
  blade({.084,-.197},{.401,-.537},{.553,-.854},.28,petal);
  disk({.016,-.261},.206,gold);
  if(screen(1.)>7.6){
      thread({.131,-.217},{.154,-.504},{.107,-.729},leaf,.079,.02);
      thread({-.194,.36},{-.475,.327},{-.592,.116},husk,.071,.018);
      line({.318,.062},{.542,.025},leaf,.051);
  }
}
// The sprays sit in the folds rather than on a rigid, repeating grid.
inline void sprigs(const Stroke& contour,const Act& p,double x0,double y0,double x1,double y1,double advance,double fall,bool sleeve=false){
    if(screen(advance)<3.47)return;
    Clip weave(contour);
    int i=0;
    for(double y=y0;y<y1;y+=fall,++i){
        int j=0;
        for(double x=x0+advance*.49*(i%2);x<x1;x+=advance,++j){
            double pitch=.464*sin(.148*x+.093*y)+.195*sin(.413*x)+.127*(rnd(i,j)-.5);
            double xx=x+.851*sin(.087*y+j*.931)+.061*sin(i*2.22);
            double yy=y+.524*sin(.189*x+i*.676)+.33*sin(i*2.28);
            if(!visible({xx,yy},advance))continue;
            double k=advance*(.203+.041*rnd(19,i,j))*(sleeve?.878:1.);
            if(!p.red&&!sleeve&&(i+j)%3==1){
               roselet({xx,yy},k*.75,0xd6a454,0x8e3624,6,pitch);
            }else bud({xx,yy},k,pitch,p.red,sleeve&&(i+j)%3==1);
            if(screen(advance)>12.35){
                disk({xx+advance*.461,yy+.071},.111,p.red?0xc99147:0xd5c589);
                disk({xx+advance*.389,yy+.269},.068,gold);
            }
        }
    }
}
inline void neckline(const Act& p,bool driver=false){
    const auto k=skinFor(p.red,driver);
    P head=driver?p.driverHead:p.head;
    auto above=[&](P a){return driver?p.mask(a):p.face(a);};
    auto below=[&](P a){return driver?p.liver(a):p.chest(a);};
    double widthNeck=p.red?1.:1.189;
    if(!visible(head+P{0,11.996},22.))return;
    P nape=above({-5.862*widthNeck,.074});
    P napePin=above({-5.654*widthNeck,6.134});
    P left=below({-9.015*widthNeck,-59.321});
    P right=below({8.544*widthNeck,-58.447});
    double swallow=driver?p.clear:.3*lobe(p.t,p.red?26.84:30.14,p.red?27.19:30.56,p.red?27.58:30.94)
         +.25*lobe(p.t,66.092,66.413,66.8)+.21*lobe(p.t,180.77,181.04,181.37);
    if(!driver)swallow+=p.lord.gulp+.331*p.lord.call+.27*p.lord.cheer;
    P throat=above({4.841*widthNeck,5.149});
    P pulse=below({5.517*widthNeck+.19+.213*swallow,-66.377-1.172*swallow});
    Stroke neck(nape);
    neck.B(napePin,below({-5.062*widthNeck,-65.12}),left)
        .Q(below({-3.301,-53.921}),right)
        .Q(below({4.939*widthNeck,-63.779}),pulse)
        .B(pulse+P{.256+.209*swallow,-.792},above({5.159*widthNeck,10.141}),throat);
    paint(neck,k.body,k.ink,width(.311));
    Clip m(neck);
    paint(Stroke(above({-6.214,-1.276})).Q(above({-6.071,14.415}),below({-5.077,-58.741}))
        .Q(above({-.492,12.212}),above({5.45,10.219})).L(above({7.114,1.177})),k.umber);
    paint(Stroke(nape).L(below({-7.023*widthNeck,-61.856}))
          .Q(above({-3.363,5.117}),above({6.572,10.11}))
          .L(throat),k.shadow);
    wash(above({-.134,11.49}),6.76,4.34,k.rose,driver?.213:.149,.274);
    C middle=tint(k.body,k.umber,.547);
    C light=tint(k.body,k.cream,.69);
    vein(above({-1.264,5.927}),below({-1.571,-66.314}),below({1.991,-64.61}),right,middle,.509,.044);
    vein(above({3.742,9.408}),pulse-P{1.602,1.404},pulse-P{.728,-.335},below({7.23,-61.174}),light,.357);
    vein(above({-3.222,4.72}),above({-4.012,7.44}),below({-4.329,-64.901}),below({-6.89,-62.49}),k.umber,.244,.058);
    if(hairline()){
       P d=pulse+P{-.842,-.365};
       thread(d+P{-.571,-.59},d+P{.141,-.372},d+P{.218,.33},k.cream,.079,.046);
       vein(d+P{-.258,.83},d+P{-1.23,1.038},d+P{-2.034,.849},d+P{-2.728,.694},middle,.076);
       for(int j=0;j<13;j++){
          double q=(j+.241)/13.;
          P h=above({-5.628+q*3.891,7.028+4.427*q});
          thread(h,h+P{-.19,1.742},h+P{-.612-.26*q,2.221+1.434*rnd(953,j)},
              tint(k.umber,k.shadow,.146+.353*rnd(857,j)),.072+.017*rnd(98,j),.014);
       }
       if(!driver){
          P o=below({.105,-63.397});
          wash(o,7.47,1.742,k.shadow,.189,.013);
          hair(below({-1.279,-65.426}),o+P{.565,.424},o+P{2.972,-.743},o+P{3.684,-.471},k.umber,.116,.01);
       }
    }
    if(!hairline())return;
    for(int j=0;j<8;j++){
        double u=j/8.;
        P a=above({-.758+u*6.471,6.763+u*3.233});
        thread(a,a+P{-1.42,.651},a+P{-1.675,1.809},tint(k.umber,k.shadow,.57),.069,.021);
    }
}
inline void ends(const Act& p,const Cloth& m){
    // A quilt of fabric falls down behind the saddle. The ends are never
    // pinned to the same phase of the gait as the pearl necklaces.
    double a=p.fabric-.23*p.skew;
    if(!bounds(-64,-67,13,42))return;
    P x=p.chest({-8.114,-58.449}),y=p.chest({-9.42,-33.28});
    P b=p.chest({-18.163,-50.482});
    P c={-17.77+2.33*a,-26.594-1.223*p.skew};
    P d={-32.+3.82*a,-7.51+.733*p.skew};
    P e={-33.+3.08*a,17.655+.768*p.skew};
    Stroke end(x);
    end.B(b,c,d).Q({-36.897+2.616*a,2.671},e)
       .Q(e+P{7.653,4.348},e+P{13.078,3.346})
       .B(e+P{8.731,-15.321},d+P{8.137,-10.263},y).L(x);
    paint(end,m.silk,m.trim,width(.418));
    {
       Clip fill(end);
       for(int i=0;i<4;i++){
          double u=double(i)/4.;
          P h=e+P{u*13.,3.586*u};
          vein(x,b+P{u*5.353,3.367},c+P{11.027*u,-1.953},d+P{12.474*u,0},i%2?shade(m.silk,1.23):shade(m.silk,.711),.681);
          thread(d+P{11.647*u,-1.006},d+P{-3.913+13.127*u,8.575},h,m.trim,.474,.055);
       }
       embroidery({e-P{.826,4.822},e+P{2.366,-2.142},e+P{8.314,-.114},e+P{15.073,-.444}},2.128,p.red,8);
    }
    for(int j=0;j<13;j++){
       P a=quad(e,e+P{7.653,4.348},e+P{13.078,3.346},(j+.15)/13.);
       P end=a+P{.744*sin(p.t*2.331+j*.213),.6+.718*rnd(651,j)};
       line(a,end,j%3?gold:old,.161);
    }
}
inline void jewelledBuckle(P o,double size,bool r,double angle=0){
    if(!visible(o,size*1.42))return;
    Place e(o,size,angle);
    for(int i=0;i<10;i++){
        double q=i*tau/10.;
        blade(vec(q)*.19,vec(q)*.637,vec(q)*1.162,.451,gilt,trace,.063);
        if(screen(1.)>4.)slanted(vec(q)*.805,.207,.115,q,i%2?leaf:glint);
    }
    disk({},.671,gold,trace,.069);
    for(int j=0;j<9;j++)seed(vec(tau*j/9.+.162)*.546,.107);
    gem({},.321,r?greenGem:ruby,r?greenFlare:redGlint);
}
inline void drape(const Act& p,const Cloth& m){
    if(!bounds(-22.,-67.,34.,6.))return;
    double swell=p.heave;
    double chest=(p.red?.263:1.81)-.33*swell;
    Stroke coat({-12.919,-5.476});
    coat.B({-10.422,-23.871},{-15.297,-38.442},{-13.491,-51.138})
       .B({-12.585,-58.562},{-10.25,-62.004},{-7.086,-63.134})
       .B({-4.621,-59.778},{3.161,-59.155},{7.273,-61.86})
       .Q({11.318+chest,-58.513},{14.08+chest,-49.714})
       .Q({18.236+chest,-42.88},{15.413+chest,-35.745})
       .B({15.292+chest,-25.305},{14.849+chest,-16.26},{18.468+chest*.54,-8.321})
       .Q({6.227,-1.587},{-12.919,-5.476});
    paint(coat,m.ground,m.edge,width(.481));
    {
      Clip texture(coat);
      paint(Stroke({-13.116,-64.011}).Q({-6.331,-42.226},{-8.813,-21.39})
           .Q({-3.373,-15.36},{4.219,-14.227})
           .L({.209,3.552}).L({-20.,3.462}).L({-21.,-65.}),m.shadow);
      paint(Stroke({-11.718,-57.623}).Q({.131,-37.197},{-3.871,-27.836})
           .Q({.216,-24.016},{9.303,-23.117}).B({-1.794,-19.438},{-6.61,-22.719},{-9.769,-25.882})
           .Q({-7.315,-44.472},{-11.718,-57.623}),m.fold);
      paint(Stroke({8.684+chest,-55.073}).Q({14.66+chest,-49.476},{14.932+chest,-40.811})
           .L({12.914+chest,-35.221})
           .Q({14.735+chest,-44.897},{8.684+chest,-55.073}),m.high);
      sprigs(coat,p,-14.,-59.,18.+chest,-11.,p.red?5.15:4.39,p.red?5.98:4.9);
      for(int i=0;i<8;i++){
         P start={-11.422+.441*i,-56.15+4.826*i};
         vein(start,start+P{5.516,5.31},start+P{14.531,12.331},start+P{30.271,12.032},m.fold,.882,.131);
         vein(start+P{.114,.65},start+P{4.484,7.291},start+P{10.621,10.831},start+P{19.823,11.676},m.tuck,.13,.019);
      }
      vein({12.849+chest,-52.614},{17.061+chest,-42.794},{13.751+chest,-36.061},{16.741+chest,-20.782},m.high,.644);
      vein({-.563,-59.932},{6.944,-55.085},{10.261+chest,-43.595},{13.013+chest,-40.017},m.high,.432);
      if(p.wet>.012){
         Opacity damp(.29*p.wet);
         for(int i=0;i<23;i++){
            double x=rnd(125,i)*27.223-11.963,top=-62.397+rnd(33,i)*29.114;
            double h=5.333+18.637*rnd(194,i);
            P q={x,top};
            paint(Stroke(q).B(q+P{1.199,3.533},q-P{.411,-5.49},q+P{1.519,h})
               .Q(q+P{4.214,h*.893},q+P{3.315,.214}),tint(m.shadow,0x2f5869,.186));
         }
      }
    }
    // Wrapped placket and the line of fastenings.
    Cadence placket{{5.247,-59.953},{12.164+chest,-56.87},{15.667+chest,-41.271},{15.543+chest,-20.514}};
    embroidery(placket,1.189,p.red,24,false);
    for(int j=0;j<7;j++){
       double u=.39+.088*j;
       P p=placket.spot(u);
       blade(p-P{2.234,.259},p-P{1.239,-.009},p,.699,m.silk,m.trim,.076);
       seed(p-P{1.917,.212},.371,goldink,leaf);
    }
    double fall=p.red?.00:.33;
    double tug=p.tug;
    Stroke collar({-7.749,-65.93-fall});
    collar.B({-4.442,-64.137-fall},{3.479+.297*tug,-63.511-fall-.647*tug},{6.111+.435*tug,-64.904-fall-1.155*tug})
           .Q({7.436+.413*tug,-62.941-.567*tug},{8.814+.271*tug,-60.874-.219*tug}).Q({1.283,-56.322},{-8.426,-60.227}).L({-7.749,-65.93-fall});
    paint(collar,m.silk,m.trim,width(.194,.59));
    Cadence piping{{-7.718,-65.431-fall},{-4.273,-63.678-fall},{3.625+.295*tug,-63.091-fall-.591*tug},mime::blueCollar(p)+P{0.,p.red?.33:0.}};
    rim(piping.path(),m.trim,p.red?leaf:0x8cbebb,p.red?glint:pearlE,.353);
    embroidery({{-7.828,-63.622},{-3.478,-61.501},{4.516+.392*tug,-61.627-.365*tug},{7.345+.415*tug,-62.577-.876*tug}},1.391,p.red,11,true);
    if(hairline()){
       vein({-7.11,-61.263},{-4.137,-59.954},{-.114,-59.071},{3.113,-59.807},m.trim,.441);
       for(int j=0;j<23;j++){
           P a=piping.spot((j+.019)/23.);
           line(a+P{.093,.197},a+P{.041,.441},j%3?m.trim:leaf,.068);
       }
    }
    line({-8.335,-60.124},{-7.463,-59.788},m.high,.165);
}
inline void necklaces(const Act& p){
    bool r=p.red;
    double wind=(p.string+.421*p.lean)*12.03;
    if(!bounds(-15.,-67.,29.,-13.))return;
    // Strings run behind the shoulder and pull inwards again at the open
    // collar. Near rows are loose. The filagree falls well below them.
    for(int j=0;j<(r?3:6);j++){
        double q=j;
        P a={-5.076+.247*q,-60.381+.682*j};
        P b={(-2.049+wind*.344)-1.891*q,-52.336+5.426*q};
        P c={16.167+.869*q+wind,-41.997+5.11*q};
        P d={9.134+1.041*q,-60.144+.897*q};
        P end=bez(a,b,c,d,.681);
        if(j==0||(!r&&j==4)){
           Cadence arc{a,b,c,d};
           goldPiping(arc,j?1.328:2.263);
           for(int i=0;i<15;++i){
               double u=(i+.588)/15.;
               P z=arc.spot(u);
               if(i%3==0)gem(z,j?.497:.664,i%2?greenGem:ruby,i%2?greenFlare:redGlint);
               else seed(z,j?.38:.47);
           }
        }else{
           double thick=j==1?.599:j==3?.626:.528;
           int count=25+j*5;
           rope(a,b,c,d,thick,count,old,j%3?pearlE:leaf);
           if(j==1&&!r)tag(end,end+P{p.string*.966,.667},.859);
        }
    }
    P pendant={14.012+.912*wind,r?-32.954:-24.333};
    P tether=pendant+P{-1.41,-3.348};
    rope({-6.188,-60.543},{-5.387,-43.809},{-3.319+wind,-32.741},tether,.492,r?32:39,old);
    rope({9.721,-58.721},{16.71,-53.198},{20.241+wind,-34.72},tether,.539,r?24:34,old);
    line(tether,pendant,gold,1.072);seed(tether,.816);
    jewelledBuckle(pendant,r?2.429:2.818,r,p.string);
    tag(pendant+P{0,1.831},pendant+P{-.06+p.string*2.24,3.294},.809,.48*p.string);
}
inline void sash(const Act& p,const Cloth& m){
    double z=p.red?.377:1.474;
    Stroke knot({-13.141,-21.131});
    knot.B({-3.41,-19.986},{8.357,-18.074},{16.869+z,-20.596})
         .L({18.939+z,-10.247}).Q({4.252,-6.486},{-13.63,-10.131});
    paint(knot,m.silk,m.trim,width(.407));
    {
       Clip clip(knot);
       for(int j=0;j<6;j++){
          Cadence strip{{-13.186,-20.75+j*1.712},{-4.147,-15.204+j*1.468},{11.09,-18.719+j*2.304},{19.178+z,-20.206+j*1.63}};
          if(j==2||j==4)goldPiping(strip,.413);
          else vein(strip.a,strip.b,strip.c,strip.d,j%2?shade(m.silk,1.391):shade(m.silk,.674),.686);
       }
       for(int j=0;j<11;j++){
          P c={-12.041+j*2.923,-13.748+.781*sin(.331*j)};
          roselet(c,.768,gold,m.ground,5,.38*sin(j));
       }
    }
    embroidery({{-13.056,-20.688},{-3.951,-19.414},{10.274,-18.571},{17.404+z,-20.237}},1.551,p.red,19);
    embroidery({{-13.172,-10.594},{-1.463,-8.823},{10.182,-9.305},{18.882+z,-10.1}},1.362,p.red,19);
    jewelledBuckle({16.111+z,-15.487},2.737,p.red,p.lean);
}
}
