#pragma once
// A single broken reed. It first touches the left bill as the bird
// bows, hovers questioningly, then clears the lake on the upward toss.
namespace cranes { namespace relief {
inline Pt holdReed(const Pose& p){return p.world(p.skull({128,5.62+42*p.gape}));}
inline void reed(Ctx c,double frame){
    double t=frame/24.,pick=2.15,letgo=5.785;
    Pt stalk=holdReed(invite(lim(t,pick,letgo),0));
    double angle=-.063+(-.69+.083*lilt(t*1.7))*sm(2.52,3.56,t);
    angle+=.139*sm(4.26,4.86,t)+.041*std::sin(7*t)*sm(pick,3.4,t);
    angle-=.48*through(t,4.14,4.57,5.14,5.58);
    double curl=sm(2.6,3.7,t)*(1-sm(5.3,6.12,t));
    constexpr double taken=6.39,released=7.43;
    if(t>letgo){
        Pt h=holdReed(invite(taken,1));
        double f=span(t,letgo,taken);
        // The stem turns over once. The answering bird catches it close
        // to the seed head, so the long end now points the opposite way.
        double alpha0=-.614+.083*lilt(letgo*1.7)+.041*std::sin(7.*letgo);
        angle=mix(alpha0,2.89,f);
        stalk=lerp(stalk,h,f)+Pt{11.,-67.}*(4*f*(1-f));
        if(t>taken){
            double u=lim(t,taken,released);
            stalk=holdReed(invite(u,1));
            angle=2.89+.27*sm(6.39,6.88,u)+.114*std::sin(6.4*(u-taken));
        }
        if(t>released){
            double fall=t-released;
            stalk.x+=43*fall-15*fall*fall;
            stalk.y+=49*fall+482*fall*fall;
            angle+=2.9*fall+.17*std::sin(4*fall);
            if(stalk.y>1040)return;
        }
    }
    push(c);clip(c,-1000,-1000,4400,1929);shift(c,stalk.x,stalk.y);CGContextRotateCTM(c,angle);
    Dice r(93131);
    Pt a={-87.,3.1},b={-29,-5.9},d={35,2.1},e={121.,-17.-8*curl};
    auto stem=[&](double x){return bez(a,b,d,e,x);};
    fill(c,0x623d21);stripe(c,a,b,d,e,3.95);solid(c);
    fill(c,0xffcc72);stripe(c,a+Pt{0,-.87},b+Pt{0,-.7},d+Pt{0,-.55},e,2.1);solid(c);
    for(int i=0;i<3;++i){
        Pt k=stem(.07+.15*i);
        brush(c,k+Pt{0,-1.65},k+Pt{-.12,1.2},k+Pt{.81,1.82},1.2,0x704120);
        for(int j=0;j<3;j++)brush(c,k,k+Pt{r(4,13),r(-5,2)},k+Pt{r(15,26),r(-8,4)},r(.64,1.67),j%2?0xffd58e:0x855023);
    }
    for(int i=0;i<21;i++){
        double v=.56+.40*i/20.,u=(i%2)?1.:-1.;
        double scale=(1.24-v)*1.38;
        Pt x=stem(v),h=x+Pt{r(20,44)*scale,u*r(11,34)*scale},z=x+Pt{r(47,78)*scale,r(-11,8)+u*r(15,31)*scale};
        brush(c,x,h,z,4.2*scale,0x815126,.96);
        for(int j=0;j<4;j++){
            Pt w=quad(x,h,z,.2+.14*j),m=w+Pt{r(5,17)*scale,u*r(1.9,10)*scale};
            Pt l=lerp(m,z,.86)+Pt{r(-3.24,7.),u*r(2.2,9.3)};
            brush(c,w,m,l,r(3.1,7.88)*scale,j%3?0xc2873b:0x87502a);
            brush(c,w+Pt{0,-.85},m+Pt{0,-1},l+Pt{1,-1.04},r(1.37,3.76)*scale,0xffdd8e);
        }
    }
    pop(c);
}
} }
