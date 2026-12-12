#pragma once
#include "atelier.hpp"
namespace crowns::atelier {
// The old painters let the eye keep its full shape even on a pure profile.
// Its opening is not scaled for a blink. Each end of each lid holds its
// own corner while the two moving arcs meet just below the pupil.
inline void eyeInk(const Look& l,const Skin& k,bool r,bool attendant=false){
    P c=attendant?P{6.37,-2.2}:mime::eye(r);
    Place zoom(c,{attendant?.838:1.,0},{0,attendant?.935:1.});
    double f=sat(l.lid);
    double joy=l.smile,shut=l.crush,shock=l.caught;
    double tilt=l.vanity+.261*l.staff;
    double creased=sat(.9*joy+.31*l.cheer+.26*l.seam);
    double openness=(1.-f)*max(.044,.993+.473*l.wake-.156*l.staff-.276*joy-.071*l.down-.524*shut+.189*shock);
    // The iris remains a dark crescent until the two lids meet.
    // Compress the last bright slit as the cheek bunches into a laugh.
    openness*=1.-.087*shock;
    openness*=1.-step(.74,1.16,joy+.34*shut)*step(.371,.046,openness);
    double arc=(r?.998:1.155)*openness,top=.301+.151*l.down-.427*joy-.313*shut;
    P tail={-2.872-.103*joy,-.26-.038*joy-.053*l.brow-.161*tilt+.122*shock+.19*shut};
    P front={1.861,.081+.047*l.staff+.211*tilt-.053*shock};
    P a={-1.238-.164*shock,top-arc*1.659-.229*tilt-.137*shut};
    P b={.44+.282*shock,top-arc*1.372+.314*tilt-.091*shut};
    P e={b.x,top+arc*(.624+.103*shock)+.314*tilt-.091*shut};
    P d={a.x,top+arc*(.711+.122*shock)-.229*tilt-.137*shut};
    C socket=tint(k.umber,k.shadow,.27);
    wash({-.113,-.39},3.58,2.157,socket,.38,-.105);
    paint(Stroke(tail+P{-.22,0}).B(a+P{-.53,-.81},b+P{.321,-.783},front+P{.17,.137})
          .B(b+P{-.073,-.011},a+P{.38,.06},tail),tint(k.body,k.umber,.524));
    if(openness>.004){
        Stroke opening(tail);opening.B(a,b,front,18).B(e,d,tail,18);
        paint(opening,sugar);
        {
          Clip limit(opening);
          P pup={.072+.902*l.ahead,-.016+.609*l.down+.124*f-.179*joy-.062*shut};
          if(r)pup.y-=.023;
          double rad=(r?.938:1.023)*(1.-.075*shock+.039*joy);
          if(hairline())blade({-1.94,.041},{-1.419,.332},{-.809,.352},.105,pearlHi);
          disk(pup,rad,kohl);
          if(hairline()){
            disk(pup+P{.078,.086},rad*.806,0x70412c);
            disk(pup+P{.091,-.089},rad*.715,0x502d22);
            blade(pup+P{-.474,.357},pup+P{.17,.79},pup+P{.503,.241},.16,0xa56934);
            if(jewelScale()){
               for(int j=0;j<16;j++){
                 double w=tau*j/16.;
                 line(pup+vec(w)*(rad*.527),pup+vec(w+.10)*(rad*(.75+.052*sin(j*8.1))),j%3?0x76401f:0xbd7847,.036);
               }
            }
            disk(pup+P{.011,-.014},rad*(.564-.108*shock+.087*joy),0x150f17);
            pen(Stroke(tail).B(a,b,front),0xa5774e,.13);
            disk(pup+P{-.168,-.241},.161+.053*shock+.027*l.call,0xfffce6);
            disk(pup+P{.303,-.05},.059,0xfff1da);
            disk(pup+P{.15,.571},.04,glint);
            line({1.523,.078},{1.993,.036},k.rose,.236);
          }
        }
        hair(front,e,d,tail,contours,width(.135,.57),.054);
        if(hairline()){
          vein(front+P{-.19,.196},e+P{.033,.19},d+P{.23,.32},tail+P{.14,.15},k.cream,.118);
          vein(front+P{-.194,.333},e+P{.057,.418},d+P{.02,.521},tail+P{.39,.431},k.umber,.082);
        }
    }
    double t=.26+.091*(1.-f);
    vein(tail,a,b,front,kohl,width(t,.95),width(.152,.51));
    hair(bez(tail,a,b,front,.24),tail+P{.157,-.071},tail+P{-.42,-.29},tail+P{-1.096,-.32-.23*l.smile},kohl,.19,.016);
    if(hairline()){
       vein(tail+P{-.03,-.098},a+P{-.197,-.49},b+P{.236,-.571},front+P{.114,.117},k.shadow,.088,.02);
       hair(tail+P{-.37,-.004},a+P{-.29,-.79},b+P{.22,-.70},front+P{.147,-.459},k.cream,.124,.028);
       for(int i=0;i<9;i++){
          double u=.075+.063*i;
          P q=bez(tail,a,b,front,u);
          thread(q,q+P{-.22,-.039-.051*openness},q+P{-.341+.028*i,-.158-.162*openness},kohl,.057,.016);
       }
       if(faceScale()){
           for(int i=0;i<6;i++){
              auto q=bez(front,e,d,tail,.61+i*.052);
              line(q,q+P{-.102,.114},k.ink,.029);
           }
           hair({1.02,1.086},{.283,1.536},{-1.766,1.256},{-2.47,.266},k.umber,.081,.014);
           thread({-1.52,.869},{-2.05,.788},{-2.69,.324},k.cream,.086,.03);
           disk(front-P{.188,.009},.077,k.lip);
        }
    }
    if(!attendant&&creased>.002){
        Opacity pinch(creased);
        hair(tail-P{.026,.031},tail+P{-.371,-.062},tail+P{-.793,-.254},tail+P{-1.138,-.407},k.shadow,.124,.012);
        hair(tail+P{.068,.132},tail+P{-.423,.19},tail+P{-.715,.082},tail+P{-1.092,.222},k.umber,.095,.011);
        thread(tail+P{.191,.251},tail+P{-.214,.322},tail+P{-.694,.608},k.shadow,.115,.021);
        hair(d+P{-.469,.167},d+P{-.598,.312},e+P{-.411,.161},front+P{-.814,.089},k.cream,.146,.013);
    }
    double arch=l.brow-.29*l.flinch;
    P start={-4.462,-.594-.38*arch-.634*l.vanity-.349*creased};
    P u={-2.98,-2.23-1.089*arch-.262*l.staff-.67*l.vanity-.226*creased};
    P v={-.832,-2.94-.934*arch+.592*l.staff+.31*l.vanity-.18*shock};
    P end={1.854-.161*shock,-1.77-.786*arch+.529*l.staff+.246*l.vanity+.193*joy-.309*shock};
    // A narrow strip of skin remains between kohl and the heavy end of
    // the eyebrow, even under the most ferocious demand.
    double clearance=min(bez(tail,a,b,front,.792).y-.936,front.y-.98);
    end.y=min(end.y,clearance);
    v.y=min(v.y,bez(tail,a,b,front,.632).y-1.141);
    Stroke brow(start);
    brow.B(u,v,end,17).Q(end+P{.328,.195},end+P{.017,.572})
        .B(v+P{-.044,.74},u+P{.12,.144},start,15);
    paint(brow,k.hair,kohl,.077);
    if(hairline()){
        for(int j=0;j<22;++j){
            double w=(j+.19)/22.;
            P p=bez(start,u,v,end,w);
            double h=.037+.28*sin(pi*w)+w*.38;
            hair(p+P{.09,h},p+P{-.19,h*.69},p+P{-.27,-.043},p+P{-.237-.136*w,-.12-.105*sin(63.31*w)},j%4?k.hair:k.grey,.070,.013);
        }
        vein(start+P{.297,-.171},u+P{.124,-.381},v+P{-.09,-.344},end+P{-.335,-.278},k.cream,.119);
        if(r&&!attendant){
           double furrow=arch*.141;
           thread({-2.467,-.117},{-2.846,.341+furrow},{-3.227,.469+furrow},k.shadow,.089,.027);
           vein({-2.427,-.074},{-2.901,.127},{-3.031,.143},{-3.487,.02},k.umber,.066);
           vein({-2.231,.446},{-1.497,1.447-.52*l.smile},{-.762,1.449-.43*l.smile},{.646,1.349-.311*l.smile},tint(k.umber,k.shadow,.21),.083);
           vein({-2.058,.833},{-1.531,1.533-.528*l.smile},{-.814,1.62-.48*l.smile},{-.369,1.641-.48*l.smile},tint(k.cream,k.body,.43),.083);
           thread({1.629,-2.11-.326*arch},{1.139,-3.14-.37*arch},{-.512,-3.119-.38*arch},tint(k.shadow,k.body,.3),.107,.019);
           thread({.903,-3.661-.269*arch},{.048,-3.993-.211*arch},{-.847,-3.86-.297*arch},tint(k.shadow,k.body,.3),.067,.019);
           hair({1.303,-2.205-.29*arch},{1.52,-2.834},{1.34,-3.211},{.422,-3.359},k.umber,.076,.017);
           thread({1.644,-2.036},{1.931,-2.62},{1.811,-2.953},k.shadow,.103,.025);
           hair({-.53,-3.85-.32*arch},{-1.463,-4.079},{-2.52,-3.7},{-3.167,-3.21},tint(k.body,k.umber,.73),.06,.009);
        }
    }
}
// A man who has worn a large pair of earrings for a great many years.
inline void ear(const Skin& k,bool /*r*/,bool attendant){
    Stroke l({1.305,-1.112});
    l.B({.314,-3.43},{-1.507,-3.412},{-2.216,-1.656})
     .B({-2.976,.343},{-1.034,1.09},{-.609,2.434})
     .B({-.199,3.541},{.838,3.461},{1.282,2.262}).Q({1.421,1.331},{1.165,.654});
    paint(l,shade(k.body,.92));pen(l,k.ink,width(.225,.52));
    if(!hairline())return;
    paint(Stroke({.525,-1.488}).B({-.394,-2.393},{-1.595,-1.875},{-1.497,-.598})
         .B({-1.243,-1.013},{-1.046,-1.098},{-.994,-.139}).B({-.912,.737},{.535,.436},{.108,1.714})
         .Q({1.239,1.25},{.727,.175}).Q({-.036,-.38},{.525,-1.488}),tint(k.shadow,k.rose,.42));
    hair({.791,-1.723},{-.313,-3.313},{-2.691,-1.923},{-1.715,-.306},k.cream,.238,.056);
    vein({.803,-1.17},{.219,-2.489},{-1.477,-2.792},{-1.645,-.823},k.shadow,.094);
    hair({-.655,-1.174},{-.732,.405},{1.308,-.069},{-.13,1.554},k.shadow,.162,.049);
    thread({-.633,.911},{.286,.942},{-.217,1.29},k.cream,.194,.051);
    thread({.91,.052},{.52,.236},{1.144,.717},k.cream,.149,.034);
    wash({.204,2.005},.711,1.054,k.lip,.21,.2);
    if(!attendant)disk({.575,2.524},.227,k.shadow);
}
inline void ringlet(P p,double s,double angle,C light,C dark){
   Place place(p,s,angle);
   paint(Stroke({-.336,-1.469}).B({-1.801,-.27},{-.59,.814},{.303,.585}).B({.87,.497},{.912,.09},{.656,-.541})
         .Q({.37,-1.306},{-.336,-1.469}),dark);
   vein({-.501,-.963},{-1.117,.33},{.077,.941},{.594,.125},light,.111);
   thread({.431,.054},{-.014,.659},{-.422,.006},shade(light,.79),.081,.028);
}
inline void hairlineAtEar(const Look& l,const Skin& k,bool r,bool boy){
    double w=l.wet;
    hair({-7.266,-8.184},{-6.742,-5.443},{-5.623,-1.0},{-3.027,.221},k.hair,6.59,4.544);
    Stroke h({-9.61,-9.49});
    h.Q({-11.151,-5.145},{-9.69,-1.121})
       .B({-8.156,3.367},{-5.527,3.384},{-3.27,3.37+w*1.17})
       .Q({-2.01,3.74},{-1.29,2.635})
       .L({-.381,-1.68}).Q({1.017,-3.591},{1.707,-2.432})
       .B({2.573,-1.031},{1.64,-.093},{2.625,1.364+.48*w})
       .B({2.139,-3.43},{2.891,-4.661},{4.576,-5.848})
       .Q({5.711,-6.541},{8.156,-7.966}).L({5.779,-12.352});
    paint(h,k.hair,kohl,width(.237,.52));
    if(screen(1.)<2.)return;
    double v=boy?1.07:1;
    for(int j=0;j<21;j++){
       double u=(j+.25)/21.;
       P a={-9.277+u*10.674,-8.95-u*1.318};
       P z={-8.557+u*6.73,(1.597+w*1.17)+2.712*u+.633*sin(3.592*j)+.107*l.wind};
       P b={a.x-2.234+1.18*u,-4.33},c={z.x-1.119+1.78*u,z.y-.833};
       double k1=.48+.22*sin(3.673*j);
       if(j<17)ringlet(z,.75+.211*sin(j*4.17),-.117+.314*sin(j*.34),tint(k.grey,k.hair,k1),k.hair);
       if(hairline()){
          vein(a,b,c,z,tint(k.grey,k.hair,k1),v*(.061+.025*(j%3)),.02);
          hair(a+P{.18,-.41},b+P{.226,.261},c+P{.2,.121},z+P{.112,.36},kohl,.077,.02);
       }
    }
    if(hairline()){
       for(int j=0;j<11;j++){
          double u=j/11.;
          hair({-2.286+8.167*u,-9.19-.281*u},{-2.323+6.59*u,-6.392},
             {-.542+2.38*u,-5.914+.572*u},{2.063+.286*u,-.33+.367*j/8.},
             j%4?tint(k.hair,k.grey,.527):tint(k.grey,k.cream,.14),.077,.019);
       }
       if(r&&!boy){
          for(int i=0;i<37;++i){
             double u=i/36.; double q=sin(39.2*u);
             P a={-6.096+11.193*u,-8.19-.92*q};
             P z={-3.672+6.164*u,-1.341+.916*q};
             if(u>.69)z.y-=1.675*(1.-u);
             P b={a.x-1.62,-6.891+.51*q},c={z.x-.932,z.y-1.942+.556*q};
             hair(a,b,c,z,tint(k.grey,paleHair,.22+.46*rnd(i,881)),.056+.029*rnd(i,77),.019);
          }
       }
       hair({3.079,-4.71},{1.29,-2.161},{2.617,1.161},{3.191,1.239+.75*w},k.hair,.262,.026);
       hair({2.398,-1.131},{2.107,.719},{2.375,1.477},{3.112,1.998+.527*w},k.hair,.126,.019);
       hair({3.92,-5.471},{1.813,-4.062},{2.437,-1.001},{2.871,-.481},k.shadow,.099,.021);
       if(w>.01){
           Opacity wet(w);
           hair({3.563,-5.784},{2.171,-2.026},{3.281,.635},{3.687,1.889},k.hair,.117,.013);
           hair({4.272,-5.947},{3.886,-4.06},{2.875,-2.86},{3.278,-2.43},k.hair,.138,.021);
       }
    }
    ear(k,r,boy);
}
}
namespace crowns::atelier {
inline void aureole(const Skin& k,bool r,const Look& l,bool boy){
    double smile=l.smile;
    mime::Voice mouth(r,l);
    auto jaw=[&](P a){return mouth.jaw(a);};
    {
       P tip=mime::nose(r);
       Stroke path({-8.459,1.79});
       path.B({-11.666,-8.222},{-6.444,-15.137},{.056,-14.601})
          .B({6.139,-14.391},{9.44,-10.522},{9.513,-5.081})
          .Q({9.657,-4.017},{9.328,-3.141});
       if(r)path.B({9.449,-2.19},{10.616,-.651},{12.372,.673}).Q({12.806,1.031},{12.56,1.38})
               .Q({12.342,1.922},{11.862,1.849}).Q({11.203,1.688},{10.193,1.987});
       else path.B({9.351,-1.717},{10.237,-.657},{11.218,.39}).Q({11.617,.911},{11.41,1.25})
               .Q({11.195,1.673},{10.014,1.969});
       mouth.silhouette(path);
       paint(path,k.body,k.ink,width(.288,.69));
       {
          Clip lineFace(path);
          paint(Stroke({-3.33,-9.62}).L({10.56,-8.231}).L({10.314,-6.251})
                 .B({5.86,-7.123},{2.936,-3.878},{2.212,-1.291}).Q({1.568,6.537},{8.12,8.29})
                 .Q({7.21,8.642},{9.467,8.318}).L({8.636,12.94}).L({-7.622,8.54}),tint(k.body,k.umber,.572));
          paint(Stroke({-1.36,1.373}).Q({1.749,5.735},jaw({6.273,7.77})).Q(jaw({7.623,8.677}),jaw({10.468,7.493}))
                 .Q(jaw({10.43,11.238}),jaw({5.022,10.509})).Q({-.762,8.83},{-1.36,1.373}),tint(k.umber,k.shadow,.191));
          wash({6.787,-.959},4.099,6.23,k.cream,.312);
          wash({5.33,1.029},3.313,2.237,k.lip,.364-.128*l.wet,-.109);
          double cheek=sat(.69*smile+.176*l.cheer+.32*l.seam);
          wash({4.501-.449*cheek,1.258-.474*cheek},2.801+.343*cheek,1.777,k.rose,.605+.227*cheek,-.208);
          if(cheek>.001){
              Opacity blush(cheek);
              wash({4.674,.741},1.899,1.486,k.lip,.27,-.323);
              blade({3.66,.741},{4.487,.033},{5.782,.152},.264,tint(k.cream,k.rose,.378));
              thread({3.879,1.568},{3.741,1.997},{4.3,2.334},k.umber,.128,.018);
              hair({3.211,1.541},{2.92,1.983},{3.747,2.632},{4.321,2.496},k.cream,.127,.017);
          }
          wash({6.292,-5.829},3.5,1.366,k.cream,.518,-.13);
          wash({9.732,1.906},2.739,1.664,k.rose,.455,.36);
          if(hairline()){
             // Transparent diagonal hatching beneath the cheekbone.
             for(int a=0;a<47;a++){
                double v=a/46.;
                double z=.34*sin(v*5.4);
                P from={1.86+2.23*v+z,.318+4.782*v};
                double offset=.476+.608*sin(v*pi);
                hair(from,from+P{.08,.429},from+P{.713*offset,.969},from+P{1.218*offset,1.21},tint(k.umber,k.body,.124+.44*rnd(107,a)),.036,.011);
             }
             for(int a=0;a<18;a++){
                double u=rnd(535,a),v=rnd(96,a);
                P mote={3.4+4.435*u,.50+.472*sin(3.873*u)+1.42*v};
                disk(mote,.024+.042*rnd(87,a),tint(k.rose,k.shadow,.494));
             }
             hair({3.225,.731},{4.477,-.027},{5.671,.231},{6.326,.654},tint(k.cream,k.body,.45),.141,.03);
             thread({3.769,.593},{4.47,.201},{5.191,.392},k.cream,.112,.022);
             if(r){
                hair({-.389,3.918},{1.22,6.041},jaw({4.926,8.334}),jaw({7.612,8.134}),k.shadow,.126,.017);
                thread(jaw({7.562,7.513}),jaw({9.128,7.46}),jaw({9.025,6.746}),k.cream,.225,.056);
                // The salt-and-pepper edge of the jaw, broken like laid paper.
                for(int i=0;i<72;i++){
                    double u=rnd(289,i),v=rnd(103,i);
                    P a=bez({.24,4.087},{2.994,7.77},jaw({7.46,9.346}),jaw({8.79,8.176}),u);
                    a.y-=v*.815;
                    line(a,a+P{-.071-.104*rnd(5,i),-.101-.115*rnd(68,i)},tint(k.umber,k.shadow,.268+.448*u),.031);
                }
             }
             if(!r){
                vein({.94,5.166},jaw({1.697,6.394}),jaw({4.27,7.44}),jaw({4.783,7.235}),tint(k.umber,k.shadow,.73),.111,.034);
                thread({.2,5.012},{1.278,7.345},{3.912,8.149},k.shadow,.138,.017);
                vein(jaw({4.212,7.93}),jaw({5.41,8.43}),jaw({7.986,8.741}),jaw({9.13,7.156}),k.cream,.105,.05);
             }
             if(smile>.003){
                Opacity soft(smile);
                hair({6.723,.973},{5.638,2.51},{5.581,3.892},{5.883,4.115},k.shadow,.118,.027);
                vein({3.471,-1.413},{3.154,-1.219},{2.866,-1.168},{2.486,-1.153},k.shadow,.08);
                vein({3.887,-1.008},{3.116,-.585},{3.121,-.363},{2.797,-.36},k.umber,.062);
             }
             if(!boy)disk({r?4.265:3.822,r?1.333:1.86},r?.113:.087,tint(k.hair,k.ink,.33));
          }
       }
       // A slender spark of sunlight down the far edge of the nose.
       P base={r?9.265:9.223,-2.813};
       double flare=l.flare*.28+l.cheer*.11;
       P ala={(r?8.139:7.884)-.426*flare,(r?1.489:1.349)-.297*flare};
       if(r)paint(Stroke({9.083,-2.572}).B({9.685,-1.439},{10.238,-.451},{12.185,1.008})
                 .Q({12.031,1.531},{11.317,1.28}).B({10.179,.938},{9.176,-.306},{9.083,-2.572}),tint(k.cream,k.body,.16));
       else paint(Stroke({9.092,-2.868}).Q({9.134,-.336},{10.591,1.239}).Q({11.394,1.227},{11.027,.706})
                 .Q({9.781,-.231},{9.092,-2.868}),k.cream);
       paint(Stroke(ala).Q(ala+P{-.14,1.304},{10.33,1.969}).Q({11.52,1.316},tip)
             .Q({10.141,1.67},{9.322,.893}).Q({8.519,.37},ala),tint(k.umber,k.shadow,.49));
       if(hairline()){
         hair(ala+P{.77,-.838},ala+P{-.58,-1.11},ala+P{-.751,.784},ala+P{.401,.639},k.ink,.123,.044);
         hair(ala+P{.039,.016},ala+P{.189,-.736},ala+P{.752,-.633},ala+P{1.237,-.301},k.cream,.159,.045);
         vein(base+P{-.016,.671},{9.856,-.701},tip-P{.849,1.314},tip-P{.281,.219},tint(k.cream,sugar,.37),.124);
         thread({9.108,-6.128},{9.463,-4.292},{9.071,-3.856},k.cream,.211,.057);
         thread({8.89,-2.651},{8.811,-1.247},{9.465,-.516},k.umber,.124,.027);
         hair(ala+P{-.21,-.329},ala+P{-1.237,.577},ala+P{-1.741,1.726},ala+P{-1.587,2.583},k.umber,.103,.012);
         hair(ala+P{-.24,.067},ala+P{-.891,.76},ala+P{-1.313,1.48},ala+P{-1.366,2.302},k.cream,.136,.024);
       }
       slanted(ala+P{.978,.303},.547+.392*flare,.206+.34*flare,-.104-.32*flare,k.ink);
       thread(ala+P{.366,.221},ala+P{.908,-.092},ala+P{1.891,.112},k.shadow,.18,.026);
       pen(Stroke(tip).Q(tip+P{-.259,.522},tip+P{-.736,.451}),k.ink,.139);
       if(l.wet>.173&&faceScale()){
          Opacity glisten(l.wet);
          thread(tip+P{-.241,-.187},tip+P{-.769,-.452},tip+P{-1.593,-1.326},pearlHi,.137,.029);
          vein({9.152,-4.531},{9.274,-4.036},{9.193,-3.977},{9.08,-3.638},pearlHi,.078);
          thread({4.187,-.336},{4.095,.211},{4.261,.78},pale,.071,.022);
          sap({4.284,.883},.147);
          sap({6.116,1.114},.116);
       }
    }
}
// At rest the lips come together on a continuous, fine vermilion line.
// The shout has a bite at the front. A laugh shows the lifted cheek first,
// with a narrow band of warm ivory still visible under the wet whisker.
inline void mouthInk(bool r,const Skin& k,const Look& l,bool boy){
    mime::Voice q(r,l);double s=l.smile,a=l.open;
    double reveal=sat(.89*l.call+1.003*s+.324*l.bite+.293*l.cheer-.317*l.purse);
    const P A=q.corner,T=q.lip,B=q.front;
    double x=q.x;
    P u=mix(A,q.top,.48)+P{.061,-.482-.191*l.call-.162*s};
    Stroke upper(A);
    upper.Q(u,q.top).Q({x+.468+.376*q.round-.146*q.edge,3.679-.159*q.force-.168*s+.092*q.round},T)
         .B(q.curveB,q.curveA,A);
    paint(upper,shade(k.lip,.853),k.ink,width(.114,.44));
    if(a>.001){
        Stroke mouth(A);mouth.B(q.curveA,q.curveB,T);
        q.openingLine(mouth);
        mouth.B(q.lowB,q.lowA,A);
        paint(mouth,0x32151b,kohl,width(.132,.53));
        Clip opening(mouth);
        if(a>.093){
            P back=q.between(.137,.53);
            paint(Stroke(back).B(q.between(.314,.35),q.between(.757,.852),q.front)
                     .Q(q.front+P{-.574,.591},q.low).L(A),0x61232a);
            P t=q.between(.517,.777);
            paint(Stroke(q.between(.257,.981)).B(q.between(.414,.482),q.between(.728,.751),q.between(.929,.867))
                     .Q(q.between(.916,1.17),q.low).L(q.between(.242,1.536)),0xa9403e);
            hair(q.between(.37,.764),q.between(.454,.674),q.between(.531,.67),q.between(.78,.807),0xd77356,.078,.021);
            if(hairline())thread(t+P{-.306,.161},t+P{-.207,.061},t+P{-.061,.104},0xe3a478,.042,.012);
        }
        if(reveal>.001){
            // A painted tooth band is curved across the arch of the mouth.
            // Only the edge of the two nearer incisors breaks the line.
            Opacity shown(sat(reveal*1.242)*step(.018,.154,a));
            double thickness=min(1.86*a,.52+.143*s+.087*l.call);
            auto bottom=[&](double x){
                return q.upper(x)+P{-.047*thickness,thickness*(.576+.387*x+.157*sin(x*pi))};
            };
            P start=q.upper(.035),end=q.upper(.987);
            Stroke enamel(start);
            enamel.B(q.curveA-P{.2,.32},q.curveB-P{.13,.33},end-P{-.31,.25});
            enamel.L(bottom(1.019));
            for(int j=23;j>=0;j--){
                double t=.049+.941*j/23.;
                P p=bottom(t);
                if(j==17||j==11)p.y-=.088*thickness;
                enamel.L(p);
            }
            paint(enamel,tint(0xe4bd85,ivory,.72));
            Stroke light(bottom(.237));
            light.B(bottom(.521)+P{.045,-.34*thickness},bottom(.779)+P{.02,-.37*thickness},bottom(.987)+P{.12,-.385*thickness})
                 .L(bottom(.987)).Q(bottom(.354)+P{-.007,.108},bottom(.237));
            paint(light,0xffedbf);
            if(faceScale()){
                for(double t:{.55,.747})thread(bottom(t)-P{.019,.244*thickness},bottom(t)-P{.04,.111*thickness},bottom(t),0xcf9265,.029,.052);
                thread(q.upper(.215),q.upper(.571)+P{.067,.219},q.upper(.928),0xbe855b,.091,.024);
            }
        }
    }
    Stroke lower(A);
    lower.B(q.lowA,q.lowB,B)
         .B(B+P{.519,.237},q.jaw({x-.032+.219*q.round,4.783-.162*s}),q.low)
         .B(q.jaw({7.83,5.168-.299*s}),A+P{.458,.439+.704*a},A);
    paint(lower,k.lip,k.ink,width(.119,.47));
    {
        Clip under(lower);
        P left=q.lower(.29),middle=q.lower(.691);
        paint(Stroke(A).B(left+P{.316,.369},middle+P{.08,.388},B+P{.361,.232})
             .L(B-P{-.713,.112}).L(A-P{.113,.624}),shade(k.lip,.814));
        hair(q.lower(.48)+P{.122,.296},q.lower(.61)+P{.116,.483},q.lower(.835)+P{-.021,.384},B+P{.099,.253},
            tint(k.cream,k.lip,.32),.142,.048);
        if(hairline())thread(q.lower(.717)+P{.117,.424},q.lower(.788)+P{.039,.385},q.lower(.888)+P{.016,.32},k.cream,.064,.024);
    }
    hair(A-P{.057,.011},q.curveA,q.curveB,T,kohl,width(.142,.635),width(.098,.41));
    hair(q.low-P{-.053,-.091},q.low+P{-.211,.216},q.jaw({7.847,5.168}),q.jaw({7.361,5.348}),k.shadow,.111,.02);
    disk(A,.137+.038*s+.026*a,k.ink);
    if(!boy){
        double fold=sat(.066+.87*s+.33*l.call+.36*l.seam+.38*l.bite);
        Opacity comedy(fold);
        hair(A+P{-.041,-.347},A+P{-.564,.123},A+P{-.023,.922},A+P{.617,.981},k.shadow,.179,.024);
        thread(A+P{-.133,.015},A+P{.113,.657},A+P{.75,.864},k.cream,.138,.023);
        if(hairline()){
            P d=A+P{-.763,-.161};
            hair({7.601,1.611},{6.336,.997},d+P{-.159,-.627},d,k.umber,.138,.012);
            thread(d-P{.079,.386},d-P{.111,.04},d+P{.124,.377},k.shadow,.068,.023);
            thread(d+P{.236,.315},d+P{.374,.794},d+P{.686,1.044},k.cream,.097,.017);
        }
    }
}

// Each half is combed like the growing hair itself. A spring in the last
// third of the blue king's moustache yields to the water in two stages.
struct Whiskers{
    bool r,boy;
    double sag,smile;
    P base,left,right,turn,comb,sweep,end;
    Whiskers(bool red,bool driver,const Look& l,P last):
       r(red),boy(driver),sag(l.sag),smile(l.smile),end(last){
       double s=smile;
       base={(r?9.943:10.052)+.141*l.purse-.176*s,2.894-.164*s-.118*l.call};
       left={9.218-.11*s,2.272-.263*s-.191*l.call};
       right={7.935-.47*s,3.288-1.263*s+.16*sag};
       turn={6.284-.508*s,(r?3.417:3.588)-1.713*s+.377*sag-.422*l.call-.174*l.bite-.23*l.seam};
       comb={r?4.261:3.164,(r?3.736:4.313)-1.177*s+1.588*sag};
       sweep=end-vec(mix(r?-1.363:-.925,-4.668,sm(sag)))*(r?1.185-.176*sin(pi*sag):2.003-1.17*sin(pi*sag));
       if(!r)sweep+=P{-.129,.076}*sin(pi*sag);
       auto spine=(comb-right).unit();
       right=turn-spine*(r?.975:1.129);
       comb=turn+spine*(r?1.68:2.011);
       if(boy){
          turn={6.091,3.192-.48*s};
          comb={4.731,3.305-.48*s};sweep={3.916,3.228-.28*s};end={3.181,2.717-.17*s};
       }
    }
    P spot(double t)const{
       return t<.47?bez(base,left,right,turn,t/.47):bez(turn,comb,sweep,end,(t-.47)/.53);
    }
    double thickness(double t)const{
       double bulge=sin(pi*t*.91);
       return ((r?.26:.441)+(.419+.127*sag)*bulge)*step(1.02,.681,t)*(boy?.492:1.)*
              (1.-.52*smile*lobe(t,.01,.371,.708));
    }
    P point(double t,double f)const{
       P m=spot(t);
       P across=(spot(t-.025)-spot(t+.025)).unit().perp();
       return m+across*(f*thickness(t));
    }
};
inline void beardInk(const Skin& k,bool r,const Look& l,P end,bool boy=false){
    if(boy&&r)return;
    Whiskers brush(r,boy,l,end);
    int n=faceScale()?47:20;
    Stroke shape;
    for(int i=0;i<n+1;i++)shape.L(brush.point(double(i)/n,-1));
    for(int i=n;i>=0;--i)shape.L(brush.point(double(i)/n,+1));
    shape.Q(brush.base+P{.24,.442},shape.p.front());
    paint(shape,k.hair,kohl,width(.109,.47));
    if(!hairline())return;
    int length=boy?10:r?19:23;
    for(int i=0;i<length;i++){
       double width=(i+.5)/length*2.-1.;
       C light=i%4?tint(k.grey,k.hair,.19+.542*rnd(981,i)):kohl;
       if((i==5||i==16||i==2||i==14)&&r)light=tint(paleHair,k.grey,.23);
       if((i==4||i==14)&&!r)light=tint(paleHair,k.grey,.41);
       Stroke h;
       double begin=.001+.122*rnd(14,i),far=.94+.093*rnd(441,i);
       for(int j=0;j<31;++j){
          double u=mix(begin,far,j/30.);
          h.L(brush.point(u,width+.099*sin(i*2.37+5.34*u)+.047*sin(9.17*u))+
             P{-.381*max(0.,u-.74)*sin(i*71.6),.005+.066*cos(1.57*i)});
       }
       taper(h,light,.065,.013);
    }
    for(int j=0;j<7;j++){
       double u=j/6.;
       P q=brush.point(.687,.74*u);
       P over=brush.point(.807,.873*u)+P{-.125,.24*u};
       P a=brush.spot(.89)+P{-.176,.201*u};
       P stop=brush.end+P{-.283+.28*u, .131*u-.191+(r?.066:.33)*l.sag};
       hair(q,over,a,stop,j%3?k.hair:k.grey,.081,.026);
    }
    if(!r&&!boy){
       double u=l.sag;
       P t=brush.end;P b=brush.point(.824,.191);
       hair(b,brush.sweep,t+P{.452-1.194*u,-1.37+1.16*u},t+P{.393-.774*u,.06+.292*u},k.hair,.306,.021);
       double spill=step(.41,.92,l.sag);
       if(spill>0){
           Opacity water(spill);
           for(int j=0;j<8;j++){
              double off=j*.144-.45;
              P a=brush.point(.71,.33+off*.42);
              P b=brush.point(.828,.29+off*.41);
              P c=brush.end+P{off*.41-.466,-.56};
              P d=brush.end+P{off-.17,.118+.196*sin(j*3.43)};
              hair(a,b,c,d,j%4?k.hair:0x7f644f,.109,.013);
           }
       }
    }
}
inline void faceArt(const Act& p,bool driver=false){
   bool r=p.red;
   const Skin k=skinFor(r,driver);
   const Look& l=driver?p.boy:p.lord;
   if(!visible({0,-1.274},20.))return;
   aureole(k,r,l,driver);
   eyeInk(l,k,r,driver);
   hairlineAtEar(l,k,r,driver);
   mouthInk(r,k,l,driver);
   beardInk(k,r,l,p.moustache,driver);
}
}
