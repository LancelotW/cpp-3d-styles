#pragma once
#include "model.hpp"
namespace salone::visitors {
// The epochs are heel contacts on the gallery clock. Walking is measured
// in alternating *steps*, not cycles. The last steps of the girl and the
// reader have successively less travel as they come to the case.
struct Path {
    V mark;
    float bearing,beat,period,stride,height;
    int action;
};
enum Action { CROSS, TOTE, GIRL, READER, DEPART, STUDY, SPEAK, WALK, GLASS };
constexpr Path paths[]={
    {{-90,0,1980},1.575f,91.595f,.555f,590,1.058f,CROSS},
    {{-87,0,1649},1.522f,92.235f,.530f,543,.958f,TOTE},
    {{559,0,517},-PI*.5f,95.460f,.455f,405,.816f,GIRL},
    {{785,0,1033},-PI*.5f,96.125f,.565f,561,1.014f,READER},
    {{170,0,1986},-1.537f,97.825f,.575f,553,.974f,DEPART},
    {{-1748,0,2606},-.327f,92.89f,.6f,0,.981f,STUDY},
    {{1595,0,2671},.396f,93.43f,.6f,0,.949f,SPEAK},
    {{2150,0,2751},-.623f,94.88f,.6f,0,1.052f,STUDY},
    {{-493,0,7460},-3.112f,95.20f,.623f,429,1.044f,WALK},
    {{152,0,6170},.038f,95.20f,.588f,461,.914f,WALK},
    {{-598,0,9332},1.556f,95.20f,.587f,412,1.053f,WALK},
    {{643,0,8640},.028f,94.34f,.64f,502,.944f,WALK},
    {{428,0,13300},1.49f,93.30f,.671f,412,.936f,WALK},
    {{-219,0,-1580},-1.61f,93.00f,.564f,533,.991f,GLASS},
    {{-330,0,-1103},1.65f,98.70f,.601f,534,.958f,GLASS},
};
constexpr int crowd=sizeof(paths)/sizeof(paths[0]);
inline bool pause(const Path& p){return p.action==GIRL||p.action==READER;}
inline float advance(const Path& p,float u){
    if(!pause(p))return u;
    if(u<-2)return u+1;
    float v=sat(-.5f*u);
    return -2*v*v*v*(1-.5f*v);
}
inline float age(const Path& p,float t){return (t-p.beat)/p.period;}
inline V station(const Path& p,float t){return p.mark+yaw(p.bearing).f*(advance(p,age(p,t))*p.stride);}
inline bool inHall(int i,V centre){
    if(paths[i].action==GLASS)return std::abs(centre.x)<2940;
    if(paths[i].action==WALK)return centre.z>0&&centre.z<14990&&std::abs(centre.x)<3066;
    // The final passer steps on from the right after the canvas bag
    // clears the wings, still more than a second outside the gate.
    if(paths[i].action==DEPART&&centre.x>2570)return false;
    return centre.x>=-2870&&centre.x<=2870;
}
inline Basis enlarge(Basis b,float size){
    return {b.p,b.r*size,b.u*size,b.f*size};
}
inline V hinge(V start,V end,float upper,float lower,V pole){
    V d=end-start;float length=len(d);
    V f=d/length,u=norm(pole-f*dot(f,pole));
    float along=.5f*(length+(upper*upper-lower*lower)/length);
    float altitude=std::max(0.f,sq(upper)-sq(along));
    return start+f*along+u*sqrtf(altitude);
}
struct Acting {
    int i=0,role=0;
    float t=0,amount=0,phase=0,height=1,stature=1;
    Basis world,hips,body,head,foot[2],hand[2],bag,guide;
    V glance=Z,leg[2],knee[2],ankle[2],shoulder[2],elbow[2];
    bool support[2]{};
};
inline float takeUp(float t){
    // The bag snags on a fold and is lifted back onto the shoulder.
    return smooth(92.435f,92.654f,t)*(1-smooth(92.668f,92.981f,t));
}
inline Basis grip(const Acting& p){
    bool carrying=p.role==TOTE;
    V pt=carrying?V(183-6.8f*takeUp(p.t),358+26.7f*takeUp(p.t)+2.1f*sinf(p.phase-.073f),155):V(127,354,123);
    return p.body*moveTo(pt)*roll(carrying?.237f:.096f);
}
inline Basis leaf(const Acting& p,float side){
    float angle=.377f+.127f*pulse(p.t,96.48f,.195f)+.094f*std::cos(p.phase)*p.amount;
    return p.guide*moveTo({43.f*side,0,0})*yaw(-side*angle)*moveTo({43.f*side,0,0});
}
inline Acting play(int i,float t){
    auto& path=paths[i];
    Acting a;
    a.i=i;a.role=path.action;a.t=t;a.height=path.height;
    bool girl=a.role==GIRL,reading=a.role==READER,bag=a.role==TOTE;
    bool stopped=pause(path),fixed=path.stride==0;
    const float H=path.height,u=age(path,t);
    const float amount=fixed?0.f:stopped?smooth(.22f,-1.85f,u):1.f;
    float turn=stopped?smooth(-2.48f,.32f,u):0;
    float exchange=i==6?smooth(92.639f,93.723f,t)*(1-smooth(94.37f,95.81f,t)):
                   i==7?smooth(93.19f,94.117f,t)*(1-smooth(94.813f,95.637f,t)):0.f;
    float study=stopped?smooth(-.75f,1.96f,u):fixed?1:0;
    float phase=PI*u,weight=cosf(phase+.176f)*amount;
    float quiet=sinf(t*1.292f+i*1.031f),glance=sinf(t*.867f+i*.411f);
    float shift=sin(phase-.225f)*amount;
    float direction=girl?-.407f:reading?-.358f:0;
    a.amount=amount;a.phase=phase;
    V position=station(path,t)+Y*floorY;
    a.world=enlarge(moveTo(position)*yaw(path.bearing),H);
    float width=i==0||i==3||i==7||i==10?1.057f:i==2?.928f:.996f;
    a.stature=width;
    float baseHeight=875+(1-amount)*10.f-17.8f*cosf(phase*2-.611f)*amount;
    float cant=direction*turn;
    float lat=19*shift+(1-amount)*(12.91f*quiet+(girl?-18.f:4.f));
    // Her gaze gets there first. She drops onto the planted foot, then
    // stays down to peer across the loaf. The knees give before the waist.
    float crouch=girl?smooth(95.172f,95.867f,t)*(1-smooth(96.59f,97.88f,t)):0;
    float peer=girl?smooth(95.272f,95.98f,t)*(1-smooth(96.68f,98.04f,t)):0;
    float catchWeight=girl?pulse(t,95.535f,.144f):0;
    float settle=girl?10.f*study+64.f*crouch+14.f*catchWeight:reading?4.6f*study:0;
    V pelvis(lat+8.4f*crouch,baseHeight-settle,11.6f+6.32f*amount*sinf(2*phase+.23f)-28.f*crouch);
    a.hips=moveTo(pelvis)*yaw(.126f*weight+cant*.63f)*roll(.043f*shift-.017f*study);
    for(int s=0;s<2;s++){
        int side=2*s-1;
        float step=2*floorf((u-s)*.5f)+s;
        float local=u-step;
        const float span=path.stride/H;
        const float step0=(s==0?0.f:-1.f);
        // Every stride ends on a specific world-space mark. The last mark
        // of a stopping visitor remains planted as the chest turns.
        float from=stopped?std::min(step0,step):step;
        float to=stopped?std::min(step0,step+2):step+2;
        auto place=[&](float contact){
            float travel=span*(advance(path,contact+.511f)-advance(path,u));
            float footTurn=stopped?smooth(-2.52f,.13f,contact):0;
            if(fixed)travel=side*(i&1?57.f:-48.f);
            float apart=92*side*width+footTurn*side*10.f;
            if(stopped)travel+=footTurn*side*(girl?-32.f:-47.f);
            return V(apart,0,travel);
        };
        float travel=ease(1.09f,1.978f,local);
        bool stow=fixed||from==to;
        float air=stow?0:sin(PI*sat((local-1.09f)/.91f));
        float stride=stow?0.f:stopped?smooth(.4f,-3.f,step):1.f;
        float plane=stopped?smooth(-2.72f,.02f,mix(from,to,travel)):0;
        V at=mix(place(from),place(to),travel);
        at.x+=side*16*air*stride;
        float kick=smooth(.696f,1.217f,local)*(1-smooth(1.224f,1.902f,local));
        auto strike=[&](float k){return fixed?0.f:stopped?smooth(1.21f,-2.54f,k):1.f;};
        float heel=(1-smooth(.024f,.267f,local))*strike(step)+smooth(1.597f,1.954f,local)*strike(step+2);
        float angle=.453f*kick*stride-.133f*heel;
        float orient=side*.123f+direction*plane;
        // The welt in couture.hpp runs from -49.2 to 161.2. The shoe
        // pitches about the heel, rolls flat, then breaks at the toe.
        Basis heading=yaw(orient);
        float pivot=angle<0?-49.2f:161.2f;
        at+=heading.f*(pivot*(1-cosf(angle)));
        at.y=pivot*sinf(angle)+air*85.46f*stride;
        a.foot[s]=moveTo(at)*heading*pitch(angle);
        a.leg[s]=a.hips.point(88*side*width,3,-2);
        a.ankle[s]=a.foot[s].point(0,78,0);
        a.knee[s]=hinge(a.leg[s],a.ankle[s],423,428,yaw(orient*.68f).f+X*(.088f*side));
        a.support[s]=stow||local<1.09f;
    }
    float bend=girl?.168f*study+.116f*peer+.106f*pulse(t,98.39f,.58f):reading?.107f*study:fixed?.089f:.0f;
    float torsoYaw=cant-.123f*weight+.034f*glance+study*.05f*quiet;
    torsoYaw+=(i==6?.203f:-.156f)*exchange;
    float sway=(.047f+amount*.036f)*quiet*.14f+.022f*shift;
    float updown=2.39f*quiet-2*study;
    auto belt=a.hips.point(1,17+updown,11);
    a.body=moveTo(belt)*yaw(torsoYaw)*pitch(.054f+.029f*amount+bend)*roll(-sway);
    // A step or two before she stops, she notices what is below the glass.
    float curious=girl?smooth(94.314f,95.672f,t):reading?smooth(95.10f,96.917f,t):0;
    float headYaw=girl?-.126f*curious+.162f*peer-.249f*pulse(t,97.616f,.719f):
        reading?-.257f*curious:bag?.118f:fixed?.227f*sinf(t*1.21f+i):.036f;
    headYaw+=(i==6?.714f:-.453f)*exchange;
    float nod=girl?.176f*curious+.073f*pulse(t,96.848f,.541f):reading?.362f*curious:fixed?.199f+.058f*quiet:.071f;
    nod+=exchange*(-.113f+.065f*pulse(t,(i==6?94.272f:94.703f),.212f));
    a.head=a.body*moveTo({0,girl?680.f:670.f,18})*yaw(headYaw+.028f*glance)*pitch(nod-.018f*weight-.177f*peer)*roll(.029f*quiet+.041f*study+.111f*peer);
    if(girl||reading){
        // The child looks from the dark crust to the pale inscription.
        // The companion notices what has stopped her one beat later.
        float attention=girl?smooth(94.293f,95.161f,t):smooth(95.204f,96.322f,t);
        float follow=girl?smooth(96.137f,96.618f,t):smooth(96.318f,97.081f,t);
        V target=girl?mix(V(67,75,-9),V(-104,38,-28),follow):
                      mix(V(96,73,19),V(453,171,414),follow);
        auto d=norm((a.world*a.head).local(target));
        float turn=std::clamp(atan2f(d.x,d.z),-.56f,.56f);
        float dip=std::clamp(-asinf(d.y),-.37f,.37f);
        a.head=a.head*yaw(.484f*turn*attention)*pitch(.508f*dip*attention);
        Basis eye=a.world*a.head*moveTo({0,10,91});
        a.glance=norm(mix(Z,norm(eye.local(target)),attention));
    }
    auto front=a.body.point(2,177,257);
    a.guide=moveTo(front)*yaw(torsoYaw)*pitch(-.765f-.188f*study)*roll(-.11f+.071f*pulse(t,96.48f,.288f));
    float drop=.058f*amount*sinf(phase-.449f);
    int carry=1;
    if(bag){
        a.bag=a.body*moveTo({264,-14+11*shift+18.76f*takeUp(t-.059f),-91+42*sinf(phase-.776f)-8*takeUp(t-.132f)})*roll(.043f+drop)*pitch(.118f*weight)*yaw(-.03f+.053f*shift);
    }else {
        float bounce=girl?pulse(t,95.536f,.095f)-.36f*pulse(t,95.698f,.093f):0;
        a.bag=a.body*moveTo({0,292.f-8.9f*bounce,-171+11.8f*bounce})*pitch(-.039f*weight-.027f*bounce);
    }
    for(int s=0;s<2;s++){
        int side=2*s-1;
        V shoulder=a.body.point(179*side*width,490-side*4.7f*weight,-2);
        float swing=weight*side;
        V wrist=a.body.point(side*width*229,14+52*amount*sq(weight)+13*study,35+183*swing);
        float special=0;
        if(girl){
            special=1;
            if(s==0){wrist=a.body.point(-191,9+11*study+29*amount,32+13*quiet-112*weight);special=.07f;}
            else wrist=grip(a).point(37,-36,14);
        }else if(reading) {
            special=1;
            wrist=leaf(a,float(side)).point(71.f*side,-59.f,-33.f);
        }else if(bag&&side==carry){
            special=1;wrist=grip(a).point(33,-43,10);
        }else if(fixed&&s==(i%2)){
            special=1;wrist=a.body.point(side*(104+58.f*exchange),216+20*quiet+52.f*exchange,
                                          198+33*glance+73.f*exchange);
        }else if(bag){
            wrist=a.body.point(-206,30+44*sq(weight),70-137*weight);
        }
        if(bag&&side>0)shoulder+=a.body.u*(9.8f*takeUp(t));
        a.shoulder[s]=shoulder;
        float L=290,F=246;
        V pole=a.body.dir(V(side*(.311f+.404f*special),-.173f-.733f*special,-1.11f));
        a.elbow[s]=hinge(shoulder,wrist,L,F,pole);
        V fore=norm(wrist-a.elbow[s]);
        V aim=reading?a.guide.f:girl&&s==1?a.body.dir(V(-.36f*side,.868f,.081f)):
            bag&&side==carry?a.body.dir({-.2f,1,.031f}):fore;
        if(reading)aim=norm(a.guide.u*.33f-a.guide.r*(.62f*side)+a.guide.f*.701f);
        a.hand[s]=upright(wrist,norm(mix(aim,fore,(girl||reading||(bag&&side==carry))?.131f:.71f)),a.body.r);
    }
    return a;
}
}
