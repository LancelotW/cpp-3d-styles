#pragma once
#include "cue.hpp"
namespace dog {
namespace action {
constexpr double pi=3.14159265358979323846,tau=2*pi;
inline double clamp(double x,double a=0,double b=1){return std::max(a,std::min(b,x));}
inline double ease(double a,double b,double t){double z=clamp((t-a)/(b-a));return z*z*(3-2*z);}
inline double arc(double t,double a,double b,double c,double d){return ease(a,b,t)*(1.-ease(c,d,t));}
inline double frac(double x){return x-std::floor(x);}
inline double mix(double a,double b,double u){return a+(b-a)*u;}
inline P mix(P a,P b,double u){return a+(b-a)*u;}
inline P unit(double rad){return {std::cos(rad),std::sin(rad)};}
inline double angle(P v){return std::atan2(v.y,v.x);}
inline double sq(double x){return x*x;}
inline double dot(P a,P b){return a.x*b.x+a.y*b.y;}
inline P cubic(P a,P b,P d,P e,double t){
    double f=1.-t;return a*(f*f*f)+b*(3*f*f*t)+d*(3*f*t*t)+e*(t*t*t);
}
inline double cardinal(double a,double b,double ma,double mb,double u){
    double v=1.-u;return b*u*u*(3.-2*u)+a*v*v*(1.+2*u)+u*v*(v*ma-u*mb);
}
// Nonuniform periodic hermite rails. Derivative at the support keys is
// exactly minus the stride length in x and zero in y.
struct Key {double f,x,y,direction,foot;bool bearing=false;};
struct Sample {P paw;double direction,foot,load;bool contact;};
template<size_t N>inline Sample rail(const Key (&k)[N],double f,double travel){
    f=frac(f);int n=(int)N,j=n-1;
    for(int i=0;i<n;++i)if(f>=k[i].f)j=i;
    auto a=k[(j+n-1)%n],b=k[j],c=k[(j+1)%n],d=k[(j+2)%n];
    if(a.f>=b.f)a.f-=1;
    if(c.f<=b.f)c.f+=1;
    if(d.f<=c.f)d.f+=1;
    if(f<b.f)f+=1;
    double h=c.f-b.f,u=clamp((f-b.f)/h);
    auto value=[&](double Key::*v,double velocity,bool support){
        double ma=((b.*v-a.*v)/(b.f-a.f)+(c.*v-b.*v)/(c.f-b.f))*.5;
        double mb=((c.*v-b.*v)/(c.f-b.f)+(d.*v-c.*v)/(d.f-c.f))*.5;
        if((b.*v-a.*v)*(c.*v-b.*v)<=0)ma=0;
        if((c.*v-b.*v)*(d.*v-c.*v)<=0)mb=0;
        if(support&&b.bearing)ma=velocity;
        if(support&&c.bearing)mb=velocity;
        return cardinal(b.*v,c.*v,ma*h,mb*h,u);
    };
    bool touch=b.bearing&&c.bearing;
    auto q=P{value(&Key::x,-travel,true),std::min(0.,value(&Key::y,0,true))};
    if(touch)q={b.x-travel*(f-b.f),0};
    double load=touch?arc(u,0,.19,.67,1):0;
    return {q,value(&Key::direction,0,false),value(&Key::foot,0,true),load,touch};
}
// Two distinct suspensions. The wrists fold back under the sternum as
// the rear feet overtake them. The spine gathers around the airborne feet.
inline Sample rawSprint(double f,int i){
    constexpr Key fore[]={
        {0,.958,-.576,.129,.072},{.062,.914,-.399,.318,.134},
        {.139,.727,-.110,.593,-.106},{.205,.465,0,.945,0,true},
        {.375,-.2575,0,1.891,0,true},{.411,-.405,-.049,2.198,.442},
        {.487,-.591,-.251,2.55,.985},{.555,-.524,-.405,2.45,1.237},
        {.66,-.323,-.450,2.351,1.292},{.731,-.045,-.485,2.145,1.21},
        {.811,.318,-.548,1.731,.917},{.906,.767,-.661,.775,.418},{.966,.93,-.641,.236,.143}
    };
    constexpr Key otherFore[]={
        {0,.813,-.327,.344,.023},{.046,.637,-.088,.646,-.091},
        {.085,.473,0,.963,0,true},{.253,-.241,0,1.924,0,true},
        {.283,-.347,-.041,2.21,.427},{.35,-.558,-.19,2.57,1.06},
        {.438,-.637,-.39,2.686,1.295},{.54,-.411,-.486,2.407,1.319},
        {.642,-.113,-.504,2.245,1.19},{.737,.236,-.565,1.873,1.029},
        {.811,.547,-.626,1.309,.618},{.887,.814,-.658,.496,.244},
        {.945,.927,-.551,.218,.099}
    };
    constexpr Key rear[]={
        {0,-1.987,-.725,2.978,.374},{.083,-1.906,-.515,2.93,.704},
        {.176,-1.603,-.363,2.839,1.102},{.267,-1.184,-.315,2.248,1.274},
        {.368,-.684,-.326,1.37,1.08},{.471,-.249,-.289,.831,.494},
        {.554,-.127,-.137,.636,.066},{.604,-.179,-.045,.738,-.079},
        {.644,-.319,0,1.047,0,true},{.821,-1.07125,0,1.973,0,true},
        {.866,-1.364,-.126,2.308,.464},{.929,-1.81,-.504,2.812,.747}
    };
    constexpr Key otherRear[]={
        {0,-1.79,-.487,2.903,.716},{.076,-1.538,-.307,2.719,1.041},
        {.17,-1.217,-.249,2.347,1.215},{.263,-.83,-.241,1.75,1.12},
        {.347,-.481,-.259,1.076,.86},{.42,-.186,-.188,.708,.315},
        {.47,-.108,-.099,.713,-.013},{.525,-.241,0,1.035,0,true},
        {.697,-.972,0,1.932,0,true},{.75,-1.273,-.156,2.339,.515},
        {.834,-1.701,-.461,2.778,.847},{.908,-1.885,-.594,3.003,.483},
        {.968,-1.836,-.539,2.99,.587}
    };
    if(i==0)return rail(fore,f,4.25);
    if(i==1)return rail(otherFore,f,4.25);
    if(i==2)return rail(rear,f,4.25);
    return rail(otherRear,f,4.25);
}
// The draw under the belly is a rotation about the carpus. In the
// original study the paw rose with the elbow and folded almost to zero.
// Here the pastern turns aft first. The broad end of the forearm travels
// in front of the elbow, with room for the two hocks to come through.
inline Sample sprint(double f,int i){
    auto base=rawSprint(f,i);f=frac(f);
    if(i>1||base.contact)return base;
    double w=i?arc(f,.253,.325,.768,.887):arc(f,.375,.448,.815,.902);
    if(w<=0.)return base;
    constexpr Key near[]={
       {.375,-.2575,0,1.891,0,true},{.414,-.407,-.056,2.246,.533},
       {.477,-.536,-.166,2.690,1.372},{.535,-.512,-.228,2.937,1.794},
       {.611,-.353,-.246,2.848,1.968},{.700,-.064,-.256,2.568,1.814},
       {.774,.221,-.296,2.093,1.463},{.846,.526,-.407,1.486,.942},
       {.906,.767,-.661,.775,.418},{.966,.93,-.641,.236,.143}
    };
    constexpr Key far[]={
       {.253,-.241,0,1.924,0,true},{.288,-.372,-.050,2.229,.491},
       {.346,-.539,-.140,2.632,1.297},{.413,-.556,-.207,2.889,1.776},
       {.490,-.397,-.236,2.784,1.914},{.570,-.166,-.255,2.585,1.858},
       {.654,.096,-.300,2.26,1.571},{.729,.344,-.369,1.836,1.233},
       {.802,.597,-.492,1.302,.712},{.865,.772,-.620,.703,.359},
       {.887,.814,-.658,.496,.244},{.945,.927,-.551,.218,.099}
    };
    auto shape=i?rail(far,f,4.25):rail(near,f,4.25);
    base.paw=mix(base.paw,shape.paw,w);
    base.direction=mix(base.direction,shape.direction,w);
    base.foot=mix(base.foot,shape.foot,w);
    return base;
}
inline Sample quietStep(Move gait,double phase,int i){
    bool rear=i>=2,tip=gait==Move::Tiptoe,trot=gait==Move::Trot;
    // Diagonal pairs in the trot, a four-beat lateral sequence in the walk.
    constexpr double walk[]={0,.5,.782,.282},jog[]={0,.5,.49,.99};
    double f=frac(phase-(trot?jog[i]:walk[i]));
    double length=stride(gait),stance=trot?.406:tip?.672:.604;
    double mid=rear?-.921:.071,lead=.5*length*stance,step=mid+lead;
    if(f<stance){
        double v=f/stance;return {{step-f*length,0},mix(.772,1.997,v)+(rear?.059:0),0.,arc(v,0,.145,.68,1.),true};
    }
    double u=(f-stance)/(1.-stance),v=1-u;
    double x=cardinal(mid-lead,step,-length*(1-stance),-length*(1-stance),u);
    double height=trot?(rear?.179:.235):tip?.155:.111;
    double y=-16*u*u*v*v*height*(1.+.18*std::cos(pi*u));
    double phi=mix(1.997,.772,ease(.23,.94,u))+.57*arc(u,0,.23,.28,.63)+(rear?.059:0);
    double a=(trot?.928:.561)*arc(u,0,.236,.378,.814)-.133*arc(u,.66,.819,.88,1);
    return {{x,y},phi,a,0,false};
}
struct Leg {
    P root,elbow,ankle,paw;
    double toe=0,weight=1;
    bool planted=true;
};
struct Rig {
    P s,h,eye,nose,jaw,ball,collar,collarAxis,brow,earRoot[2],earTip[2],tail[5];
    Leg leg[4];
    double head=0,mouth=0,tongue=0,blink=0,gaze=0,arch=0,ear=0,wet=0,breath=0;
    double folded=0,bow=0,turn=0,tuck=0,lunge=0,drag=0,shake=0,carry=0,energy=0;
    double profile=1,front=0,view=1;
};
inline void setFeet(Rig& m){
    constexpr P paws[]={{.102,0},{-.152,0},{-1.183,0},{-.819,0}};
    for(int i=0;i<4;++i){
        auto& l=m.leg[i];l.paw=paws[i];l.root=(i>=2?m.h:m.s)+P{i%2?-.028:.029,0};
        if(i>=2)l.ankle=l.paw+P{i%2?-.078:-.054,-.237};
        else l.ankle=l.paw+P{i%2?-.049:-.066,-.169};
    }
}
// Give the existing edit its exact matching exposures at both ends.
inline double movingInk(double t){
    double d=100.;
    for(int i=0;i<4;++i)d=std::min(d,std::abs(t-matchTime(i)));
    return ease(.045,.164,d);
}
inline void travelling(Rig&m,const Cue& c,double recovery=1.){
    double f=frac(c.phase),p=tau*f;
    bool sprinting=c.move==Move::Gallop||c.move==Move::Duck;
    double duck=c.move==Move::Duck?clamp(c.u):0;
    if(sprinting){
        m.energy=1;m.lunge=1;
        double gather=.5-.5*std::cos(p+.38);
        m.tuck=gather;
        m.s={0,-.774-.077*std::cos(2*p-.28)+.046*std::sin(p)+.249*duck};
        m.h={-1.047+.365*gather,-.808-.081*std::cos(2*p+.10)-.046*std::sin(p)+.128*duck};
        m.eye={.616-.111*gather,-1.105+.079*std::sin(p-.46)-.026*std::cos(2*p)+.344*duck};
        m.head=.045-.078*std::sin(p+.94)+duck*.125;
        m.arch=.071+.179*gather-.057*duck;
        m.mouth=.55+.16*std::cos(p-.49);m.ear=-.36+.18*std::sin(p-1.08);
        m.tongue=.29+.16*std::sin(p-.4);m.gaze=.19+.117*std::cos(p-.139);
    }else{
        bool trot=c.move==Move::Trot,tip=c.move==Move::Tiptoe;
        double bounce=(trot?.041:tip?.025:.017)*std::cos(2*p-1.367);
        m.s={0,-.787+bounce+.13*tip};m.h={-.946+.028*std::sin(p),-.812+bounce*.76+.056*tip};
        m.eye={.49+(trot?.042:.0)+.137*tip,-1.272+.051*std::cos(2*p-2.1)+.27*tip};
        m.head=.121+.05*std::sin(2*p)+.076*tip;
        m.energy=trot?.53:.25;m.arch=.054+ .022*std::sin(p);m.ear=.11;
        m.mouth=trot?.45:.16;m.tongue=trot?.23:0;
    }
    for(int i=0;i<4;++i){
        bool rear=i>=2;
        auto b=sprinting?sprint(f,i):quietStep(c.move,f,i);
        if(sprinting&&i<2&&recovery<1.){
            auto v=rawSprint(f,i);
            b.paw=mix(v.paw,b.paw,recovery);
            b.direction=mix(v.direction,b.direction,recovery);
            b.foot=mix(v.foot,b.foot,recovery);
        }
        if(sprinting&&i==2&&f>.821){
            // Keep the landing and the instant of release. Carry the
            // lighter hind pad up and aft through the entire suspension,
            // instead of spending the bulk of the stroke in one exposure.
            constexpr Key push[]={
                {.821,-1.07125,0,1.973,0,true},{.839,-1.163,-.047,2.107,.269},
                {.862,-1.288,-.157,2.289,.494},{.907,-1.565,-.392,2.590,.782},
                {.949,-1.818,-.607,2.845,.754},{.984,-1.965,-.713,2.974,.473},
                {1.,-1.987,-.725,2.978,.374}
            };
            auto move=rail(push,f,4.25);
            double w=movingInk(c.t)*arc(f,.821,.838,.98,1.);
            b.paw=mix(b.paw,move.paw,w);b.direction=mix(b.direction,move.direction,w);
            b.foot=mix(b.foot,move.foot,w);
        }
        auto& l=m.leg[i];l.paw=b.paw;l.planted=b.contact;l.weight=b.load;l.toe=b.foot;
        double hz=sprinting?(rear?.235:.185):(rear?.224:.167);
        if(duck>0){
            l.paw.y*=1.-.293*duck;
            l.toe*=1.-.166*duck*(1.-ease(.071,.134,-l.paw.y));
            if(!rear)l.paw.x+=.053*duck*std::min(1.,std::abs(l.paw.y)*3.);
        }
        l.root=(rear?m.h:m.s);
        l.root.x+=clamp((l.paw.x-l.root.x)*(rear?.075:.144),-.091,.142);
        l.root.y+=(rear?.018:.024)*std::sin(p+(i%2?1.03:-.27));
        if(duck>0.&&!rear){
            // The scapula slides up the ribs while the carpus rolls
            // forward over a fixed pad, leaving space for the elbow.
            double press=duck*(i?arc(f,.092,.227,.333,.483):arc(f,.213,.341,.441,.60));
            l.root=l.root+P{-.038,-.077}*press;
            b.direction+=press*.539;
        }
        l.ankle=l.paw-unit(b.direction)*hz;
        if(l.ankle.y>-.069)l.ankle.y=-.069;
        if(rear&&sprinting&&l.toe>.0&&l.paw.x<m.h.x-.52){
            // The extended rear foot is in plantar flexion. The toes point
            // aft, then the pads roll down as the hock comes towards him.
            l.toe=mix(l.toe,pi-.23,clamp((m.h.x-l.paw.x-.52)*2.58));
        }
        if(sprinting&&rear&&!l.planted){
            // Reach the pointed foot by rolling from the toes. The kick
            // unfolds on a time curve rather than a distance threshold.
            double after=frac(f-(i==2?.821:.697));
            double point=i==2?arc(after,.015,.164,.236,.428):arc(after,.012,.192,.264,.443);
            double roll=mix(b.foot,pi-.23,point);
            l.toe=mix(l.toe,roll,movingInk(c.t));
        }
    }
}
inline void repose(Rig&m,const Cue&,double waking,double rise){
    double h=ease(0,1,waking);
    double hind=ease(.009,.664,rise),chest=ease(.224,1,rise),head=ease(.0,.92,rise);
    m.folded=1.-.5*(chest+hind);m.energy=.08+.19*head;
    m.s=mix({0,-.226-.009*m.breath},{0,-.791},chest);
    m.h=mix({-.823,-.237},{-.951,-.812},hind);
    m.h.x+=.097*arc(rise,.02,.37,.52,.9);
    m.eye=mix(mix({.57,-.273-.003*m.breath},{.464,-.831},h),{.478,-1.307},head);
    m.head=mix(mix(.232,-.141,h),.116,head);m.arch=.011+.069*hind;
    m.ear=mix(-.621,.64,h)-.44*head;
    m.blink=1.-ease(.075,.384,waking);
    m.mouth=.021*h;m.tongue=0;
    setFeet(m);
    for(int i=0;i<4;++i){
        constexpr P flatP[]={{.759,0},{.882,-.014},{-.404,0},{-.555,-.013}};
        constexpr P flatW[]={{.569,-.051},{.7,-.072},{-.609,-.055},{-.739,-.077}};
        auto& l=m.leg[i];
        double begin=i==0?.524:i==1?.307:i==2?.027:.19;
        double u=ease(begin,begin+.31,rise),arc=4*u*(1.-u);
        l.paw=mix(flatP[i],l.paw,u)+P{0,-.114*arc};
        l.ankle=mix(flatW[i],l.ankle,u)+P{0,-.11*arc};
        l.root=(i>=2?m.h:m.s)+P{i%2?-.015:.034,0};
        l.toe=.46*arc;l.planted=arc<.001;l.weight=1.-ease(0,.31,arc);
    }
}
inline void stand(Rig&m,const Cue& c){
    double t=c.t,weary=clamp(c.wet),bearing=clamp(c.carry);
    double relaxed=.64*weary+.36*bearing;
    m.s={0,-.79-.009*m.breath};m.h={-.951,-.812-.005*m.breath};
    m.eye={mix(.471,.583,relaxed),mix(-1.308-.008*m.breath,-1.276,relaxed)};
    m.head=mix(.116,.185,relaxed);
    m.arch=.052;m.ear=.19+.09*std::sin(t*4.65)-.14*weary;
    m.mouth=.103+.027*m.breath;m.energy=.13;
    setFeet(m);
}
inline void pivotFeet(Rig&,const Cue&);
inline void smallGestures(Rig&m,const Cue&c){
    double u=clamp(c.u),v=ease(0,1,u);
    if(c.move==Move::Bow){
        m.bow=v;m.s.x+=.117*v;m.s.y+=.472*v;m.h.x+=.045*v;m.h.y-=.073*v;
        m.eye=mix(m.eye,{.638,-.495},v);m.head=mix(m.head,-.048,v);
        m.ear+=.376*v;m.mouth+=.586*v;m.tongue=.19*v;m.arch-=.119*v;
        for(int i=0;i<4;i++){
            auto&l=m.leg[i];l.root=i>=2?m.h:m.s;
            if(i<2){
                double z=ease(i?.025:.084,i?.97:.86,u);
                l.paw=mix(l.paw,{i?.645:.842,0},z);
                l.ankle=mix(l.ankle,{i?.451:.66,-.069},z);
                double high=4*z*(1-z)*.065;l.paw.y-=high;l.ankle.y-=high;
                l.planted=high<.001;l.weight=1.-ease(0,.023,high);
            }
        }
    }
    if(c.move==Move::Sniff){
        m.eye=mix(m.eye,{.669,-.342},v);m.head=mix(m.head,.855,v);
        m.s.y+=.176*v;m.s.x+=.075*v;m.ear-=.31*v;
        m.eye.x+=.014*std::sin(c.t*24.)*v;m.mouth*=1.-v;
        for(int i=0;i<2;++i)m.leg[i].root=m.s;
    }
    if(c.move==Move::Rear){
        m.s=mix(m.s,{-.454,-1.513},v);m.h=mix(m.h,{-.884,-.879},v);
        m.eye=mix(m.eye,{-.08,-2.036},v);m.head=mix(m.head,-.259,v);m.ear+=.35*v;
        for(int i=0;i<4;++i){
            auto& l=m.leg[i];l.root=i>=2?m.h:m.s;
            if(i<2){l.paw=mix(l.paw,{i?.056:.181,i?-1.157:-1.3},v);
                l.ankle=mix(l.ankle,{i?.054:.148,i?-1.332:-1.477},v);
                l.toe=1.337*v;l.planted=v<.001;l.weight=1.-ease(0,.079,v);}
        }
    }
    if(c.move==Move::Shake){
        double env=arc(u,0,.11,.818,1.);
        double r=2*pi*(12.6*u-.94*std::sin(pi*u))+.11;
        auto wave=[&](double lag){return env*std::sin(r-lag);};
        m.shake=wave(.0);m.drag=wave(1.21);
        m.arch+=.053*wave(2.02);
        m.eye=m.eye+P{.108*wave(.18),.112*wave(1.72)};
        m.s=m.s+P{.073*wave(.93),.029*wave(2.15)};
        m.h=m.h+P{.061*wave(2.69),.031*wave(3.53)};
        m.head+=.27*wave(1.45);m.ear+=.81*wave(2.42);
        m.blink=std::max(m.blink,env);
        for(int i=0;i<4;++i){
            double side=i%2?-1.:1.,lag=i>=2?2.74:1.22;
            m.leg[i].root=(i>=2?m.h:m.s)+P{.043*wave(lag)*side,.027*wave(lag+1.)*side};
        }
    }
    if(c.move==Move::Turn){
        double z=pi*mix(u,v,.195);m.profile=std::abs(std::cos(z));m.front=std::sin(z);m.turn=z/pi;
        double k=m.profile,f=m.front;
        m.h.x*=k;m.h.y+=.014*f;m.s.y+=.064*f;m.eye.x*=k;
        m.eye.y+=.078*f;m.arch*=k;m.ear+=.226*f;m.mouth+=.16*f;
        // The pelvis trails the look and traverses a broader arc than
        // the shoulders. A planted front pair takes the turning load.
        double q=.5-std::sin(std::asin(1.-2.*u)/3.);
        double hipTurn=pi*mix(q,u,.227);
        m.h.x=-.951*std::abs(std::cos(hipTurn));
        m.h.y+=.027*std::sin(2.*hipTurn)*f;
        pivotFeet(m,c);
    }
}
inline Rig interpolate(const Rig&a,const Rig&b,double u){
    if(u<=0.)return a;
    if(u>=1.)return b;
    Rig m=a;
    for(auto p:{&Rig::s,&Rig::h,&Rig::eye,&Rig::nose,&Rig::jaw,&Rig::ball,&Rig::collar,&Rig::collarAxis,&Rig::brow})
        m.*p=mix(a.*p,b.*p,u);
    for(auto p:{&Rig::head,&Rig::mouth,&Rig::tongue,&Rig::blink,&Rig::gaze,&Rig::arch,&Rig::ear,&Rig::wet,&Rig::breath,
          &Rig::folded,&Rig::bow,&Rig::turn,&Rig::tuck,&Rig::lunge,&Rig::drag,&Rig::shake,&Rig::carry,&Rig::energy,
          &Rig::profile,&Rig::front,&Rig::view})m.*p=mix(a.*p,b.*p,u);
    for(int i=0;i<4;++i){
        auto &z=m.leg[i];auto& x=a.leg[i];auto& y=b.leg[i];
        z.root=mix(x.root,y.root,u);z.ankle=mix(x.ankle,y.ankle,u);
        z.paw=mix(x.paw,y.paw,u);z.toe=mix(x.toe,y.toe,u);
        // Across a bow or a leap the paw can point in almost opposite
        // directions. Describe that turn in angles, preserving its length.
        if(std::max(a.lunge,b.lunge)>.73){
            P first=x.paw-x.ankle,last=y.paw-y.ankle;
            double length=mix(first.len(),last.len(),u);
            double shortage=1.-ease(.72,.985,(z.paw-z.ankle).len()/std::max(.001,length));
            if(shortage>0.){
                double roll=std::atan2(dot(first.perp(),last),dot(first,last));
                P v=rotate(first.unit(),u*roll)*length;
                z.ankle=mix(z.ankle,z.paw-v,shortage);
            }
        }
        z.planted=std::abs(z.paw.y)<.001&&(x.planted||y.planted);
        z.weight=mix(x.weight,y.weight,u);
    }
    for(int i=0;i<2;++i){m.earRoot[i]=mix(a.earRoot[i],b.earRoot[i],u);m.earTip[i]=mix(a.earTip[i],b.earTip[i],u);}
    for(int i=0;i<5;++i)m.tail[i]=mix(a.tail[i],b.tail[i],u);
    return m;
}
inline void leap(Rig&m,const Cue&c,double u){
    const Rig start=m;Rig reach=m;Cue launch=c;launch.move=Move::Gallop;launch.phase=.007;
    travelling(reach,launch);
    double fly=arc(u,0,.248,.598,.927),early=arc(u,0,.083,.126,.246),late=ease(.578,.966,u);
    m=interpolate(m,reach,fly);
    m.s.y+=.115*early+.022*late;m.h.y+=.177*early-.095*late;
    m.eye.y+=.027*early-.104*fly+.114*late;
    m.eye.x+=.07*fly;m.head+=-.203*arc(u,0,.22,.42,.68)+.269*late;
    m.mouth+=.199*late;m.ear+=.21*std::sin(pi*u);m.arch+=.074*late;
    // The nearer wrist reaches, then the far wrist flexes to find the
    // ground. The pelvis follows a beat later, passing under the spine.
    // Keep the gaze steady through the suspension.
    double sail=arc(u,.211,.366,.397,.617),gather=arc(u,.352,.591,.629,.89);
    P chest{0,.018*gather-.011*sail},rump{.078*gather-.014*sail,-.049*gather+.034*sail};
    m.s=m.s+chest;m.h=m.h+rump;
    m.arch+=.056*gather-.012*sail;m.tuck+=.117*gather;
    m.ear+=.12*gather-.059*sail;m.tongue+=.105*sail-.076*gather;
    for(int i=0;i<4;++i){
        auto& l=m.leg[i];bool rear=i>=2,far=i%2;
        l.root=l.root+(rear?rump:chest);
        l.root.y+=(rear?.177:.115)*early;
        P p=rear?P{far?-1.23:-1.41,far?-.273:-.408}:P{far?.321:.578,far?0:-.108};
        P n=rear?P{.133,-.197}:P{-.149,-.082};
        l.paw=mix(l.paw,p,late);l.ankle=mix(l.ankle,p+n,late);
        l.toe=mix(l.toe,rear?1.885:0.,late);
        constexpr P stretch[]={{.031,-.055},{.056,-.082},{.016,.062},{-.021,-.034}};
        constexpr P collect[]={{-.076,.063},{-.171,.033},{.162,-.086},{.217,-.067}};
        constexpr P bend[]={{.011,-.039},{.058,-.063},{.033,.038},{.061,.037}};
        constexpr double fold[]={.112,.404,-.221,-.365};
        P extension=stretch[i]*sail+collect[i]*gather;
        l.paw=l.paw+extension;
        l.ankle=l.ankle+extension+bend[i]*gather;
        l.toe+=fold[i]*gather+(far?.052:-.047)*sail;
        // From rest, let the haunches sink over planted pads. One hind
        // foot pushes a fraction longer. The running blend joins this at
        // full extension and shares the same subsequent flight.
        constexpr double release[]={.012,.028,.091,.071};
        double airborne=ease(release[i],rear?.164:.118,u);
        l.paw=mix(start.leg[i].paw,l.paw,airborne);
        l.ankle=mix(start.leg[i].ankle,l.ankle,airborne);
        l.toe*=airborne;
        l.planted=airborne==0||(i==1&&late==1);
        l.weight=1.-ease(0,.213,airborne)+(i==1?ease(.864,1.,late):0.);
    }
}
inline void land(Rig&m,const Cue& c,double u){
    const Rig end=m;Rig initial=m;leap(initial,c,1);
    m=interpolate(initial,m,ease(.01,.59,u));
    double squat=arc(u,.0,.21,.292,.931);
    m.s.y+=.206*squat;m.h.y+=.097*squat;m.eye.y+=.246*squat;
    m.head+=.157*squat;m.ear+=.376*squat;m.arch+=.057*squat;
    for(int i=0;i<4;++i){
        // The first forepaw stays put through compression. Only after
        // the other three land can it lift and take a recovery step.
        constexpr double begin[]={0,.441,.063,.028},finish[]={.207,.809,.389,.313};
        auto& l=m.leg[i];double t=ease(begin[i],finish[i],u);
        double step=i==1?4*t*(1-t):0;
        l.root.y+=(i<2?.206:.097)*squat;
        l.paw=mix(initial.leg[i].paw,end.leg[i].paw,t)+P{0,-.099*step};
        l.ankle=mix(initial.leg[i].ankle,end.leg[i].ankle,t)+P{.041*step,-.093*step};
        l.toe=initial.leg[i].toe*(1.-t)+.707*step;
        l.planted=t==1||(i==1&&t==0);
        l.weight=i==1?1.-step:ease(.84,1.,t);
    }
}
inline void swim(Rig&m,const Cue& c){
    double z=tau*c.phase;
    m.lunge=.73;m.s.y=-.754-.059*std::sin(z);m.h={-.913,-.732+.049*std::cos(z)};
    m.eye={.606,-1.051-.072*std::sin(z+.7)};m.head=-.147+.102*std::sin(z);
    m.arch=.074+.047*std::cos(z);m.mouth=.29;m.ear=-.39;m.energy=.79;
    for(int i=0;i<4;++i){
        auto& l=m.leg[i];bool rear=i>=2;
        double q=z+(i%2?pi:0)+(rear?2.58:0),a=std::cos(q),b=std::sin(q);
        l.root=rear?m.h:m.s;
        l.paw=l.root+P{(rear?-.201:.257)+a*(rear?.283:.452),.411+.207*b};
        l.toe=(rear?1.34:1.197)-.968*a+.259*b;l.ankle=l.paw-unit(l.toe+.24)*(rear?.247:.186);
        if(rear&&c.glide>0){
            double glide=clamp(c.glide);
            P reach=m.h+P{-(i%2?.813:.996)+.037*b,.096+.111*a+.058*b};
            l.paw=mix(l.paw,reach,glide);
            l.ankle=mix(l.ankle,reach+P{.225,-.045-.052*b},glide);
            l.toe=mix(l.toe,2.814+.23*b,glide);
        }
        l.planted=false;l.weight=0;
    }
}
inline void expression(Rig&m,const Cue&c){
    m.wet=clamp(c.wet);m.carry=clamp(c.carry);
    m.mouth=clamp(c.mouth<0?m.mouth:c.mouth);
    m.tongue=clamp(c.tongue<0?m.tongue:c.tongue)*(1.-m.carry);
    m.mouth=mix(m.mouth,.948,m.carry);
    m.eye.y-=c.lift;
    if(c.aim){
        P target=c.local(c.target)-m.eye;
        double desire=std::atan2(target.y,std::max(.03,target.x));
        m.head=clamp(desire*.84,-1.002,.91);
        m.gaze=clamp(2.4*(desire-m.head),-1.,1.);
    }
    m.head+=c.pitch;
    if(m.front>0)m.head=mix(m.head,clamp(m.head,-.185,.464),ease(.349,.926,m.front));
    m.gaze=clamp(m.gaze+c.gaze-.089*m.carry,-1.,1.);
    if(c.blink>=0)m.blink=clamp(c.blink);
    else{
        m.blink=std::max(m.blink,.085*m.carry+.044*m.wet);
        for(double t:{12.11,13.45,16.405,21.17,29.51,32.12,37.423,43.724,49.3,53.346,55.71,57.402,
                    63.288,67.57,70.92,73.156,78.46,82.23,85.035,87.15,91.65,93.02,94.756}){
            m.blink=std::max(m.blink,arc(c.t,t-.053,t,t+.033,t+.109));
        }
    }
    m.ear=clamp(m.ear+c.ears,-1.,1.);
    double t=c.t;
    m.ear+=.51*arc(t,7.04,7.178,7.22,7.442)+.31*arc(t,8.34,8.437,8.492,8.67);
    m.ear+=.57*arc(t,11.5,11.684,11.774,12.09)+.22*arc(t,99.006,99.12,99.16,99.422);
    m.ear+=.26*arc(t,86.423,86.54,86.63,87.006);
    auto head=[&](P v){P a=rotate(v,m.head);return m.eye+P{a.x*m.profile,a.y};};
    m.nose=head({.338,.033});m.nose.y+=.057*m.front*m.front;m.brow=head({.038,-.043});
    m.jaw=head({mix(.281-.042*m.mouth,.313,m.carry),mix(.123+.144*m.mouth,.281,m.carry)});m.jaw.y+=.069*m.front*m.front;
    m.ball=head(rotate({.292,.219},-.185));
    m.collar=mix(m.s,m.eye,.591)+P{-.009*m.profile,.015};
    m.collarAxis=(m.eye-m.s).unit();
    for(int i=0;i<2;i++){
        double side=i?-1.:1.;
        m.earRoot[i]=head({-.122-.022*side,-.074+.011*side})+P{side*m.front*.126,0};
        double beat=std::sin(t*12.8+.3+side*.663)+.6*std::cos(t*17.37-side*.8);
        double kick=m.lunge*(.039*std::sin(tau*c.phase-1.14*side)+beat*.021);
        double high=.143*m.ear+.036*i+.03*m.drag*side+.018*beat*(1-m.folded);
        if(i&&m.folded>0){
            // One ear hears the dropping ball a blink before the other.
            double tick=arc(t,7.04,7.178,7.22,7.442)+arc(t,8.34,8.437,8.492,8.67)
                     +arc(t,11.5,11.684,11.774,12.09)+arc(t,99.006,99.12,99.16,99.422);
            double after=arc(t,7.151,7.264,7.297,7.485)+arc(t,8.425,8.52,8.58,8.76)
                       +arc(t,11.61,11.769,11.88,12.13)+arc(t,99.1,99.21,99.26,99.485);
            high+=m.folded*(-.044*tick+.035*after);
        }
        m.earTip[i]=m.earRoot[i]+P{(-.179-.018*side-.053*m.lunge+.035*m.wet+.056*m.folded)*m.profile+side*.074*m.front,
             .049+.074*m.wet+.062*m.folded-kick-high};
        m.earTip[i].x-=.042*m.shake*side;
        m.earTip[i].y+=.081*m.drag*side-.04*i*(1.-m.lunge);
        if(m.front>0){
            double turn=ease(.17,.84,m.front);
            P root=m.eye+P{-.104*m.profile-.129*side*m.front,-.076+.006*side};
            P tip=root+P{-.139*m.profile-.081*side*m.front,-.069-.046*side*std::cos(m.turn*pi)+.034*beat};
            if(i)tip=tip+P{.039,-.028}*ease(.664,.968,m.front);
            m.earRoot[i]=mix(m.earRoot[i],root,turn);m.earTip[i]=mix(m.earTip[i],tip,turn);
        }
    }
}
inline void tail(Rig&m,const Cue&c){
    double f=c.phase,t=c.t,travel=m.lunge,fold=m.folded;
    double wag=c.wag<0?.242+.34*m.energy+.32*m.bow:c.wag;
    if(c.wag<0)wag+=.46*arc(t,12.18,12.74,14.3,14.85)+.39*arc(t,92.2,93.05,95.67,96.67);
    double delayed=.63*m.drag+.44*m.shake;
    m.tail[0]=m.h+P{-.129*m.profile,-.079};
    for(int i=1;i<=4;++i){
        double u=.25*i;
        double a=std::sin(t*15.5-2.81*u-.27),b=std::sin(8.5*t-2.2*u);
        double swing=wag*(.65*a+.46*b)*(1.-.38*travel);
        P atRest[]={{},{-.307,.058},{-.391,.376},{-.497,.651},{-.689,.686}};
        P full[]={{},{-.415,-.066},{-.669,-.037},{-.919,-.076},{-1.16,-.006}};
        P flat[]={{},{-.378,-.027},{-.517,.071},{-.461,.192},{-.158,.193}};
        P q=mix(atRest[i],full[i],travel);
        q.x+=-.073*swing*u+.083*delayed*u*u;
        q.y+=-.333*swing*u*u-.278*m.bow*u+.092*std::sin(tau*f-.879*i)*travel*u;
        q.y+=.184*delayed*u;
        if(c.move==Move::Swim)q.y+=.151*std::sin(tau*f-3.8*u);
        q=mix(q,flat[i],fold);
        if(c.move==Move::Turn){
            // Momentum leaves the tail pointing the old way for another
            // beat, before the tip swings around to follow the haunch.
            double sway=pi*(m.turn-.188*m.front*u);
            q.x=(q.x*std::cos(sway)-.336*m.front*u*u*(1.-.83*ease(.422,.585,m.turn)))*(m.turn>=.5?-1.:1.);
            q.y-=(.235+.213*u+.131*m.front*m.front)*m.front*u;
        }else q.x*=m.profile;
        m.tail[i]=m.h+q;
        m.tail[i].y=std::min(-.035,m.tail[i].y);
    }
    double tick=arc(t,97.065,97.31,97.5,98.079)+arc(t,8.356,8.56,8.72,9.03);
    m.tail[4].y-=fold*(.061*tick+.005*(1.+std::sin(t*4.9)));
}
inline Rig evaluate(Cue&c,double recovery=1.){
    Rig m;
    m.breath=.72*std::sin(c.t*3.63+.27*std::cos(c.t*1.651))+.28*std::sin(c.t*5.1+.21);
    stand(m,c);
    Rig neutral=m;
    switch(c.move){
        case Move::Gallop:case Move::Trot:case Move::Walk:case Move::Tiptoe:case Move::Duck:travelling(m,c,recovery);break;
        case Move::Sleep:repose(m,c,0,0);break;
        case Move::Wake:repose(m,c,clamp(c.u),0);break;
        case Move::Rise:repose(m,c,1,clamp(c.u));break;
        case Move::Leap:leap(m,c,clamp(c.u));break;
        case Move::Land:land(m,c,clamp(c.u));break;
        case Move::Swim:swim(m,c);break;
        default:smallGestures(m,c);break;
    }
    if(c.move==Move::Rise||c.move==Move::Land)m=interpolate(m,neutral,ease(.82,1.,c.u));
    if(c.move==Move::Shake)m=interpolate(neutral,m,arc(c.u,0,.087,.942,1.));
    if(c.move==Move::Turn&&c.u>=.5)c.face=-c.face;
    if(c.move==Move::Sniff||c.move==Move::Bow||c.move==Move::Rear)
        m=interpolate(neutral,m,ease(.0,.083,c.u));
    expression(m,c);tail(m,c);
    for(int i=0;i<4;++i){m.leg[i].ankle=m.leg[i].ankle+c.pad[i];m.leg[i].paw=m.leg[i].paw+c.pad[i];}
    return m;
}
inline P hinge(P a,P b,double upper,double lower,double side){
    auto axis=b-a;double len=std::max(.0001,axis.len());
    // Reach a full extension gradually. A hard limit makes the elbow
    // accelerate without bound when the two bones are almost collinear.
    double sum=upper+lower,band=sum*.116,low=sum-band;
    double eff=len>low?low+band*(1.-std::exp((low-len)/band)):len;
    double stretch=len/std::max(.00001,eff);
    upper*=stretch;lower*=stretch;
    double dist=clamp(len,std::abs(upper-lower)+.00001,upper+lower-.00001);
    double pos=(sq(upper)-sq(lower)+sq(dist))/(2.*dist);
    double flex=std::sqrt(std::max(0.,sq(upper)-sq(pos)));
    return a+axis.unit()*pos+axis.unit().perp()*(side*flex);
}
// A straight reach is an angular rotation around the bearing joint.
// Interpolating elbow *positions* across the fold shortened the upper
// arm, and in a low stance put the elbow right on top of the carpus.
inline P bearing(P root,P wrist,P freeElbow,bool rear,double extension){
    P axis=wrist-root,arm=freeElbow-root;
    double sign=rear?-1.:1.,d=axis.len();
    double phi=std::atan2(axis.y,sign*axis.x);
    if(phi<-.5*pi)phi+=2.*pi;
    double bend=std::acos(clamp(dot(axis.unit(),arm.unit()),-1.,1.));
    double line=rear?.449:.414,offset=rear?.061:.042;
    double reach=extension*ease(rear?.431:.347,rear?.736:.681,d);
    double angle=phi+mix(bend,std::atan2(offset,line*d),reach);
    // Near the deepest part of the duck the upper arm is almost flat
    // against the thorax. The projected radius diminishes very gently.
    if(angle>2.89)angle=2.89+.282*(1.-std::exp((2.89-angle)/.282));
    double longArm=std::hypot(line*d,offset);
    double radius=mix(arm.len(),longArm,reach);
    return root+P{sign*std::cos(angle),std::sin(angle)}*radius;
}
inline void joints(Rig&m,double ink=1.){
    for(int i=0;i<4;++i){
        auto& l=m.leg[i];bool rear=i>=2;
        double stretch=rear?.004:.036;
        double v=m.front;
        double upper=(rear?.338:.278)+m.lunge*stretch*.44;
        double lower=(rear?.411:.376)+m.lunge*stretch*.56;
        l.elbow=hinge(l.root,l.ankle,upper,lower,rear?-1:1);
        P freeElbow=l.elbow;
        double extension=(rear?ease(.336,.747,m.h.x-l.paw.x):ease(.472,.896,l.paw.x))
            *ease(.06,.49,-l.paw.y)*m.lunge;
        if(extension>.0){
            P mid=mix(l.root,l.ankle,rear?.449:.414);
            mid=mid+(l.ankle-l.root).unit().perp()*(rear?-.061:.042);
            l.elbow=mix(l.elbow,mid,extension);
        }
        auto reach=l.ankle-l.root;
        double close=1.-ease(.107,.302,reach.len());
        double high=1.-ease(-.023,.207,reach.y);
        double wrong=1.-ease(-.082,.083,l.elbow.y-l.root.y);
        double correct=std::max(close,std::max(.88*high,wrong))*(1.-extension);
        P fold0=l.root+P{rear?.223:-.205,.169};
        if(!rear)fold0.x+=.108*ease(-.122,.209,reach.x);
        l.elbow=mix(l.elbow,fold0,correct);
        double paint=ink*ease(.731,.998,m.lunge);
        if(paint>0.)
            l.elbow=mix(l.elbow,bearing(l.root,l.ankle,freeElbow,rear,extension),paint);
        if(v>0)l.elbow=mix(l.elbow,mix(l.root,l.ankle,.51)+P{(i%2?-.03:.03),.029},v*v);
        if(m.folded>0.){
            P lie=rear?P{-.572-(i%2)*.122,-.139}:P{.051-(i%2)*.119,-.089};
            l.elbow=mix(l.elbow,lie,ease(.125,.91,m.folded));
        }
        if(m.bow>0&&i<2){
            double fold=m.bow;
            l.elbow=mix(l.elbow,P{i?.095:.166,i?-.154:-.105},fold);
            if(i==1)l.elbow.y-=.147*fold*(1.-fold);
        }
    }
}
#include "revision.hpp"
}
struct Pose {
    Cue c;
    P shoulder,hip,nose,eye,jaw,ball,collar,ear[2],paw[4],elbow[4],tailTip;
    bool planted[4]={};
    double radius=0;
    P at(P v)const{return c.at(v);}
    action::Rig rig;
};
inline Pose finishPose(Cue c,action::Rig m){
    action::joints(m,action::movingInk(c.t));
    if(c.move==Move::Rise)action::getUp(m,c);
    Pose p;p.c=c;p.rig=m;
    p.shoulder=c.at(m.s);p.hip=c.at(m.h);p.nose=c.at(m.nose);p.eye=c.at(m.eye);
    if(m.front>.625){
        double tilt=.003+.054*std::sin(action::pi*m.turn*2.)+.097*m.head*m.profile;
        p.eye=c.at(m.eye+rotate({-.081*action::ease(.47,.988,m.front),.002},tilt));
    }
    p.jaw=c.at(m.jaw);p.ball=c.at(m.ball);p.collar=c.at(m.collar);p.tailTip=c.at(m.tail[4]);
    p.radius=.1175*c.g;
    for(int i=0;i<4;++i){p.paw[i]=c.at(m.leg[i].paw);p.elbow[i]=c.at(m.leg[i].elbow);p.planted[i]=m.leg[i].planted;}
    for(int i=0;i<2;++i)p.ear[i]=c.at(m.earTip[i]);return p;
}
inline Pose pose(Cue c){
    auto m=action::evaluate(c);
    if(c.move==Move::Bow&&c.t<14.50&&c.t>14.418)action::pushOff(m,c,0.,.63125);
    return finishPose(c,m);
}
inline Pose blend(Cue a,Cue b,double w){
    // Settle the last withdrawing pad onto its existing mark just
    // before the nose touches the giant red disc.
    double recovery=b.move==Move::Sniff?1.-action::ease(.68,.974,w):1.;
    auto x=action::evaluate(a,recovery),y=action::evaluate(b);w=action::clamp(w);
    Cue c=w<.5?a:b;
    for(auto field:{&Cue::t,&Cue::x,&Cue::y,&Cue::g,&Cue::angle,&Cue::sx,&Cue::sy,&Cue::phase,&Cue::u,&Cue::pitch,&Cue::lift,&Cue::gaze,&Cue::ears,&Cue::wet,&Cue::carry,&Cue::glide})c.*field=action::mix(a.*field,b.*field,w);
    auto body=action::interpolate(x,y,w);
    if(a.move==Move::Bow&&b.move==Move::Gallop){
        double phase=action::frac(b.phase);
        double distance=c.t<18.?(c.x-a.x)/c.g:4.25*(phase-.525);
        action::pushOff(body,c,distance,phase);
    }
    return finishPose(c,body);
}
inline P matchBall(int i,double dt=0){return i==4?pose(match(i,dt)).ball:P{1339.+245.*dt,564.-540.*dt+920.*dt*dt};}
}
