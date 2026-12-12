#pragma once
#include "navigation.h"

namespace littoral {

struct OarMark {V at;float radius,age,amplitude;};
struct Breakers {
    const Fleet&nav;float sec;
    vector<OarMark> strokes;
    Breakers(const Fleet&nav,float s):nav(nav),sec(s){
        for(auto&b:nav.ships)if(b.rig==PULLING&&b.id==20){
            for(int side:{-1,1})for(int j=0;j<3;j++){
                float t=fr(oarBeat(sec,j,side))*1.25f;
                for(int u=0;u<2;u++){
                    float age=t+u*1.25f;
                    Stroke paddle(b,sec-age+min(age,.49f),j,side);
                    V at=b.to(paddle.blade)-b.course*(b.speed*max(0.f,age-.49f));
                    at.y=0;
                    strokes.push_back({at,.13f+.476f*age,age,ss(2.41f,.34f,age)*ss(-.017f,.089f,age)});
                }
            }
        }
    }
    // xy is a gradient in the XZ plane. The leading curls diverge behind
    // the bow. The patches stirred by an oar stay behind after its recovery.
    inline void hulls(V p,V&w,float&white,float&light)const{
        bool nearOars=false;
        for(auto&b:nav.ships){
            V diff=p-b.p;
            float reach=b.L*1.12f+5.2f*b.speed;
            if(abs(diff.x)>reach||abs(diff.z)>reach)continue;
            float z=dot(diff,b.course),x=dot(diff,b.right);
            float side=abs(x);
            if(side>b.B*.66f+reach*.44f||z>.5f*b.L+2.27f||z< -reach)continue;
            nearOars|=b.id==20;
            float radius=b.B*.46f,fore=.5f*b.L;
            // Intersect the incoming surface with the same carvel section
            // used to build the boat. A high rail, a rolling stem and a
            // half-empty skiff all meet the wash at different widths.
            float q=z/(.467f*b.L);
            float heel=b.p.y+b.r.y*x+b.f.y*z;
            float draft=.172f*b.B;
            float chord=1.f;
            if(abs(q)<1.19f){
                float local=clip(q,-1.f,1.f);
                float t=sat((w.y-heel+draft+.031f)/(draft+b.gun(local)));
                chord=.053f+.957f*sinf((.059f+.941f*t)*1.687f);
            }
            float edge=side-chord*b.beam(q);
            float bowSide=ss(.19f,.77f,q)*ss(1.11f,.951f,q);
            float shade=ss(1.71f,-.17f,edge)*ss(1.25f,.966f,abs(q));
            light*=1.f-.801f*shade;
            if(b.speed<.37f){
                white+=.27f*ss(.36f,.0f,abs(edge))*ss(1.04f,.87f,abs(q));
                continue;
            }
            float aft=fore-z;
            float energy=ss(.0f,2.26f,b.speed);
            float run=max(0.f,aft);
            float s=ss(-.45f,.88f,aft)*ss(b.L+5.14f*b.speed,.47f*b.L,aft)*energy;
            if(s<.001f)continue;
            float lead=radius*.94f*ss(-.31f,.26f*b.L,run);
            float curlNoise=noise(x*1.12f+.25f*sec,z*.81f-.29f*sec,b.id+173);
            float kelvin=side-lead-.212f*run+(.052f+.013f*run)*(curlNoise-.5f);
            float line=kelvin/(.214f+.048f*run);
            float curl=ss(2.43f,-.16f,abs(line));
            float e=ss(6.17f,.18f,abs(line));
            float stern=ss(-.07f,.29f,-q-.81f)*ss(radius*1.13f+.087f*run,.015f,side);
            float f=curl*(.562f+.388f*curlNoise)+(.34f+.33f*curlNoise)*stern;
            float rim=ss(.49f,.036f,abs(edge))*ss(1.02f,.82f,abs(q));
            float bow=ss(-.213f,.76f,q)*ss(1.12f,.94f,q);
            float roll=ss(1.32f,.21f,abs(q));
            float splash=ss(.321f,.021f,abs(edge-.091f))*bowSide;
            float slap=.532f+.468f*sinf(2.68f*sec+.77f*b.id+(x<0?-.463f:.463f));
            float slip=ss(.82f,.161f,abs(edge-.404f))*roll;
            white+=s*f+rim*energy*(.338f+.726f*bow)+energy*(
                    splash*(.441f+.332f*slap)+slip*(.054f+.134f*curlNoise));
            float wave=-.31f*sec+run*.285f;
            float a=2.07f*line+.32f*sinf(3.08f*run+wave*3);
            float dh=.083f*s*e*cosf(a)+(.018f+.077f*bow)*rim*energy;
            float running=5.89f*edge+.647f*run+1.416f*curlNoise+sec*1.86f;
            w.y+=dh+.057f*splash*slap*energy+.024f*sin(running)*slip*energy;
            w+=b.right*((-.319f*s*e*sinf(a)+energy*(.136f*slip*cosf(running)
                         -.228f*splash))*(x<0?-1:1));
        }
        if(nearOars)for(auto&m:strokes){
            V q=p-m.at;
            float r=q.x*q.x+q.z*q.z;if(r>3.2f)continue;
            float rr=sqrtf(r+.0001f);
            float ring=ss(.341f,.044f,abs(rr-m.radius));
            float a=m.amplitude*(.76f*ring+.83f*ss(m.radius,.05f,rr));
            w.y+=.034f*ring*m.amplitude;
            w+=V(q.x,0,q.z)*(-.23f*ring*m.amplitude/rr);
            white+=a;
        }
    }

