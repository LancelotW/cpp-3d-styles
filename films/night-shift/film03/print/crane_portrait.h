#pragma once
// The vermilion block. The eye is a nest of small cuts, so a 5x portrait
// can hold on the change of light as the nictitating lid slips across.
namespace cranes { namespace relief {
inline void craneEye(Ctx c,double eyelid,double yaw=0){
    double o=lim(eyelid);
    fill(c,0x0b1520);M(c,-1.8,-1.3);Q(c,3,-11,12.7,-7.45);
    Q(c,15.4,-5.9,18,-4.9);Q(c,9.5,3.3,-1.8,-1.3);solid(c);
    // Lids clip the globe. The painted flesh carries a sepia rim.
    push(c);
    M(c,-.2,-1.75);Q(c,4.6,-2.2-10.2*o,15.7,-4.8);Q(c,10,-3.7+10.35*o,-.2,-1.75);CGContextClip(c);
    fill(c,0x512f27);dot(c,7.7,-3.45,4.5,4.62);
    fill(c,0xd68539);dot(c,7.6,-3.35,4.04,4.16);
    Dice r(336);for(int j=0;j<37;++j){
        double a=r(0,2*pi);auto k=unitAngle(a);Pt h={7.6,-3.35};
        fill(c,j&1?0xefbd66:0x7e4029,r(.45,1.));slash(c,h+k*r(2.55,3.54),h+k*r(3.72,4.04),r(.08,.5));solid(c);
    }
    fill(c,0x111a20);dot(c,7.8,-3.39,3.1,3.19);
    fill(c,0x070e15);dot(c,8.05,-3.15,2.77,2.54);
    fill(c,0x829691,.54);oval(c,{7.12,-4.94},1.98,.69,-.27);
    fill(c,0xffefc9);oval(c,{8.9,-4.91},.78,.64,-.32);
    fill(c,0xf7ffff,.66);dot(c,10.01,-4.79,.245,.255);
    fill(c,0xa3b5a7,.42);dot(c,6.7,-1.82,.35,.43);
    pop(c);
    brush(c,{-2,-1.05},{5.2,-3.4-10.0*o},{16.5,-4.98},1.42,0xb29669,.83);
    brush(c,{-.14,-1.55},{8.35,-2+9.18*o},{17.91,-5.47},1.06,0x9a927a,.62);
    brush(c,{.5,-6.54},{6,-12.68},{13,-8.78},.7,0x536766,.73);
    brush(c,{-1.,-1.24},{3,5.13},{10.92,3.22},.75,0x364f59);
    brush(c,{5.35,-8.51},{8.47,-9.95},{11.55,-8.52},.6,0xccad6a,.9);
    for(int j=0;j<11;++j){
        double a=r(.68,2.6);Pt h={7.6,-3.35},k=unitAngle(a);
        brush(c,h+k*5.6,h+k*6.28+Pt{-.35,-.3},h+k*r(6.4,7.7)+Pt{-.56,-.28},r(.2,.42),0x866f50,.75);
    }
}
inline void craneCap(Ctx c){
    M(c,-26.7,-10.5);C(c,-25.6,-20.4,-13.8,-28.1,1,-27.45);
    Q(c,13.6,-27.86,21.4,-21.45);Q(c,26.63,-17.5,28.4,-12.4);
    C(c,17,-17,10,-17.84,-.15,-15.1);Q(c,-15.73,-10.97,-26.7,-10.5);
    tone(c,0xda321c,0x9e1f17,-25,-11);
    // Each fleck on the bare crown is cut along the line of the skull.
    Dice r(86542);
    for(int k=0;k<470;++k){
        double x=r(-1,1),u=x*x,v=r(.03,1);
        double px=x*26+.13,py=-27.55+9.66*u-1.23*x+std::pow(u,3)*4.57;
        double base=-15.49+2.64*u-1.8*x-.74*std::sin(x*3.8);
        double y=mix(py,base,v),X=px+r(-.23,.23); double len=r(.28,1.24),w=r(.19,.93);
        Pt a={X,y},n={len*.48+len*.24*x,-len*.86+len*.32*x};
        fill(c,(k%7<3)?0x852211:((k%6==3)?0xf68b3e:0xe74a1b),r(.22,.82));
        nick(c,a-n*.65,a+Pt{w*.51,.1},a+n,w);solid(c);
    }
    fill(c,0xfd8c51,.59);stripe(c,{-22,-18.85},{-14,-27.1},{-4.7,-26.97},{10.73,-26.46},.63);solid(c);
    for(int j=0;j<25;j++){
        double x=r(-25,27),y=-15.49+2.64*sq(x/26)-1.8*x/26-.74*std::sin(x/26*3.8);
        brush(c,{x-1,y+.95},{x+.62,y-1.8},{x+2.56,y-2.77},r(.5,1.17),j%2?0x692317:0xb42111,.8);
    }
}
inline void beak(Ctx c,const Pose&p){
    Dice r(9491);
    if(p.gape>.006){
        fill(c,0x51281c);M(c,15,5);L(c,65,5);L(c,59,7+36*p.gape);Q(c,35,11+22*p.gape,15,5);solid(c);
        brush(c,{21,8},{40,6+16*p.gape},{71,7+32*p.gape},2.2,0xe0854c,.92);
    }
    push(c);shift(c,17.8,6.65);CGContextRotateCTM(c,p.gape);shift(c,-17.8,-6.65);
    M(c,18,5.3);Q(c,68,7.9,130,4.2);C(c,121.5,7.1,82,11.76,52,13.6);
    Q(c,37,14.38,29,11.72);Q(c,22.81,9.6,18,5.3);
    tone(c,0x28313a,0xb09669,5.45,14.5);
    brush(c,{23,7.7},{42,16.5},{102,8.1},1.45,0x594b35,.76);
    brush(c,{26,8.41},{43,13.36},{101,8.79},1.14,0xffd794,.65);
    for(int i=0;i<26;i++){double x=r(29,71),y=r(8.3,11.4)-.02*(x-37);
        brush(c,{x,y},{x+5,y+r(-.3,.35)},{x+r(6,24),y-r(.21,1.1)},r(.12,.55),i%3?0xe6c786:0x32474a,r(.2,.7));}
    pop(c);
    // Upper plate, ridge, tiny nail, striations and breathing slit.
    M(c,22,-10.83);Q(c,33,-11.6,47,-8.95);Q(c,86,-2.31,125,2.17);
    Q(c,130,2.9,131.2,4.18);Q(c,115,5.84,93.4,6.48);Q(c,57,8.17,31,7.54);
    Q(c,24.36,7.1,17.1,5.86);Q(c,25.1,3.82,27.89,.07);Q(c,27.2,-7.72,22,-10.83);
    tone(c,0xe5d3a4,0x7c8c7a,-9.9,7.48);
    fill(c,0xeadaaa,.6);M(c,29,-9.7);Q(c,34,-10.3,41,-9.47);Q(c,77,-4,112,1.2);
    Q(c,62,-4.04,49,-5.44);Q(c,36,-7.03,29,-9.7);solid(c);
    brush(c,{24.53,-10.65},{42,-11.59},{121,1.91},1.73,0xfbebb7,.88);
    brush(c,{23.66,5.71},{38,5.1},{114,4.47},1.56,0x536353,.95);
    brush(c,{32.74,-1.97},{38.57,-6.41},{57.7,-3.1},3.7,0x5e654d);
    brush(c,{34.45,-1.95},{42.4,-5.29},{53.7,-3.41},2.39,0x27302b);
    brush(c,{34.2,-.84},{46,-3.8},{61,-2.2},.89,0xffecad,.99);
    brush(c,{23.6,5.61},{45.75,.32},{78.14,.43},.95,0x697254,.77);
    brush(c,{18,6},{41,9.56},{130.8,4.19},1.6,0x151f21);
    brush(c,{78,6.7},{113,4.77},{131,4.18},.86,0x233632,.92);
    brush(c,{18.6,6.6},{26,8.61},{42,9.66},1.43,0xa27c53,.87);
    for(int j=0;j<105;++j){
        double x=r(28,120),q=(x-27)/104.,y=mix(-8.7+11.9*q,6.99-2.55*q,r(.01,.97)),d=r(.9,16)*(1-q);
        Pt a={x,y};Pt z=lerp(a,{133,4.4},d/(133-x));
        brush(c,a,lerp(a,z,.47)+Pt{r(-.1,.1),r(-.24,.2)},z,r(.14,.55),j%3?0x596751:0xffecb6,r(.18,.63));
    }
    for(int i=0;i<18;++i){double x=r(26.4,34),y=r(-9,6);
        brush(c,{x-2.6,y},{x-.74,y+.77},{x+r(.1,2.6),y+r(.12,1.4)},r(.26,.7),i%3?0x485342:0xb4b594,.79);}
}
inline void forwardBill(Ctx c,double vis,double z){
    double x=24.38*vis;
    Pt tip={130.5*vis,4.+27.7*z},ridge={x,-9.12},a={x-10.36*z,2.78},b={x+10.01*z,1.86};
    M(c,a);Q(c,{x-7.41,-7.77},ridge);Q(c,{x+6.71,-8.27},b);Q(c,lerp(b,tip,.52)+Pt{.45,1.87},tip);
    Q(c,lerp(a,tip,.36)+Pt{-2.1,1.22},a);tone(c,0xe0daba,0x6b7866,-8,24);
    fill(c,0x5b695d,.9);M(c,a);Q(c,{x-7.41,-7.77},ridge);Q(c,lerp(ridge,tip,.53)+Pt{-2.44,-.72},tip);Q(c,lerp(a,tip,.36)+Pt{-2.1,1.22},a);solid(c);
    brush(c,ridge,lerp(ridge,tip,.56)+Pt{.7,.93},tip,2.42,0xffeabd,.94);
    brush(c,b,lerp(b,tip,.61)+Pt{.82,2.14},tip,1.27,0x35463f,.88);
    brush(c,a,lerp(a,tip,.49)+Pt{-.91,1.75},tip,1.36,0x121f25,.9);
    for(int sign:{-1,1}){
        Pt k={x+sign*5.36,-2.45};
        brush(c,k,lerp(k,tip,.078)+Pt{sign*.71,.24},lerp(k,tip,.19),1.98,0x263831,.94);
    }
    Dice r(16356);for(int k=0;k<32;k++){
        Pt root={x+r(-7,7),r(-3,3)};
        brush(c,root,lerp(root,tip,.3)+Pt{r(-.36,.29),.02},lerp(root,tip,r(.35,.95)),r(.23,.68),k%2?0xffdf9b:0x374437,r(.27,.65));
    }
}
inline void face(Ctx c,const Pose&p){
    push(c);shift(c,p.head.x,p.head.y);CGContextRotateCTM(c,p.billAngle*(p.look>=0?1:-1));
    double vis=std::abs(p.look),yaw=1-vis;
    double foreshortening=std::sqrt(std::max(0.,1.-vis*vis));
    scale(c,p.look>=0?1:-1,1);
    // Dense triangular facial feathers merge into the black throat.
    M(c,-28.2,5.94);C(c,-32.3,-17,-6.8,-29.5,14,-21.7);
    Q(c,27.68,-17.43,30.8-5*yaw,-5.22);Q(c,37.-8*yaw,4.5,35.-11*yaw,9.86);
    C(c,26.5,10.77,18.8,18.35,10.06,21.87);
    Q(c,-3,26.7,-16.4,22.3);Q(c,-26.5,18,-28.2,5.94);
    tone(c,0x172532,0x101b26,-14,15);
    Nape shaft(p);
    Pt seam=turn(shaft.at(.902,p.look>=0?-.72:.57)-p.head,-p.billAngle*(p.look>=0?1:-1));
    seam.x*=p.look>=0?1.:-1.;seam.x=lim(seam.x,-48.,-16.);seam.y=lim(seam.y,-14.,40.);
    Pt endpoint=lerp({-27.,19.},seam,.93);
    fill(c,0xfffae8);M(c,-1.3,-21.62);C(c,{-24,-25.4},{-31.2,-6.1},lerp({-32.55,7.81},endpoint,.47));
    Q(c,lerp({-36.,11.},endpoint,.67),endpoint);
    C(c,lerp({-12.58,8.7},endpoint,.47),{-15,1.1},{-3.84,-8.62});Q(c,1.1,-13.6,11.3,-17.76);solid(c);
    Dice r(668);
    for(int k=0;k<116;++k){
        double u=r(0,1),v=r(0,1);
        Pt a=lerp(Pt{-4,-15},Pt{-26,-10},u),b=lerp(Pt{-21,-4},Pt{-33,-.88},u),d=lerp(lerp(Pt{-15.5,8.1},endpoint,.36),endpoint,u);
        Pt z=quad(a,b,d,v),e=quad(a,b,d,std::min(1.19,v+.11+r(.01,.29)));
        brush(c,z,lerp(z,e,.62)+Pt{-.88,.2},e,r(.5,1.39),u<.17?0xf2eddc:(k%4==0?0x769399:0xfbf9e6),r(.32,.95));
    }
    // Dry cuts along cheek and throat, arranged as three feather groups.
    for(int k=0;k<212;++k){
        double u=r(0,1),v=r(0,1),d=r(.13,.4);
        Pt a={21.5+u*5,-9.5+u*19.7},b={r(-7,4),-16.8+u*37.8},z={-18.1+u*5,6.1+u*15.3};
        Pt start=quad(a,b,z,v),end=quad(a,b,z,std::min(1.05,v+d));
        brush(c,start,lerp(start,end,.49)+Pt{r(-.67,.31),-.79},end,r(.28,1.26),k%3?0x455768:0x060f16,r(.18,.68));
    }
    if(yaw>.002){
        fill(c,0x142230,sm(.002,.62,yaw));
        M(c,-27,-2);C(c,-21,-23,17,-25,26,-4);Q(c,28,19,13,21.3);
        C(c,8,25,-7,24,-15.4,21.3);Q(c,-27,16,-27,-2);solid(c);
        fill(c,0x51696f,.44*sm(.03,.72,yaw));
        for(int j=0;j<76;j++){
            Pt a={r(-23.,23.),r(-12.,6.)},z={a.x*.64,a.y+r(8.,16.)};
            nick(c,a,lerp(a,z,.45)+Pt{.04*a.x,.12},z,r(.19,.84));
        }solid(c);
    }
    craneCap(c);
    double sight=foreshortening;
    push(c);shift(c,-7.55+7.55*vis-19.8*sight,0);shift(c,7.55,0);scale(c,1-.49*yaw,1);shift(c,-7.55,0);
    craneEye(c,p.eyes);pop(c);
    if(vis<.55){
        double threshold=sm(.55,.21,vis);
        push(c);shift(c,7.55*vis+19.8*sight,0);scale(c,-.51*threshold,1);shift(c,-7.55,0);
        craneEye(c,p.eyes);pop(c);
    }
    push(c);
    // A single mandible pair rotates through the foreshortened front view.
    // Even facing the lens the bill retains the transverse width of its base.
    if(vis<.42)forwardBill(c,vis,sight);
    else {
        CGContextConcatCTM(c,CGAffineTransformMake(vis,.249*sight,-.77*sight,1.,0.,-2.1*sight));
        beak(c,p);
    }
    pop(c);
    pop(c);
}
} }
