#pragma once
#include "stock.h"
#include "cadence.hpp"

namespace orchestra { namespace shop {

struct Beat {
    float time, stroke, pressure, drift, drive, tip, shoulder, head, lean, bowOff, release, look, eyes, blink, breath, fingers, hand, note, accent, accord;
    bool active;
};
inline float partial(float a,float b,float seconds) {
    float x=clamp1((seconds-a)/(b-a));
    return .62f*x+.38f*x*x*(3-2*x);
}
inline float phrase(float seconds,int voice,float flex){
    // The first desk leads. In the weak beats, the heel stays nearer the
    // stick's middle so the next accented note can take a long stroke.
    constexpr float treble[]={.14f,.89f,.38f,.65f,.11f,.72f,.34f,.88f,.41f,.74f,.13f,.68f,.26f};
    constexpr float lower[]={.18f,.74f,.42f,.78f,.17f,.58f,.26f,.83f,.44f,.73f,.11f,.7f,.45f};
    const float* positions=voice?lower:treble;
    int k=std::clamp(int(seconds*2+.00001f),0,11);
    // A weighted first beat and two short answering bows. The hand
    // continues its smaller recovery after the string has stopped speaking.
    float span=k%3==0?.865f:.615f;
    float u=partial(.5f*k,.5f*(k+span),seconds);
    u=.88f*u+.12f*partial(.5f*k,.5f*(k+1),seconds);
    return lerp(positions[k],positions[k+1],u)*.92f+.04f+flex*sinf(u*tau*.5f)*.02f;
}
inline float melody(float local,bool fast) {
    // Bow reversals come directly from the composer's note onsets. A shorter
    // note takes less hair. The brisk return has its own, shorter envelope.
    constexpr float marks[]={.103f,.846f,.453f,.749f,.146f,.899f,.59f,.896f,
                             .192f,.519f,.233f,.838f,.264f,.654f,.329f,.846f};
    int i=0;
    while(i<14&&local>=OrchestraCadence::lead120[i+1]) ++i;
    float end=i<14?float(OrchestraCadence::lead120[i+1]):5.91667f;
    float u=partial(float(OrchestraCadence::lead120[i]),end,local);
    return .49f+(lerp(marks[i],marks[i+1],u)-.49f)*(fast?.76f:1.f);
}
inline float bowPattern(const Member& player,float music,bool faster) {
    if(player.job==Violin)return melody(music,faster);
    if(player.job==Bass) {
        float bar=music/1.5f;
        int first=int(bar);
        float draw=partial(0,.581f,bar-first);
        return lerp(.23f,.72f,(first&1)?1-draw:draw);
    }
    if(player.job==Viola||player.job==Cello) {
        float b=phrase(music,player.job==Cello,rs(player.i,48));
        return .49f+(b-.49f)*(faster?.815f:1.f);
    }
    // Swells in the winds are in half notes, breath in the brass is by bar.
    float length=player.job>=Horn?1.5f:1.f;
    return .5f-.29f*cosf(music*tau/(2*length));
}
inline float releaseLine(const Member& player,float seconds) {
    // The wrapper takes the trill while the strings continue the tune.
    // The two separate final cuts are A4 and F sharp, an eighth apart.
    float previous=bowPattern(player,6.f,true);
    if(player.job==Violin) {
        if(seconds<53.f) {
            float local=(seconds-50.f)*1.5f;
            float seed=melody(0,true);
            return 1.f-melody(local,true)+(previous-(1.f-seed))*(1-sm(0,.46f,local));
        }
        float before=1.f-melody(4.5f,true);
        if(seconds<53.f+1.f/6)return lerp(before,.697f,partial(53,53.f+1.f/6,seconds));
        return lerp(.697f,.229f,partial(53.f+1.f/6,float(OrchestraCadence::sweetLanding),seconds));
    }
    float beat=std::min(10.f,(seconds-50.f)*3.f);
    if(player.job==Bass) {
        float bar=beat/3.f;
        int first=int(bar);float u=partial(0,.57f,bar-first);
        return lerp(.23f,.72f,(first&1)?1-u:u);
    }
    if(player.job> Bass)return .5f+(previous-.5f)*cosf(beat*tau/6);
    static constexpr float end[]={.715f,.32f,.767f,.31f,.486f,.307f,.59f,.22f,.694f,.19f};
    int k=std::clamp(int(beat),0,9);
    return lerp(k?end[k-1]:previous,end[k],partial(k,k+1,beat));
}
inline Beat performance(const Member& a,float t) {
    Beat b={};
    float phase=a.phase,lag=.017f*rs(a.i,48);
    constexpr float halt1=5.9166667f,halt2=16.4166667f;
    constexpr float fall=float(OrchestraCadence::sweetLanding);
    bool late=t>=46.f;
    float beat=0.f;
    if(t<14.f) {
        float live=std::min(halt1,t);
        float ready=sm(13.514f,14.f,t);
        b.stroke=lerp(bowPattern(a,live,false),bowPattern(a,0,false),ready);
        beat=lerp(live*2.f,12.f,ready);
    } else if(t<46.f) {
        float live=std::min(halt2,t)-14.f;
        float check=sm(2.275f,halt2-14.f,live);
        b.stroke=lerp(bowPattern(a,live,false),.665f,check);
        b.stroke+=.052f*bell(26.16f,26.41f,26.46f,26.82f,t);
        float prep=sm(45.51f,46.f,t);
        b.stroke=lerp(b.stroke,bowPattern(a,0,true),prep);
        beat=lerp(live*2.f,6.f,prep);
    } else {
        float returnT=std::min(t,fall);
        float body=sm(54.f,54.54f,t);
        beat=(returnT-46.f)*3.f+body*.94f;
        b.stroke=t<50.f?bowPattern(a,(t-46.f)*1.5f,true):releaseLine(a,returnT);
        b.stroke=lerp(b.stroke,.822f,body);
    }
    if(std::abs(beat-roundf(beat))<.00003f)beat=roundf(beat);
    float z=beat-floorf(beat);
    b.time=t;b.active=OrchestraCadence::pulse(t).orchestra;
    b.drive=(1-sm(halt1-.08f,halt1,t))+bell(13.53f,14.f,16.33f,halt2,t)+
        bell(45.65f,46.f,53.24f,fall,t)+bell(53.98f,54.f,54.36f,54.74f,t);
    b.accent=expf(-4.7f*std::max(0.f,z));
    b.note=beat;
    b.stroke=clamp1(.5f+(b.stroke-.5f)*(1+.074f*rs(a.i,15)));
    b.pressure=.31f*b.accent+.69f*(.5f+.5f*sinf(beat*tau/3.f));
    float wave=sinf(tau*beat/3.f+phase*.081f+lag*9);
    float counter=sinf(tau*beat/3.f+.53f+lag*9);
    b.drift=(wave*.036f+(.5f-b.stroke)*.053f)*(late?1.18f:1.f);
    b.lean=.046f*counter+.023f*cosf(tau*z+.48f)+.017f*b.accent;
    b.shoulder=.013f*wave+.012f*(b.stroke-.5f)-.009f*b.accent;
    b.head=.027f*counter+.028f*cosf(tau*z+.38f);
    b.tip=.073f*sinf(beat*tau/3.f+phase*.104f)+.064f*(b.stroke-.5f);
    b.fingers=sinf(beat*3.14159f+.04f*phase);
    // A long physical stop. The bow and its horsehair go completely dead.
    float caught=bell(26.13f,26.34f,26.48f,26.86f,t);
    float read=bell(26.88f,27.38f,27.69f,28.34f,t)*(.11f+.53f*rnd(a.i,337));
    if(a.i==4||a.i==0||a.i==13)read*=1.56f;
    float prep=bell(13.48f,13.8f,13.9f,14.08f,t);
    float dismissed=sm(55.34f+.13f*rnd(a.i,12),56.21f+.22f*rnd(a.i,19),t);
    b.release=dismissed;
    float hold=sm(19.1f+.8f*rnd(a.i,15),20.88f+.85f*rnd(a.i,19),t)*(1-sm(25.45f,26.18f,t));
    b.bowOff=.013f*sm(5.78f,halt1,t)*(1-sm(13.8f,14.f,t))+.052f*prep+
             .008f*sm(16.29f,halt2,t)*(1-sm(45.51f,45.96f,t))+.072f*hold+.041f*caught+
             .102f*sm(27.1f,28.31f,t)*(1-sm(45.51f,45.98f,t))+
             .019f*sm(53.232f,fall,t)*(1-sm(53.87f,54.f,t))+.121f*sm(54.4f,54.74f,t);
    if(b.active&&t<53.333334f&&(a.job==Viola||a.job==Cello)) {
        // Violists recover silently over the bass note. On two and three
        // both desks let the stick spring a little before the next attack.
        int quarter=int(beat)%3;
        if(a.job==Viola&&quarter==0)b.bowOff+=b.drive*.014f*(1-sm(.69f,1.f,z));
        else b.bowOff+=b.drive*(quarter?.009f:.004f)*bell(quarter?.42f:.72f,quarter?.64f:.84f,.87f,1.f,z);
    }
    b.breath=.009f*caught+.018f*prep+.012f*bell(38.99f,39.61f,39.77f,40.3f,t);
    float wait=.19f*rnd(a.i,711);
    float glimpse=bell(18.43f+wait,19.13f+wait,20.41f+wait,21.9f,t);
    if(a.i==4)glimpse=bell(18.13f,18.7f,20.6f,22.f,t);
    if(a.i==0)glimpse*=.44f;
    float ask=28.93f+.96f*rnd(a.i,167);
    float witness=sm(ask,ask+1.34f+.51f*wait,t)*(1-sm(45.56f,45.97f,t));
    float ovation=sm(55.86f+wait,56.99f+wait,t);
    b.look=clamp1(glimpse*.88f+witness+ovation);
    b.eyes=clamp1(b.look+bell(18.16f,18.51f,18.68f,19.47f,t)*.62f+
           .91f*bell(29.07f,29.3f,29.75f,30.12f,t));
    b.head+=.113f*caught-.158f*read+.065f*prep-.094f*sm(66.23f,67.05f,t);
    b.lean+=.038f*caught+.06f*read+.031f*sm(66.24f,66.81f,t);
    b.hand=sm(56.39f+wait,56.95f+wait,t)*(1-sm(59.88f+wait,60.85f,t));
    b.accord=sinf(phase+(12.51f+.91f*rs(a.i,262))*(t-56.69f))*b.hand;
    float pauseEyes=std::abs(fmodf(t+phase,5.71f)-2.094f);
    b.blink=1-sm(.018f,.108f,pauseEyes);
    if(a.i==4)b.blink=bell(18.33f,18.42f,18.46f,18.57f,t);
    return b;
}

struct Player {
    Basis chest,face; V hip,neck,shoulder[2],ear,chin,lip,grip[2];
    float shaft,half,wide,deep; V eyes;
};
inline Player seatActor(const Member& a,const Beat& b) {
    Player p={}; Basis r=a.seat;
    float k=a.size;
    float pelvis=a.stand?.936f*k:.531f;
    p.hip=r(0,pelvis,.006f);
    p.shaft=(.504f+rs(a.i,28)*.019f)*k;
    p.wide=(.185f+.013f*rs(a.i,21))*a.mass;
    p.deep=.136f*(.86f+.14f*a.mass);
    p.half=.204f*(.95f+.052f*a.mass)*k;
    float lean=(a.stand?.021f:.073f)+b.lean+b.release*.009f;
    V top=p.hip+r.vec(b.drift,p.shaft+b.shoulder+b.breath,lean);
    V back=unit(top-p.hip);
    V across=orth(r.l,back);
    V front=unit(cross(back,across));
    float shoulderAngle=-.051f+.054f*(b.stroke-.5f);
    if(a.job==Trombone)shoulderAngle+=.191f;
    if(a.job==Horn)shoulderAngle+=.047f;
    p.chest=Basis{top,across,back,front}.turn(shoulderAngle);
    p.neck=top+p.chest.u*.064f+p.chest.f*.019f;
    p.shoulder[0]=p.chest(-p.half,-.049f,.003f);
    p.shoulder[1]=p.chest(p.half,-.044f,.012f);
    V centre=p.neck+p.chest.u*(.124f*k)+p.chest.f*.031f;
    float inclined=(a.job==Violin||a.job==Viola)?1.f:0.f;
    centre+=p.chest.l*(.021f*inclined);
    V star=unit(V{.078f,1.486f,0.f}-centre),aud=unit(boxSeat-centre);
    p.eyes=unit(mix(star,aud,b.eyes));
    V look=unit(mix(star,aud,b.look));
    float yaw=atan2f(dot(look,r.l),dot(look,r.f));
    float pitchAngle=asinf(std::clamp(look.y,-1.f,1.f));
    float drift=std::clamp(yaw,-1.18f,1.18f);
    float nod=inclined*.041f+.016f*rs(a.i,49);
    p.face=Basis{centre,r.l,Y,r.f}.turn(drift+.15f*inclined*(1-b.look)).tilt(
             std::clamp(pitchAngle*.73f,-.23f,.28f)+b.head-nod);
    p.face=p.face.roll((inclined?.16f:.016f)*(1-b.release)+.037f*rs(a.i,22));
    p.ear=p.face(.105f,-.021f,0);p.chin=p.face(0,-.125f,.047f);p.lip=p.face(0,-.068f,.114f);
    return p;
}
} }
