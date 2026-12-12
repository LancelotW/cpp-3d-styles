#pragma once
#include "atelier.hpp"
#include "stains.hpp"
namespace crowns::atelier {
// Bright flakes of gold stamped among block-printed dots. In a run of
// matched flowers no two centres sit on quite the same register.
inline void stars(const Stroke& cloth,C stamp,double w=1.66,double angle=0,double richness=.274){
    if(screen(w)<2.83)return;
    Clip border(cloth);
    for(int row=0;row<11;row++)
       for(int i=0;i<22;i++){
          P p={-17.61+(i+.47*(row%2))*w,-23.58+1.01*w*row};
          p.y+=.067*p.x-.0097*sq(p.x+3.05);
          p+=P{rnd(row,i)-.5,rnd(i,77,row)-.5}*.053;
          if(!visible(p,1))continue;
          if((row+i*3)%5==0&&faceScale()){
             roselet(p,.669*w*.391,stamp,ruby,5,angle+.279);
          }else{
             double a=angle+row*.127;
             slanted(p,.548*richness,.911*richness,a,stamp);
             if(screen(w)>8.44){
                 slanted(p,.579*richness,.856*richness,a+1.51,stamp);
                 disk(p,.051,0xc67e33);
             }
          }
       }
}
struct Cadence {
   P a,b,c,d;
   P spot(double u)const{return bez(a,b,c,d,u);}
   P t(double u)const{return quad(b-a,c-b,d-c,u).unit();}
   Stroke path(double from=0,double to=1,int steps=18)const{
       Stroke bar;for(int j=0;j<=steps;j++)bar.L(spot(mix(from,to,double(j)/steps)));return bar;
   }
};
inline void silkfold(const Stroke& fold,C pigment,C boundary,C light,double thickness=.151){
   paint(fold,pigment,boundary,width(thickness,.427));
   if(!hairline())return;
   size_t m=fold.p.size();
   Stroke shadeCloth;
   for(size_t j=1;j<m/2;j++)shadeCloth.L(fold.p[j]+P{-.037,.198});
   pen(shadeCloth,light,.067);
}
inline void embroidery(Cadence strip,double w,bool r,int beads,bool rich=true){
    P a=strip.a,b=strip.b,c=strip.c,d=strip.d;
    double k=screen(w);
    ribbon(a,b,c,d,trace,w*1.27,23);
    ribbon(a,b,c,d,gold,w,23);
    ribbon(a,b,c,d,r?groundRed:shade(groundBlue,.731),w*.55,23);
    if(k<1.8)return;
    if(k>3.12){
       Stroke dash,bright,lower;
       for(int j=0;j<35;j++){
          double u=j/34.;P n=strip.t(u).perp(),s=strip.spot(u);
          bright.L(s-n*(w*.386));lower.L(s+n*(w*.413));
          if(!(j%3))line(s-n*.39,s-n*.74,trace,.062);
       }
       pen(bright,glint,max(.063,.101*w));pen(lower,old,max(.059,.113*w));
    }
    for(int j=0;j<beads;j++){
       double u=(j+.53)/beads;
       P s=strip.spot(u),t=strip.t(u),n=t.perp();
       if(!visible(s,w))continue;
       if(j%3==0&&rich){
          P a=s+t*(.284*w),b=s+n*(.239*w);
          paint({a,b,s-t*(.284*w),s-n*(.239*w)},glint,trace,.052);
          disk(s,.106*w,r?greenGem:ruby);
       }else seed(s,.215*w,trace,j%2&&rich?leaf:pearlE);
    }
}
inline void earDrops(const Act& p,bool driver=false){
    double swing=driver?p.driverPitch+p.roll-.28*p.bounce+.442*p.skew*.04:p.pitch+p.roll+p.string*.76;
    Place stud({.437,2.369},1.,-swing);
    if(!visible({0,4.},8.))return;
    if(driver){
       ellipse({0,1.175},.88,1.272,0,trace,.511);
       ellipse({0,1.175},.88,1.272,0,goldBand,.315);
       disk({},.335,honey,goldink,.14);if(!p.red)seed({-.011,2.542},.423);
       return;
    }
    if(p.red){
       // A hammered hoop, with the small cut stone on the loose end.
       ellipse({-.237,2.021},1.548,2.11,0,trace,.812,.045);
       ellipse({-.237,2.021},1.548,2.11,0,gold,.562,.045);
       if(hairline()){
           arc({-.237,2.021},{1.51,0},{0,2.104},3.22,4.46,glint,.194);
           arc({-.237,2.021},{1.51,0},{0,2.054},.003,.94,honey,.184);
           for(int i=0;i<4;i++)seed({1.047+.14*sin(i*1.26),1.916+i*.419},.227,trace,i%3?leaf:pearlE);
       }
       gem({},.721,greenGem,greenFlare);
       Place d({-.286,4.163},1.,-.67*p.string);
       gem({},.534,ruby,redGlint);
       for(int i=-1;i<=1;i++)seed({i*.611, .811-.119*abs(i)},.442);
       tag({0,1.131},{.064,1.52},.637);
    }else{
       // A pierced gold lotus over an articulated bell, on seven strings.
       P a={-.303,1.711};
       line({},a,trace,.671);line({},a,gold,.403);
       roselet({0,.084},1.661,leaf,ruby,9,.261,trace);
       gem({},.71,ruby,redGlint);
       Place drop(a,1.,.247*p.string);
       gem({},.782,greenGem,greenFlare);
       ellipse({-.143,1.08},.604,.711,0,trace,.433);
       ellipse({-.143,1.08},.604,.711,0,leaf,.248);
       auto bell=Stroke({-2.514,3.887});
       bell.Q({-2.263,1.571},{-.129,1.359}).Q({1.958,1.414},{2.324,3.862})
           .Q({.364,4.382},{-2.514,3.887});
       paint(bell,gold,trace,width(.169,.51));
       for(int j=-2;j<=2;j++){
           P a={-.128+.067*j,1.603};
           P b={-.126+.849*j,3.903-.058*j*j};
           blade(a,mix(a,b,.51)+P{.317*j,0},b,.46,j%2?sapphire1:greenGem,trace,.064);
       }
       rim(Stroke({-2.579,3.647}).Q({-.131,4.136},{2.413,3.603}),trace,leaf,glint,.318);
       for(int j=-3;j<=3;j++){
           double displace=.71*j;
           P p0={-.121+displace,4.031-.041*sq(j)};
           P p1={-.121+displace,5.105-.13*sq(j)};
           p1.x+=.306*sin(j*.97+3.3*p.t)*p.string;
           tag(p0,p1,.426-.026*abs(j),p.string*.514);
       }
       if(hairline())seed({0,1.683},.27);
    }
}
inline void redWrap(const Act& p){
    const C dark=redInk;
    C body=tint(groundRed,deepRed,p.wet*.712);
    C lit=tint(glazeRed,lac,p.wet*.561);
    C dim=tint(0xa62222,claret,p.wet*.53);
    Stroke shape({-12.317,-4.341});
    shape.B({-14.721,-7.777},{-13.572,-12.527},{-11.449,-14.758})
       .Q({-10.701,-16.971},{-9.062,-17.067})
       .Q({-6.37,-21.181},{-3.17,-21.384}).Q({-.066,-21.735},{4.722,-18.334})
       .B({7.611,-18.653},{11.654,-17.26},{12.216,-13.618})
       .Q({13.392,-10.294},{11.464,-7.937})
       .Q({8.637,-6.719},{5.44,-6.221}).B({-.214,-4.84},{-8.541,-2.039},{-12.317,-4.341});
    paint(shape,dim,dark,width(.327));
    Clip cap(shape);
    // The bunched crest catches the highest light.
    Stroke knot({-10.621,-16.01});
    knot.Q({-6.939,-21.106},{-3.189,-21.468}).B({.11,-22.093},{6.531,-18.183},{8.262,-15.581})
           .Q({-.505,-12.612},{-9.386,-13.322});
    paint(knot,body,dark,.144);
    stars(knot,0xf9cc79,1.243,-.41,.172);
    vein({-8.614,-16.617},{-6.118,-19.207},{-2.518,-20.63},{.011,-19.798},lit,.712,.059);
    vein({-7.212,-17.716},{-5.733,-20.705},{-2.558,-21.526},{.025,-20.411},0xffab5d,.151,.056);
    vein({-4.116,-20.954},{-2.124,-20.864},{.716,-20.16},{2.938,-18.057},dark,.14,.027);
    for(int i=0;i<6;i++){
        double a=i/6.;
        vein({-8.041+11.*a,-17.187-2.436*sin(a*pi)},
             {-8.33+11.62*a,-15.946-2.157*sin(a*pi)},
             {-6.97+12.07*a,-15.763},{-6.4+12.51*a,-14.548},dark,.222);
    }
    Stroke turn({-13.626,-10.966});
    turn.Q({-12.33,-16.046},{-9.51,-17.812}).Q({-.325,-17.528},{11.663,-13.703})
        .Q({3.661,-11.316},{-1.134,-9.006}).Q({-8.106,-10.472},{-13.626,-10.966});
    silkfold(turn,lit,dark,0xfd8a53);
    ribbon({-13.662,-13.746},{-7.512,-15.503},{.028,-14.448},{8.136,-13.106},body,1.18);
    vein({-10.421,-17.276},{-3.011,-16.709},{5.044,-15.141},{5.618,-14.371},dark,.173);
    vein({-13.021,-13.829},{-7.633,-14.73},{-1.116,-12.458},{1.124,-11.418},dark,.163);
    vein({-10.147,-16.528},{-3.044,-16.281},{3.921,-14.551},{6.321,-13.786},0xffb365,.136);
    Stroke topK({-13.72,-10.912});
    topK.B({-5.256,-12.311},{-1.403,-14.871},{3.531,-17.041})
       .Q({7.947,-19.85},{11.384,-17.982}).L({13.389,-13.356})
       .Q({6.127,-13.574},{1.179,-10.081})
       .Q({-6.414,-5.508},{-13.73,-6.071});
    silkfold(topK,body,dark,lit);
    stars(topK,0xfabe7a,1.51,.32,.219);
    vein({-13.429,-10.172},{-5.134,-11.694},{1.428,-15.442},{6.092,-17.597},lit,.47);
    vein({-12.528,-9.581},{-6.963,-10.413},{1.92,-14.473},{4.731,-16.241},0xe09b43,.132);
    vein({-12.651,-7.619},{-3.598,-8.96},{4.449,-13.614},{8.327,-14.989},dark,.167);
    vein({-12.442,-10.313},{-5.552,-11.984},{-.116,-15.01},{3.528,-16.207},0xffc082,.125);
    Stroke band({-13.496,-6.963});
    band.B({-4.829,-7.508},{6.887,-14.571},{13.212,-14.749}).L({13.426,-8.888})
        .B({2.571,-7.894},{-6.892,-3.329},{-13.496,-3.931});
    silkfold(band,lit,dark,0xff8f4b);
    vein({-13.116,-5.882},{-4.253,-6.807},{5.713,-12.313},{11.758,-12.868},body,.557);
    embroidery({{-13.679,-5.266},{-3.844,-5.705},{4.315,-10.822},{13.161,-11.97}},1.399,true,21);
    vein({-13.154,-4.576},{-6.532,-4.194},{5.149,-9.607},{11.446,-9.537},dark,.24);
    if(p.wet>0.){
       inkblot(p,{7.14,-17.6},{5.699,-7.177},2.041,0x451725,18,.783);
       inkblot(p,{-2.46,-20.7},{-3.39,-14.66},1.312,0x451725,73,.624);
       inkblot(p,{-10.11,-15.873},{-10.639,-5.154},1.627,0x451725,64,.56);
       inkblot(p,{1.49,-10.004},{1.747,-4.421},.973,0x451725,12,.81);
    }
    Cadence border{{-12.681,-3.866},{-6.346,-2.57},{4.404,-7.451},{11.911,-8.067}};
    rim(border.path(),trace,gold,glint,.41);
    if(faceScale()){
       for(int i=0;i<38;i++){
           double u=rnd(53,i);
           P m=border.spot(u),n=border.t(u).perp();
           line(m-n*.619,m-n*.345,i%3?dark:lit,.056);
       }
    }
}
inline void goldPiping(Cadence band,double r){
   rim(band.path(),trace,leaf,glint,r);
   if(!hairline())return;
   for(int i=0;i<35;++i){
      double u=(i+.51)/35.;
      P a=band.spot(u),n=band.t(u).perp(),t=band.t(u);
      thread(a+n*r*.5-t*.11,a-n*.18,a-n*r*.51+t*.12,old,.067,.026);
   }
}
inline void blueWrap(const Act& p){
    const C dark=blueInk;
    C body=tint(lapisblue,0x172349,p.wet*.57);
    C light=tint(0x337ab0,lapisblue,p.wet*.58);
    C fold=tint(groundBlue,0x171834,.42*p.wet);
    Stroke h({-12.028,-4.261});
    h.Q({-14.392,-6.673},{-13.662,-10.419})
      .Q({-14.131,-15.441},{-9.808,-16.904}).Q({-7.877,-18.873},{-2.753,-19.632})
      .B({1.548,-20.673},{7.467,-18.837},{8.779,-17.317})
      .Q({12.412,-14.826},{12.09,-10.206}).Q({11.926,-8.561},{10.204,-7.052})
      .B({3.684,-7.348},{-.231,-4.684},{-4.534,-4.122}).Q({-9.583,-3.129},{-12.028,-4.261});
    paint(h,fold,dark,width(.346));
    Clip cap(h);
    Stroke turban({-12.634,-13.82});
    turban.B({-7.565,-19.123},{1.448,-22.72},{8.237,-18.092})
       .Q({13.,-15.255},{10.427,-10.38}).L({-7.476,-5.699});
    silkfold(turban,body,dark,light);
    stars(turban,0x79c6bf,1.017,.138,.147);
    for(int i=0;i<5;i++){
        double x=i*1.651;
        vein({-9.321+x,-17.164-.531*i},{-6.713+x,-17.513},{-6.148+x,-15.513},{-6.833+x,-12.161},light,.936);
        hair({-8.553+x,-16.893-.514*i},{-6.608+x,-17.333},{-5.811+x,-16.504},{-6.19+x,-12.061},dark,.23,.053);
    }
    for(int i=0;i<3;i++){
        Stroke roll({-14.62+i*.461,-11.328+i*3.074});
        roll.B({-7.468,-11.714+i*2.822},{-2.482,-17.708+i*3.724},{7.688+i*1.43,-18.427+i*2.73})
            .Q({13.73,-17.807+i*3.176},{13.22,-14.621+i*2.82})
            .B({4.456,-14.687+i*3.158},{-5.121,-8.03+i*3.761},{-14.643,-7.786+i*3.027});
        silkfold(roll,i==1?body:fold,dark,light,.218);
        vein({-14.137,-10.991+i*2.919},{-3.753,-12.593+i*2.88},{4.125,-19.129+i*3.21},{10.943,-17.589+i*2.921},light,1.192,.044);
        vein({-14.413,-9.691+i*3.282},{-4.768,-10.892+i*3.279},{1.666,-17.331+i*3.143},{11.173,-16.064+i*2.901},dark,.223,.014);
        goldPiping({{-13.98,-9.788+i*3.05},{-7.471,-9.906+i*2.905},{3.949,-17.671+i*3.14},{12.96,-16.002+i*3.147}},.32);
    }
    Stroke crossing({-13.583,-14.468});
    crossing.Q({-10.109,-18.231},{-8.422,-18.289})
       .B({-5.793,-14.341},{3.3,-9.736},{11.214,-9.069}).Q({9.922,-6.428},{6.544,-5.892})
       .Q({-8.348,-8.787},{-13.583,-14.468});
    silkfold(crossing,body,dark,light);
    vein({-10.875,-16.71},{-7.23,-12.284},{.474,-9.539},{10.479,-7.772},light,.48);
    vein({-12.273,-15.776},{-7.317,-10.998},{1.368,-9.199},{9.825,-7.336},fold,.504);
    embroidery({{-10.726,-17.849},{-5.742,-12.176},{4.078,-9.419},{11.628,-8.164}},1.002,false,19);
    Stroke last({-14.694,-5.61});
    last.B({-5.438,-4.419},{3.48,-9.989},{12.393,-10.518}).L({12.66,-5.59}).L({-1.,-1.337}).L({-13.56,-2.894});
    silkfold(last,fold,dark,light);
    if(p.wet>0.){
       inkblot(p,{6.97,-18.197},{6.119,-6.82},2.783,0x0c141f,21,.933);
       inkblot(p,{3.218,-11.973},{2.163,-6.034},1.476,0x090e2e,18,.684);
       inkblot(p,{-3.777,-13.939},{-4.186,-3.002},2.471,0x100f2b,33,.93);
       inkblot(p,{-9.193,-14.918},{-8.336,-4.63},1.537,0x060f2e,25,.736);
    }
    embroidery({{-13.455,-4.642},{-4.719,-3.75},{3.331,-9.271},{11.797,-8.943}},1.897,false,21);
}
}
namespace crowns::atelier {
inline void redMount(const Act& p){
    P f=mime::pin();
    // The point of the plume lives in the narrow gold collet behind the
    // thumbprint ruby. The little empty opening remains visible afterwards.
    {
       Place base(f,1.,p.quill-p.tilt+pi*.5);
       Stroke slot({-.623,.743});
       slot.L({-.341,-2.244}).Q({.032,-2.662},{.816,-2.13}).L({.669,.723});
       paint(slot,gold,trace,width(.154,.471));line({.518,-1.882},{.544,.253},burnished,.218);
       ellipse({.226,-2.238},.676,.221,p.t<163.38?ochre:carbon,trace,.135);
       line({-.132,-1.824},{-.176,.263},glint,.113);
       if(p.wet>.12)sap({.614,-1.883},.149,0,p.wet);
    }
    Stroke stem({4.86,-9.119});
    stem.Q({6.678,-10.458},{6.003,-12.729}).Q({5.379,-14.89},{7.002,-16.427})
        .Q({9.761,-17.143},{10.163,-14.049}).Q({8.356,-14.623},{8.452,-12.171})
        .Q({8.351,-9.182},{5.431,-8.528});
    paint(stem,gold,trace,.166);
    vein({5.863,-9.34},{9.057,-11.861},{5.174,-14.856},{7.843,-15.931},burnished,.441);
    gem({7.994,-15.541},.716,ruby,redGlint,.12,1.134);
    P heart={6.598,-10.992};
    for(int j=0;j<9;j++){
        double a=j*tau/9.;
        slanted(heart+vec(a)*1.812,.791,.394,a,leaf,trace,.094);
        seed(heart+vec(a)*2.368,.324,trace,pearlE);
    }
    gem(heart,1.324,greenGem,greenFlare,-.016,1.221);
    for(int i=0;i<4;i++){
       P a={6.791+i*.396,-13.508-.277*sin(i*.873)};
       seed(a,.283);
    }
    auto pearlRow=Cadence{{-11.089,-8.751},{-6.137,-6.614},{2.667,-7.131},{6.058,-11.019}};
    rope(pearlRow.a,pearlRow.b,pearlRow.c,pearlRow.d,.226,34);
    gem({-10.863,-8.927},.844,ruby,redGlint);
    tag({-10.675,-8.183},{-10.917+.967*p.string,-6.796},.429,p.string);
}
inline void blueMount(const Act& p){
    // Hand-pierced leaf, twin ruby-set rosettes, strands of pearls across
    // the ghera and one outsized baroque pearl beneath the rosette.
    P knot={6.845,-12.187};
    for(int j=0;j<3;j++){
       double u=.794*j;
       P a={-11.677-.773*j,-8.962-.715*j};
       P b={-8.616,-6.637+u+1.216*p.string};
       P c={1.506,-5.348+1.18*u+1.39*p.string};
       P d=knot+P{-.071*j,.631*j};
       rope(a,b,c,d,j==2?.375:.301,j==2?25:29,goldLow,j==1?leaf:pearlE);
    }
    for(int j=0;j<5;j++){
       Place set(knot+P{-.561,-.382},1.,-.99+.389*j);
       Stroke leafMount({-.076,-1.152});
       leafMount.Q({-1.69,-3.181},{-.105,-5.993-(j==2?1.4:.18)})
             .Q({1.638,-3.861},{.071,-1.102});
       paint(leafMount,gold,trace,.156);
       blade({.028,-1.474},{-.157,-4.116},{-.123,-5.247},.721,j%2?greenGem:ruby,trace,.093);
       vein({-.167,-1.8},{-.582,-3.193},{-.282,-4.387},{-.115,-4.96},j%2?greenFlare:0xe7b764,.182);
       seed({-.035,-5.766-(j==2?1.47:0.)},.328);
    }
    roselet(knot,2.923,leaf,old,13,-.038,trace);
    for(int j=0;j<12;j++){
        double a=tau*j/12.;seed(knot+vec(a)*1.983,.32);
    }
    gem(knot,1.358,ruby,redGlint,-.317,1.184);
    gem({-11.978,-9.585},1.271,ruby,redGlint);
    for(int j=0;j<3;j++)
        tag({-12.837+.716*j,-8.758},{-12.791+.822*j+.94*p.string,-7.297+.821*j},.444,.394*p.string);
    P a={6.811,-10.18},b={6.994+1.36*p.string,-8.945};
    tag(a,b,.84,.474*p.string);
}
inline void tassel(const Act& p){
    // Assorted lengths and lag as the wind finds the end of the unstarched
    // wrapping. The knot is in the hair plane. The cloth trails well behind.
    if(!visible({-18,-4.},34.))return;
    double wet=p.wet;
    mime::Fringe fringe(p);
    P a=fringe.a,b=fringe.b,c=fringe.c,d=fringe.d;
    C ground=p.red?tint(groundRed,claret,.17+.54*wet):tint(lapisblue,nil,.427+.451*wet);
    C slash=p.red?0xe37538:0x2e6aa0;
    Stroke sash(a);
    sash.B(b,c,d).Q(d+P{.831,.768},d+P{4.516,1.881})
        .B(c+P{5.144,1.662},b+P{3.336,.063},a+P{.881,-1.334});
    paint(sash,ground,p.red?redInk:blueInk,width(.224));
    hair(a,b+P{1.174,0},c+P{1.449,-.661},d+P{1.038,.516},slash,.694,.15);
    vein(a,b+P{1.764,.228},c+P{3.211,.572},d+P{2.194,.718},p.red?lac:deep,.375);
    ribbon(a,b+P{.491,-.218},c+P{.591,-.231},d+P{.537,.319},gilt,.188);
    if(wet>.001){
       Clip edge(sash);
       inkblot(p,b+P{2.476,4.931},d+P{2.726,1.561},1.779,p.red?0x60131b:0x100f2b,9);
    }
    Cadence edge{d-P{.021,1.244},d+P{2.123,-.734},d+P{2.767,.069},d+P{4.661,.596}};
    embroidery(edge,.948,p.red,5,false);
    if(!hairline())return;
    for(int i=0;i<11;i++){
       line(fringe.root(i),fringe.end(i),i%2?old:gold,.116);
    }
}
inline void regalia(const Act& p){
    if(!visible({0,-11.},21.4))return;
    Place anchor(mime::pin(),1.,p.tilt);Place back(-mime::pin());
    if(p.red){
       redWrap(p);redMount(p);
    }else{
       blueWrap(p);blueMount(p);
    }
    if(faceScale()&&p.wet>.01){
       Opacity wet(.7*p.wet);
       for(int i=0;i<48;i++){
          double x=-11.38+22.117*rnd(71,i);
          double h=-6.63-.167*x-9.11*rnd(79,i);
          slanted({x,h},.039+.06*rnd(i),.056+.088*rnd(i,91),-.22,i%2?pearlE:pale);
       }
       for(P a:{P{10.316,-8.663},P{5.91,-7.328},P{-3.11,-5.361},P{-8.196,-4.562}})
              sap(a,.126+.048*sin(a.x*7.81));
    }
}
}