    inline void shore(V p,V&w,float&white,float&tide,float*overturn=nullptr)const{
        if(p.z<-8.8f||p.z>5.6f||abs(p.x)>523.f)return;
        float h=beach(p.x,p.z);
        float z=5.9f*h;
        float a=.941f*z+.074f*p.x-2.177f*sec
             +.67f*sinf(.17f*p.x+.41f*sec)+.26f*sinf(.56f*p.x-.45f*sec);
        float lip=ss(-.375f,.97f,cosf(a));
        float side=ss(-6.7f,-1.33f,z),fade=ss(.72f,-1.48f,z);
        float thin=ss(-2.6f,-.16f,z);
        float drift=sin(.81f*sec+p.x*.043f);
        float depth=ss(-4.95f,0.f,z);
        w*=1-.63f*thin;
        w.y+=side*(.154f*lip*lip+.101f*cosf(a-.67f)+.032f+.041f*drift);
        w.z-=side*(.261f*sinf(a)*lip+.071f*sinf(a-.67f));
        float comb=.96f*lip*lip+.47f*ss(.48f,.04f,abs(sinf(.5f*a-.411f)));
        float film=ss(.25f,.023f,w.y-h);
        float surge=noise(p.x*.411f+.14f*sec,z*.59f-.38f*sec,474);
        float fingers=sin(4.7f*p.x+2.1f*sec+1.9f*sinf(2.84f*p.x-.87f*sec));
        w.y+=.044f*thin*((surge-.5f)+.35f*fingers);
        // Tilt each leading lip forward. Its unbroken rear shoulder
        // carries only streaks, the collapsing edge entrains white air.
        float shell=side*fade*ss(.22f,.88f,surge+.17f*fingers);
        float cap=shell*q4(lip);
        float under=.5f+.5f*sinf(a+.128f);
        float hurtle=cap*(.84f+.16f*fingers);
        if(overturn)*overturn=.226f*hurtle;
        w.y+=.047f*hurtle-.037f*shell*ss(.1f,.86f,under)*lip;
        w.z-=.247f*hurtle*under;
        w.x+=.069f*shell*fingers*lip;
        white+=.268f*hurtle*(.64f+.59f*under);
        white+=side*fade*(.146f+comb*(.54f+.33f*surge))+
               film*depth*(.314f+.441f*surge)+(.207f+.141f*surge)*thin;
        tide=depth;
    }
};

}
