#pragma once
#include "pose.h"
namespace father {
struct Finger {
    V a,b,c,tip,across,out;
    float r;
};
struct Digits {Finger finger[5];};
// The measured skeleton used to cast the five fingers. The small child
// grasps the metacarpals. Fingers two to five then fall round his palm.
inline Digits bones(const Arm& h){
    V x=h.across,y=h.inner,z=h.forth;
    float grip=h.hold,relief=1-grip;
    Digits hand{};
    constexpr float space[]={-.0304f,-.0092f,.0122f,.0321f};
    constexpr float length[]={1.f,1.074f,.977f,.782f};
    constexpr float radius[]={.01084f,.01103f,.01052f,.00941f};
    constexpr float start[]={.032f,.036f,.032f,.023f};
    constexpr float diverge[]={-.163f,-.044f,.107f,.27f};
    for(int k=0;k<4;k++){
        float d=length[k];V a=h.P(space[k],.0018f*abs(k-1.15f),start[k]);
        float fan=lerp(.16f+.62f*relief+.37f*h.spread,.12f,h.smart);
        V forward=unit(z+x*(diverge[k]*fan)),across=normalTo(x,forward);
        auto turn=[&](float angle){return forward*cosf(angle*deg)+y*sinf(angle*deg);};
        float pitch=lerp(34.f+2.1f*k,12.7f+2.19f*k,relief);
        float curl=lerp(102.f+1.7f*k,21.8f+4.2f*k,relief);
        float last=lerp(151.f+1.8f*k,33.4f+6.03f*k,relief);
        if(k==0){pitch-=5.11f;curl-=5.f;last-=3.5f;}
        pitch=lerp(pitch,2.f+.37f*k,h.smart);curl=lerp(curl,4.f+.96f*k,h.smart);
        last=lerp(last,7.f+1.34f*k,h.smart);
        float rise=h.wrap*(1-h.wrap);
        float clasp=clamp(h.wrap+.307f*(k-1.74f)*rise);
        if(h.bare){
            float melt=(h.soft*(k-1.27f)+h.lag*(.88f-.39f*k))*(1.f-h.smart);
            pitch+=melt*3.6f;curl+=melt*5.48f;last+=melt*8.28f;
        }
        if(h.cradle>0){
            // Different breadth at the two handholds. The first joints
            // lie quiet on the knitted back, the last follow its round.
            float close=h.cradle,press=h.press;
            bool lower=dot(cross(h.forth,h.inner),h.across)<0;
            float seating=lower?(k==0?2.7f:k==1?1.1f:k==2?.5f:-3.48f):
                                (k==0?2.9f:k==1?1.7f:k==2?-.54f:-.13f);
            pitch=lerp(pitch,5.4f+.74f*k+1.9f*press+seating,close);
            curl=lerp(curl,16.1f+1.31f*k+3.4f*press+1.14f*seating,close);
            last=lerp(last,28.84f+1.93f*k+4.69f*press+1.43f*seating,close);
        }
        if(clasp>0){
            // His little finger moves first. The index lies over the
            // child's ring finger a fraction of a second later.
            constexpr float pitchAt[]={31.8f,48.3f,40.7f,20.5f},bendAt[]={139.8f,138.1f,114.1f,85.9f},tipAt[]={171.8f,185.7f,183.5f,154.4f};
            pitch=lerp(pitch,pitchAt[k]+h.squeeze*1.12f,clasp);
            curl=lerp(curl,bendAt[k]+h.squeeze*1.34f,clasp);
            last=lerp(last,tipAt[k]+h.squeeze*1.70f,clasp);
        }
        if(h.pinch>0){
            pitch=lerp(pitch,k==0?21.f:28.f+4*k,h.pinch);
            curl=lerp(curl,k==0?94.f:91.f+4*k,h.pinch);
            last=lerp(last,k==0?146.f:137.f+5*k,h.pinch);
        }
        V b=a+turn(pitch)*((h.bare?.03635f:.034f)*d),c=b+turn(curl)*((h.bare?.0267f:.025f)*d),
          e=c+turn(last)*((h.bare?.02367f:.0205f)*d);
        V out=forward*sinf(last*deg)-y*cosf(last*deg);
        hand.finger[k]={a,b,c,e,across,out,radius[k]};
    }
    V a=h.P(-.028f,.0068f,-.023f),b=h.P(-.043f-.006f*relief,.018f,-.004f),
      c=h.P(-.045f-.017f*relief,.032f,.014f),d=h.P(-.020f-.045f*relief,.033f-.006f*relief,.039f);
    b=mix(b,h.P(-.039f,.011f,.002f),h.smart);
    c=mix(c,h.P(-.042f,.017f,.024f),h.smart);
    d=mix(d,h.P(-.035f,.023f,.049f),h.smart);
    float oppose=h.wrap-.28f*h.wrap*(1-h.wrap);
    b=mix(b,h.P(-.0535f,.020f,-.0154f),oppose);
    c=mix(c,h.P(-.0623f,.0438f,-.0121f),oppose);
    d=mix(d,h.P(-.0393f,.0541f-h.squeeze*.0023f,-.0061f),oppose);
    b=mix(b,h.P(-.049f,.026f,-.014f),h.pinch);
    c=mix(c,h.P(-.047f,.040f,.005f),h.pinch);
    d=mix(d,h.P(-.029f,.044f,.025f),h.pinch);
    if(h.cradle>0){
        float thumb=dot(cross(h.forth,h.inner),h.across)<0?-.00476f:.00311f;
        b=mix(b,h.P(-.043f,.0089f+.31f*thumb,-.0131f),h.cradle);
        c=mix(c,h.P(-.057f,.0109f+.76f*thumb,.0047f),h.cradle);
        d=mix(d,h.P(-.061f,.0125f+h.press*.0008f+thumb,.0248f),h.cradle);
    }
    V normal=normalTo(z*.74f-y*.44f,unit(d-c));
    hand.finger[4]={a,b,c,d,normal,unit(-x*.67f+y*.32f-z*.31f),.01372f};
    return hand;
}
} // namespace father
