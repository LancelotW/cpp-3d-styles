#pragma once
#include "blocking.h"
namespace gift {
// Each actor owns its own phase and head motion. The common stage and the
// shell rig retain the 64s pose. Only the animal's idle clock runs outside
// the take with the original breaking wave.
struct Animal : coenobita::Animal {
    float s;
    bool small;
    V pupil[2]{},whip[2]{},stem[2]{},sample[2]{},feet[2][2]{};
    V centre;
    ShellPose blue;
    V pollex,upper;
    explicit Animal(Stage& d,const CrabPose&q,float t):coenobita::Animal(d,q),s(t),small(q.id==1){
        time=small?s*.973f+6.157f:s;
        blue=capAt(t);
        lod=d.w<745?2:3;
        if(gait>.003f)past.read(c,t);
        brine=s<64.19f?0:.032f*ss(64.19f,64.93f,s);
        if(small){
            ink.red=rgb(187,71,33);ink.flame=rgb(232,119,54);ink.purple=rgb(155,60,56);
            ink.edge=rgb(193,91,92);ink.horn=rgb(57,16,22);ink.bone=rgb(247,197,127);
            ink.rust=rgb(154,62,30);ink.sensor=rgb(225,124,45);
            brine=.173f+.1f*ss(signal,peep+.12f,s);
            if(!cap){
                float crouch=.47f*pulse(s,69.231f,69.451f,69.525f,69.749f)+ss(74.892f,75.30f,s);
                H.y-=.078f*crouch;B.y-=.073f*crouch;
                H.z+=.021f*crouch;
            }else{
                float leanout=ss(signal-.324f,peep+.268f,s);
                float push=ss(rise-.059f,rise+.558f,s);
                float edge=.585f+.294f*leanout;
                // The test is all feeler, then the two eyes. The mouthbrushes
                // remain tucked into the chamber for those first moments.
                float high=.301f-.082f*leanout+.098f*ss(78.442f,77.947f,s);
                V outside=to(bed(c.aperture.p+F*edge,high));
                V behind=outside-Z*.112f+Y*.024f;
                float stride=.011f*gait*(.45f-sinf(2*TAU*phase+.67f));
                float crimp=-.048f*hitch(s)+.021f*recover(s);
                V face(lean+.026f*hitch(s),.248f+breath+stride+crimp,.093f);
                V breast(-lean*.431f,.23f+breath+.46f*stride+.77f*crimp,-.013f);
                H=mix(outside,face,push);
                B=mix(behind,breast,push);
                V look=un(V(.039f*sinf(time*1.47f+.62f*sinf(time*2.28f))+.023f*gait*sinf(TAU*phase),
                            .016f+.038f*sinf(time*3.51f),1.f));
                // Follow the first eyestalk a few frames later. Both
                // leading feet stay where the walking rig planted them.
                float check=answer(s-.104f);
                H+=V(.022f,.013f,.021f)*check;
                B+=V(.006f,.008f,.009f)*check;
                look=un(look+V(.155f,.108f,0)*check);
                headF=un(mix(un(Z+Y*.037f),look,push));
                headX=coenobita::perp(X,headF);headY=un(cross(headF,headX));
                V hinge=to(c.aperture.p+F*(.327f-.061f*leanout)+Y*.143f);
                A=mix(hinge,A,push);
            }
        }else{
            float under=effort(s);
            float fear=seek(s);
            float bend=pulse(s,79.72f,81.122f,82.35f,83.34f);
            float arch=.114f*under-.018f*fear-.047f*bend;
            H+=V(.011f*under,arch,.033f*under+.023f*bend);
            B+=V(.004f*under,.754f*arch,.013f*under);
            // Look before pivoting. There is no face animation or invented
            // expression. The shield twists a few degrees under the eyestalks.
            float yaw=-.15f*pulse(s,67.212f,67.695f,68.151f,68.57f)
                      -.122f*pulse(s,85.482f,85.865f,86.111f,86.969f);
            float up=.064f*under-.091f*bend+.166f*pulse(s,69.089f,69.358f,69.489f,69.756f)
                    +.074f*pulse(s,75.033f,75.267f,75.439f,75.516f);
            headF=un(headF+X*yaw+Y*up);
            headX=coenobita::perp(headX,headF);headY=un(cross(headF,headX));
        }
        centre=world(H);
    }
    void chela(int side);
    void leg(int side,int pair,bool traceOnly=false);
    void walkLeg(int side,int pair,bool traceOnly=false){
        float prev=legs;
        if(small&&cap){
            const float set=pair?(side==1?78.536f:78.747f):(side<0?78.415f:78.624f);
            legs=max(legs,ss(set-.319f,set,s));
        }
        if(!small&&s>75.331f&&s<76.64f){
            if((side<0)==(pair==1)) legs=1.f;
        }
        leg(side,pair,traceOnly);
        legs=prev;
    }
    void observe(int side);
    void antenna(int side);
    void draw(){
        float crouch=pulse(s,69.15f,69.408f,69.573f,69.971f);
        if(small)covecrab::torso(*this,cap?.162f:1.f,crouch,wiggle(s,5.811f));
        else trunk();
        for(int j:{-1,1}){
            walkLeg(j,1);walkLeg(j,0);chela(j);observe(j);antenna(j);
        }
        eat();
    }
};

struct AnimalClock{
    Stage& g;float before;
    explicit AnimalClock(Stage& g):g(g),before(g.s){g.s+=32.f;}
    ~AnimalClock(){g.s=before;}
};

inline void play(Stage&g,const CrabPose&c,V*eyes=nullptr){
    if(!c.visible||!g.visible(c.p+Y*.438f,c.D*1.11f))return;
    AnimalClock clock(g);
    Animal a(g,c,clock.before);
    a.draw();
    if(eyes){eyes[0]=a.pupil[0];eyes[1]=a.pupil[1];}
}
// The performers use their near antennae to sample one another. They
// approach from different heights. Two near contacts share one exact point.
inline float meeting(float t){
    return max(pulse(t,touch-.442f,touch-.026f,touch+.099f,touch+.279f),
               pulse(t,brush-.297f,brush-.028f,brush+.124f,brush+.56f));
}
inline V junction(float s){
    float q=ss(touch+.131f,brush-.056f,s);
    return point(-1.594f-.064f*q+.021f*wiggle(s,22.27f),.913f+.077f*q+.022f*wiggle(s,19.63f),
                 -1.237f+.084f*q+.019f*wiggle(s,19.69f));
}
}
#include "stance.h"
#include "arm.h"
#include "whisk.h"
#include "sensory.h"
