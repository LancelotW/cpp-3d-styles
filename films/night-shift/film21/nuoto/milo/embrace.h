#pragma once
#include "board.h"
#include "../father/hug.h"
namespace milo {
inline Basis family(int who) {
    if(who==2)return {{-16.81f,.16f,0},Z,Y,X};
    return {{10,.16f,8.54f},X,Y,-Z};
}
inline Plant lastStep(const hug::Chart&h,int i){
    const auto&m=size(h.child);Basis a=family(h.child);
    float cy=h.child==2?-180.f:90.f;
    float z=h.child==2?.355f:.375f;
    float left=step(-2.50f,-1.87f,h.u),right=step(-1.87f,-1.28f,h.u),close=step(-1.28f,-.78f,h.u);
    float lift=i?hump(right):hump(left)+.73f*hump(close);
    float distance=i?blend(.87f+.006f,z+.009f,right):blend(blend(.87f-.006f,z+.166f,left),z-.009f,close);
    V point=a(-side(i)*(m.halfHip+.004f+.007f*lift),.048f*lift*m.scale(),distance);
    float angle=i?4.f:-4.f;
    float roll=i?(-9+16*right)*lift:((-12+19*left)*hump(left)+(-7+12*close)*hump(close));
    return {rollFoot(point,cy+angle,roll,side(i)*1.68f*lift,m.scale()),1-lift,lift};
}
inline Pose embrace(float t){
    hug::Chart h=hug::chart(t);
    Pose p;p.who=h.child;p.t=t;
    auto&m=p.m();
    Basis a=family(h.child);
    bool blue=h.child==2;
    float yaw=blue?-180.f:90.f;
    Plant feet[]={lastStep(h,0),lastStep(h,1)};
    float catchBreath=blue?ramp(-1.02f,-.62f,-.5f,.31f,h.u):0;
    float sway=feet[0].swing-feet[1].swing;
    float arrive=step(-2.55f,-.723f,h.u);
    float hug0=step(-1.67f,-.44f,h.u);
    float nest=ramp(-1.22f,-.22f,.77f,1.91f,h.u);
    float angle=2.76f*nest-8.7f*h.look+1.8f*catchBreath;
    float hipHeight=m.hip-(h.child==0?.024f:.007f)*nest-.003f*h.press;
    p.hip=place(a(h.kid)+Y*hipHeight,yaw+4*sway,-1.4f*nest,-.67f*sway);
    fitLegs(p,feet,.001f);
    p.chest=place(a(h.shoulder),yaw-2.8f*sway-.63f*nest-2.7f*h.lift,-angle,-3.3f*catchBreath+.79f*h.look);
    float cant=(h.child==0?1.4f:h.child==1?-1.52f:.83f)*(1-h.press);
    float turn=blue?(-1.7f+1.15f*h.look+4.26f*h.lift):(-1.74f+2.7f*h.child)*(1-h.press);
    p.head=place(a(h.capCentre),yaw+turn,h.headPitch/rad,cant-.77f*h.look);
    for(int i=0;i<2;i++){
        float s=side(i);
        standArm(p,i,-8.f-s*10.f*sway,6,17,.21f,.19f);
        Arm&a0=p.arm[i];
        V base=a0.wrist;
        float reach=step(-1.46f+(i?0.f:.17f),-.52f,h.u);
        float curl=.22f+.24f*hug0;
        float relax=.115f*h.look;
        V garment=p.chest(s*(.099f+.004f*i)*m.scale(),(-.187f-.034f*i-relax)*m.scale(),(.207f-.024f*i-.035f*h.look)*m.scale());
        V loose=p.chest(s*.109f*m.scale(),-.308f*m.scale(),.131f*m.scale());
        V goal=mix(base,mix(loose,garment,reach),step(-1.94f,-.892f,h.u));
        V dir=mix(a0.dir,p.chest.v(-.29f*s,.22f+.16f*i,.873f),hug0);
        V palm=mix(a0.palm,p.chest.v(-.76f*s,-.11f,.635f),hug0);
        float snug=step(-1.61f,-1.08f,h.u);
        float tucked=blue?.16f:h.child==1?.13f:.14f;
        V pole=p.chest.v(s*blend(.36f,tucked,snug),-.72f,-.58f);
        if(blue&&i){
            // The index pad is fixed to the wool. The wrist and elbow,
            // rather than the cloth, make the accommodation on the way up.
            float pick=h.take;
            V point=a(h.pinch);
            float fold=1-step(.015f,.4f,h.lift);
            a0.root+=p.chest.v(-.009f,-.018f,-.014f)*(pick*fold);
            V finger=unit(p.chest.v(-.25f-.366f*h.lift,.941f,.186f+.303f*h.lift));
            V north=project(p.chest.v(-.57f,-.08f,.81f),finger);
            V wrist=point-finger*(.101f-.007f*fold)-north*.0115f;
            goal=mix(goal,wrist,pick);
            goal+=p.chest.v(.026f,-.012f,.043f)*hump(pick);
            dir=mix(dir,finger,pick);palm=mix(palm,north,pick);
            // He starts with his upper arm alongside the towel. The
            // elbow comes out and forward as the knuckles go up, never
            // crossing the shoulder-to-wrist line in the transfer.
            float raise=step(0,.68f,h.lift);
            V out=p.chest.v(-.114f+.864f*step(0,.956f,h.lift),
                -.526f-.366f*step(.0f,.338f,h.lift)+.152f*step(.61f,1,h.lift),-.867f+1.077f*raise);
            pole=mix(pole,out,pick);
            a0.blot=pick;a0.pinch=point;
            curl=blend(curl,.48f,pick);
        }
        elbow(a0,m,goal,pole,dir,palm,curl,.25f-.1f*hug0);
        float swing=i?1.91f:1.45f+2.47f*step(-2.28f,-1.57f,h.u);
        if(!blue)carry(p,i,swing*step(-1.163f,-1.406f,h.u));
    }
    auto&f=p.act;
    V line=p.head.local(a(h.eyes));
    f.mark=line;
    f.fix=h.look*max(1-step(87.38f,87.625f,t),step(90.736f,91.38f,t));
    line.y+=.006f;
    float gaze=std::clamp(atan2f(line.y,max(.06f,line.z-.053f))/.501f,-.82f,.86f);
    f.rise=gaze*(.62f+.38f*h.look)+.29f*ramp(87.43f,87.69f,88.014f,88.29f,t)
             -.72f*ramp(88.09f,88.26f,88.567f,88.848f,t)+.17f*h.lift;
    f.across=std::clamp(line.x*2.6f,-.35f,.37f)+.41f*h.lift+.40f*ramp(88.08f,88.26f,88.66f,88.99f,t);
    f.blink=max({ramp(-.47f,-.153f,.24f,.83f,h.u),gauss(t,87.203f,.073f),gauss(t,88.714f,.061f),
                 gauss(t,90.48f,.081f),gauss(t,91.968f,.087f)});
    f.worry=(blue?.20f:.03f)*(1-arrive)+.21f*ramp(86.719f,87.623f,88.235f,89.019f,t);
    f.ask=(blue?.22f:.07f)+.33f*ramp(86.742f,87.645f,88.380f,89.23f,t)-.076f*h.lift;
    f.lower=.104f+.18f*h.lift+.162f*step(91.146f,92.046f,t);
    f.aperture=.961f+.079f*h.look-.109f*h.lift;
    f.uneven=.13f+.20f*h.look;
    f.smile=blue?.06f+.24f*nest+.048f*step(90.612f,92.04f,t):.30f+.29f*nest;
    f.part=.126f*(1-arrive)+.179f*ramp(86.793f,87.58f,88.28f,88.785f,t);
    f.purse=.11f+.27f*h.lift;f.breath=.24f+.14f*cosf(4*t);f.wet=blue?0:1;
    if(blue){
        // The answer waits for the very last twelve exposures. The eye
        // does not break contact. The cheek moves first, the mouth three
        // frames later, very slightly more on the side the camera sees.
        f.relief=step(92.457f,92.835f,t);
        f.ask-=.139f*f.relief;
        f.lower-=.072f*f.relief;
        f.aperture-=.052f*f.relief;
        f.uneven+=.084f*f.relief;
        f.smile+=.276f*step(92.585f,92.964f,t);
        f.purse-=.104f*step(92.43f,92.735f,t);
        f.part+=.047f*ramp(92.418f,92.69f,92.786f,93.13f,t);
    }
    return p;
}
} // namespace milo
