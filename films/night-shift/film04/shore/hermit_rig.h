#pragma once
#include "hermit_sculpt.h"
namespace coenobita {

// A walking foot has a fixed address on the beach during its stance. For
// random-access rendering we reconstruct those addresses by inverting the
// gait phase of the blocking curve in a short interval around the shutter.
struct WalkPast {
    enum { HALF=10, COUNT=HALF*2+1 };
    std::array<CrabPose,COUNT> sample;
    bool stepped=false;
    void read(const CrabPose &c,float s){
        if(stepped)return;
        for(int i=0;i<COUNT;i++)sample[i]=i==HALF?c:block(s+(i-HALF)*.038f).crabs[c.id];
        stepped=true;
    }
    V contact(float phase,V rest,float diameter)const{
        auto foot=[&](const CrabPose& q){
            V p=q.p+(facing(q.yaw)*rest.z+un(cross(facing(q.yaw),Y))*rest.x)*diameter;
            float rise=max(0.f,q.p.y-ground(q.p.x,q.p.z)-.036f*q.D*q.twist);
            p.y=ground(p.x,p.z)+rise-diameter*.0032f;
            return p;
        };
        if(phase<sample.front().phase)return foot(sample.front());
        for(int k=1;k<COUNT;k++) {
            auto &a=sample[k-1],&b=sample[k];
            if(!(a.phase<=phase&&phase<=b.phase))continue;
            if(!a.visible||!b.visible||len2(a.p-b.p)>sq(diameter*.5f))break;
            float t=sat((phase-a.phase)/max(.00001f,b.phase-a.phase));
            return mix(foot(a),foot(b),t);
        }
        return foot(sample.back());
    }
};
struct Animal:Engraver{
    // E is the outward normal of the temporary home. L and T span its lip.
    V A,E,L,T,H,B,headX,headY,headF;
    float out,legs,eyes,feel,gait,twist,phase,time,reach,probe,lean,breath,ask,establish;
    WalkPast past;
    bool cap;
    Animal(Stage& g,const CrabPose& c):Engraver(g,c) {
        out=sat(c.emerge);eyes=sat(c.eyes);legs=sat(c.legs);feel=sat(c.feelers);twist=sat(c.twist);
        gait=sat(max(c.gait,c.walk));phase=c.phase;time=S*(1.f-.059f*c.id)+c.id*6.157f;
        cap=c.home==0;
        A=to(c.attachment);E=localDir(c.axis);
        if(len2(E)<.75f){E=un(V(0,-.51f,.86f));A=V(0,.32f,-.10f);}
        E=un(E);L=perp(X,E);T=un(cross(E,L));
        if(T.y<-.03f&&abs(E.z)>.15f){L=-L;T=-T;}
        if(c.id==0&&c.home==1){
            // A side-on breaker rolls the aperture towards the lens. The
            // wet, retracted mass settles on the lower, left-hand rim, then
            // levers itself up from a toe planted just beyond that rim.
            float settle=ss(68.66f,70.11f,S)*ss(76.32f,75.31f,S);
            A-=(T*.115f+E*.066f+L*.028f)*settle;
        }
        ask=c.id==0?ss(58.28f,59.60f,S)*ss(62.14f,61.77f,S):0.f;
        establish=(c.id==0&&S<3.29f)?1.f:0.f;
        probe=sat(max(c.bigWeight,c.smallWeight));reach=sat(c.reach);
        breath=.0026f*sinf(time*5.57f+.44f*sinf(time*1.75f))+.0011f*sinf(time*11.6f);
        lean=(.008f*sinf(TAU*phase+.46f)*gait+.017f*twist-.008f*c.bigWeight);
        float recoil=-.014f*probe-.021f*twist;
        float rise=breath+recoil+.0094f*gait*(.45f-sinf(2*TAU*phase+.67f));
        V active(lean,.260f+rise,.088f+.020f*probe+.012f*ask+.025f*twist);
        V fold=A-E*.169f+T*.015f;
        // In the cap the forehead first slides forward in shadow and dips
        // around the flange. Only eyes and whip tips should clear the rim.
        float sniff=ss(.008f,.64f,feel)*.16f+ss(0.f,.66f,eyes)*.84f;
        V hidden=cap ? mix(fold,A+T*.321f+E*.039f,ss(0,.89f,sniff))
                     : mix(fold,A+T*.028f-E*.091f,ss(0,.95f,sniff));
        float emerge=ss(.025f,.945f,out);
        if(cap){
            hidden.y=max(.102f,hidden.y);
            emerge*=.14f+.86f*ss(.192f,.498f,E.z);
        }
        H=mix(hidden,active,emerge);
        V foldBase=A-E*.143f;
        if(cap)foldBase+=T*(.116f*sniff)+E*(.085f*sniff);
        B=mix(foldBase,mix(V(-lean*.4f,.221f+rise*.79f,-.010f),H-E*.102f,.16f),emerge);
        float az=.048f*sinf(time*1.47f+.62f*sinf(time*2.28f))+.028f*gait*sinf(TAU*phase)+.052f*(c.smallWeight-c.bigWeight);
        float pitch=.026f*sinf(time*3.51f)-.07f*probe+.034f*ask;
        V nose=un(V(az,pitch,1));
        if(probe>.02f) {
            V d=to(c.bigWeight>c.smallWeight?c.tipBig:c.tipSmall)-H;
            if(len2(d)>.002f)nose=un(mix(nose,un(d),probe*.21f));
        }
        V half=cap?un(T*.97f+E*.188f):un(E*.68f+Z*.32f);
        if(!cap&&dot(half,nose)<-.7f)half=un(half+Y*.22f);
        headF=un(mix(half,nose,emerge));
        headX=perp(mix(L,X,emerge),headF);
        headY=un(cross(headF,headX));
        float bank=(-.042f*gait*cosf(TAU*phase)+.06f*twist+.012f*sinf(time*2.43f))*out;
        headX=un(headX+headY*bank);headY=un(cross(headF,headX));
    }
    V face(float x,float y,float z)const{return H+headX*x+headY*y+headF*z;}
    float staged(float f,float offset)const{return ss(offset,1.f,f);}
    V foot(int side,int pair,float& lift) {
        float s=float(side),fore=pair==0?1.f:0.f;
        V rest(s*(.311f+.027f*fore+.018f*h(1,side,code+pair)),0,fore?.248f+.028f*h(2,side,code):-.097f+.029f*h(7,side,code));
        // The near side and far side form two diagonal tripods with a claw.
        float offset=(side==1?.0f:.50f)+(pair?.48f:0.f)+.047f*pair*(side==1?1:-1);
        float age=fr(phase+offset),on=.594f+.066f*(1.f-gait),first=phase-age+.5f*on;
        float swing=ss(on,1.f,age);lift=sinf(PI*swing)*gait;
        V step=world(rest);step.y=ground(step.x,step.z)+max(0.f,c.p.y-ground(c.p.x,c.p.z)-.036f*D*twist)-D*.0032f;
        if(gait>.003f) {
            past.read(c,S);
            V plant=mix(past.contact(first,rest,D),past.contact(first+1,rest,D),swing);
            V delta=limit((plant-step)/D,.175f);
            step+=delta*D*ss(.015f,.21f,gait);
        }
        V q=to(step);
        // Sand clearance is lowest on the return stroke. The testing leg
        // reaches out before either hind leg and takes the load on its tip.
        q.y+=lift*(.064f+.017f*fore);
        q.x+=lift*s*.026f;
        if(c.id==0&&pair==0){
            float tap=(s<0?1.f:0.f)*(gaussian((S-2.617f)*14)+gaussian((S-76.208f)*8.8f));
            float dance=ask*ss(60.01f,60.48f,S)*ss(61.87f,61.52f,S)*(.5f+.5f*sinf(S*23.3f+s*1.6f));
            q+=V(s*.009f,.033f,.061f)*tap+V(s*.012f,.028f,.017f)*dance;
            lift+=tap*.43f+dance*.42f;
        }
        return q;
    }
    void trunk();
    void walkLeg(int side,int pair);
    void chela(int side);
    void ocular(int side);
    void antenna(int side);
    void eat();
    void draw();
};

inline void abdomen(Animal& g);
inline void Animal::trunk(){
    abdomen(*this);
    // Broad cephalothorax, tapered in front. Two shoulders, a low raised
    // shield and a central pointed rostrum over the antennule sockets.
    auto m=skin(mix(ink.red,ink.dark,.25f),RUSSET,30,.35f,.37f);
    sweep({{B-headF*.056f,.069f,.052f},{B,.112f,.074f},{face(0,-.022f,-.052f),.130f,.089f},
           {face(0,-.012f,.026f),.119f,.075f},{face(0,-.019f,.076f),.087f,.062f},
           {face(0,-.030f,.101f),.039f,.043f}},headX,m,22,3,.027f,.238f);
    auto top=sweep({{face(0,.025f,-.142f),.052f,.020f},{face(0,.032f,-.088f),.118f,.047f},
                    {face(0,.042f,-.029f),.117f,.048f},{face(0,.040f,.015f),.104f,.040f},
                    {face(0,.045f,.059f),.064f,.024f},{face(0,.032f,.090f),.012f,.013f}},
                    headX,skin(mix(ink.red,ink.flame,.15f),RUSSET,32,.28f,.43f),26,3,.015f,.220f);
    spines(top,282,39,1.55f,1.41f,.17f,.90f,.0036f,.90f,ink.red);
    for(int j:{-1,1}){
        float a=j;
        V side=face(.085f*a,.011f,.047f);
        berry(side,headX*.034f,headY*.049f,headF*.052f,skin(ink.red,RUSSET,38+j),14,9);
        sweep({{face(.043f*a,.058f,-.091f),.012f,.016f},{face(.070f*a,.055f,-.058f),.013f,.021f},
               {face(.092f*a,.035f,-.002f),.012f,.024f},{face(.109f*a,.027f,.048f),.017f,.020f},
               {face(.115f*a,.028f,.078f),.001f,.003f}},
              headY,skin(mix(ink.rust,ink.flame,.36f),JOINT,44+j),12,2,.013f,.18f);
        for(int k=0;k<3;k++){
            float e=k*.022f;
            V p=face(a*(.079f-.005f*k),-.053f,-.067f+e);
            berry(p,headX*.032f,headY*.029f,headF*.018f,skin(mix(ink.bone,ink.joint,.63f),VENTRAL,59+j+k),10,6);
        }
    }
}
} // namespace coenobita
