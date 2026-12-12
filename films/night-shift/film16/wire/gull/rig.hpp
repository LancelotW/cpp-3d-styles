#pragma once
#include "brush.hpp"

namespace wire::gull {
// A wing is ruled by its spar. The whole drawing from the broken primary
// tips to the small coverts shares this airfoil, so that a hatch laid on
// the upper arm stays on it right through a rolling power stroke.
struct WingRig {
    const Actor& a;
    int side;
    double t,w,phase,recovery;
    struct Section {V o,x,y;};
    static constexpr int length=820, step=2, size=length/step+1;
    Section spar[size];
    explicit WingRig(const Actor& actor,int s):
      a(actor),side(s),t(a.t),w(a.beat.w),phase(a.beat.phase+.032*s*std::sin(3.1*t+.16)),
      recovery(.5-.5*std::cos(phase-.37)){
        // The humerus starts the stroke. The wrist follows, then the long
        // flexible hand. During the recovery the arm draws back and the
        // primaries turn into the apparent wind. Integrating the tangent
        // keeps the scale of the skeleton fixed through the whole gesture.
        V v{0,19,0},last{};
        double drift= .038*std::sin(3.87*t+.12*s)+.029*std::sin(7.14*t+.44*s);
        double lift= .052*std::sin(1.38*t+.9*s)+.022*std::sin(5.03*t+.12*s);
        double balance= .045*std::sin(t*1.82+1.3)+.022*std::sin(4.26*t+.41);
        double bank=std::clamp(a.bank,-.92,.92);
        double lean=.13*pulse(79.67,80.4,80.83,81.67,t);
        for(int i=0;i<size;++i){
            double z=i*step,span=z/752.;
            double arm=smooth(116,246,z),hand=smooth(289,424,z),flag=smooth(415,739,z);
            double wake= .048*std::sin(7.7*t-5*span+.8*s)
                        +.029*std::sin(3.13*t-3.1*span+.64);
            double attitude=.166+.021*arm-.394*hand+.144*flag+.109*smooth(631,759,z);
            attitude+= .064*std::sin(2.38*t+.35*s-1.4*span)
                      +drift*(1.-hand)+lift*hand+flag*wake;
            attitude+= s*(balance-.06*bank+lean)*(.46+.54*hand);
            double root=smooth(15,78,z);
            double lag=phase-.29*arm-.44*hand-.41*flag;
            double swing=-(.72+.21*arm+.16*hand)*std::sin(lag)
                        +.075*.8*std::cos(2*lag-.92)-.15*hand*recovery;
            double angle=root*(attitude*(1-.60*w)+w*swing);
            double fold=w*std::pow(recovery,1.23);
            double sweep=root*((-.335+.532*arm-.697*hand+.18*flag)*fold
                - .053*hand*std::sin(t*1.91-span+.22*s) - (.046+.07*s*bank)*hand
                +.042*std::sin(2.76*t+.36*s)*arm);
            double twist= .019-.093*hand-.046*flag+.03*std::sin(4.18*t-3*span+.12*s)
                          +.017*s*bank+root*w*(.052+.13*arm+.298*hand)*(-std::cos(lag-.21))
                          +.066*std::sin(2.83*t-1.08*s)*flag;
            double ca=std::cos(angle),sa=std::sin(angle),cg=std::cos(sweep),sg=std::sin(sweep);
            V tangent{sg*ca,sa,cg*ca};
            if(i)v+=(last+tangent)*(.5*step);
            last=tangent;
            V u{0,ca,-sa};
            V chord=X*std::cos(twist)+u*std::sin(twist);
            V up=u*std::cos(twist)-X*std::sin(twist);
            auto world=[&](V p){return a.spine.dir({p.x*.001,p.y*.001,s*p.z*.001});};
            spar[i]={a.spine.p+world(v),world(chord),world(up)};
        }
    }
    V place(double x,double y,double z)const{
        double q=z/step;
        int k=std::clamp(int(q),0,size-2);
        auto l=spar[k],r=spar[k+1];
        return mix(l.o+l.x*x+l.y*y,r.o+r.x*x+r.y*y,q-k);
    }
    // The curves bound the vanes. The first sixteen run from shoulder
    // and elbow back along the secondaries. The remaining ten turn under
    // the wrist into the long, sickle-shaped primaries. Orthographic X/Z
    // measurements were drawn in the gliding, unloaded position.
    struct Guide {double a,b,c,d,e,f,g,h;};
    static constexpr Guide sticks[]{
        {78,22, 9,15, -113,9, -160,14},
        {88,43, 12,37, -118,25, -169,29},
        {88,63, 8,58, -124,43, -179,46},
        {83,82, 7,79, -125,62, -184,65},
        {75,102, 3,101, -128,83, -188,84},
        {67,122, -5,123, -130,105, -192,105},
        {61,142, -9,144, -131,126, -194,127},
        {57,162, -13,166, -135,148, -194,149},
        {56,182, -12,186, -135,172, -193,172},
        {58,203, -9,210, -131,193, -190,195},
        {63,225, -6,233, -127,217, -185,218},
        {70,247, 4,255, -116,241, -177,242},
        {78,269, 11,278, -106,266, -168,266},
        {87,291, 24,303, -91,291, -155,291},
        {96,312, 34,325, -79,319, -141,315},
        {103,332, 45,347, -64,341, -125,337},
        {108,350, 57,368, -52,362, -109,360},
        {111,366, 67,386, -41,387, -95,388},
        {112,381, 72,410, -34,415, -88,425},
        {112,396, 76,434, -34,456, -93,470},
        {110,410, 77,454, -38,492, -112,522},
        {108,424, 80,477, -47,547, -139,579},
        {105,437, 83,500, -60,592, -166,630},
        {102,449, 87,519, -71,640, -194,675},
        {98,461, 89,546, -96,686, -213,712},
        {94,473, 89,569, -101,715, -224,741},
        {90,484, 71,596, -85,733, -215,761}
    };
    static constexpr int count=int(std::size(sticks))-1, primaries=16;
    static V ray(int i,double u) {
        const Guide&g=sticks[std::clamp(i,0,count)];
        return {curve(g.a,g.c,g.e,g.g,u),0,curve(g.b,g.d,g.f,g.h,u)};
    }
    // Smooth the common boundary without replacing the cuts in the tips.
    V rest(double s,double u)const{
        int i=std::clamp(int(s),0,count-1);
        double v=s-i;
        V p=ray(i,u),q=ray(i+1,u),d=q-p;
        V a=i>0?(q-ray(i-1,u))*.5:d;
        V b=i<count-1?(ray(i+2,u)-p)*.5:d;
        return mix(p,q,v)+v*(1.-v)*(((a-d)*(1.-v))-(b-d)*v);
    }
    static double terminal(int j,double frac,double u){
        double primary=smooth(15.,25.,j);
        double d=.031+.009*std::sin(j*3.89)+primary*(.062+.026*(1.-frac));
        double f=sat((u-1.+d)/d);
        double k=std::sqrt(sat(1-std::pow(f,2.17-primary*.54)));
        return mix(.44+.10*primary,frac,k);
    }
    // span is continuous across the entire arm. u is chord fraction
    // along that particular feather, zero being at the leading edge.
    V sheet(double span,double u,int face,double raise=0)const{
        V q=rest(span,u);
        double z=q.z;
        double hand=smooth(305,573,z),outer=smooth(510,743,z);
        double taper=std::sqrt(sat((count-span)*.71));
        double root=smooth(14,93,z);
        double thickness=(.54+.46*root)*(27.-10*smooth(39,321,z)-10.5*hand-4.3*outer)*taper;
        double camber=-7.4*(1.-root)+(.65+.35*root)*(16.-5*smooth(210,457,z)-7.5*outer)*std::sin(pi*u)
                     -(14.-9*hand)*u;
        double thick=(1.50*std::sqrt(std::max(0.,std::sin(pi*u)))*std::pow(sat(1-u),1.47))*thickness;
        double cut=(span-std::floor(span));
        double flute=.98*std::sin(pi*cut)*smooth(.29,.62,u)*(.78+.37*hand);
        double vane=face*(thick+flute+.28*smooth(.13,.57,u)*taper+raise);
        // A very small differential in tip deflection. Most of the time
        // they part by less than the width of a pencil stroke.
        double curl= (1.63+3.5*w)*std::sin(3.17*span+7*t+.43*side)*smooth(.79,1,u)*(.4+.62*hand);
        double handroll=w*(.5-.5*std::cos(phase-.51))*smooth(19,25,span)*smooth(.63,1,u);
        q.x-=9.8*handroll*(1-std::cos(2*pi*cut))*.5;
        return place(q.x,camber+vane+curl+handroll*(7*std::sin(2*pi*cut)+9.),z);
    }
    V point(int j,double fraction,double u,int face,double raise=0)const{
        return sheet(j+terminal(j,fraction,u),u,face,raise);
    }
};
}
