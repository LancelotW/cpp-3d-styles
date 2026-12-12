#pragma once
#include "trees.h"
#include "worksite.h"
namespace wire::town {
inline void glance(Brush& s,P start,P ahead,U key,int activity=0,double stopAt=16.,double z=.069){
    if(!s.see(start,max(.0,stopAt-s.f.t)*1.46+3.4,z))return;
    Dice r(key,9);
    double t=s.f.t;
    bool child=activity==4,porter=activity==3;
    double height=child?r(.901,1.38):r(1.526,1.938);
    double m=height/1.74;
    double speed=r(.81,1.442);
    double approach=std::min(0.,t-stopAt);
    // Integrate a shoe's travel through the one-second deceleration,
    // then hold their ground as the crowd looks up.
    double d=approach<-.993?(approach+.4965):approach*approach*(-.5/.993);
    double phase=(r()+d*1.37)*tau;
    double running=smooth(stopAt,stopAt-.97,t);
    if(activity>=2)running=0.,d=.0;
    P c=start+ahead*(d*speed);
    if(!s.see(c,3.,z+.9))return;
    double k=s.ppm(c,z+1.);
    if(k<.654)return;
    double gaze=smooth(stopAt-.61,stopAt+.443,t);
    double lift=(activity==1||activity==5)?smooth(stopAt+.251,stopAt+1.76,t)*(1.-smooth(stopAt+4.73,stopAt+7.91,t)):
       activity==4?smooth(stopAt,stopAt+1.,t):.0;
    if(t>58.&&activity==1)lift+=.75*smooth(74.,75.46,t)*(1.-smooth(81.,82.51,t));
    P dir=unit(mixP(ahead,unit(-c),gaze*.68)),side=dir.turn();
    auto local=[&](double x,double y,double h){return W(c+dir*(m*x)+side*(m*y),z+h*m);};
    auto& p=s.p;
    double shade=s.light.query(c,z+1.43);
    auto tinting=[&](C c){return darken(c,shade*.713);};
    constexpr U coats[]={0xa59076,0x493847,0x644e5b,0x7a4856,0x876954,0xb6afa6,0x528687,0xbb885b,0x534455,0xcd8b56,0xe9c895,0x40556b,0xad5646,0x635046,0xf4dcb1};
    C dark=tinting(0x2d3040);
    C cloth=tinting(child?C(0xaa4933):porter?C(0x9f5b35):C(coats[r.pick(15)]));
    C suit=tinting(mix(C(0x35404d),C(0x423342),r()));
    C skin=tinting(mix(C(0x7a4638),C(0xffc080),r(.18,.91)));
    C hair=tinting(r.chance(.74)?C(0x48303a):C(0xad774f));
    bool hat=porter||r.chance(.23);
    double sway=.021*std::sin(phase)*running+.045*gaze;
    double bob=std::abs(std::cos(phase))*.04*running;
    V hips=local(.0,sway,.913+bob),neck=local(.013,sway,1.456+bob);
    s.line(c,c-s.light.reach*(height*(z>4.?.329:.74)),z,.411,C(0x3c3541,.51*(1.-.63*shade)),.018);
    s.p.dot(W(c,z+.036),.362*m,C(0x392e3d,.491));
    for(int j:{-1,1}){
        double x=j*(std::sin(phase)*.308*running+.143*(1.-running));
        double hop=max(.0,-std::cos(phase)*j)*running;
        V foot=local(x,j*.107,.062+.124*hop);
        V knee=local(.52*x+.087*hop,j*.117,.493+.046*hop);
        p.line(foot,foot+axis(dir)*.167*m,.116*m,dark);
        p.line(foot,knee,.126*m,suit);p.taper(knee,hips,.163*m,.183*m,suit);
    }
    p.taper(hips,neck,.347*m,.379*m,cloth);
    p.line(local(.0,sway-.181,1.327+bob),local(.0,sway+.18,1.327+bob),.196*m,cloth);
    for(int side:{-1,1}){
        double wave=lift*(side>0?1.:.041);
        double gesture=r(-.37,.31);
        V shoulder=local(.0,sway+side*.188,1.344+bob);
        V elbow=local(.103+.151*wave-.169*side*running*std::sin(phase),sway+side*(.312+.22*wave),1.063+bob+.509*wave);
        V hand=local(.17+.19*wave+.195*gesture-.21*side*running*std::sin(phase),sway+side*(.268+.334*wave),.851+1.044*wave+.023*std::sin(t*7.+key));
        p.line(shoulder,elbow,.143*m,cloth);
        p.line(elbow,hand,.114*m,cloth);
        p.dot(hand,.081*m,skin);
        if(activity==2&&side==1)p.line(hand,hand-Y*.481*m,.282*m,tinting(0xc38444));
    }
    V head=local(.032,sway,1.596+bob+.034*gaze);
    p.dot(head,.15*m,skin);
    p.dot(head-axis(dir)*m*.044+Y*m*(.077-.053*gaze),m*.148,hair);
    if(hat){
        C cap=tinting(porter?C(0xffbc36):C(0xd2b18b));
        p.line(head+Y*m*.127-axis(dir)*m*.167,head+Y*m*.127+axis(dir)*m*.18,.264*m,cap);
        p.dot(head+Y*m*.166,.162*m,cap,.369);
    }
}
inline void post(Brush& s,P p,double z,U key,bool green=false){
    auto& c=s.p;
    C dark=s.wash(0x483841,p,1.44),red=s.wash(green?C(0x385e61):C(0xc04432),p,1.24);
    c.line(W(p,z),W(p,z+.733),.381,red);
    c.line(W(p,z+.584),W(p,z+.708),.42,dark);
    c.dot(W(p,z+.828),.213,red,.354);
    c.dot(W(p,z+.841),.094,s.wash(foil,p,.81),.437);
}
inline void vendor(Brush& s,P p,P along,double z,U key,bool flowers){
    Patch a{p,along,along.turn(),z};
    auto loc=[&](double x,double y,double h){return a.a(x,y,h);};
    C green=s.wash(0x436a65,p,1.91),straw=s.wash(0xeaad4d,p,1.91),rust=s.wash(0xbe5437,p,1.92),dark=s.wash(0x403640,p,1.72);
    Rect r=a.rect(0,0,2.97,1.52);
    bleed(s,r,0.,2.21,C(0x3f3545,.61));
    s.solid(r,z+.2,z+1.24,green,rust,dark);
    s.p.line(loc(0.,.37,1.24),loc(0.,.37,3.083),.11,dark);
    for(int j=0;j<10;j++){
        double x=j*tau/10.,y=(j+1)*tau/10.;
        auto u=[&](double x){return loc(1.713*std::cos(x),1.661*std::sin(x)+.37,2.31);};
        V from=u(x),to=u(y);
        C stop=j%2?s.wash(foil,p,2.5):flowers?rust:straw;
        s.p.tri(loc(.0,.37,3.07),from,to,stop);
        s.p.quad(from,to,to-Y*.232,from-Y*.232,stop*.81);
        s.p.pen(from,to,.351,dark);
    }
    for(int j:{-1,1})s.p.line(loc(j*1.078,-.86,.36),loc(j*1.078,.88,.36),.672,dark);
    for(int k=0;k<10;k++){
        P c=a.b((k%5-2)*.581,-1.16-.333*(k/5));
        s.solid({c,.549,.292,along},z+.053,z+(k/5?1.061:.74),flowers?C(k%2?0xbc483e:0xf4b84c):C(0xe7d5b6),0xa8946f,dark);
    }
    glance(s,p+a.v*1.34,-a.v,key,2,17.,z);
}
inline void awning(Brush& s,P a,P b,P out,double z,double depth,U key,C colour){
    double length=size(b-a);int n=max(3,int(length/.64));auto& p=s.p;
    auto point=[&](double x,double y,double h){return W(mixP(a,b,x)+out*y,h+z);};
    C light=s.wash(colour,a,z,.82),dark=s.wash(mix(colour,C(0x523b43),.47),b,z,.89);
    for(int i=0;i<n;i++){
        double u=i/double(n),v=(i+1.)/n;
        C face=(i%2==0)?light:mix(light,s.wash(foil,b,z),.382);
        V x=point(u,.0,.0),y=point(v,.0,.0),w=point(u,depth,-1.21),r=point(v,depth,-1.21);
        p.quad(x,y,r,w,face);
        p.quad(w,r,r-Y*.317,w-Y*.317,dark);
        p.pen(w,r,.63,light);
        p.taper(w,r,.441,.136,face);
        if(i==0||i+1==n)p.line(w,point(u,depth,-z+.037),.137,0x433537);
    }
}
inline void parkLot(Brush& s){
    // The low parcel between Liberty and the copper roof is still taking
    // cars. Brake red, warm roofs, an attendant on a step above the queue.
    Rect land{{-54.61,-133.37},82.11,23.79};
    if(!s.see(land.p,63.,1.))return;
    s.rect(land,-.139,s.wash(0x877a69,land.p,-.138));
    s.rect(land.grow(-2.23),-.081,s.wash(0x655d59,land.p,.0));
    constexpr double stripe[]={-92.84,-47.16,-38.48,-15.161};
    for(int j:{0,1}){
        double x0=stripe[j*2],x1=stripe[j*2+1];
        int n=int((x1-x0)/2.911);
        for(int l:{-1,1}){
            P axis=unit(P{-.178,l*1.});
            for(int i=0;i<n;i++){
                double x=mix(x0,x1,(i+.51)/n);
                P where{x,-133.23+l*6.41};
                P corner=where+E*1.381;
                s.line(corner-axis*2.731,corner+axis*2.67,-.056,.142,s.wash(0xddd2ac,where),.11);
                Dice d(427+j*37+i,l);
                if(d.chance(.176)||(!j&&l==1&&i==n-1))continue;
                carriage(s,where+N*d(-.21,.33),axis*d.sign(),hash(886+j,l,i),d.chance(.07)?1:0,-.01);
            }
        }
        chain(s,{x0,-122.746},{x1,-122.746},1.178,416+j);
    }
    P booth{-46.46,-124.67};
    hut(s,{booth,2.91,3.86},-.013,2.811,0x994f48,0xc5543b,935);
    s.p.line(W(booth+E*1.691,1.23),W(booth+E*6.12,1.23),.21,s.wash(0xe9d3a7,booth));
    for(int j=0;j<5;j++)s.line(booth+E*(1.91+j*.877),booth+E*(2.47+j*.877),1.266,.229,s.wash(0xb32c2f,booth));
    glance(s,booth+E*1.77,N,533,3,17.);
    archLamp(s,W({-65.1,-123.22}),-N,.827,2.);
    awning(s,{-82.41,-147.31},{-73.31,-147.31},N,5.54,2.81,63,0x425d57);
}
inline void footway(Brush& s,P a,P b,double width,U key,bool close){
    double l=size(b-a);P u=(b-a)/l,n=u.turn();
    if(!s.see((a+b)*.5,l*.581+9.7))return;
    int pieces=std::max(1,int(l/3.87));
    double z=-.021;
    for(int i=0;i<pieces;i++){
        P p=mixP(a,b,(i+.5)/pieces);
        if(!s.see(p,10.+width))continue;
        Rect r{p,l/pieces+.011,width,u};Dice d(key,i);
        C c=s.wash(mix(C(0xb59c84),C(0xd7bba2),d(.17,.689)),p,z);
        s.rect(r,z,c,.008);s.pen(r.j(),r.l(),z+.009,.517,C(0x665664,.63),.073);
        s.pen(r.l(),r.d(),z+.011,.769,s.wash(0xfceed7,p,.21,.81),.119);
        if(i%9==1&&close){
            P q=p-n*(width*.5-.36);
            archLamp(s,W(q,z),-n,1.064,double(i));
            s.line(q,q-s.light.reach*6.34,z+.051,.156,C(0x3d3143,.29),.037);
        }
        if(i%11==4)post(s,p-n*(width*.31),z+.054,key+i);
        if(i%13==5){
            P q=p+n*(width*.184);
            s.solid({q,1.692,.881,u},.071,1.261,0x564950,0x604c43,0x303343);
            s.line(q-u*.714,q+u*.71,1.267,.426,s.wash(0x574b41,q));
        }
    }
}
inline void serviceRamp(Brush& s){
    P gate{-65.5,-97.04};
    if(!s.see(gate,17.,.08))return;
    // Meet the loading court without a lip across the dropped kerb.
    auto pin=[&](double x,double y){
        double fall=smooth(1.3,6.09,y);
        return W(gate+P{x,-y},-.003-.066*fall);
    };
    auto pigment=[&](double x,double y){
        P p=gate+P{x,-y};
        return s.wash(mix(C(0xb49c89),C(0x928679),smooth(.0,6.04,y)),p);
    };
    for(int j=0;j<6;j++){
        double y=j*1.019,b=y+1.02;
        double a=4.11+smooth(1.3,6.1,y)*.87,d=4.11+smooth(1.3,6.1,b)*.87;
        s.p.quad(pin(-a,y),pin(a,y),pin(d,b),pin(-d,b),
            pigment(-a,y),pigment(a,y),pigment(d,b),pigment(-d,b),.286);
        for(int edge:{-1,1}){
            s.p.pen(pin(a*edge,y),pin(d*edge,b),.647,C(0x4f4245,.57),.382);
            for(int n=0;n<3;n++){
                double cx=edge*(1.512+.07*n);
                auto p=[&](double t){return pin(cx-.0743*t*t,t);};
                s.p.line(p(y),p(b),.278,C(0x453542,.124),.412);
            }
        }
        if(j%3==1)s.p.pen(pin(-a,y),pin(a,y),.57,C(0x51434a,.61),.395);
    }
}
inline void sidewalks(Brush& s){
    footway(s,{-97.11,-100.08},{115.32,-100.08},6.07,713,true);
    footway(s,{115.13,117.11},{-96.97,117.11},4.23,918,true);
    footway(s,{-98.82,115.23},{-98.82,-97.86},3.59,571,true);
    footway(s,{117.26,-97.05},{117.26,115.43},4.48,714,true);
    footway(s,{-98.69,-120.1},{-12.88,-120.1},6.23,412,true);
    footway(s,{-96.84,-218.51},{-96.84,-117.31},6.68,641,true);
    footway(s,{-98.51,-571.},{-98.51,-226.26},4.216,936,true);
    footway(s,{-98.51,137.},{-98.51,632.},4.216,933,true);
    footway(s,{-98.76,136.746},{117.16,136.746},5.11,913,true);
    serviceRamp(s);parkLot(s);
    for(int j=0;j<13;j++){
        double y=-143.31-30.44*j;
        if(std::abs(y+225.)<6.||std::abs(y+313.)<6.)continue;
        P a{-96.55,y};
        if(!s.see(a,21.))continue;
        tree(s,a,.04,7.11+2.7*nrand(734,j),2.69+1.09*nrand(j,27),j+726,.729);
    }
    for(int j=0;j<7;j++){
        P c{-89.38+j*11.52,-120.023};
        if(j==4)continue;
        s.solid({c,2.46,2.49},-.014,.187,0x4b4841,0x766251,0x51424a);
        tree(s,c,.19,6.23+1.85*nrand(j,83),2.94,712+j,.68);
    }
    for(int j=0;j<9;j++){
        P c{-92.31+j*24.68,136.57};
        if(j==4)continue;
        tree(s,c,.03,6.74+3.16*nrand(8,j),3.77,563+j,.719);
    }
    vendor(s,{-87.45,-120.01},E,.026,351,true);
    vendor(s,{-98.91,-75.19},-N,.026,461,false);
    vendor(s,{117.463,-16.1},N,.026,535,false);
    for(int k=0;k<11;k++){
        P c=k<6?P{-98.621,-84.+k*31.61}:P{-78.5+(k-6)*37.15,-99.421};
        if(!s.see(c,27.))continue;
        int n=k==1||k==3?17:k<5?8:12;
        for(int i=0;i<n;i++){
            U key=hash(k,i,173);Dice r(key);
            P p=c+(k<6?P{r(-1.13,1.061),r(-5.87,5.91)}:P{r(-5.67,5.83),r(-1.661,1.44)});
            P heading=(k<6?N:E)*r.sign();
            glance(s,p,heading,key,i==3?4:i%8==1?1:0,r(17.,30.));
        }
    }
    for(int j=0;j<51;j++){
        U key=hash(j,3877);Dice r(key);
        P c={r(-96.6,-15.82),r(-121.77,-117.96)};
        glance(s,c,E*r.sign(),key,j%11==0?1:0,r(21.,38.));
    }
    for(int j=0;j<87;j++){
        U key=hash(j,7742);Dice r(key);
        P c={r(-99.37,-96.71),r(-443.52,-138.31)};
        if(std::abs(c.y+229.)<8.46||std::abs(c.y+316.)<8.71||std::abs(c.y+396.)<7.9)continue;
        glance(s,c,N*r.sign(),key,j%9==7?2:0,r(16.,46.));
    }
}
}
