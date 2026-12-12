#pragma once
#include "board.h"
#include "../sisters/ceremony.h"
#include "ring.h"
namespace milo {
// On the way to the towel his feet are still wet. A heel takes the
// next tile before the other toes release. The last step is short;
// at the second squeeze only the outside heel comes off the ground.
inline Plant beachStep(const ceremony::Chart& h,int i){
    float t=h.t,s=side(i);
    float a=soft(106.62f,107.235f,t),b=soft(107.308f,107.898f,t),c=soft(107.958f,108.420f,t);
    float support=i?hump(b):hump(a)+hump(c);
    float peel=i?
        score(t,{{106.923f,0},{107.164f,-7.2f,-59.f},{107.313f,-19.8f,-88.f},
            {107.448f,-26.9f},{107.657f,-2.92f,115.f},{107.801f,7.98f},{107.898f,6.42f,-32.f},
            {108.034f,0},{108.488f,0},{109.052f,-2.76f,-8.61f},{109.63f,-10.74f},
            {109.863f,-9.68f,5.5f},{110.616f,0},{115.206f,0},{115.688f,-6.32f,-14.f},
            {116.156f,-9.84f},{116.931f,-1.76f},{117.246f,0}}):
        score(t,{{106.507f,0},{106.659f,-8.61f,-82.f},{106.785f,-15.61f},
            {107.036f,1.74f,65.f},{107.178f,8.26f},{107.235f,7.08f,-28.f},{107.387f,0},
            {107.697f,0},{107.954f,-11.58f,-66.f},{108.075f,-16.03f},{108.314f,-3.06f,36.f},
            {108.42f,-1.36f,7.89f},{108.556f,0}});
    float z=i?-.603f+.594f*b:-.651f+.436f*a+.215f*c;
    // Gold has put her left foot forward. His other foot steps just
    // inside it as he reaches for her, turning in a fraction on landing.
    V floor=h.floor+V{i?-.068f-.011f*support+.034f*b:.069f+.009f*support,0,z};
    float toe=90+s*4.27f+s*support*(i?3.19f:2.32f)-(i?6.29f*b:0.f);
    Basis shoe=place(floor,toe,peel,-s*2.27f*support);
    float spin=peel*rad;
    float hinge=peel<0?.13654f:-.0186f;
    shoe.o+=place({},toe).f*(hinge*(1-cosf(spin)));
    // The pad under the first metatarsal gives way to the big toe
    // during push-off. Measured along the bent skin of the sole.
    float back=max(0.f,-sinf(spin)),front=max(0.f,sinf(spin));
    float rise=.13654f*back-.00043f*step(0,.029f,back)+.00095f*step(.311f,.52f,back)
              +.01615f*front+.00578f*max(0.f,front-.084f);
    float air=i?ramp(107.308f,107.502f,107.633f,107.898f,t):
        ramp(106.62f,106.827f,106.971f,107.235f,t)+ramp(107.958f,108.082f,108.183f,108.42f,t);
    float riseFree=i?.071f-.042f*step(107.458f,107.711f,t):
        .052f-.024f*step(106.781f,107.106f,t)+.014f*step(107.518f,108.064f,t);
    shoe.o.y+=blend(rise,riseFree,air);
    float grounded=i?1-ramp(107.21f,107.322f,107.872f,108.001f,t):
        1-ramp(106.49f,106.64f,107.222f,107.349f,t)-ramp(107.847f,107.973f,108.38f,108.516f,t);
    return {shoe,grounded,support};
}
inline float giveWay(float wish,float limit){
    float delta=wish-limit;
    return .5f*(wish+limit-sqrtf(delta*delta+.000071f));
}
inline float receive(Pose&p,const ceremony::Chart&h){
    auto&m=p.m();
    float t=h.t;
    Plant feet[2]={beachStep(h,0),beachStep(h,1)};
    float stepIn=score(t,{{106.34f,.006f},{106.801f,-.037f},{107.157f,-.007f,.115f},
                {107.531f,.033f},{107.889f,-.006f,-.109f},{108.131f,-.025f},{108.617f,.006f},
                {108.926f,.002f},{109.658f,.022f},{110.317f,.010f,-.031f},
                {110.941f,-.009f},{111.567f,-.0034f},{113.9f,.0025f},
                {115.182f,-.0021f},{115.968f,.0194f},{116.959f,.0134f}});
    float shift=score(t,{{106.392f,-.62f},{107.23f,1},{107.931f,-.91f},{108.408f,.212f},{108.748f,0}});
    float thrust=score(t,{{106.41f,-.21f},{106.952f,1},{107.588f,-.876f},{108.236f,.238f},{108.592f,0}});
    float drop=score(t,{{106.402f,.008f},{106.68f,.014f},{106.905f,.002f},
        {107.228f,.025f,.101f},{107.321f,.0309f},{107.594f,.004f},
        {107.885f,.00741f,.049f},{108.011f,.0118f},{108.241f,.00817f},{108.481f,.006f},
        {108.718f,.0063f},{109.097f,.0179f},{109.682f,.0184f},{110.02f,.0211f},
        {110.464f,.012f,-.034f},{111.206f,-.001f},{113.104f,.0005f},{114.857f,-.0019f},
        {115.38f,.0071f},{115.962f,.0173f},{116.379f,.0203f},{116.937f,.012f}});
    float heel=step(107.788f,108.3f,t);
    V pelvic=h.centre+V{stepIn-(h.centre.x-h.floor.x)+.0091f*feet[0].swing*step(107.4f,107.8f,t),m.hip-drop,
        -.014f*h.hug-.0047f*h.squeeze-.012f*h.look-.0132f*gauss(t,108.412f,.281f)};
    float flex=score(t,{{106.29f,0},{106.93f,-2.2f},{107.38f,-4.18f},{107.8f,-2.3f},{108.61f,.98f},{109.46f,-2.7f},{110.43f,-.92f},{111.3f,.08f}});
    p.hip=place(pelvic,90+6.53f*shift-4.34f*h.look+1.87f*h.squeeze,flex-1.74f*h.squeeze,
        2.96f*thrust+.86f*h.hug-.83f*h.look+1.78f*h.squeeze);
    for(int i=0;i<2;i++){
        V ankle=feet[i].foot(0,m.ankle,0);
        V root=p.hip(side(i)*m.halfHip,0,0);
        float high=sqrtf(max(.003f,sq(m.leg-.00162f)-sq(root.x-ankle.x)-sq(root.z-ankle.z)));
        p.hip.o.y=giveWay(p.hip.o.y,ankle.y+high-(root.y-p.hip.o.y));
    }
    for(int i=0;i<2;i++){
        float s=side(i);
        V knee=safe(p.hip.f*.33f+feet[i].foot.f*.67f+p.hip.r*s*(.042f+.027f*feet[i].swing+.044f*h.squeeze));
        standLeg(p,i,feet[i].foot,knee,feet[i].load);
    }
    // The rib cage floats forward over the point of support. A tiny
    // delay lets the cap continue after a step has come to rest.
    float match=soft(107.727f,108.106f,t);
    float wait=gauss(t,108.31f,.18f);
    V rib=p.hip.o+V{.0066f*thrust,.3778f+.0025f*sinf(4.04f*t-.33f),
        .0237f+.011f*shift+.0043f*thrust};
    V lift=h.shoulder+Y*.014f;
    float shrug=gauss(t,108.754f,.201f),settle=gauss(t,109.182f,.183f);
    V core=mix(rib,lift,soft(107.778f,108.326f,t))+Y*(.0021f*shrug-.00168f*settle-.0019f*wait);
    p.chest=place(core,90-5.06f*shift-11.3f*h.look+1.17f*h.squeeze,
        -3.21f*(1-heel)-3.94f*h.hug+4.9f*h.look-1.11f*shrug,
        -2.03f*thrust+.67f*shift-.83f*h.hug+.88f*h.look-.92f*h.squeeze);
    float turn=74.48f*h.look+1.41f*(1-h.press)*sinf(2.37f*t);
    V freeCap=core+V{-.0029f*thrust,.1809f-.0032f*gauss(t,107.355f,.116f),
                       .0207f-.0033f*thrust};
    p.head=place(mix(freeCap,h.capCentre,match),90-turn-1.65f*thrust,
        h.headPitch/rad-3.84f*h.look+(1-match)*(1.61f*shift+1.53f*thrust),
        (1-h.press)*(.81f+3.72f*h.look-.93f*h.squeeze)+1.9f*thrust);
    return score(t,{{106.49f,-.533f},{107.242f,1},{107.975f,-.463f},{108.409f,.088f},{108.768f,0}});
}
// Read the two contact marks on Gold’s moving waist. The fingers brush
// up a stripe, wait while the two turn to look, then take hold again.
inline Basis cradle(float t,int hand){
    float f=(t-108.166666667f)*24.f;
    constexpr int n=int(sizeof(seamstress)/sizeof(Waist));
    int i=0;while(i<n-2&&f>seamstress[i+1].frame)++i;
    auto&a=seamstress[max(0,i-1)],&b=seamstress[i],&c=seamstress[i+1],&d=seamstress[min(n-1,i+2)];
    float q=sat((f-b.frame)/(c.frame-b.frame)),w=q*(1-q)*(c.frame-b.frame);
    auto track=[&](int j){
        j+=hand*3;
        V x=(c.surface[j]-a.surface[j])/(c.frame-a.frame);
        V y=(d.surface[j]-b.surface[j])/(d.frame-b.frame);
        return mix(b.surface[j],c.surface[j],ease(q))+(x*(1-q)-y*q)*w;
    };
    V pos=V{9.2f,1.f,8.60f}+track(0)*.001f;
    V inward=safe(track(1)),along=project(track(2),inward);
    return {pos,inward,side(hand)*safe(cross(along,inward)),along};
}
// Gold could wrap him with her eyes shut. He waits for the familiar
// rustle, leans in, and gets both hands round his sister's waist.
inline Pose home(float t){
    Pose p;p.t=t;
    const auto&m=p.m();
    const auto h=ceremony::chart(t,1);
    float sway=receive(p,h);
    for(int i=0;i<2;i++){
        float s=side(i),u=t-.089f*i;
        float reach=step(107.202f,108.92f,u);
        float loose=ramp(110.18f,111.08f,115.31f,115.92f,t+.033f*i);
        float gather=step(107.287f,108.086f,t-.026f*i);
        standArm(p,i,-6.f+s*14.68f*sway+6.3f*gather,5.37f+7.6f*gather,15.4f+6.84f*s*sway,.27f,.18f);
        auto&a=p.arm[i];
        a.root+=p.chest.v(-.0021f*s,.0036f*h.squeeze,.0117f*h.hug+.0104f*h.squeeze);
        float stroke=ramp(109.181f,109.888f,109.965f,110.44f,t)+ramp(115.539f,116.11f,116.28f,116.985f,t);
        Basis target=cradle(t,i);
        float settle=step(108.278f,109.218f,u);
        float close=step(108.692f,109.292f,u);
        float grip=(.81f+.19f*h.squeeze)*close;
        float answer=step(115.41f,116.04f,t);
        V dir=safe(target.f+target.r*(.081f-.070f*h.squeeze+.046f*loose+.017f*answer));
        float tuck=gauss(t,110.66f,.128f)+gauss(t,115.49f,.13f);
        float hold=step(116.47f,116.88f,t);
        float roll=10.56f+3.89f*h.squeeze+.86f*i-.84f*loose-2.09f*answer+hold*(i?8.7f:4.06f)+4.42f*tuck*(1-i);
        V in=rot(project(target.r,dir),dir,s*roll);
        float depth=.01457f+.00039f*h.squeeze-.00174f*loose*(1-i)+.00086f*tuck+.0013f*hold;
        float shift=gauss(t,115.526f,.082f);
        if(!i)depth+=.0018f*gauss(t,110.72f,.102f)+.0022f*shift-.00202f*ramp(115.78f,116.03f,116.43f,116.69f,t);
        if(i)depth+=.00174f*gauss(t,115.785f,.047f);
        V palm=target.o-dir*.0374f-target.r*depth;
        V ready=p.chest(s*(.174f+.028f*gather),-.187f+.034f*i,.211f);
        V wrist=mix(a.wrist,ready,step(107.401f,108.127f,t-.023f*i));
        wrist=mix(wrist,palm,settle);
        wrist+=p.chest.v(s*.023f,-.026f,.021f)*hump(reach);
        wrist+=p.chest.v(s*.018f,.023f,-.016f)*hump(settle);
        wrist+=p.chest.v(.003f*s,.061f,-.011f)*gauss(t,107.884f,.159f);
        float fan=.29f+.019f*loose+.095f*h.squeeze;
        fan+=.108f*loose*(1-i)+.147f*answer*(1-i);
        V pole=p.chest.v(s*fan,-.97f,-.57f);
        float slide=(i?gauss(t,110.457f,.158f):gauss(t,110.66f,.17f))*.079f;
        float finger=blend(.173f,.321f,grip)-(.018f+.04f*(1-i))*h.squeeze-.020f*loose-slide;
        finger+=(1-i)*(loose*.022f-.061f*shift)-.025f*answer-.051f*hold;
        elbow(a,m,wrist,pole,mix(a.dir,dir,reach),mix(a.palm,in,reach),finger,.29f);
        // The hands stay ahead of the moving towel. The near elbow
        // comes up first to let the blue corner through.
        if(i){
            float elbowUp=gauss(t,108.611f,.269f);
            V pivot=safe(a.wrist-a.root);
            a.elbow=a.root+rot(a.elbow-a.root,pivot,-55.6f*elbowUp);
            a.palm=rot(a.palm,a.dir,-18.3f*elbowUp);
        }else{
            V pivot=safe(a.wrist-a.root);
            float elbowUp=gauss(t,108.743f,.234f);
            a.elbow=a.root+rot(a.elbow-a.root,pivot,41.3f*elbowUp);
            a.palm=rot(a.palm,a.dir,13.9f*elbowUp);
        }
        float uncoil=.67f*ramp(107.423f,107.967f,108.427f,109.21f,u);
        freeHand(a,mix(a.dir,safe(a.wrist-a.elbow),uncoil),a.palm,
            a.curl-.055f*gather*(1-h.wrap)+.016f*stroke,a.spread+.17f*gather*(1-h.wrap));
        a.thumb=.21f-.154f*h.hug+.091f*gather*(1-h.wrap);
        a.palmFlat=.997f*reach;
        carry(p,i,(i?3.28f:3.91f)*step(107.552f,107.201f,t));
    }
    auto&a=p.act;
    float glance=ramp(110.72f,110.96f,115.165f,115.52f,t);
    // Papa turns back to him over the little sleeve. Wait for the
    // return glance and give him a breath before dropping the eyes.
    V father=mix(V{10.8285f,1.475f,8.235f},V{10.8172f,1.4443f,8.2748f},step(112.4f,114.43f,t));
    father=mix(father,V{10.7172f,1.4354f,8.2487f},step(114.535f,114.925f,t));
    father+=V{-.0016f*step(114.933f,115.125f,t),0,.0029f*gauss(t,114.848f,.057f)};
    a.mark=p.head.local(mix(h.girlEyes,father,glance));a.fix=1;
    a.across=-.51f*glance;a.rise=.52f-.29f*h.look;
    a.blink=max({gauss(t,107.36f,.074f),ramp(109.13f,109.57f,110.16f,110.69f,t),
                 gauss(t,113.53f,.092f),gauss(t,115.395f,.074f),ramp(115.72f,116.023f,116.57f,117.28f,t)});
    a.ask=.127f+.25f*h.look;a.worry=.041f;a.uneven=.15f+.17f*h.look;
    a.aperture=.96f-.047f*h.squeeze;a.lower=.11f+.22f*h.squeeze;
    a.part=.17f*(1-h.wrap)+.137f*h.look;
    a.smile=.29f+.27f*h.hug+.19f*h.squeeze+.22f*h.look+.15f*step(114.851f,115.21f,t);
    a.relief=.25f+.41f*h.squeeze;
    // The first glance is a question. He sees the grin, laughs back and
    // shuts his eyes to press his cheek into Gold's shoulder.
    float reply=gauss(t,115.188f,.126f)+.47f*gauss(t,115.47f,.089f);
    a.laugh=.293f*reply;a.jaw=.221f*reply;
    a.part+=.204f*reply;a.ask+=.258f*gauss(t,114.897f,.142f);
    a.aperture+=.114f*ramp(114.47f,114.736f,115.107f,115.32f,t);
    a.breath=.46f+.163f*sinf(t*3.91f)+.28f*h.hug-.095f*reply;
    a.wet=1.f;
    return p;
}
}
