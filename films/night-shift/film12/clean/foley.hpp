#pragma once
#include "contacts.hpp"
#include "instruments.hpp"

inline void bounceTrack(Objects&o){
    const double oil[]={12.18,13.08,13.96,14.60,15.37,16.235,17.014,17.748};
    for(int j=0;j<8;j++)o.ball(oil[j],Rug,j<2?1.25:j==2?.72:.88,j<2?-.04+j*.21:.34);
    const double woven[]={18.83861,20.25,21.79,23.125,26.26,27.25,28.25,29.55,30.69,31.875,32.94,33.748};
    for(int j=0;j<12;j++)o.ball(woven[j],Wool,.85+.12*(j%3==0));
    const double tile[]={34.83861,35.66667,38,38.583333,39.083333,39.625,40.208333,40.75,41.25,41.708333,42.333333,43.125,43.791667,44.541667};
    for(int j=0;j<14;j++)o.ball(tile[j],Tile,.78+.12*(j%3==0));
    const double cloud[]={45.5,46.541667,47.666667,48.5,49.166667,49.74834};
    for(double t:cloud)o.ball(t,Cloud,.76);
    const double graphic[]={50.84,51.64,56.96,57.92,59.13,60.16,61,61.83,62.83,63.79,64.62,65.746};
    for(double t:graphic)o.ball(t,Print,.88);
    o.ball(66.83861,Rock,.92);
    const double wave[]={68.376,69.177,69.857,70.472,70.957,71.966,72.524,72.991,73.325};
    for(double t:wave){o.ball(t,Cloud,.38);if(o.m.use("ball"))o.drop(t+.008,.25,.34,1100.,false);}
}
inline void museum(Objects&o){
    if(!o.m.use("museum"))return;
    // Two views of the same hall, approached from opposite sides.
    constexpr double steps[]={2.91,3.61,4.36,5.14,5.94,6.77};
    for(int j=0;j<6;j++)
        fetchclean::step(o.m,o.hand,steps[j],.31-.038*j,-.27-.093*j,.60);
    fetchclean::latch(o.m,6.30,1.,-.65);
    fetchclean::latch(o.m,96.34,.57,.66);
    // Load the latch, ease the door across, then seat it in its stop.
    Random r(0x4d6f726eULL);
    Mode rail(123.,.023,0.),jamb(292.,.009,0.);
    Low air(1260.);double next=0.;
    o.m.source(o.m.picture.at(96.393),o.m.picture.span(.59),.69,.0069,Bus::Studio,.48,[&](double time){
        double t=time*114./o.m.picture.duration;
        if(t>=next){
            rail.x+=r.between(-.24,.24);jamb.x+=r.between(-.085,.085);
            next=t+r.between(.005,.033)/(.36+.71*sin(pi*t/.59));
        }
        return air(rail()+jamb())*window(t,.59,.133,.21);
    });
    fetchclean::pad(o.m,r,96.98,.26,.68,.54,128.);
    for(int j=0;j<5;j++)fetchclean::step(o.m,r,97.43+j*.64,.11-.012*j,.62-.06*j,.49);
    for(int j=0;j<19;j++){
        double t=98.20+j*.126+.009*sin(j*1.7);
        o.tap(t,290.+11*(j%3),.044,.036+.016*(j%4==0),.38-.035*j,.36,.33);
    }
    o.spring(98.64,.029,.32,565.,.19);
}
inline void dogDetails(Objects&o){
    if(!o.m.use("dog"))return;
    // In the wide view the ear is read in silence. The hand, followed
    // by the planted feet, supplies the tiny sounds near the first ball.
    fetchclean::release(o.m,o.hand,10.92,.15,.48,.18);
    fetchclean::release(o.m,o.hand,11.5,.055,.56,.24);
    o.breath(55.167,.105,.63,-.04,true);o.breath(55.75,.121,.70,-.04,true);
    o.flap(86.54,.31,-.03,true);o.breath(86.82,.41,.24,-.03);
    o.breath(87.29,.29,.20,-.03);o.flap(87.81,.27,-.03,true);
    const double head[]={88.095,88.275,88.454,88.629,88.800,88.966,89.127,89.283,89.434,89.581,89.722,89.860,89.994,90.125,90.252,90.377,90.499,90.619,90.738,90.854,90.970,91.084,91.198,91.311,91.424};
    const double shoulder[]={88.138,88.318,88.496,88.670,88.840,89.005,89.165,89.320,89.470,89.615,89.756,89.892,90.026,90.155,90.282,90.406,90.528,90.648,90.766,90.882,90.997,91.112,91.225,91.338,91.451};
    const double hip[]={88.239,88.418,88.594,88.766,88.933,89.095,89.252,89.404,89.552,89.694,89.833,89.967,90.099,90.227,90.352,90.475,90.595,90.714,90.831,90.947,91.061,91.175,91.288,91.401};
    for(int j=0;j<25;j++){
        double t=head[j],e=rise(88,88.385,t)*(1-rise(90.863,91.5,t));
        o.flap(t,e*(j%2?.65:.96),j%2?.10:-.10,true);
        // The wave travels through the coat. The tip of the ear leads
        // the shoulder, the hip follows and the droplets leave tangentially.
        double side=j%2?1.:-1.;
        double water=1.-.76*rise(88.28,91.48,t);
        o.brush(shoulder[j],.097,e*.62,side*.22,990.,1.3);
        if(j<24)o.brush(hip[j],.109,e*.42,side*.32,477.,.82);
        for(int k=0;k<int(4+6*water);k++){
            double u=o.hand.unit(),pan=side*(.15+.76*u);
            double a=e*o.hand.between(.065,.163)*(.38+.70*water)*(1.-.34*u);
            o.spatter(shoulder[j]+.022+.17*u,a,pan,o.hand.between(1150.,3490.));
        }
        if(j%5==1)o.drop(shoulder[j]+.141,e*.060*water,side*.56,o.hand.between(812.,1640.),false);
    }
    for(int j=0;j<9;j++){
        double t=91.49+j*.187+o.hand.between(-.056,.068);
        if(j==0||j==4)o.drop(t,.064,-.30+.09*j,1410.+j*117,false);
        else o.spatter(t,.11*(1-j*.073),-.28+.061*j,1200.+j*111);
    }
    o.breath(91.79,.33,.27);
    fetchclean::release(o.m,o.hand,94.43,.17,.67,.17);
    fetchclean::pad(o.m,o.hand,94.50,.29,.25,.21,195.);
    fetchclean::release(o.m,o.hand,94.75,.33,.51,-.05);
    fetchclean::pad(o.m,o.hand,95.34,.21,-.08,.13,110.);
    o.breath(95.71,.44,.13);fetchclean::pad(o.m,o.hand,97.31,.109,-.25,.09,181.);
}
inline void wovenWorld(Objects&o){
    if(!o.m.use("weave"))return;
    // Four distant horses, heard as soft cloth-covered impacts rather than
    // literal iron horseshoes. No wall of galloping extras.
    for(int h=0;h<4;h++)for(int j=0;j<11;j++){
        double t=18.4+h*.31+j*.328;if(t>23.35)continue;
        double pan=.68-(t-18.4)*.28,e=sin(pi*clamp((t-18.2)/5.4));
        fetchclean::pad(o.m,o.hand,t,.183*e,pan,.045,97.+h*11);
        o.brush(t+.014,.047,.094*e,pan,740.,1.1,Bus::Studio,.025);
    }
    Players p{o.m};p.horn(21.30,62,.21,.56,-.36,Bus::Studio);p.horn(21.57,69,.23,.63,-.41,Bus::Studio);p.horn(21.87,74,.21,.58,-.46,Bus::Studio);
    o.tap(24.208333,410.,.42,1.00,.36,.94,.08);
    o.spring(24.208333,.52,.36,220.,.38);
    o.tap(24.708333,620.,.12,.33,.33,.45,.035);
    o.brush(24.79,.24,.27,.30,760.,1.6,Bus::Studio,.025);
    o.tap(25.041667,1030.,.068,.42,.31,.81,.025);
    // A bird holds a knot until 8.73 s into the tapestry. As the
    // braid takes the dog's weight its separate plies pull free.
    for(int j=0;j<3;j++){
        double f=451.+216.*j,offset=.006*j;
        for(double t=25.05+offset;t<29.38;){
            double u=(t-25.05)/4.33;
            double pull=.19+.51*sq(sin(4.82*pi*u+.49*j))+.30*sin(pi*u);
            double pitch=f*o.hand.between(.88,1.12)*(1.15-.45*u);
            double life=o.hand.between(.006,.014),side=.36-.35*u+.073*(j-1);
            double ph=0.;
            o.m.source(o.m.picture.at(t),o.m.picture.span(.089),side,.00102*pull,Bus::Studio,.068,[&](double time){
                double age=time*114./o.m.picture.duration;
                ph+=dt*pitch*(1.+.058*exp(-age/.009));
                return (wave(ph)+.35*wave(2.37*ph)+.14*wave(4.21*ph))*exp(-age/life)*window(age,.089,.0017,.042);
            });
            if(o.hand.unit()<.49)o.brush(t,.033,.129*pull,side,1360.+120*j,1.3,Bus::Studio,.035);
            t+=o.hand.between(.027,.105)/(pull+.14);
        }
    }
    o.flap(26.692,.33,.23);o.brush(26.72,.22,.33,.18,1245.,1.05);
    for(double t:{26.26,27.25,28.25,29.55,30.69,31.875,32.94}){
        Mode cable(96.+o.hand.between(-13.,21.),.044,.31),ply(227.,.026,.13);
        o.m.source(o.m.picture.at(t),o.m.picture.span(.17),.29,.006,Bus::Studio,.073,[&](double time){
            double age=time*114./o.m.picture.duration;
            return (cable()+ply())*window(age,.17,.0023,.061);
        });
    }
    o.brush(27.47,.27,.14,.05,680.,.7,Bus::Studio,.02);
    o.brush(29.15,.52,.11,-.15,1050.,.9,Bus::Studio,.03);
    o.brush(30.70,1.31,.13,.08,1510.,1.1,Bus::Studio,.04);
    o.brush(32.20,.61,.08,.17,920.,.7,Bus::Studio,.03);
}
inline void miniatureWorld(Objects&o){
    if(!o.m.use("garden"))return;
    // The manuscript's fountain is already running when we reach
    // it. Its crown lifts the ball. A trickle arrives before the jet,
    // followed by the two small toe splashes painted on either rim.
    for(int i=0;i<62;i++){
        double u=(i+o.hand.unit())/62.,t=35.91+1.64*u;
        double pan=.56-.92*u+o.hand.between(-.15,.15);
        double weight=.15+.84*exp(-sq((t-36.62)/.35));
        double f=o.hand.between(705.,2090.),v=o.hand.between(.06,.23)*weight;
        if(i%3==0)o.drop(t,v,pan,f,true);else o.spatter(t,v,pan,f);
    }
    o.drop(36.50,.325,.28,533.,true);o.drop(36.558,.208,.25,871.,true);
    for(double t:{36.594,37.432})for(int j=0;j<12;j++){
        double dt=o.hand.between(.0,.14),f=o.hand.between(950.,2530.);
        double pan=o.hand.between(-.19,.01),v=o.hand.between(.056,.17);
        o.spatter(t+dt,v,pan,f);
    }
    o.tap(40.04,188.,.12,.21,-.38,.21,.22);o.tap(40.76,176.,.09,.17,-.46,.12,.21);
    const double flutters[]={36.69,44.61,46.05,47.10};
    for(int j=0;j<4;j++){
        for(int k=0;k<5;k++)o.brush(flutters[j]+k*.058,.047,(j==3?.21:.10)*(1-k*.12),-.30+.14*k,1700.+130*k,.7,Bus::Studio,.10);
        if(j==1||j==2){
            Random r(701+j);Band air(4250.,1.);double phase=0;
            o.m.source(o.m.picture.at(flutters[j]+.032),o.m.picture.span(.16),-.38+.24*j,.0028,Bus::Studio,.10,[&](double time){
                double t=time*114./o.m.picture.duration;
                double f=3100+920*sin(pi*t/.16)+180*sin(34*t);phase+=f*dt;
                return (.72*wave(phase)+.13*wave(2*phase)+.38*air(r.noise()))*window(t,.16,.018,.05);
            });
        }
    }
}
inline void graphicWorld(Objects&o){
    if(!o.m.use("graphic"))return;
    o.tap(52.42,460.,.10,.55,.36,.82,.08);o.spring(52.42,.67,.30,82.,.55);
    // A braking pad sticks and slips on printed paper. As it stops,
    // the interval between slips opens and the sheet ceases vibrating.
    Random r(0x536b6964ULL);double next=0;
    Mode board(283.,.009,0.),paper(871.,.005,0.),tooth(1550.,.0034,0.);
    Low surface(2460.);
    o.m.source(o.m.picture.at(52.62),o.m.picture.span(.61),-.08,.013,Bus::Studio,.086,[&](double time){
        double t=time*114./o.m.picture.duration,speed=1.-rise(.0,.61,t);
        if(t>=next){
            double amp=r.between(.34,1.);
            board.x+=.32*amp;paper.x+=.38*r.noise();tooth.x+=.16*r.noise();
            next=t+r.between(.0014,.0052)/(.078+.83*speed);
        }
        double pressure=.37+.62*exp(-sq((t-.12)/.083))+.42*exp(-sq((t-.371)/.063));
        return surface(board()+paper()+tooth())*window(t,.61,.021,.187)*(.45+.55*speed)*pressure;
    });
    // Two short rubber catches, offset between the braced forefeet.
    for(int j=0;j<2;j++){
        double ph=0;
        o.m.source(o.m.picture.at(52.676+.218*j),o.m.picture.span(.135),-.11+.08*j,.0029,Bus::Studio,.09,[&](double time){
            double t=time*114./o.m.picture.duration;
            ph+=dt*(376.+108.*(1.-rise(.011,.122,t))+51.*j);
            return (wave(ph)+.11*wave(ph*2.01))*window(t,.135,.035,.091);
        });
    }
    // The joke is the same ball sound at an absurd scale. Both contacts
    // have the falling pitch of the little ball and a much bigger air mode.
    for(int j=0;j<2;j++){
        double ph=0,at=j?53.53:53.19,len=j?.22:.48;
        Mode floor(109.,.082,.28),frame(225.,.038,.18),edge(471.,.012,.12);
        Low shell(1230.);
        o.m.source(o.m.picture.at(at),o.m.picture.span(len),.34,j?.0053:.022,Bus::Studio,.23,[&](double time){
            double t=time*114./o.m.picture.duration;
            ph+=dt*(76.+49.*exp(-t/.040));
            return shell((wave(ph)+.20*wave(2*ph+.12))*.71*exp(-t/.077)+floor()+frame()+edge())*window(t,len,.0027,.085);
        });
    }
    o.brush(55.96,.28,.23,.32,1740.,.9,Bus::Studio,.06);
    for(double t:{56.03,56.19,56.36,56.56})o.spring(t,.10,.25,460.+(t-56)*410,.18);
    o.tap(56.08,730.,.09,.30,.37,.60,.08);
    o.brush(57.27,2.21,.23,-.10,590.,.75,Bus::Studio,.08);
    o.brush(60.94,2.40,.21,.08,690.,.73,Bus::Studio,.08);
    o.tap(59.10,223.,.13,.27,-.06,.55,.08);
}
inline void fish(Objects&o){
    if(!o.m.use("fish"))return;
    o.drop(103.85,.51,.03,960.,true);
    o.brush(106.23,.11,.21,.06,720.,1.2);
    o.tap(106.40,174.,.19,1.15,.06,.39,.34);
    o.splash(106.40,.20,.68,.06,.65);
    o.tap(106.426,630.,.065,.23,.07,.67,.23);
    o.brush(109.10,.13,.30,.06,1130.,1.5);o.tap(109.19,263.,.08,.20,.07,.26,.20);
    o.drop(112.90,.25,.13,1370.,false);
}
inline void foley(Mix&m){
    // Keep each performance reproducible when soloed. A skipped
    // instrument must never move another performer's random stream.
    Objects o{m};bounceTrack(o);
    auto part=[&](uint64_t seed,auto play){Objects performer{m,Random(seed)};play(performer);};
    part(0x50617773ULL,contact::all);part(0x48616c6cULL,museum);
    part(0x486f756e64ULL,dogDetails);part(0x576f6f6cULL,wovenWorld);
    part(0x47617264656eULL,miniatureWorld);part(0x5072696e74ULL,graphicWorld);
}
