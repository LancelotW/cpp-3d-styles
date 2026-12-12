#pragma once
#include "stage.h"
#include "polisher.h"
#include "botany.h"
#include "../tessera/continuity.h"
#include "../tessera/specimen.h"

// Local clock for the pickup. It is spliced after PASSENGER by the editor.
// One mechanical thought in the lift, followed by three ellipses in time.
namespace lamplight {
using namespace solaire;
using automatic64::Pose;
using automatic64::timing::drive;
using automatic64::timing::ease;
using automatic64::timing::kick;
using automatic64::timing::bump;
constexpr int car=10, landing=11, trial=12, copper=13, blueHour=14, midnight=15;
constexpr V stamp{.257,0,9.394}, rose{0,0,tessera::axis};
constexpr float rSpoke=.181f;
inline V hd(float q){return october::horiz(q);}
inline V crossbar(float q){return october::side(q);}
inline V flat(V v){return {v.x,0,v.z};}
inline float direction(V line){return atan2f(line.x,-line.z);}
inline float beat(double t){
    // Stage times are floats. Recover the exact tick at the three cuts,
    // while retaining sub-frame times for the shutter and wheel bearings.
    float k=float((t-75.)*24.),frame=roundf(k);
    return abs(k-frame)<.00022f?frame:k;
}
inline int part(float f){return f<138?car:f<168?landing:f<240?trial:f<280?copper:f<320?blueHour:midnight;}
inline float pulse(float f,float u,float v,float in=1.24f,float out=1.76f){
    return float(ease(f,u-in,u+.28f)-ease(f,v-.19f,v+out));
}
inline float progress(float x,float a,float b){
    return float(drive(x,a,a+(b-a)*.29,a+(b-a)*.687,b));
}
inline float curveAt(float x,std::initializer_list<october::Knot> key){
    return october::spline(x,key).x;
}
struct Piece{
    V p;float yaw=0,size=.104f,tilt=0,roll=0,curl=.167f;
    int colour=0xf1330a,seed=519,type=0;
    float floor=.00031f;
    october::Blade blade(Scene&s,int lod)const{
        return october::Blade(s,p,size,yaw,tilt,roll,curl,colour,seed,lod,type,floor);
    }
    V tip(october::UV edge)const{Scene s;return blade(s,3).point(edge);}
};
struct Parts{
    int sprung=0,socket=0,arm=0,optics=0,wire=0,visor=0;
};
struct Gesture {
    Pose p;
    float tilt=.036f,force=0,where=0,extension=0;
    V touch{},target{};
    int key=-1;
    float track=0;
    V base()const{return {p.x,0,p.z};}
    V ahead()const{return hd(float(p.yaw));}
    float rise()const{return .068f+.034f*step(.042f,.537f,tilt)+extension;}
    float advance()const{return .025f+.058f*step(.081f,.59f,tilt);}
    V local(V q)const{
        auto at=automatic64::mount(p,q.x,q.y,q.z);
        return {at.x,at.y,at.z};
    }
    V glass()const{
        float d=advance()+.0818f*cosf(tilt);
        return local({-.045+d*sin(p.turret),.3567f+rise()-.0818f*sinf(tilt),.035+d*cos(p.turret)});
    }
    V optic(float below=0)const{
        float angle=tilt+below;
        V d(sin(p.turret)*cosf(angle),-sinf(angle),cos(p.turret)*cosf(angle));
        return norm(local(d)-local({}));
    }
    // The brass ferrule is 49 mm above the tile. The hook sweeps forward
    // toward its worn end. A low, crumpled margin can meet the horsehair
    // a fraction earlier than the raised point of the same blade.
    static float rake(float y){
        return y>=.025f?.0025f*(.049f-y)/.024f:y>=.010f?
            .0025f+.0115f*(.025f-y)/.015f:.014f+.0074f*step(.010f,.0018f,y);
    }
    void stroke(const Piece& leaf,float blend,float load,int id){
        force=load;key=id;target=leaf.p;
        if(blend<.000001f)return;
        V front=ahead(),side=crossbar(p.yaw),o=base();
        float d=10.f;
        auto test=[&](V q){
            V v=q-o;
            float x=dot(v,side),w=abs(x);
            if(w>.0465f)return;
            float reach=dot(v,front)-rake(q.y)+.21f*max(0.f,w-.032f)
                +max(0.f,w-.041f);
            if(reach<d){d=reach;where=x;touch=q;}
        };
        Scene s;auto b=leaf.blade(s,3);
        // The lateral lobes take the lift nudge. In the hall he rolls the
        // oval leaves through the fan, handing off from tooth to tooth.
        for(int h:{-1,1}){
            if(!leaf.type){
                for(auto uv:tessera::Specimen::edge)test(b.point({uv.x*h,uv.y}));
            }else{
                Lamina paper{b};
                for(int j=0;j<=Lamina::divisions;j++)test(b.point(paper.outline(h,j)));
            }
        }
        if(d>1.f)d=dot(leaf.p-o,front)-leaf.size;
        track=(d-.346f-.001f+.0036f*load)/.18f;
        p.reach=lerp(float(p.reach),std::clamp(track,0.f,1.f),blend);
    }
};
// Passenger 519. The small missing crescent near one edge and the broken
// secondary vein later identify this same specimen in the daylight insert.
inline Piece passenger(float f){
    float glide=progress(f,76,84),flex=bump(f,80.4,2.56),ring=kick(f,83.1,2.96,.13);
    float go=std::max(0.f,f-158.f);
    V p=mix(V(.216,.006,9.45),stamp+Y*.00166f,glide);
    p+=V(.003,0,-.001)*flex+V(.001,0,-.0034)*ring;
    p+=hd(.347f)*(.00137f*go*go);
    return {p,-.644f-.537f*glide-.044f*ring,.104f,
            .031f*flex+.018f*ring,.051f*flex-.013f*ring,.167f+.078f*flex,0xf1330a,519,0,.00126f};
}
inline Gesture inCar(float f){
    Gesture a;auto& p=a.p;
    p=automatic64::pose(75.);
    float sink=progress(f,7,28),slide=progress(f,52,75),seat=progress(f,76,84);
    float lose=progress(f,30,42),caught=progress(f,48,54);
    float g=f-96,up=progress(g,5,12),back=progress(g,15,21),idea=progress(g,26,34);
    float walk=std::max(0.f,g-62),move=.0835f*slide+.00137f*walk*walk;
    p.x=move*sinf(.347f);p.z=10.02f-move*cosf(.347f);
    p.yaw=pi*.10+.028*slide+.020*seat+.0038*kick(f,83.7,3.64,.107)
         -.288*progress(g,31,44)-.012*kick(g,43.5,3.8,.124)
         +.288*progress(g,48,59);
    // The gear continues beyond the bright spot. The body remains behind
    // while the lens, on its own spindle, backs up to find the light again.
    p.turret=.121*sink-.89*lose+.850*caught+.048*kick(f,53.55,3.1,.102)
        -.052*seat-.325*up+.344*back-.422*idea+.309*progress(g,34,44)
        +.060*kick(g,32.7,3.67,.107)-.288*progress(g,47,58);
    a.tilt=.036f+.534f*sink+.026f*kick(f,26.6,4.13,.108)
        -.232f*lose+.283f*caught+.054f*kick(f,53.4,3.76,.126)
        -.091f*seat-.535f*up+.453f*back-.487f*idea+.066f*kick(g,33.1,4.24,.109)
        +.149f*progress(g,48,63);
    p.light=1-.253*progress(f,5,22)-.728*progress(f,33,43)
        +.431*progress(f,48,54)-.192*progress(g,1,10)
        -.174*progress(g,14,21)+.916*progress(g,25,34);
    p.light=std::clamp(p.light,0.,1.);
    a.extension=.021f*up-.021f*back+.046f*idea+.0148f*bump(g,35.67,2.82)
        +.003f*kick(g,37,3,.139)-.029f*progress(g,46,65);
    double level=sink-.37*caught-.55*up+.54*back-.62*idea;
    p.pitch=-.027*level+.009*kick(f,26.3,5.4,.09)-.0054*bump(f,80.4,4.)
        +.0088*kick(f,84.5,3.42,.123)+.012*kick(g,11.3,3.5,.112)
        +.018*idea+.012*kick(g,35,4.23,.119)+.016*bump(g,66,4);
    p.roll=-.011*lose+.011*caught+.008*kick(f,55,4.84,.085)-.012*bump(g,39.3,4.4);
    p.heave=-.0056*level+.0024*kick(f,24,4.23,.1)+.0067*bump(g,35,2.68)
        +.0022*kick(g,36.5,4.53,.136);
    p.reach=.028*slide;
    Piece leaf=passenger(f);
    float deploy=progress(f,62,76)-progress(f,86,93)+progress(g,50,62);
    a.stroke(leaf,deploy,pulse(f,76,84)+progress(g,61.1f,62.2f),519);
    return a;
}
struct Action{float hit,release;};
constexpr Action sorting[]={{7,14},{27,34},{50,58},{62,64}};
constexpr float spokeAngle(int i){return -.5f*pi+float(i-1)*(.25f*pi);}
inline Piece spoke(int i){
    float theta=spokeAngle(i);
    int ink[]={0xf7ae2d,0xffde84,0xf09a17,0xffcf64,0xf4a01b,0xffd47a,0xf0ae2e,0xffcf69};
    return {rose+hd(theta)*rSpoke,theta,.085f-.001f*(i%3),.022f,-.046f+.014f*(i%4),.19f,ink[i],9195+737*i,1};
}
inline Piece trialLeaf(int i,float f){
    Piece w=spoke(i);
    auto e=sorting[i];float q=progress(f,e.hit,e.release);
    float spring=kick(f,e.release-.4,2.41,.131);
    float tap=i==2?1-progress(f,62,64):0;
    V start[]={{-.224,0,.191},{-.217,0,.041},{-.173,0,-.207}};
    float turn[]={.781f,-.307f,-.651f};
    V axis=norm(flat(w.p-V(-.655,0,rose.z)));
    w.p=mix(rose+start[i],w.p,q)-axis*(.0091f*tap-.0031f*spring);
    w.yaw+=turn[i]*(1-q)+.089f*tap+.058f*spring;
    w.tilt+=.113f*sinf(q*pi)+.052f*spring;
    w.roll+=.138f*(i-1)*sinf(q*pi)+.074f*spring;
    return w;
}
inline V pointed(const Piece& l){
    if(!l.type)return l.tip({0,1.111f});
    Scene s;auto blade=l.blade(s,3);return blade.point({.043f*blade.asym*sinf(4.f),1.13f});
}
inline Gesture firstThree(float f){
    Gesture a;auto& p=a.p;
    auto toe=[&](int i,float at){return flat(pointed(trialLeaf(i,at)));};
    p.x=-.679;p.z=rose.z;p.light=1;p.spin=.363;
    V target[3];
    for(int k=0;k<3;k++)target[k]=mix(toe(k,-1),toe(k,70),.5f);
    float yaw0=direction(target[0]-a.base()),yaw1=direction(target[1]-a.base()),yaw2=direction(target[2]-a.base());
    // A small steering correction as each curved margin takes the load.
    // Keep the next leaf clear of the two big idling polishing pads.
    yaw0-=.094f*progress(f,8.5f,13.7f);
    yaw1+=.055f-.117f*progress(f,27,34);
    yaw2+=.106f*progress(f,51,56);
    float t=progress(f,15.4f,24.6f),u=progress(f,35.3f,46.9f);
    p.yaw=lerp(lerp(yaw0,yaw1,t),yaw2,u)+.012*kick(f,24,2.73,.135)+.014*kick(f,46.2,3.6,.110);
    p.roll=-.014*bump(f,19,3.22)+.009*kick(f,24,3.7,.106)-.016*bump(f,39,3.93)+.011*kick(f,45,4.25,.092);
    p.reach=.019;
    float head1=progress(f,13.5,20.6),head2=progress(f,32.7,41.9);
    p.turret=lerp(lerp(yaw0,yaw1,head1),yaw2,head2)-p.yaw-.087f
              +.46*progress(f,65,71);
    a.tilt=.599f+.088f*(1-cosf(.107f*f))-.21f*progress(f,65,72);
    int j=f<20?0:f<41?1:2;auto e=sorting[j];
    float stop=j==2?60.f:e.release+4.4f;
    float advance=progress(f,e.hit-5.8f,e.hit)-progress(f,e.release+.3f,stop);
    float force=pulse(f,e.hit,e.release);
    if(j==2){
        advance=progress(f,e.hit-5.8f,e.hit)-.18f*(progress(f,58.35f,60.1f)-progress(f,60.1f,62.f))
            -progress(f,64,69);
        force+=pulse(f,62,64);
    }
    Piece leaf=trialLeaf(j,f);
    a.stroke(leaf,advance,force,j);
    p.pitch=-.0082*force+.0102*kick(f,e.release-.1,3.03,.108);
    p.heave=-.0022*force+.0013*kick(f,e.release,2.97,.11);
    return a;
}
Gesture lateShift(float f);
inline Gesture motion(double t){
    float f=beat(t);
    return f<168?inCar(f):f<240?firstThree(f-168):lateShift(f-240);
}
}
