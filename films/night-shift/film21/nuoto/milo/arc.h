#pragma once
#include "studio.h"

// Timing and path shared with the camera and the underwater unit.
// No lookup table derived from neighbouring exposures. The centre of
// mass follows its parabola while the girl changes her moment of inertia.
namespace milo {
inline float jumps(int j){return j?18.625f:8.50f;}
inline float entry(int j){return j?20.25f:10.00f;}
inline Pose flightShape(int j,float t){
    Pose p;p.who=j;p.t=t;
    const auto&m=p.m();
    const float a=jumps(j),q=t-entry(j),u=sat((t-a)/(entry(j)-a));
    const float turn=step(.10f,1.20f,q),stroke=step(.67f,1.23f,q);
    const float underwater=step(-.02f,.28f,q);
    const float swim=step(.41f,1.23f,q);
    float base=j?
       score(u,{{0,12,96},{.295f,48,145},{.535f,99,268},{.73f,148,159},{.92f,171,36},{1,174.7f,15}}):
       score(u,{{0,14,81},{.25f,36,137},{.45f,75,207},{.615f,108,185},{.83f,151,147},{.963f,172,67},{1,174.5f,23}});
    float fold=j?
       score(u,{{0,-1,4},{.18f,11,148},{.395f,54,154},{.515f,69,57},{.605f,71,0},{.749f,46,-291},{.938f,-.6f,9},{1,0}}):
       score(u,{{0,-1,-9},{.27f,-8,-31},{.47f,-15,0},{.67f,-9,43},{.91f,.8f},{1,0}});
    if(q>=0){
        base=score(q,{{0,j?174.7f:174.5f,8},{.154f,173,-29},{.4f,156,-93},{.72f,117,-123},
                    {.98f,91,-61},{1.38f,69,-28},{1.88f,57,-9},{2.56f,53,8},{3.25f,57,2}});
        fold=score(q,{{0,0},{.22f,-3,-20},{.62f,-14},{1.04f,-8,18},{1.65f,-.8f},{2.25f,-6.5f},{3.25f,-1.5f}});
    }
    float arcBack=j?0:ramp(.05f,.29f,.55f,.88f,u);
    float tuck=j?ramp(.235f,.48f,.597f,.802f,u):0;
    float bodyRoll=-8.5f*arcBack-3.5f*tuck+swim*(7.2f*sinf(4.3f*q-2.4f)-7.f);
    Basis chest=place({},0,-base-fold).turn(bodyRoll);
    p.hip=place({},0,-base-.77f*fold).turn(.43f*bodyRoll);
    p.chest=chest.at(chest.u*(m.shoulder-m.hip-.018f*tuck)+chest.f*(.012f*tuck));
    float chin=(j?1.f:4.f)+23*arcBack-20*tuck-5.f*step(.71f,.94f,u)
              +14.f*turn+3.f*swim*sinf(3.6f*q-.51f);
    attachNeck(p,chest.pitch(chin).turn(-4*arcBack+swim*score(q,{{.5f,-5},{1.5f,-22},{2.78f,-11},{3.25f,-9}})));
    for(int i=0;i<2;i++){
        const float s=side(i);
        Leg& l=p.leg[i];l.root=p.hip(m.halfHip*s,0,0);
        const float kick=s*swim*sinf(q*10.6f-.52f);
        const float behind=s*swim*sinf(q*10.6f-1.46f);
        float fan=-1.43f+.63f*arcBack+.21f*tuck+.23f*swim;
        Basis legs=place({},0,-base+fold).turn(.36f*bodyRoll);
        Basis thigh=legs.pitch(-.3f+10.5f*kick+.7f*s*arcBack).roll(s*fan);
        Basis shin=legs.pitch(-1.52f+10.f*behind+12.f*swim*max(0.f,-kick)-1.4f*s*arcBack).roll(s*(fan+.18f));
        l.knee=l.root-thigh.u*m.upperLeg();
        l.ankle=l.knee-shin.u*m.lowerLeg();
        float point=57.08f+6*step(0,.12f,u)-3.5f*tuck-6.f*swim*max(0.f,behind);
        l.foot=shin.pitch(-point).turn(s*3.1f);
        l.foot.o=l.ankle-l.foot.u*m.ankle;
        l.grip=0;l.load=0;l.fan=.18f*arcBack+.11f*swim;
    }
    for(int i=0;i<2;i++){
        float s=side(i);Arm&a=p.arm[i];
        // The shoulder blade itself rotates when the arm comes against
        // the ear. The spaces between the fingers close one knuckle later.
        float stream=1-step(.105f,.315f,u)+step(.685f,.928f,u);
        stream*=1-step(.58f+.09f*i,1.313f+.11f*i,q);
        float closed=asinf((.023f-m.halfArm+.021f*stream)/(m.upper+m.lower+m.hand))/rad;
        float abduct=j?score(u,{{0,4,18},{.16f,21,155},{.33f,61,218},{.52f,110},{.67f,94,-190},{.83f,28,-386},{.944f,closed},{1,closed}}):
                        score(u,{{0,8,69},{.192f,55,367},{.365f,108,151},{.536f,120,0},{.65f,110,-179},{.804f,45,-432},{.935f,closed},{1,closed}});
        float bank=arcBack*(24+12*s);
        float forwardTilt=j?score(u,{{0,8},{.18f,26,187},{.38f,70,140},{.63f,92},{.809f,46,-350},{.947f,0},{1,0}}):3*(1-step(.08f,.32f,u));
        float elbowFlex=arcBack*9+tuck*19;
        float curl=.01f+.18f*tuck+.10f*arcBack;
        float roll=s*arcBack*8;
        if(q>.43f){
            const float w=q-i*.116f;
            abduct=score(w,{{.46f,closed},{.77f,3,57},{1.15f,46,155},{1.53f,98,113},{1.89f,135,70},
                 {2.07f,140},{2.49f,85,-220},{2.83f,22,-113},{3.17f,closed}});
            forwardTilt=score(w,{{.43f,0},{1.04f,16},{1.65f,35},{2.14f,61},{2.52f,32},{3.14f,0}});
            elbowFlex=score(w,{{.5f,0},{1.10f,8},{1.62f,30},{1.91f,52},{2.25f,89},{2.54f,54},{3.12f,0}});
            curl=stroke*.16f;
        }
        auto armRay=[&](float angle,float tilt,float sweep){
            float z=angle*rad,b=tilt*rad;
            return unit(p.chest.v(s*sinf(z)*cosf(b),cosf(z)*cosf(b),sinf(b)-sinf(z)*sinf(sweep*rad)));
        };
        V upper=armRay(abduct+roll,forwardTilt,bank);
        V fore=armRay(abduct+roll-elbowFlex,forwardTilt+elbowFlex*.57f,bank+10*arcBack);
        V hand=armRay(abduct+roll-elbowFlex+7*arcBack,forwardTilt+elbowFlex*.43f,bank+17*arcBack);
        // Streamline. The upper arms pass on opposite sides of the cap,
        // carrying the shoulder girdle up around the ears. Only beyond
        // the crown do the forearms close into the knife of the hands.
        float overhead=step(.68f,.978f,dot(upper,p.chest.u));
        float channel=max(stream,overhead*step(37,13,abduct));
        float seal=step(17,-6,abduct)*overhead;
        float root=blend(m.halfArm,m.cap.x+.046f*m.scale(),channel);
        a.root=p.chest(s*root,.029f*channel,.006f+.010f*tuck);
        if(seal>0){
            upper=safe(mix(upper,armRay(-.52f,forwardTilt,0),seal));
            float x=root+s*dot(upper,p.chest.r)*m.upper;
            // On resurfacing she opens the two thumbs a little more
            // than in the entry knife. They no longer share a seam.
            float halfGap=.031f+.004f*swim+.0074f*step(2.62f,3.141f,q);
            float angle=asinf((halfGap-x)/(m.lower+m.hand))/rad;
            V edge=armRay(angle,0,0);
            fore=safe(mix(fore,edge,seal));
            hand=safe(mix(hand,edge,seal));
        }
        a.elbow=a.root+upper*m.upper;
        a.wrist=a.elbow+fore*m.lower;
        V palm=p.chest.v(-s*(.15f+.78f*channel),-.36f,.28f+arcBack+.53f*swim);
        freeHand(a,hand,palm,curl,.054f+.52f*arcBack+.22f*tuck+.20f*swim);
        if(j&&tuck>0){
            const Leg&l=p.leg[i];V north=unit(l.ankle-l.knee);
            // Put the heel of the hand just on the calf. As the
            // pike opens she leads the retreat with the little finger
            // and lets the outside of her knee pass the palm.
            float sweep=ramp(.578f,.66f,.699f,.797f,u);
            V touch=mix(l.knee,l.ankle,.55f)+p.hip.r*((.06573f+.0247f*sweep)*s);
            V goal=mix(a.wrist,touch-north*.063f,tuck);
            elbow(a,m,goal,p.chest.v(s*.9f,-.3f,.49f),mix(hand,north,tuck),mix(palm,p.hip.r*(-s),tuck),curl,.14f);
        }
        // The last half of the pull folds in front of the ribs before
        // the second reach, leaving clear water beneath the chin.
        float scull=ramp(1.48f,1.91f,2.24f,2.84f,q-.11f*i);
        if(scull>0){
            float w=q-.11f*i;
            V draw=p.chest(s*score(w,{{1.48f,.34f},{1.94f,.153f},{2.25f,.075f},{2.84f,.09f}}),
                    score(w,{{1.48f,-.06f},{1.94f,-.29f},{2.19f,-.18f,1},{2.47f,.137f,1.25f},{2.84f,.45f}}),
                    score(w,{{1.48f,.26f},{2.f,.21f},{2.35f,.265f},{2.84f,.12f}}));
            V goal=mix(a.wrist,draw,scull);
            V dir=p.chest.v(-.22f*s,blend(-.64f,1.f,step(1.89f,2.33f,w)),.62f);
            elbow(a,m,goal,p.chest.v(s,-.55f,-.19f),mix(a.dir,dir,scull),mix(a.palm,p.chest.v(-s,.05f,.64f),scull),.12f,.29f);
        }
    }
    p.act.blink=ramp(-.39f,-.08f,.25f,.79f,q)+.86f*gauss(q,2.28f,.078f);
    p.act.rise=.41f*arcBack+.43f*turn;
    p.act.across=-.18f*turn;
    p.act.part=.23f*arcBack+.38f*stroke;
    p.act.breath=.35f-.29f*underwater;
    p.act.purse=.42f*turn;
    p.act.wet=underwater;
    return p;
}
struct Ballistic {V start,end,speed;};
inline Ballistic flightChart(int j){
    auto make=[](int j){
        Pose p=flightShape(j,jumps(j)),q=flightShape(j,entry(j));
        float dt=entry(j)-jumps(j);
        V toe=(p.toe(0)+p.toe(1))*.5f,finger=(q.fingertips(0)+q.fingertips(1))*.5f;
        V start=p.com()+V{-9.220f,10.000f,0}-toe;
        V end=q.com()+V{j?-6.90f:-6.70f,0,0}-finger;
        V speed=(end-start)/dt+Y*(4.905f*dt);
        return Ballistic{start,end,speed};
    };
    static const Ballistic b[2]={make(0),make(1)};
    return b[j];
}
inline V flightMass(int j,float t){
    auto b=flightChart(j);
    float e=entry(j),w=t-e,u=t-jumps(j);
    if(t<e)return b.start+b.speed*u-Y*(4.905f*u*u);
    float vy=b.speed.y-9.81f*(e-jumps(j));
    float x=score(w,{{0,b.end.x,b.speed.x},{.235f,b.end.x+.33f,1.27f},{.61f,b.end.x+1.001f,2.42f},
        {1.05f,b.end.x+2.22f,2.855f},{1.76f,b.end.x+4.04f,2.31f},{2.41f,b.end.x+5.39f,1.89f},{3.39f,b.end.x+7.22f,1.76f}});
    float y=score(w,{{0,b.end.y,vy},{.154f,-.828f,-10.5f},{.397f,-2.502f,-4.08f},{.729f,-3.364f,-1.47f},
        {1.017f,-3.552f,.04f},{1.64f,-3.106f,1.109f},{2.65f,-1.879f,1.261f},{3.39f,-.965f,1.175f}});
    float z=b.end.z+.108f*step(.15f,1.62f,w)-.043f*step(1.34f,3.42f,w);
    return {x,y,z};
}
inline Pose airborne(int j,float t){
    Pose p=flightShape(j,t);
    p.move(flightMass(j,t)-p.com());return p;
}
inline float driveFrom(int j){return j?-.397f:-.372f;}
// Height of the last over the board as the pads roll onto the big toe.
// Measured on the carved underside at a succession of ankle angles.
inline float pressHeight(float drop){
    return .001f*score(drop,{{0,10.50f,-25.f},{.05f,9.52f,-11.4f},{.219f,7.48f,-11.4f},
       {.41f,5.68f,-9.2f},{.60f,3.73f,-11.f},{.804f,1.39f,-11.5f},{.925f,.068f,-4.4f},{.949f,0}});
}
inline Pose windUp(int j,float t){
    Pose p;p.who=j;p.t=t;auto&m=p.m();
    float a=jumps(j),d=t-a;
    Pose take=airborne(j,a);
    float preload=j?ramp(-.87f,-.452f,-.397f,.001f,d):ramp(-1.06f,-.489f,-.372f,.001f,d);
    float push=step(-.319f,0,d);
    float slow=step(driveFrom(j),0,d);
    float rise=ramp(-2.28f,-1.44f,-1.12f,-.80f,d);
    float walk=1-step(5.73f,6.22f,t);
    float rock=sin(pi*step(4.06f,5.89f,t));
    float bend=preload*(j?30:23)+3.3f*walk;
    float hingeTorso=blend(bend,j?11.f:13.f,slow);
    float y=10.f+m.hip-(j?.231f:.173f)*preload+.028f*rise;
    V feet[2]{};
    for(int i=0;i<2;i++){
        float s=side(i);
        // She walks to the lip. Keep the back foot down for the first
        // settled frame of each new support, even in the distant wide.
        float step1=step(i?4.782f:4.18f,4.736f+.48f*i,t);
        float step2=step(i?5.727f:5.261f,5.68f+.48f*i,t);
        float left=1-step1,right=1-step2;
        float start=i?.79f:1.06f,mid=i?.173f:.47f;
        V datum=place({},s*4.8f).v(-.012f*s*m.scale(),.0105f*m.scale(),m.sole);
        V tip=take.toe(i);
        float x=tip.x-datum.x-left*(start-mid)-right*mid;
        float z=blend(s*(m.halfHip+.008f),tip.z-datum.z,step2);
        feet[i]={x,10+.068f*(hump(step1)+hump(step2)),z};
    }
    float shift=(feet[0].x+feet[1].x)*.5f;
    p.hip=place({shift-.083f*preload+.029f*rise,y,.015f*rock*sinf(t*6.2f)},0,-hingeTorso*.59f);
    p.hip=between(p.hip,take.hip,slow);
    Basis foot[2];
    for(int i=0;i<2;i++){
        float s=side(i);
        float pitch=-rise*14;
        V key{-.012f*s*m.scale(),.0105f*m.scale(),m.sole};
        Basis flat=place(feet[i],s*4.8f);
        V pin=flat(key);
        foot[i]=between(flat.pitch(pitch),take.leg[i].foot,push);
        pin.y=feet[i].y+m.scale()*pressHeight(-foot[i].f.y);
        foot[i].o=pin-foot[i].v(key);
        V root=p.hip(s*m.halfHip,0,0),ank=foot[i](0,m.ankle,0);
        float reach=sqrtf(max(.02f,sq(m.leg-.0006f)-sq(root.x-ank.x)-sq(root.z-ank.z)));
        p.hip.o.y=min(p.hip.o.y,ank.y+reach);
    }
    p.chest=place(p.hip.o,0,-hingeTorso,-1.5f*rock);
    p.chest.o+=p.chest.u*(m.shoulder-m.hip);
    float lookDown=ramp(5.42f,6.13f,6.66f,7.20f,t);
    attachNeck(p,place({},-7.f*walk,2.f-19.f*lookDown+4.f*rise-5.f*preload,1.2f*walk));
    attachNeck(p,between(p.head,take.head,slow));
    for(int i=0;i<2;i++){
        float s=side(i);
        standLeg(p,i,foot[i],p.hip.f+p.hip.r*(.08f*s),1-push);
        float opening=j?1:step(-2.07f,-1.28f,d);
        float swing=(j?score(d,{{-.96f,150},{-.76f,135,-238},{-.48f,-25,-365},{-.39f,-39},{-.16f,75,845},{0,168}}):
            score(d,{{-5,-7},{-2.48f,-7},{-1.35f,137,70},{-1.04f,153},{-.55f,-22,-344},{-.394f,-48},{-.189f,58,810},{0,168}}));
        swing+=s*rock*25*sinf(t*6.2f);
        float spread=8+(j?5:51)*opening*(1-step(-1.14f,-.67f,d))+9*preload;
        standArm(p,i,swing,spread,8+8*preload,.11f,.3f);
        Arm&a=p.arm[i],b=take.arm[i];
        // Rotate the segments to the streamline, starting at the
        // shoulder blade. A blend of world points would shorten the arms
        // by a quarter at the very instant they should be extending.
        float armSet=step(-.154f,0,d);
        V humerus=safe(mix(a.elbow-a.root,b.elbow-b.root,armSet));
        V forearm=safe(mix(a.wrist-a.elbow,b.wrist-b.elbow,armSet));
        a.root=mix(a.root,p.chest(take.chest.local(b.root)),push);
        a.elbow=a.root+humerus*m.upper;
        a.wrist=a.elbow+forearm*m.lower;
        freeHand(a,mix(a.dir,b.dir,armSet),mix(a.palm,b.palm,armSet),.12f*(1-armSet),.3f*(1-armSet));
    }
    p.act.ask=.18f*rise;p.act.rise=-.33f*lookDown;
    p.act.blink=gauss(t,5.74f,.072f)+gauss(d,-1.171f,.075f);
    p.act.breath=.57f*rise+.86f*preload;
    return p;
}
// The push starts at the bottom of the knee bend and ends at the
// parabola's exact launch velocity. Solve the hips under that centre
// of mass, keeping both toe pins fixed throughout the transfer.
inline Pose preparation(int j,float t){
    Pose p=windUp(j,t);
    float a=jumps(j),span=-driveFrom(j),start=a-span;
    if(t<=start)return p;
    struct Wind {V at,speed;float knee;};
    auto initial=[](int j){
        float t0=jumps(j)+driveFrom(j);
        Pose p0=windUp(j,t0);V com=p0.com();
        const Leg&l=p0.leg[0];
        float bend=acosf(std::clamp(dot(unit(l.knee-l.root),unit(l.ankle-l.knee)),-1.f,1.f));
        return Wind{com,(com-windUp(j,t0-.002f).com())*500,bend};
    };
    static const Wind holds[]={initial(0),initial(1)};
    auto&v=holds[j];auto b=flightChart(j);
    float u=sat((t-start)/span);
    V target=mix(v.at,b.start,ease(u))+(v.speed*(1-u)-b.speed*u)*(span*u*(1-u));
    Pose take=airborne(j,a);
    Basis feet[]={p.leg[0].foot,p.leg[1].foot};auto&m=p.m();
    float targetKnee=blend(v.knee,1.23f*rad,powf(u,1.47f));
    float radius=sqrtf(sq(m.upperLeg())+sq(m.lowerLeg())+2*m.upperLeg()*m.lowerLeg()*cosf(targetKnee));
    for(int n=0;n<6;n++){
        V delta=(target-p.com())*1.12f;
        for(int i=0;i<2;i++){
            auto&l=p.leg[i];
            // Let the thigh extend first. The last few degrees of it
            // drive the heel off the plank. With an independently timed
            // ankle the knee would stay bent until the last exposure.
            float s=side(i),k=m.scale();
            V pin=take.toe(i),key{-.012f*s*k,.0105f*k,m.sole};
            Basis flat=place({},s*4.8f);
            auto roll=[&](float w){
                Basis q=between(flat,take.leg[i].foot,w);
                q.o=pin+Y*(k*pressHeight(-q.f.y))-q.v(key);return q;
            };
            float lo=0,hi=1;
            for(int it=0;it<12;it++){
                float mid=.5f*(lo+hi);
                if(len(l.root+delta-roll(mid)(0,m.ankle,0))>radius)lo=mid;
                else hi=mid;
            }
            feet[i]=roll(.5f*(lo+hi));
            V ankle=feet[i](0,m.ankle,0);
            V diff=l.root+delta-ankle;
            float room=sqrtf(max(.003f,sq(m.leg-.000028f)-sq(diff.x)-sq(diff.z)));
            delta.y=min(delta.y,room-(l.root.y-ankle.y));
        }
        p.move(delta);
        for(int i=0;i<2;i++){
            standLeg(p,i,feet[i],p.hip.f+p.hip.r*(.08f*side(i)),1-step(.62f,.998f,u));
        }
    }
    return p;
}
inline Pose diver(float t){
    int j=t<16.f?0:1;
    return t<jumps(j)?preparation(j,t):airborne(j,t);
}
struct Dive {
    V cap,nose,hips,fingers,toes;
    V finger[2],elbow[2],toe[2],ankle[2],knee[2],wrist[2],shoulder[2];
};
inline Dive dive(float t){
    Pose p=diver(t);Dive a{};
    a.cap=p.head.o;a.nose=p.head(0,-.033f,.117f);a.hips=p.hip.o;
    for(int i=0;i<2;i++){
        a.finger[i]=p.fingertips(i);a.elbow[i]=p.arm[i].elbow;
        a.toe[i]=p.toe(i);a.ankle[i]=p.leg[i].ankle;a.knee[i]=p.leg[i].knee;
        a.wrist[i]=p.arm[i].wrist;a.shoulder[i]=p.arm[i].root;
    }
    a.fingers=(a.finger[0]+a.finger[1])*.5f;a.toes=(a.toe[0]+a.toe[1])*.5f;
    return a;
}
} // namespace milo
