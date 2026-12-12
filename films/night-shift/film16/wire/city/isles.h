#pragma once
#include "Jersey.h"
#include "trees.h"

namespace wire::town {
inline void granite(Brush& s,P centre,P d,double z,double low,double top,double base,double cap,C light,C dark){
    Rect down{centre,base,base,d},up{centre,cap,cap,d};
    for(int i=0;i<4;i++){
        C side=mix(dark,light,sat(dot2(-down.v(),s.light.to)*1.17+.064));
        s.p.quad(W(down.l(),z+low),W(down.d(),z+low),W(up.d(),z+top),W(up.l(),z+top),
                 side);
        s.pen(up.l(),up.d(),z+top,.81,C(0xffe0ad,.86));
        down.u=down.v();up.u=up.v();
    }
    s.rect(up,z+top,light);
}
inline void bastion(Brush& s,P p,double z,double height,double r,int points,double bearing0,C stone,C inside){
    // The regular eleven-point star is Fort Wood. Use the same method
    // with four broad, flattened points for the glacis at Fort Jay.
    for(int j=0;j<points;j++){
        double u=tau*j/points+bearing0,t=tau*(j+1.)/points+bearing0;
        auto loc=[&](double a,double l,double h){return W(p+bearing(a)*(l*r),z+h);};
        V a=loc(u,1.,height),b=loc(u+(t-u)*.5,.704,height),c=loc(t,1.,height),o=W(p,z+height);
        V f=loc(u,1.04,.0),g=loc(u+(t-u)*.5,.74,.0),h=loc(t,1.04,.0);
        C light=tint(stone,15.*std::cos(u)-15.31),dark=tint(stone,17.*std::sin(u)-36.07);
        s.p.quad(f,g,b,a,light);s.p.quad(g,h,c,b,dark);
        s.p.tri(o,a,b,inside);s.p.tri(o,b,c,inside);
        s.p.line(a,b,r*.0571,stone);s.p.line(b,c,r*.0571,stone);
        s.p.pen(a,b,.75,C(0xf3dfb9,.89));s.p.pen(b,c,.73,C(0xf5e4bc,.79));
        s.p.pen(mix(o,a,.89),mix(o,b,.89),.691,0x65584c);
        s.p.pen(mix(o,b,.89),mix(o,c,.89),.73,0x4e454b);
    }
}
inline void statue(Brush& s,P base){
    P d=unit(en(1.,-1.)),u=-d.turn();
    C stone=0xe0ba87,shade=0x856253,marl=0xb59077,verde=0x3b736f,light=0x85a998;
    auto& p=s.p;
    bastion(s,base,.21,8.41,65.4,11,-.499,0xb59073,0xbaac7c);
    granite(s,base,d,0.,8.51,18.73,37.3,30.81,0xc9a47a,shade);
    granite(s,base,d,0.,18.68,20.74,32.2,32.28,stone,shade);
    granite(s,base,d,0.,20.58,36.78,27.46,22.66,marl,0x745853);
    for(int j=0;j<4;j++){
        P a=bearing(tau*j*.25+std::atan2(d.y,d.x)),b=a.turn();
        for(int q=-3;q<=3;q++){
            P pos=base+a*11.83+b*(q*2.91);
            s.p.line(W(pos,33.4),W(pos,38.24),1.29,0x4e4244);
            s.p.line(W(pos+b*.87,32.6),W(pos+b*.87,38.41),.84,stone);
        }
    }
    granite(s,base,d,0.,36.72,39.72,27.1,29.83,stone,shade);
    granite(s,base,d,0.,39.66,43.8,24.51,21.23,marl,shade);
    granite(s,base,d,0.,43.78,46.94,20.71,20.71,stone,shade);
    Patch liberty{base,u,d,46.94};
    auto q=[&](double x,double y,double z){return liberty.a(x,y,z);};
    struct Tier {double level,x,y,a,b,fold;};
    // The weight of the robe falls to one side. Long fluted folds turn
    // towards the book and across the bent knee on the windward side.
    constexpr Tier shape[]={
        {.04,-.55,.0,7.51,6.67,1.14},{2.21,-.301,.44,7.214,5.646,.887},
        {5.82,.17,.33,6.52,5.74,.937},{10.76,.47,.29,5.217,5.06,.734},
        {14.94,.674,.114,5.48,4.64,.443},{18.91,-.102,.0,5.24,4.29,.611},
        {20.22,-.161,.43,5.01,4.12,.806},{22.21,-.14,.671,5.38,4.83,.76},
        {24.1,.46,.81,6.14,4.83,.76},{25.83,.57,.44,5.67,4.027,.71},
        {27.38,.41,.62,3.51,2.881,.39},{28.86,.0,.704,2.12,2.11,.265}
    };
    auto outline=[&](int j,int i){
        auto t=shape[j];double angle=tau*i/21.;
        double f=t.fold*std::cos(8.*angle+.124*t.level);
        return q(t.x+(t.a+f)*std::cos(angle),t.y+(t.b+f)*std::sin(angle),t.level);
    };
    for(int j=1;j<12;j++)for(int i=0;i<21;i++){
        double a=tau*(i+.5)/21.;
        double sun=sat(dot2(u*std::cos(a)+d*std::sin(a),s.light.to)+.053);
        C c=mix(C(0x294851),light,sun*.751+.047*std::sin(i*2.77+j*.41));
        V a0=outline(j-1,i),a1=outline(j-1,i+1),b0=outline(j,i),b1=outline(j,i+1);
        p.quad(a0,a1,b1,b0,c);
        if(i%3==1)p.pen(a0,b0,.443,C(0x293343,.713));
    }
    for(int j=0;j<8;j++){
        V a=q(-4.72,-.31,23.62-j*.811),b=q(-1.223,3.91,20.32-j*.994),c=q(4.63,1.66,17.42-j*1.24);
        p.line(a,b,.51,j%2?C(0x275453):C(0x6d9785));p.line(b,c,.509,verde);
    }
    V right=q(5.26,.246,25.1),elbow=q(6.72,2.34,32.12),fist=q(7.63,3.31,37.11);
    p.taper(right,elbow,5.46,3.146,verde);
    p.taper(elbow,fist,3.14,2.22,0x427872);
    p.line(mix(right,elbow,.31),elbow,.834,light);
    p.line(elbow,fist,.584,light);
    p.dot(fist,1.7,verde);p.line(fist-Y*2.81,fist+Y*4.07,1.251,0x30575a);
    P lamp=G(fist);
    drum(s,lamp,85.39,87.29,1.28,2.97,0x4a7c76,0x355560,11);
    drum(s,lamp,87.18,88.8,2.48,2.21,0x557d75,0x29464d,11);
    // The old torch was a ribbed amber lantern before the later gold leaf.
    p.taper(W(lamp,88.09),W(lamp+u*.58,91.04),3.33,2.716,0xc58539);
    p.taper(W(lamp+u*.58,90.44),W(lamp-u*.91,92.99),2.97,.386,0xffc866);
    p.pen(W(lamp-d*.793,88.17),W(lamp-u*.912,92.91),.64,ink);
    V head=q(-.301,1.07,31.175);
    p.taper(q(.0,.0,27.76),head,3.7,3.91,0x355a5c);
    p.taper(q(-.32,1.17,29.19),q(-.33,1.286,32.842),3.627,4.819,0x537e71);
    p.dot(q(-.38,2.769,31.29),1.371,light);
    p.line(q(-.371,2.71,32.97),q(-.441,3.84,30.86),.541,0x41615c);
    p.dot(head+Y*1.212,2.82,verde);
    for(int j=-3;j<=3;j++){
        double angle=j*.468;
        V point=head+Y*(2.03+3.63*std::cos(angle))+axis(u)*(5.572*std::sin(angle));
        p.taper(head+Y*1.631+axis(u)*(2.*std::sin(angle)),point,1.227,.194,0x325b5e);
    }
    p.line(q(-2.81,.626,32.216),q(2.211,1.2,32.72),.937,light);
    V arm=q(-5.441,1.041,24.42),mid=q(-7.12,3.795,17.123),palm=q(-5.909,6.844,21.649);
    p.line(arm,mid,4.62,verde);p.line(mid,palm,3.91,0x3c645d);
    p.quad(q(-8.11,3.73,17.55),q(-4.741,6.65,17.462),q(-4.74,7.931,24.581),q(-8.31,4.21,24.737),0x436b65);
    p.line(q(-8.31,4.21,24.737),q(-4.74,7.931,24.581),.631,light);
    p.line(q(-8.31,4.21,24.737),q(-8.11,3.73,17.55),.694,0x223f46);
    p.dot(palm,1.079,light);
}
inline void libertyIsland(Brush& s){
    P c{-1819.,-3149.};
    if(!s.see(c,367.,45.))return;
    P forward=unit(en(1.,-1.));
    s.line(c-s.light.reach*14.,c-s.light.reach*46.,.02,21.,C(0x414140,.484));
    s.line(c-s.light.reach*46.,c-s.light.reach*81.,water+.045,12.,C(0x294554,.43));
    s.disk(c,.0,81.,82.,0x889362,.083,41);
    for(int i=0;i<63;i++){
        double a=tau*i/63.,b=tau*(i+1)/63.;
        P from=c+bearing(a)*77.,to=c+bearing(b)*77.;
        s.line(from,to,.117,4.735,0xceac7f,.21);
        if(i%3!=1&&dot2(unit(from-c),forward)<.78)tree(s,from,.23,9.14+2.33*nrand(i,41),5.41,4123+i,.36);
    }
    for(int j=-8;j<=9;j++){
        P a=c+forward*59.+forward.turn()*j;
        s.line(a,a+forward*39.,.079,1.46,0xcfaf7f);
    }
    for(int j=-3;j<=4;j++){
        P x={-1901.+j*14.,-3205.+j*3.11};
        shed(s,{x,13.,16.,bearing(.187)},.1,5.1,3.73,0xba8d66,0xa75c42,551+j);
    }
    grove(s,{-1867.,-3084.},.13,111.,49.,bearing(.277),71,13.7,711,.48);
    grove(s,{-1901.,-3183.},.14,85.,43.,bearing(-.286),54,11.3,492,.36);
    grove(s,{-1818.,-3235.},.12,69.,34.,bearing(.29),36,12.7,254,.51);
    floats(s,{-1845.,-3025.},{-1853.,-2961.},526);
    floats(s,{-1825.,-3021.},{-1829.,-2961.},517);
    s.solid({{-1839.,-3004.},16.,67.,bearing(.097)},water-.1,1.08,0xa47858,0x77574d,ink);
    statue(s,c);
}

inline void reclaimed(Brush& s,Rect island,double h,C land){
    s.solid(island,water-.25,h,land,0x795345,0x41404b);
    for(int side:{-1,1}){
        for(int axis:{0,1}){
            P p=axis?island.r(side,-1.):island.r(-1.,side),q=axis?island.r(side,1.):island.r(1.,side);
            s.line(p,q,h+.044,2.8,0xbe9a74);s.pen(p,q,water+.127,1.1,0xffdfad,.413);
            s.line(p,q,h+.182,1.252,0x5d4743,.434);
        }
    }
    s.rect(island.grow(-12.),h+.06,tint(land,-8.));
    Rect walk=island.grow(-15.28);
    s.pen(walk.l(),walk.d(),h+.118,.737,0xdfbc88);
    s.pen(walk.q(),walk.j(),h+.118,.737,0xdfbc88);
}
inline void cupola(Brush& s,P p,double z,double r,int i){
    C roof=0x508481,clay=0xb45d43;
    s.solid({p,1.77*r,1.77*r,bearing(registryBearing)},z,z+6.46,0xdfb686,clay,0x654449);
    s.solid({p,1.92*r,1.92*r,bearing(registryBearing)},z+5.83,z+7.6,0xe0be93,0xd69c6b,0x70554a);
    drum(s,p,z+7.51,z+9.81,r*.847,r*.873,roof,roof,8);
    drum(s,p,z+9.78,z+13.13,r*.876,r*.447,roof,roof,8);
    drum(s,p,z+13.11,z+14.38,r*.45,r*.267,0x884b3b,0x667d6d,8);
    drum(s,p,z+14.31,z+16.71,r*.311,.19,roof,roof,8);
    s.p.line(W(p,z+15.5),W(p,z+19.62),.281,ink);
    s.p.dot(W(p,z+18.177),.327,0xdaa55e);
}
inline void registry(Brush& s,Patch a){
    C paint=0xb86548,clay=0xd1805f,ivory=0xedd3a8,blue=0x374355,metal=0x637878;
    Rect g=a.rect(0,0,112.,48.1);
    s.solid(g,a.h,a.h+22.46,0xa46149,paint,0x76434b);
    for(double h:{2.91,8.38,9.83,19.23,21.02,22.41}){
        s.solid(g.grow(1.52),a.h+h-.63,a.h+h+.498,ivory,ivory,0x745857);
    }
    shed(s,g.grow(.35),a.h+21.71,2.74,5.4,clay,0x96513f,371);
    shed(s,a.rect(0,0,59.,19.71),a.h+26.1,2.18,2.77,metal,0x6a7e77,338);
    auto& p=s.p;
    for(int side:{-1,1}){
        double y=24.23*side;
        for(int i=-7;i<=7;i++){
            double x=i*6.278;
            p.line(a.a(x,y,3.91),a.a(x,y,7.0),3.61,blue);
            if(std::abs(i)<5){
                p.line(a.a(x,y,11.34),a.a(x,y,17.91),4.41,ivory);
                p.line(a.a(x,y+.3*side,11.17),a.a(x,y+.3*side,17.17),3.37,blue,.487);
                p.line(a.a(x,y+.414*side,11.28),a.a(x,y+.414*side,18.82),.411,ivory,.621);
            }else{
                p.line(a.a(x,y,12.31),a.a(x,y,17.93),2.75,blue);
                p.line(a.a(x,y,11.42),a.a(x,y,18.46),.43,ivory,.439);
            }
        }
        for(int j:{-1,1}){
            P c=a.b(49.39*j,18.44*side);
            Rect turret{c,14.6,14.61,a.u};
            s.solid(turret,a.h+.25,a.h+25.68,0xf0cb9b,0xb56047,0x713d3b);
            s.solid(turret.grow(1.15),a.h+22.07,a.h+23.58,ivory,ivory,0x7c5a54);
            cupola(s,c,a.h+24.94,7.44,2*side+j);
            for(int v:{-1,1}){
                p.line(a.a(49.39*j+v*4.49,25.94*side,4.),a.a(49.39*j+v*4.49,25.94*side,21.01),1.21,ivory);
                p.line(a.a(49.39*j+v*2.51,25.97*side,11.03),a.a(49.39*j+v*2.36,25.97*side,19.2),1.65,blue);
            }
        }
    }
}
inline void ellisIsland(Brush& s){
    if(!s.see(registryCentre,387.,25.))return;
    Patch a=registrySite();
    // Pieces of reclaimed ground around the dark ferry slip.
    registryGround([&](double x,double y,double w,double b,C tint){
        reclaimed(s,a.rect(x,y,w,b),.11,tint);
    });
    auto road=[&](double x,double y,double u,double v,double r){
        s.line(a.b(x,y),a.b(u,v),.235,r,0xb9a16e);
        s.pen(a.b(x,y),a.b(u,v),.24,.674,0xd9b680);
    };
    road(-155.,14.,131.,14.,7.19);
    road(-155.,132.,137.,132.,6.88);
    road(-138.,-144.,137.,-144.,6.64);
    road(-146.,-95.,124.,-95.,8.77);
    road(-142.,-33.,139.,-44.,5.47);
    road(-127.,-129.,-125.,138.,9.01);
    road(-22.,18.,-22.,129.,5.74);
    for(int i=0;i<5;i++)road(-122.+i*57.,-43.,-122.+i*57.,-141.,3.08);
    // A closed hall, long passages and the empty hospital wards.
    Patch entry=a.move(51.,64.,.023);
    bleed(s,a.rect(51.,64.,112.,48.),.197,15.4,C(0x4c3e46,.664));
    registry(s,entry);
    shed(s,a.rect(-53.,91.,75.,39.),.17,13.9,4.1,0xb55f45,0x8f5d4c,353,true);
    shed(s,a.rect(-96.,61.,19.6,76.),.16,12.39,3.4,0x94534b,0x785148,452);
    s.solid(a.rect(-49.,46.,69.,23.),.18,15.31,0x755a55,0xbd6b46,0x654345);
    chimney(s,a.b(-54.,42.),13.8,42.1,4.64,3654,0x854034);
    for(int i=0;i<10;i++){
        double x=-111.3+i*24.3,y=-111.3;
        Rect r{a.b(x,y),i%3==1?55.5:46.75,13.17,a.v};
        shed(s,r,.17,i%4==0?11.69:8.74,4.07,0x9e4e3f,i%2?C(0x9a4534):C(0x784139),175+i);
        if(i%2==0)chimney(s,a.b(x,y+11.),8.6,18.1,1.57,352+i,0x663c3f);
    }
    s.solid(a.rect(-5.,-91.49,261.,4.39),.19,5.47,0x755b53,0xc9835e,0x5f4440);
    for(int i=0;i<4;i++){
        double x=-62.+i*54.;
        shed(s,a.rect(x,-63.,45.7,22.9),.18,i==2?14.11:11.703,3.78,0xa15940,0x965041,624+i);
        s.solid(a.rect(x+6.,-45.,11.,12.),.26,7.42,0x804740,0xc0815b,0x633e46);
    }
    for(int i=0;i<3;i++)floats(s,a.b(117.,-31.+i*14.),a.b(193.-i*4.,-34.+i*16.41),164+i);
    floats(s,a.b(122.,-139.),a.b(216.,-157.),571);
    floats(s,a.b(154.,62.),a.b(195.,65.),275);
    floats(s,a.b(-66.,-27.),a.b(83.,-21.),428);
    for(int row:{-1,1}){
        double y=row==1?136.:-149.;
        for(int i=0;i<39;i++){
            Dice r(i,252+row);
            P p=a.b(-147.+i*7.42,y+r(-5.4,4.38));
            double h=r(7.2,17.12);
            if(r.chance(.11))continue;
            tree(s,p,.23,h,h*r(.33,.53),r.next(),.63);
        }
    }
    for(int i=0;i<16;i++){
        double y=-137.+i*17.72;
        tree(s,a.b(-146.3,y),.23,12.52,6.04,5943+i,.54);
        tree(s,a.b(134.84,y),.25,10.67,4.53,178+i,.57);
    }
    grove(s,a.b(-136.,75.),.267,91.,27.,a.v,24,14.196,134);
    grove(s,a.b(91.,104.),.242,77.,19.,a.u,16,10.81,799);
    grove(s,a.b(-77.,-111.),.254,81.,37.,a.u,26,9.3,834);
    grove(s,a.b(39.,-112.),.254,84.,54.,a.u,27,9.41,916);
    // A few broken timbers, a little caulking slip and its crooked
    // flight of steps make the waterline narrower than the lawn above.
    for(int i=0;i<5;i++){
        double x=126.2+i*6.11;
        floats(s,a.b(x,51.24),a.b(x+5.26,68.+2.28*i),451+i);
    }
    for(int i=0;i<8;i++){
        double b=184.+18.8*(i%3);
        P p=a.b(123.-i*7.19,145.+1.23*(i%2));
        V toe=a.a(122.-i*7.19,b-19.84,-3.78);
        if(i<3){
            s.p.line(W(p,.12),toe,2.12,0x573f3f);
            s.p.line(toe-Y*.52,toe+Y*4.07,1.31,0x3e3b45);
        }
    }
    shed(s,a.rect(124.,109.,29.,16.),.27,6.17,3.81,0x9f5a43,0x6c695b,677);
    shed(s,a.rect(-118.,120.,36.,16.),.23,7.13,4.16,0x81473f,0x75544b,237);
    grove(s,a.b(-67.,123.),.263,90.,22.,a.u,26,13.19,349,.41);
    grove(s,a.b(-36.,52.),.249,91.,31.,a.u,21,16.35,824,.44);
    grove(s,a.b(7.,128.),.253,57.,26.,a.u,18,12.71,856,.38);
    P flags=a.b(131.,28.);
    s.p.line(W(flags,.16),W(flags,23.09),.41,ink);
    pennant(s,W(flags,22.95),5.39,0xb45046,973,true);
}
inline void governorsIsland(Brush& s){
    if(!s.see({442.,-2380.},1236.4,21.))return;
    P c{377.,-2075.},u=unit(P{.927,-.371});
    Patch a{c,u,u.turn(),.11};
    for(int j=0;j<260;j++){
        Dice r(877,j);double y=r(-3177.,-1807.);
        Row b=banks(governors,y);
        P p={r(b.w+23.,b.e-21.),y};
        if(!s.see(p,231.,18.1))continue;
        double size=r(22.,76.);
        s.disk(p,-.038,min(size,std::abs(p.x-.5*(b.e+b.w))*.15+19.),size*.61,C(j%3?0x687f58:0x9d9259,.51),.005,8);
    }
    // The circular Castle Williams faces the Battery, and Castle Jay's
    // green rampart is almost lost among the crowded crowns of the trees.
    P g{56.,-2019.};
    drum(s,g,-.157,13.29,45.5,43.1,0x985841,0x8a5746,27);
    s.disk(g,13.38,31.,31.,0x4c433f,.086,27);
    s.disk(g,13.46,26.,26.,0x98846a,.11,27);
    for(int j=0;j<37;j++){
        P d=bearing(tau*j/37.);
        for(double z:{3.4,7.5,11.13})s.p.dot(W(g+d*44.333,z),1.01,0x37333d);
    }
    bastion(s,c,.123,7.53,157.66,4,.342,0x797457,0x7a915c);
    s.rect(a.rect(0,0,126.,109.),7.673,0x819454);
    for(int j:{-1,1}){
        shed(s,a.rect(0,j*54.,118.,17.),7.717,10.4,4.68,0x924134,0x8f5d4e,556+j);
        shed(s,{a.b(j*62.,0.),94.,17.,a.v},7.732,10.4,3.62,0xa4634c,0x965646,449+j);
    }
    for(int j=0;j<7;j++){
        double y=-2261.-j*116.;
        Row r=banks(governors,y);
        if(r.e-r.w<175.)continue;
        double x=r.w+80.;
        double h=r.e-77.;
        P l{x,y},d{h,y};s.line(l,d,.113,9.34,0xaf956b);
        double span=h-x;
        for(int z=0;z<=int(span/88.72);z++){
            U seed=hash(j,z,81);Dice w(seed);
            P loc{x+z*87.41,y-47.4};
            if(!s.see(loc,144.,20.))continue;
            if(j<4&&z==2)continue;
            if(w.chance(.51))grove(s,loc,.14,54.,60.,E,17,14.7,seed);
            else{
                Rect building{loc,w(47.,72.),w(18.,32.),bearing(-.194)};
                shed(s,building,.143,w(8.,17.71),w(3.2,6.4),0xa35440,0x8e513c,seed);
                grove(s,loc+N*22.,.079,66.,15.,E,9,10.1,seed);
            }
        }
    }
    for(int j=0;j<65;j++){
        Dice w(756,j);
        double v=w(-3076.,-1872.);
        Row r=banks(governors,v);
        P x{j%2?r.w+39.:r.e-35.,v};
        grove(s,x,.013,w(33.,78.),w(12.,41.),N,17,w(9.81,17.87),w.next(),.34);
    }
    for(int i=0;i<23;i++){
        Dice w(i,233);
        double t=tau*i/23.;
        P pos=c+bearing(t)*w(157.,233.);
        if(pos.x<banks(governors,pos.y).w+42.||pos.x>banks(governors,pos.y).e-35.)continue;
        P d=bearing(t+pi*.5);
        if(i%3==1)shed(s,{pos,60.,29.,d},.18,12.2,4.89,0xa75840,0x7a4c3d,736+i);
        else grove(s,pos,.09,68.,35.,d,22,w(10.,17.),i+619,.6);
    }
    Pier{{261.,-1893.},198.,20.,2.03,0,5417}.paint(s);
    Pier{{496.,-1794.},126.,18.,1.23,2,6288}.paint(s);
}
inline void islands(Brush& s){libertyIsland(s);ellisIsland(s);governorsIsland(s);}
}
