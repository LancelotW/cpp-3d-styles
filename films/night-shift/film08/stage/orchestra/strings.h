#pragma once
#include "phrasing.h"

namespace orchestra { namespace shop {

// The same luthier's form is used for the four instruments, with a different
// scale, neck angle, heel and pin. In instrument space x crosses the strings,
// y faces the soundboard and z is distance from the tail, measured in bouts.
struct Fiddle {
    Basis form;
    float scale,ribs,arch,bridge,bridgeTop,stop,station;
    int played,finger;
    V pluck;float snap;
    V strand(int which,float z)const{
        const float x=(which-1.5f)*.029f;
        float u=clamp1((z-bridge)/(stop-.176f-bridge));
        float y=bridgeTop+.0075f-.0048f*std::abs(which-1.5f);
        return at(lerp(x,.634f*x,u),lerp(y,.089f,u),z);
    }
    V hair,horse,tip,stick,grip,hold,contact,pin;
    bool upright,bass,viola;
    V at(float x,float y,float z)const{return form(x*scale,y*scale,z*scale);}
    float width(float a)const{
        struct Node{float z,w;};
        static constexpr Node curve[]={
            {0,.012f},{.009f,.093f},{.036f,.174f},{.082f,.233f},{.144f,.274f},{.205f,.286f},
            {.266f,.281f},{.322f,.257f},{.358f,.237f},{.391f,.218f},{.403f,.229f},
            {.414f,.177f},{.451f,.149f},{.508f,.142f},{.555f,.155f},{.587f,.182f},
            {.610f,.221f},{.619f,.204f},{.652f,.222f},{.710f,.241f},{.777f,.246f},
            {.852f,.224f},{.917f,.186f},{.961f,.131f},{.989f,.083f},{1,.035f}};
        int k=0;while(k<24&&curve[k+1].z<a)++k;
        float u=clamp1((a-curve[k].z)/(curve[k+1].z-curve[k].z));
        return lerp(curve[k].w,curve[k+1].w,u)*(bass&&a>.62f?1.f-.1f*sm(.62f,1.f,a):1.f);
    }
    float top(float x,float s)const{
        float v=x/width(s);
        return arch*std::max(0.f,1.f-v*v)*(.29f+.71f*sinf(3.14159f*s));
    }
    V skin(float x,float s,float dz=.0015f)const{return at(x,top(x,s)+dz,s);}
};
// The lead, inner parts and ground are taken from the original score.
// In the high strings the four positions are counted from the treble side.
// In particular the E at the top of the run is a stopped fourth finger.
struct Fingering { int string,finger,semitones; };
inline Fingering table(int midi,int high) {
    int string=std::clamp((high-midi+6)/7,0,3);
    int semitones=std::clamp(midi-(high-7*string),0,7);
    if(!semitones&&string<3) {++string;semitones=7;}
    int finger=semitones<3?0:semitones<5?1:semitones<7?2:3;
    return {string,finger,semitones};
}
struct Reading {
    Fingering fingering;
    float cant;
};
inline Reading reading(const Member& a,const Beat& b) {
    float at=b.note;
    bool closing=b.time>=50;
    if(closing)at-=12.f;
    int key=0,next=0;
    float change=0.f;
    int high=a.job==Violin?76:69;
    if(a.job==Violin) {
        constexpr int tune[]={67,71,74,72,71,69,67,69,72,76,74,72,71,69,66};
        int j=0;
        while(j<14&&at+.00001f>=float(OrchestraCadence::lead120[j+1])*2.f)++j;
        key=tune[j];next=tune[std::min(14,j+1)];
        if(j<14){
            float turn=float(OrchestraCadence::lead120[j+1])*2.f;
            change=sm(turn-.163f,turn,at);
        }
        if(closing&&at>=9.f) {key=at<9.5f?69:66;next=key;change=0;}
        if(b.time>=54.f){key=79;next=79;}
    }else{
        int bar=std::clamp(int(at/3),0,3),beat=int(at)%3;
        constexpr int harmony[4][4]={{43,55,59,62},{40,55,59,64},{45,57,60,64},{38,54,60,62}};
        if(a.job==Cello||a.job==Bass) {
            high=a.job==Cello?57:43;
            if(a.job==Bass)key=harmony[bar][0]-12;
            else key=harmony[bar][beat?1:0];
            if(b.time>=54.f)key=a.job==Bass?31:(a.i%2?55:62);
        } else key=b.time>=54.f?(a.i%2?67:71):harmony[bar][2+(a.i%2)];
        next=key;
        if(b.time<53.333334f) {
            int nextBar=std::min(3,bar+(beat==2));
            if(a.job==Cello)next=harmony[nextBar][beat==2?0:1];
            else if(a.job==Viola)next=harmony[nextBar][2+(a.i%2)];
            float fraction=at-floorf(at);
            change=sm(.585f,1.f,fraction);
        }
    }
    if(a.job==Bass){
        // The deep bass is tuned in fourths and carries a low-D extension.
        if(key==33)return {{2,-1,0},0};
        return {{3,key==31?1:key==28?-1:0,key-28},0};
    }
    auto now=table(key,high),up=table(next,high);
    auto angle=[](int j){return j==0?.225f:j==1?.079f:j==2?-.079f:-.225f;};
    return {now,lerp(angle(now.string),angle(up.string),change)};
}
inline float plucking(const Beat& b) {
    if(!b.active)return 0.f;
    float beat=b.time>=54.f?(b.time-54.f)*3.f:b.note;
    float bar=beat-3.f*floorf((beat+.00001f)/3.f);
    return bell(-.02f,.242f,.31f,.88f,bar);
}
inline Fiddle rigStrings(const Member& a,const Player& p,const Beat& b) {
    Fiddle q={}; const Basis& r=a.seat;
    Reading part=reading(a,b);
    q.bass=a.job==Bass;q.viola=a.job==Viola;q.upright=q.bass||a.job==Cello;
    q.scale=q.bass?1.088f:q.upright?.712f:q.viola?.406f:.367f;
    q.ribs=q.upright?.142f:.099f;q.arch=q.upright?.036f:.047f;
    q.bridge=.552f;q.bridgeTop=q.upright?.150f:.142f;
    q.stop=q.bass?1.676f:q.upright?1.642f:1.682f;
    float phase=a.phase;
    const float pulse=b.pressure*.007f;
    float playing=1.f;
    if(b.time>=16.f&&b.time<46.f)
        playing=(1-sm(16.08f,16.416667f,b.time))+sm(45.53f,46.f,b.time);
    if(b.time>=54.f)playing=1-sm(54.65f,55.33f,b.time);
    if(!q.upright) {
        float tilt=.49f+.093f*rs(a.i,12)+.053f*b.drift+.12f*b.release;
        float rise=.04f+b.tip*.28f+.09f*rs(a.i,18)-.67f*b.release;
        V axis=unit(r.f*cosf(tilt)+r.l*sinf(tilt)+Y*rise);
        V across=unit(r.l*cosf(tilt)-r.f*sinf(tilt));
        V up=orth(Y,axis);
        float roll=(a.i==4?-.29f:-.122f)+rs(a.i,21)*.107f;
        if(a.job==Violin)roll=lerp(roll,.265f+rs(a.i,21)*.067f,1-b.release);
        if(a.job==Viola)roll=lerp(roll,.128f+rs(a.i,21)*.052f,playing);
        V w=across*cosf(roll)+up*sinf(roll), n=up*cosf(roll)-across*sinf(roll);
        V origin=p.neck+r.vec(.052f,-.011f-.162f*b.release,.014f)+n*pulse;
        q.form={origin,w,n,axis};
    } else {
        float leaning=(q.bass?.306f:.194f)+.028f*sinf(phase)+b.drift*.82f;
        V axis=unit(Y+r.l*leaning-r.f*(q.bass?.185f:.222f));
        V n=orth(r.f,axis), w=unit(cross(n,axis));
        if(dot(w,r.l)<0)w=-w;
        q.pin=r(q.bass?-.197f:-.014f,.001f,q.bass?.382f:.538f);
        V origin=q.pin+axis*(q.bass?.316f:.31f);
        q.form={origin,w,n,axis};
    }
    float contact=q.bridge+(q.bass?.091f:.053f);
    q.contact=q.at(0,q.bridgeTop,contact);
    V w=q.form.l,n=q.form.u,d=q.form.f;
    // Change of string pivots about the hair contact. Fingers, frog and
    // right elbow follow from this one solved point.
    float cant=q.upright?.045f*rs(a.i,93)+b.tip*.84f:
              .48f+.052f*rs(a.i,19)+b.tip+(.11f-b.stroke*.084f);
    float easeDown=b.release;
    float onString=part.cant+b.tip*.24f+.0067f*rs(a.i,19);
    if(a.job==Violin||a.job==Cello)cant=onString;
    if(a.job==Viola)cant=lerp(cant,onString,playing);
    cant=lerp(cant,q.upright?.59f:1.18f,easeDown);
    V direction=unit(w*cosf(cant)+n*sinf(cant)+d*(.010f*rs(a.i,51)));
    V lift=unit(n*cosf(cant)-w*sinf(cant));
    // Solve the tangent of the supported string, even when the bow
    // changes its cant. Its hair clears the neighbouring strings and the
    // point on the stick stays continuous through a change of string.
    float support=-1.f;
    for(int j=0;j<4;++j) {
        float reach=dot(q.strand(j,contact)-q.contact,lift);
        if(reach>support){support=reach;q.played=j;}
    }
    q.contact+=lift*(support+(q.upright?.00131f:.00082f));
    float draw=(q.bass?.063f:.090f)+(q.bass?.375f:.475f)*b.stroke;
    float length=q.bass?.661f:q.upright?.733f:.762f;
    V point=q.contact+n*(b.bowOff*(q.upright?.41f:1.f))-r.l*(.06f*b.release);
    if(q.upright)point+=Y*(b.bowOff*(q.bass?.76f:.47f));
    V frog=point-direction*draw;
    V end=frog+direction*length;
    q.station=1.207f+(q.upright?.051f:.042f)*b.fingers;
    q.finger=part.fingering.finger;
    if(!q.upright){
        float stop=q.bridge+(q.stop-.176f-q.bridge)*exp2f(-part.fingering.semitones/12.f);
        float span=.0185f*(1.5f-q.finger);
        float centre=stop-span/q.scale;
        float weight=a.job==Violin?1.f:playing;
        q.station=lerp(q.station,std::clamp(centre,1.154f,1.338f)+b.fingers*.0062f,weight);
    }
    if(q.bass){
        q.played=part.fingering.string;
        q.finger=part.fingering.finger;
        q.station=1.222f+.043f*(3-part.fingering.semitones);
        q.snap=plucking(b);
        q.pluck=q.strand(q.played,.816f+.015f*sinf(a.phase));
    }
    V hold=q.strand(q.played,q.station);
    if(b.release>0.f){
        V answer=unit(-r.l*.218f+Y*.954f+r.f*.27f+r.l*(b.accord*.14f));
        V rest=p.hip+r.vec(-.265f,.245f+.051f*b.accord,.286f);
        V replacement=rest+answer*length;
        frog=mix(frog,rest,easeDown);end=mix(end,replacement,easeDown);
        direction=unit(end-frog);end=frog+direction*length;
        lift=orth(mix(lift,r.f,easeDown),direction);
    }
    if(q.bass) {
        // The bow rides in a leather quiver beside the tailpiece. The
        // downbeat is plucked, leaving room for the cello bow underneath.
        frog=q.at(.213f,.057f,.611f);
        direction=unit(-d-w*.159f+n*.037f);
        lift=orth(n,direction);
        end=frog+direction*length;
    }
    q.hair=frog;q.tip=end;q.horse=direction;q.stick=lift;
    q.grip=frog+direction*.043f+lift*(q.bass?.026f:.021f);
    q.hold=hold;
    return q;
}

inline void soundboard(const Member& a,const Fiddle& q,M varnish) {
    // Real corners are preserved at the ends of the two C bouts. The
    // edge strips are pressed over the rib before the dark purfling goes in.
    static constexpr float outline[]={
        0,.004f,.009f,.018f,.027f,.036f,.05f,.065f,.082f,.103f,.122f,
        .144f,.171f,.205f,.235f,.266f,.296f,.322f,.344f,.358f,.376f,
        .391f,.403f,.414f,.431f,.451f,.477f,.508f,.533f,.555f,.573f,
        .587f,.60f,.610f,.619f,.634f,.652f,.68f,.71f,.742f,.777f,.81f,
        .834f,.852f,.881f,.90f,.917f,.94f,.961f,.977f,.989f,.995f,1};
    const int n=a.near?int(std::size(outline))-1:30;
    const int m=a.i==4?12:a.near?8:4;
    const float rim=q.upright?.008f:.012f;
    auto plate=[&](float s,float f){float x=q.width(s)*f;return q.skin(x,s,0.f);};
    auto normal=[&](float s,float v){
        float slope=-2*q.arch*v/q.width(s)*(.29f+.71f*sinf(3.14159f*s));
        float longitudinal=q.arch*2.23f*(1.f-v*v)*cosf(3.14159f*s);
        return unit(q.form.u-q.form.l*slope-q.form.f*longitudinal);
    };
    float last=0;
    for(int k=0;k<n;++k) {
        float s=a.near?outline[k+1]:float(k+1)/n;
        for(int j=0;j<m;++j){
            float u=2.f*j/m-1,v=2.f*(j+1)/m-1;
            V p=plate(last,u),a1=plate(s,u),b1=plate(s,v),r=plate(last,v);
            V pn=normal(last,u),an=normal(s,u),bn=normal(s,v),rn=normal(last,v);
            M c=varnish*(.978f+.024f*rs(k+9,j+53)+.041f*(1-std::abs(.5f*(u+v))));
            smooth(p,a1,b1,pn,an,bn,c);smooth(p,b1,r,pn,bn,rn,c);
        }
        for(int side:{-1,1}) {
            float w0=q.width(last)*side,w1=q.width(s)*side;
            V p=plate(last,side),r=plate(s,side);
            V x=q.at(w0,-q.ribs,last),y=q.at(w1,-q.ribs,s);
            quad(p,r,y,x,color(mahog,varnish,.34f)*(.87f+.105f*rs(k,409)));
            if(a.near) {
                V lip=q.form.l*(q.scale*side*.008f),step=q.form.u*(q.scale*.0063f);
                V A=p+lip-step*.44f,B=r+lip-step*.44f;
                quad(p,r,B,A,varnish*1.04f);
                quad(A,B,B-step,A-step,color(walnut,varnish,.48f));
                line(A,B,q.scale*.0024f,varnish*(1.f+.19f*rs(k+19,a.i)));
                line(A-step,B-step,q.scale*.0019f,mahog);
                V a0=x+lip,b0=y+lip;
                quad(x,y,b0,a0,walnut);
                quad(a0,b0,b0+step,a0+step,rosin*.82f);
            }else line(p,r,q.scale*rim*.50f,walnut*.80f);
            line(x,y,q.scale*rim*.47f,nut);
            if(a.near||q.upright) {
                line(q.skin(w0*.939f,last,.0022f),q.skin(w1*.939f,s,.0022f),q.scale*.0034f,nut);
                line(q.skin(w0*.963f,last,.002f),q.skin(w1*.963f,s,.002f),q.scale*.0018f,amber*1.15f);
            }
        }
        quad(q.at(-q.width(last),-q.ribs,last),q.at(-q.width(s),-q.ribs,s),
             q.at(q.width(s),-q.ribs,s),q.at(q.width(last),-q.ribs,last),varnish*.82f);
        last=s;
    }
    for(float z:{0.f,1.f}) {
        float w=q.width(z);
        quad(q.at(-w,0,z),q.at(w,0,z),q.at(w,-q.ribs,z),q.at(-w,-q.ribs,z),mahog);
    }
    // The joint and irregular flame in the two halves of the spruce table.
    for(int j=-6;j<=6;++j){
        if(!a.near&&std::abs(j)>2)continue;
        float x=j*.017f+.001f*rs(a.i,71+j);
        float lo=.103f+.062f*rnd(a.i,52+j),hi=.89f-.079f*rnd(a.i,63+j);
        V last=q.skin(x,lo,.0013f);
        for(int k=1;k<=7;++k){float s=lerp(lo,hi,k/7.f);V next=q.skin(x+.0011f*sinf(s*9+j),s,.0012f);
            line(last,next,q.scale*(j==0?.0016f:.00079f),varnish*((j%3==0)?.72f:1.095f));last=next;
        }
    }
    // A tapering incision anchored to the crown of the soundboard. The
    // two navels are pierced separately and the knife turns at the notches.
    struct Slit{float x,z,w;};
    constexpr Slit slit[]={
        {.142f,.357f,.007f},{.136f,.348f,.006f},{.123f,.345f,.0041f},
        {.112f,.351f,.0038f},{.108f,.363f,.004f},{.114f,.381f,.0051f},
        {.122f,.399f,.0062f},{.123f,.415f,.0071f},{.119f,.438f,.0072f},
        {.111f,.470f,.0076f},{.102f,.501f,.007f},{.092f,.529f,.0067f},
        {.081f,.557f,.006f},{.072f,.577f,.005f},{.071f,.59f,.004f},
        {.078f,.602f,.0036f},{.092f,.605f,.0046f},{.099f,.595f,.0066f}
    };
    for(float side:{-1.f,1.f}){
        auto point=[&](float x,float t){return q.skin(x*side,t,.0029f);};
        V A{},B{};
        for(int j=0;j<int(std::size(slit));++j) {
            Slit s=slit[j],prev=slit[std::max(0,j-1)],next=slit[std::min(int(std::size(slit))-1,j+1)];
            float dz=next.z-prev.z,dx=next.x-prev.x;
            float r=s.w/sqrtf(dz*dz+dx*dx);
            V a1=point(s.x-dz*r,s.z+dx*r),b1=point(s.x+dz*r,s.z-dx*r);
            if(j) {
                quad(A,B,b1,a1,pitch);
                if(a.near)line(B,b1,.00045f,nut);
            }
            A=a1;B=b1;
        }
        tri(point(.098f,.464f),point(.111f,.465f),point(.11f,.477f),pitch);
        tri(point(.13f,.474f),point(.112f,.474f),point(.114f,.463f),pitch);
        egg(point(.142f,.357f),{q.scale*.014f,q.scale*.004f,q.scale*.014f},pitch,q.form.l,q.form.u,9,4);
        egg(point(.099f,.595f),{q.scale*.011f,q.scale*.0031f,q.scale*.011f},pitch,q.form.l,q.form.u,9,4);
    }

}

inline void fittings(const Member& a,const Fiddle& q,M maple) {
    auto p=[&](float x,float y,float s){return q.at(x,y,s);};
    V L=q.form.l,H=q.form.u,D=q.form.f;
    float k=q.scale, arc=q.stop;
    float top=q.bridgeTop,foot=q.bridge;
    if(q.upright) {
        rod(q.pin,q.form.o+q.form.f*.035f,.0068f,silver,6);
        rod(q.pin,q.pin+q.form.f*.022f,.014f,shoe,6);
    }
    // Pegbox neck with inset ebony fingerboard, heel, and two planes of scroll.
    rod(p(0,-.022f,.92f),p(0,.034f,arc-.184f),.063f*k,.034f*k,maple,9);
    rod(p(0,-.018f,.98f),p(0,-.083f,.954f),.056f*k,walnut,7);
    V n0=p(-.065f,.113f,.676f),n1=p(.065f,.113f,.676f);
    V n2=p(.041f,.081f,arc-.179f),n3=p(-.041f,.081f,arc-.179f);
    quad(n0,n1,n2,n3,ebony);
    V thickness=H*(.02f*k);
    quad(n0,n0-thickness,n3-thickness,n3,ebony*.81f);
    quad(n1,n1-thickness,n2-thickness,n2,ebony*.81f);
    quad(n0-thickness,n1-thickness,n2-thickness,n3-thickness,ebony);
    quad(n0,n1,n1-thickness,n0-thickness,onyx);
    rod(p(0,.034f,arc-.181f),p(0,-.02f,arc-.014f),k*.047f,k*.039f,nut,9);
    V scroll=p(0,.01f,arc);
    egg(scroll,{.058f*k,.063f*k,.060f*k},maple,L,H,a.near?15:10,a.near?8:6);
    // The peg box is open between dark maple cheeks. Two relief spirals
    // of differing radii rise from the throat to the eye of the scroll.
    if(a.near){
        quad(p(-.02f,.074f,arc-.172f),p(.02f,.074f,arc-.172f),
             p(.02f,.039f,arc-.051f),p(-.02f,.039f,arc-.051f),nut*.55f);
        rod(p(-.043f,.086f,arc-.177f),p(.043f,.086f,arc-.177f),.0058f*k,ebony,7);
    }
    for(float side:{1.f,-1.f}){
        V centre=scroll+L*(.049f*k*side);
        if(a.near) {
            rod(p(side*.032f,.047f,arc-.174f),p(side*.029f,.02f,arc-.038f),
                 .015f*k,.013f*k,maple,7);
            auto turn=[&](float u){
                float theta=-.55f+u*tau*1.37f,r=lerp(.054f,.009f,u)*k;
                return centre+L*(side*k*(-.013f+.03f*u))+H*(cosf(theta)*r)+D*(sinf(theta)*r);
            };
            V last=turn(0);
            for(int j=1;j<=23;++j) {
                V next=turn(j/23.f);
                rod(last,next,.0061f*k,maple*1.08f,6,false);
                line(last+D*(.0047f*k),next+D*(.0047f*k),.0021f*k,nut);
                last=next;
            }
            rod(centre,centre+L*(.019f*k*side),.011f*k,walnut,8);
            egg(centre+L*(.017f*k*side),{k*.004f,k*.007f,k*.007f},maple*.76f,L,H,8,3);
        } else {
            loop(centre,H*(.039f*k),D*(.041f*k),.0063f*k,nut,13);
            egg(centre,{.012f*k,.019f*k,.018f*k},walnut,L,H,7,3);
        }
    }
    for(int j=0;j<4;++j){
        int side=j%2?1:-1;
        V pin=p(0,.022f-j*.012f,arc-.158f+.034f*j);
        V end=pin+L*(k*side*(q.upright?.094f:.112f));
        rod(pin,end,.0094f*k,ebony,6);
        egg(end,{k*.019f,k*.031f,k*.023f},q.bass?brass:onyx,L,D,7,4);
    }
    // Tailpiece tapers into the button. The bridge is a maple tracery,
    // widened by a few millimetres for the scale of a carved puppet.
    V tail=p(0,.082f,.312f);
    quad(p(-.039f,.053f,.012f),p(.039f,.053f,.012f),p(.075f,.087f,.312f),p(-.075f,.087f,.312f),ebony);
    rod(p(-.072f,.086f,.30f),p(.072f,.086f,.30f),.009f*k,onyx,7);
    rod(p(0,.03f,.019f),p(0,-.042f,-.016f),.014f*k,ebony,6);
    if(!q.upright){
        V chin=p(-.119f,.054f,.12f);
        egg(chin,{k*.117f,k*.028f,k*.103f},ebony,L,H,11,5);
        rod(p(-.164f,.052f,.038f),p(-.164f,-.082f,.038f),.006f*k,brass,5);
        rod(p(-.086f,.055f,.019f),p(-.086f,-.095f,.019f),.006f*k,brass,5);
    }
    M cut{211,150,78,WOOD};
    for(float side:{-1.f,1.f}){
        V a0=p(side*.049f,.033f,foot),a1=p(side*.034f,top-.013f,foot);
        rod(a0,a1,.013f*k,.022f*k,cut,6);
        rod(a0-L*(.024f*k),a0+L*(.024f*k),.011f*k,cut,5);
    }
    box(p(0,top-.029f,foot),L*(.073f*k),H*(.023f*k),D*(.007f*k),cut);
    rod(p(-.069f,top-.008f,foot),p(0,top,foot),.0098f*k,cut,6);
    rod(p(.069f,top-.008f,foot),p(0,top,foot),.0098f*k,cut,6);
    for(float face:{-1.f,1.f}) {
        float z=foot+.0079f*face;
        V A=p(-.012f,top-.028f,z),B=p(.012f,top-.028f,z);
        tri(A,B,p(0,top-.044f,z),nut*.63f);
        for(float s:{-1.f,1.f}) {
            egg(p(s*.0069f,top-.027f,z),{.0069f*k,.007f*k,.0029f*k},nut*.71f,L,H,8,4);
            if(a.near){
                tri(p(s*.072f,top-.023f,z),p(s*.049f,top-.033f,z),p(s*.072f,top-.046f,z),nut*.63f);
                wire(p(s*.046f,top-.025f,z),p(s*.031f,top-.033f,z),p(s*.043f,top-.041f,z),.0038f*k,nut*.61f,6);
            }
        }
    }
    for(int j=0;j<4;++j) {
        float xx=(j-1.5f)*.029f,rr=.00047f+(3-j)*.00013f+(q.upright?.00028f:0.f);
        V low=tail+H*(.015f*k)+L*(k*xx*1.13f);
        V crest=q.strand(j,foot),end=q.strand(j,arc-.176f);
        line(low,crest,rr,j==0?brass:gut);
        line(crest,end,rr,j==0?brass:silver);
        V pin=p((j%2?.03f:-.03f),.03f-j*.012f,arc-.158f+.034f*j);
        line(end,pin,rr*.82f,j==0?brass:silver);
        if(a.near) {
            V screw=low-D*(.02f*k)+H*(.009f*k);
            rod(low,screw,.0046f*k,silver,6);
            rod(screw-H*.002f,screw+H*.002f,.0082f*k,brass,7);
            egg(low,{k*.0074f,k*.0074f,k*.0074f},silver,L,H,6,3);
            V tip=mix(end,crest,.041f);
            rod(end,tip,rr*1.11f,j%2?mahog:shoe,5,false);
        }
    }
}
inline void bow(const Member& a,const Fiddle& q,const Beat& b) {
    V d=q.horse,l=q.stick,h=q.hair,t=q.tip;
    V face=unit(cross(d,l));
    float k=q.bass?1.24f:1.f;
    float r=.0037f*k;
    V heel=h+l*(.021f*k),nose=t+l*(.017f*k);
    M cane{123,56,25,VARNISH};
    box(h+d*.027f+l*.011f,d*.029f,l*.012f,face*.008f,ebony);
    box(h+d*.056f+l*.006f,d*.005f,l*.006f,face*.0087f,silver);
    rod(heel-d*.051f,heel-d*.029f,.0071f*k,ebony,7);
    rod(heel-d*.031f,heel+d*.074f,.0053f*k,.0051f*k,walnut,8);
    for(int j=0;j<4;++j)
        rod(heel+d*(.057f+.006f*j),heel+d*(.059f+.006f*j),.0062f*k,j==3?brass:silver,6,false);
    ribbon(heel+d*.072f,mix(heel,nose,.55f)-l*(.020f+.003f*b.pressure),nose,r,.00256f*k,cane,a.near?10:6,6);
    quad(t-face*.0051f,t+face*.0051f,h+face*.0051f,h-face*.0051f,gut);
    line(t,h,.00154f*k,gut);
    if(a.near) {
        for(int j:{-2,-1,1,2}) {
            V offset=face*(j*.002f)+l*.00034f;
            line(t+offset,h+offset,.00037f*k,j%2==0?gut*.883f:gut*1.08f);
        }
        rod(heel+d*.053f,heel+d*.095f,.00543f*k,shoe,8);
        for(int j=0;j<8;++j) {
            V at=heel+d*(.095f+.0027f*j)-l*(.0016f+.00016f*j);
            rod(at,at+d*.0018f,.00492f*k,j%2==0?silver:brass,6,false);
        }
    }
    rod(t,nose,.0045f*k,.0062f*k,mahog,6);
    tri(t,t-d*.016f+l*.004f,nose,gut);
    if(a.near)for(float side:{-1.f,1.f})
        egg(h+d*.026f+l*.011f+face*(.0081f*side),{.0041f,.0041f,.0014f},gut,d,l,6,3);
}
inline void fiddle(const Member& a,const Fiddle& q,const Beat& b) {
    M maple=color(rosin,amber,.12f+.8f*rnd(a.i,614));
    if(q.bass)maple=color(maple,walnut,.35f);
    soundboard(a,q,maple);fittings(a,q,maple);bow(a,q,b);
    if(q.bass){
        V low=q.tip+q.horse*.016f,high=low-q.horse*.315f;
        rod(low,high,.021f,.034f,shoe,10);
        rod(high-q.horse*.009f,high+q.horse*.011f,.036f,mahog,10);
        line(low+q.stick*.021f,high+q.stick*.034f,.0016f,walnut);
        for(float v:{.14f,.89f}){
            V knot=mix(low,high,v);
            V hook=q.at(.072f,.077f,.043f+.286f*v);
            rod(knot,hook,.0057f,shoe,6);
            egg(hook,{.007f,.005f,.008f},brass,q.form.l,q.form.u,7,3);
        }
    }
}
} }
