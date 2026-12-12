#pragma once
namespace cranes { namespace relief {
// The white tail is uncovered as the dark secondaries lift away.
// Its vanes spread to brake the fall, and lie close together in a glide.
inline void rectrices(Ctx c,const Pose&p){
    if(p.wingOpen<=.04)return;
    double g=sm(.04,.71,p.wingOpen),f=(.60+.40*(1.-p.flight))*g;
    double response=.31*std::sin(p.fan*3.7)+.16*std::sin(p.fan*7.9);
    Dice r(85634);
    for(int i=0;i<13;i++){
        double v=i/12.,u=2*v-1.,lift=(1.-p.flight)*(1.-lim(p.airborne))*4.1;
        double w=r(9.8,14.7);
        Pt a={-56.+5*u,16.-10.*u},z={-104.-g*(119.-47.*u*u+r(-5.,5.)),5.+u*43*f};
        z.y+=g*(3.8*response+6.55*p.flex+lift+4.3*std::sin(p.fan*5.6+i*.62));
        Pt b=lerp(a,z,.47)+Pt{-12.,-20.+11*u};
        Quill q(a,b,z,w,.42);
        Ink tint=blend(0xa2b5b8,0xfffae7,r(.07,.31)+.68*(1-v));
        q.cut(c,tint,0x496d7f,155+i*481,15,.96);
        brush(c,q.edge(.28,-.12),q.edge(.74,-.49),q.tip,r(.8,2.3),0xfff2cc,.75);
    }
}
inline void flank(Ctx c,const Pose&p){
    if(p.wingOpen<.15)return;
    double g=sm(.15,.82,p.wingOpen);
    Dice r(97221);
    // Brushed layers over the thin end of the tail. No continuous ink
    // contour here, just the rhythm where one barb lies over another.
    for(int i=0;i<22;i++){
        double u=i/21.,s=std::sin(pi*u);
        double v=r(-.3,.6);
        Pt a={91.-18*u,-47.+52.*u};
        Pt z={-136.-83.*s+59.*u+r(-9.,6.),-33.+87.*u+g*(6*p.flex+3*s)};
        Pt b={-43.-33*s,46.*u-91.+u*69.};
        z=lerp({3,3},z,g);b=lerp({26,-38},b,g);
        Quill q(a,b,z,r(8.7,16.7)*g,.42+r(-.15,.13));
        Ink plate=blend(0xb3c8c9,0xfff9ea,lim(.96-.59*std::pow(u,3)+.15*v));
        q.cut(c,plate,0x657f85,71+i*511,12,.63);
    }
    fill(c,0xfffbe9,g);M(c,103,-49);C(c,122,-48,113,-9,73,18);
    Q(c,8,45,-69,10);Q(c,-146,-23,-184,1);Q(c,-91,-59,-14,-64);
    Q(c,51,-78,103,-49);solid(c);
    for(int j=0;j<77;++j){
        double u=r(.08,.91),v=r(.04,.92),q=r(.045,.25);
        Pt a={123,-63+43*v},b={73,78*v-80},d={-47,147*v-79},e={-157,37*v-35};
        auto p0=bez(a,b,d,e,u),p1=bez(a,b,d,e,u+q*.5),p2=bez(a,b,d,e,u+q);
        brush(c,p0,p1*2.-(p0+p2)*.5+Pt{-1,1.55},p2,r(.63,2.75),j%3?0x668691:0xfff3d7,r(.15,.55)*g);
    }
}
inline void shoulder(Ctx c,const Pose&p){
    if(p.wingOpen<=.28)return;
    double g=sm(.28,.9,p.wingOpen),toward=sm(-.8,.66,p.beat);
    Dice r(9317);Pt high=lerp({74,-68},{69,-41},toward);
    // The flight muscles at the hinge twist forward on a downbeat.
    for(int j=0;j<17;j++){
        double u=j/16.;
        Pt a=high+Pt{23*u,35*u},b={12.-31.*u,-53.+85*u-26*p.flex},
            z={-79.+113*u,-1.+30.*u+55*toward-8.8*p.flex};
        z=lerp(a,z,g);b=lerp(a,b,g);
        Quill q(a,b,z,r(7.2,17.2)*g,.44);
        Ink hue=blend(0xc6d6d2,0xfffaea,r(.50,.96));
        q.cut(c,hue,0x557684,1213+67*j,7,.81);
    }
    // A wash of light hides the joins in the lesser coverts.
    fill(c,0xfff9e8,g);
    M(c,85,-82);Q(c,64,-73,12,-73);
    C(c,{-23,-76},{-39.,-42.+10*toward},{-38.,-27.+22*toward});
    C(c,{-9.,-38.+18*toward},{29.,7.+39*toward},{61.,-5.+28*toward});
    Q(c,{102.,-8.+8*toward},{98.,-58.});Q(c,92,-76,85,-82);solid(c);
    for(int j=0;j<49;j++){
        double u=r(0,1),v=r(0,1);Pt a={83.-29*u,-61.+27*v},
            z={-27.+63*u,-9.+29.*v-4*g*p.flex-9*u+24*toward};
        brush(c,a,lerp(a,z,.57)+Pt{r(-12,10),r(-10,6)},z,r(.5,2.3),j%4?0x67888f:0xffe7b2,g*r(.17,.57));
    }
}
} }
