#pragma once
#include "loom.hpp"
#include "water.hpp"

namespace giants::silk {
// Soft cord passing from the back of the crown cloth under the
// driver's belt. The drivers have their hands free.
inline void plait(const Stroke&h,double width,const Inks&m,bool blue=false){
    if(h.p.size()<2)return;
    pen(h,m.black,width*1.424);pen(h,blue?m.dark:m.border,width);
    double phase=.0;
    for(size_t i=1;i<h.p.size();i++){
        P a=h.p[i-1],b=h.p[i],d=b-a;
        double l=length(d);
        if(l<.00001)continue;
        d=d/l;
        P n=d.perp();
        while(phase<l){
            P p=a+d*phase;
            line(p-(d*.212+n*.412)*width,p+(d*.079+n*.313)*width,
                 blue?m.thread:stemgold,.327*width);
            phase+=width*.791;
        }
        phase-=l;
    }
}
inline void reins(const Pose&g,const Inks&m){
    if(!bounds(21.,-48.,103.,77.))return;
    P belt=g.local(g.neck({6.798,-11.273})),ring=g.face({78.13,1.84});
    auto draw=[&](int i){
        P p=belt+P{-.63+i*3.,.83};
        P a=belt+P{-8.16+i*4.61,22.54+4.5*i};
        P b=ring+P{-5.13+3.7*g.pendulum,25.29+i*5.16};
        auto loop=cubic(p,a,b,ring,29);
        plait(loop,1.413,m,i!=0);
    };
    draw(1);draw(0);
    diskGold(ring,2.13);
    auto side=cubic(ring,g.face({66.21,9.43}),g.face({49.78,32.26}),g.earPoint({39.61,39.18}));
    plait(side,4.17,m,true);
}

inline void looseRein(const Pose&g,const Inks&m,P buckle={6.798,-11.273}){
    if(!bounds(28.,-31.,121.,48.))return;
    P belt=g.local(g.neck(buckle)),ring=g.face({91.14,7.64});
    double sway=g.pendulum+.084*sin(g.s*2.47+1.167*g.side);
    auto h=cubic(belt,belt+P{3.12-2.94*sway,24.36},
            ring+P{-18.61-3.73*sway,29.37+2.8*sway},ring,38);
    plait(h,1.44,m);
    diskGold(ring,1.728);
    ellipse(belt,1.47,1.61,m.border,gold,.436,-.271);
    disk(belt,.714,glint);
}
inline void looseRein(const Pose&g,P driverBuckle){
    if(g.calf)return;
    Place local(g.shoulder,g.scale,0.,g.side<0);
    looseRein(g,Inks(g),driverBuckle);
}
inline void flyWhisk(P o,double s,double turn,const Inks&m,double flex,C hue){
    if(!visible(o,s*1.68))return;
    Place whisk(o,s,turn);
    Stroke tail({-.127,.122});
    tail.B({-.371,.416},{-.04,.651},{-.27+flex,1.04},14)
        .Q({.046+flex,.974},{.224+flex,.841})
        .B({.164+flex*.32,.717},{.356,.419},{.117,.198});
    paint(tail,hue,m.black,.044);
    for(int i=0;i<41;i++){
        double t=i/40.,u=t-.51;
        P a={u*.211,.218};
        P b={u*.523,.474};
        P c={u*.316+flex*.474,.721};
        P d={u*.491+flex-.037+.052*sin(i*2.67),.916-u*.16+.145*rnd(i,713)};
        C fiber=tint(hue,i%3?m.dark:m.thread,.203+.467*rnd(i,821));
        sharp(cubic(a,b,c,d,9),fiber,.011+.012*sq(rnd(411,i)),.28+.35*t);
    }
    ellipse({0,.238},.161,.071,gold,darksepia,.041);
    ellipse({0,.144},.143,.112,stemgold,m.black,.035);
    ellipse({0,.169},.151,.047,m.dark,palegold,.028);
    jewel({0.,0.},.134,m.bud);
}
inline void stone(P p,double r,const Inks&m,C c){
    if(!visible(p,r*1.67))return;
    Place ring(p,r);
    P a={.0,-1.31},b={.0,1.07};
    Stroke gem(a);
    gem.B({.336,-.814},{.983,-.426},{.946,.261},9).B({.931,.919},{.354,1.19},b,8)
       .B({-.727,1.09},{-.97,.612},{-.918,.101},8).B({-.898,-.396},{-.417,-.711},a,8);
    paint(gem,old,clove,.13);
    {
        Place guard({-.016,-.044},.887);
        paint(gem,stemgold,palegold,.134);
    }
    {
        Place jewel({0.,-.026},.725);
        paint(gem,c,darksepia,.192);
        paint({{-.603,.449},{-.781,-.13},{-.043,-.987},{.033,.263}},tint(c,lampblack,.316));
        paint({{-.181,.268},{.481,.079},{.776,.511},{.046,.954}},tint(c,m.thread,.329));
        sharp(quadratic({-.571,-.213},{-.539,-.813},{.197,-.801}),m.thread,.199);
        disk({-.358,-.273},.155,0xf2fffecf);
    }
}
// A heavy cast bell with raised ribs, a turned lip, and a separate
// clapper. The clapper continues forward after the bell has stopped.
inline void throatBell(P p,double size,double swing,double load,const Inks&m){
    if(!visible(p,size*2.55))return;
    Place here(p,size,swing);
    ellipse({0,.125},.164,.27,0,clove,.142);
    ellipse({0,.125},.164,.27,0,foil,.073);
    ellipse({-.066,.071},.111,.214,0,palegold,.021,-.039);
    ellipse({.0,.377},.226,.098,gold,goldink,.088);
    Stroke bell({-.784,1.483});
    bell.B({-.549,1.282},{-.553,1.137},{-.531,.894},11)
        .B({-.491,.163},{.445,.148},{.538,.904},14)
        .Q({.567,1.26},{.758,1.47})
        .Q({.027,1.751},{-.784,1.483});
    paint(bell,leaf,darksepia,.091);
    {
        Clip metal(bell);
        bloom({.477,1.01},.642,.934,0x95602d,.816,.131,9);
        bloom({-.174,1.31},.539,.82,0xffd282,.627,.332,7);
        for(int k=-5;k<=5;k++){
            double t=k*.108;
            auto rib=cubic({t*.416,.383},{t*1.08,.702},{t*.721,1.103},{t*1.287,1.473},10);
            sharp(rib,k%2?0xbf7736:old,.044);
            if(k%2==0)sharp(moved(rib,P{-.031,-.017}),palegold,.041);
        }
        for(double y:{.597,.708,1.117,1.337}){
            auto line=quadratic({-.711,y-.061},{-.161,y+.157},{.747,y-.019});
            pen(line,goldink,.079);pen(moved(line,P{0.,-.009}),foil,.033);
        }
        for(int j=-3;j<=3;j++){
            P q={j*.161,.956-.016*abs(j)};
            if(j%2==0)jewel(q,.082,m.r?m.ground:m.bud);
            else disk(q,.047,glint);
        }
        sharp(quadratic({-.47,1.317},{-.493,.784},{-.211,.511}),glint,.063);
    }
    ellipse({-.013,1.493},.786,.11,husk,lampblack,.073);
    ellipse({.011,1.526},.677,.059,kola,goldink,.042);
    ellipse({.0,1.453},.796,.054,foil,zab,.049);
    sharp(quadratic({-.741,1.442},{-.463,1.391},{-.084,1.419}),glint,.042);
    {
        Place clapper({.0,1.52},1.,.389*load-.18*swing);
        line({.0,0.},{0.,.226},lampblack,.091);
        ellipse({0.,.196},.169,.188,husk,lampblack,.059);
        sharp(quadratic({-.112,.211},{-.119,.082},{-.017,.085}),palegold,.041);
    }
}
inline void neck(const Pose&g,const Inks&m){
    if(!bounds(-103.,-67.,131.,226.))return;
    P a=g.local(g.royal({62.,74.}));
    P d=g.earPoint({53.73,67.16});
    double rock=g.pendulum;
    double breath=g.breath;
    P head=g.face({40.91,118.6});
    P bottom={25.63-7.12*rock,mix(134.9+.836*breath,head.y+16.3,.42)};
    P across=norm(P{1.,-.094+.234*rock});
    P j=g.back({-17.16,17.27});
    auto centre=[&](double u){
        if(u<.214){
            return bez(a,a+P{19.,-.416},j-P{.84,24.3},j,u/.214);
        }
        if(u<.736)return bez(j,j+P{-.214,43.17},bottom-across*54.16,bottom,(u-.214)/.522);
        return bez(bottom,bottom+across*31.6,d+P{13.,43.32},d,(u-.736)/.264);
    };
    auto tangent=[&](double u){return norm(centre(u+.001)-centre(u-.001));};
    auto out=[&](double u,double delta){return centre(u)-tangent(u).perp()*delta;};
    auto strap=[&](double off){return sweep([&](double t){return out(t,off);},97);};
    Stroke foundation=strap(0.);
    {
        Opacity weight(.406);
        pen(moved(foundation,P{1.73,2.83}),m.black,13.26);
    }
    pen(foundation,m.black,14.91);
    pen(foundation,m.r?0x71251c:0x264646,13.21);
    pen(foundation,stemgold,11.614);
    pen(foundation,m.border,10.07);
    for(int s:{-1,1}){
        pen(strap(s*4.41),s<0?0xe9a33d:m.thread,.54);
        pen(strap(s*2.986),m.dark,.63);
    }
    double r=.0;
    for(int k=0;k<46;k++,r+=.129){
        double u=.026+.956*(k+.39)/46.;
        P a=centre(u);
        if(!visible(a,8.8))continue;
        P t=tangent(u);
        Place setting(a,t,t.perp());
        if(k%4==2){
            ellipse({0.,0.},5.13,5.4,old,m.black,.614);
            star({0,0},4.68,m,r,8,true);
            jewel({0,0},1.76,m.r?m.bud:0x0c487f);
        }else if(k%4==0){
            if(m.r)jewel({0,0},2.243,0xd34731);
            else pearlDot({0,0},2.48);
        }else{
            almond({-2.013,-.14},{2.68,.173},{-.11,.603},1.458,m.r?palegold:m.thread,m.dark);
            disk({-.341,.34},.723,m.r?husk:mallard);
        }
        for(int s:{-1,1})disk({.0,s*4.13},.677,palegold,darksepia,.271);
    }
    auto loose=[&](double t){
        P a=centre(t);
        double u=step(.281,.591,t)*step(.96,.781,t);
        double sag=17.11+4.86*sin(t*pi*4.17+.35*g.s);
        P v=-tangent(t).perp();
        return a-v*(9.54+u*sag)*(step(.246,.371,t)*step(.921,.789,t))+P{-4.97*rock*u,3.511*u};
    };
    auto hang=sweep(loose,52,.246,.921);
    pen(hang,lampblack,2.43);pen(hang,gold,1.62);
    for(int i=0;i<=62;i++){
        double t=.246+(.921-.246)*i/62.;
        P p=loose(t);
        if(!visible(p,7.))continue;
        P delta=loose(t+.003)-loose(t-.003);
        if(m.r)ellipse(p,1.937,i%2?.81:1.37,i%2?old:0,leaf,.481,atan2(delta.y,delta.x));
        else pearlDot(p,1.583+.314*(i%3==0));
    }
    double age=g.s-arrest(g.side);
    double delay=age>0.?exp(-1.267*age)*sin(9.82*age):.0;
    for(int j=0;j<6;j++){
        double t=.41+j*.0897;
        P p=loose(t);
        double turn=rock*.938+.102*sin(g.s*4.97+6.94*j)-.138*delay;
        if(j==3||j==4)continue;
        bell(p,j==1?7.81:5.24,turn,m);
        jewel(p,2.322,j%2?m.ground:m.bud);
    }
    double swing=rock-.118*delay+.061*sin(5.671*g.s+1.31*g.side);
    P main=centre(.731);
    disk(main,9.11,m.dark,lampblack,1.073);
    disk(main,8.21,stemgold,zab,.818);
    star(main,7.497,m,.19,9,!m.r);
    jewel(main,3.27,m.bud);
    auto pendant=[&](double u){
        return main+spin({-1.6*sin(pi*u),6.23+u*13.11},swing*.491);
    };
    auto line=sweep(pendant,8);
    pen(line,m.black,4.19);pen(line,gold,3.11);
    for(int j=0;j<4;j++){
        P o=pendant((j+.317)/3.7);
        ellipse(o,1.56,2.4,j%2?0:old,leaf,.78,swing*.52);
    }
    throatBell(pendant(.83),m.r?14.16:12.87,swing,delay,m);
}

inline void cap(const Pose&g,const Inks&m){
    P origin=g.face({0,0});
    Place head(origin,g.face({1,0})-origin,g.face({0,1})-origin);
    if(!bounds(42.,-51.,221.,78.))return;
    // The back hem passes directly through the place where the old
    // driver lays his palm, at local (86.5,-10.7).
    Stroke high({62.44,-.181});
    high.Q({75.16,-.197},{86.5,-10.7},11)
        .B({92.35,-16.08},{93.71,-24.31},{103.29,-25.11},13)
        .B({112.71,-26.33},{116.17,-23.31},{123.46,-24.42},10)
        .Q({139.76,-27.11},{147.43,-14.23},13)
        .Q({153.4,-4.31},{155.21,14.23},12);
    auto rim=[&](double u){
        return bez({62.44,-.181},{84.17,8.71},{119.28,20.04},{155.21,14.23},u);
    };
    auto down=[&](double u){return norm(rim(u+.001)-rim(u-.001)).perp();};
    auto cord=[&](double y){
        return sweep([&](double t){return rim(t)+down(t)*y;},54);
    };
    auto lower=cord(0.);
    Stroke textile=high;join(textile,lower,true);
    paint(textile,m.ground,m.black,1.68);
    {
        Clip cloth(textile);
        pen(high,m.border,8.91);pen(moved(high,P{1.18,.911}),stemgold,1.66);
        bloom({126.,2.36},46.,17.,m.fold,.78,.161);
        bloom({89.37,-6.53},22.46,15.8,m.dark,.576,-.31);
        for(int j=0;j<17;j++){
            P q={81.+4.7*j,-28.6};
            double x=3.17*cos(j*1.78);
            sharp(cubic(q,q+P{x+1.96,6.},
                q+P{3.16+x,26.4},q+P{.61+x,41.1}),tint(m.dark,m.ground,.546),.411,.391);
        }
        auto border=cubic({68.37,1.14},{83.7,-1.61},{97.63,-19.1},{104.63,-19.31});
        border.B({138.43,-19.78},{136.81,-18.97},{151.61,9.28});
        pen(border,m.dark,2.79);pen(border,stemgold,1.33);
        for(int j=0;j<26;j++){
            auto p=border.p[j*(border.p.size()-1)/25];
            if(m.r||j%2)diskGold(p,.741);else pearlDot(p,.88);
        }
        Stroke stripe=cord(-3.27);
        pen(stripe,m.dark,7.26);
        pen(stripe,m.r?stemgold:0x579d89,5.88);
        pen(stripe,m.border,4.46);
        for(int j=0;j<32;j++){
            double u=(j+.3)/32.;
            P p=rim(u)-down(u)*3.2;
            if(m.r)diskGold(p,1.13);else pearlDot(p,1.23);
        }
        auto shoot=cubic({75.13,-.263},{88.41,.316},{91.11,-8.21},{116.04,-5.634});
        shoot.B({123.81,-2.34},{140.93,-4.61},{149.11,12.1});
        branch(shoot,m,.77);
        for(int j:{-1,1}){
            P side={117.+j*15.18,-3.74+.73*j};
            star(side,j<0?5.41:6.072,m,.18,8,!m.r);
            paired({111.+9.*j,-6.11},{114.+19.*j,-12.77},2.31,m,-.41*j);
            paired(side+P{3.6*j,1.84},side+P{10.43*j,5.56},2.,m,.938*j);
        }
        star({89.11,-1.261},3.91,m,.2,7,true);
        star({144.34,4.7},3.89,m,.316,7,true);
        star({116.76,-4.81},10.26,m,.034,12,m.r);
        stone({116.73,-4.773},4.21,m,m.r?green:0x154686);
        dew::scattered(g,{106.,-3.81},47.,23.,26,1761,.421,.937);
    }
    pen(high,m.black,1.11);pen(lower,m.black,1.31);
    pen(cord(-.982),leaf,.934);
    double swing=g.pendulum-g.headAngle;
    for(int j=0;j<10;j++){
        double u=.205+.083*j;
        P p=rim(u);
        double t=swing*.94+.083*sin(3.813*g.s+j*3.6);
        double l=4.26+1.13*sin(pi*u)+.68*(j%2);
        if(j%2==0){
            bell(p,l*.681,t,m);
            jewel(p,1.31,m.r?m.bud:m.ground);
        }else{
            P q=p+spin({0.,l*.709},t);
            line(p,q,old,.877);pearlDot(q,l*.249);
            diskGold(p,1.09);
        }
    }
    P anchor={154.67,12.38};
    double swingTip=-.436+swing*.657+.116*sin(3.841*g.s+.811*g.side);
    auto fob=anchor+spin({0.,6.84},swingTip);
    line(anchor,fob,lampblack,3.74);line(anchor,fob,gold,2.08);
    disk(anchor,5.36,old,lampblack,.796);star(anchor,4.68,m,.036,7,true);
    jewel(anchor,2.23,m.bud);
    flyWhisk(fob,20.54,swingTip,m,-.117+.177*sin(g.s*3.73)+.086*g.tilt,
             m.r?0xb72023:0x145479);
}
}
