#pragma once
#include "headgear.h"

namespace staff {
// A garden march in 2/4. The quarter lasts twelve frames. The little
// dotted pickups are played on ones; the body works in six poses per beat.
struct March {
    float t,pose,beat,swing,beatLift,accent;
    struct Attack {float t;int keys;};
    static constexpr Attack melody[]={
      {68.00f,2},{68.50f,1},{68.875f,3},{69.00f,0},{69.25f,6},{69.50f,4},
      {70.f,5},{70.25f,0},{70.50f,1},{70.875f,2},{71.f,0},{71.50f,1},
      {72.00f,4},{72.25f,0},{72.50f,3},{72.875f,6},{73.f,1}
    };
    explicit March(const Cue& c):t(c.t),pose(c.pose){
        beat=part(pose*2.f+.0001f);
        swing=sinf(pi*pose*2.f);
        beatLift=curve(beat,{{0,0},{.16f,.51f},{.49f,.84f},{.715f,1},{.84f,.72f},{1,0}});
        accent=bell(beat,.117f,.17f)+.6f*bell(beat,.98f,.087f);
    }
    float sustained()const{
        if(t<67.8f||t>73.5f)return .77f+.15f*sinf(pi*t*4);
        return 1-.82f*span(68.18f,68.24f,68.39f,68.51f,t)-.52f*span(71.34f,71.434f,71.48f,71.544f,t);
    }
    float tongue()const{
        if(t<67.8f||t>73.5f)return .5f+.4f*sinf(pi*t*4.0f);
        float peak=0;
        for(Attack n:melody)peak=max(peak,bell(t,n.t+.047f,.065f));
        return peak;
    }
    float valve(int i)const{
        if(t<67.8f||t>73.5f)return sstep(-.34f,.31f,sinf(tau*(pose*(2+i%2)+i*.302f)));
        float q=0;
        for(Attack n:melody)q=lerp(q,(n.keys>>i)&1,sstep(n.t-.052f,n.t+.029f,t));
        return q;
    }
    float answer()const{
        return curve(pose,{{67.72f,.25f},{68.00f,.89f},{68.244f,.24f},{68.40f,.24f},
               {68.805f,.56f},{69.f,.90f},{69.242f,.172f},{69.48f,.22f},
               {69.83f,.54f},{70.f,.77f},{70.25f,.21f},{70.49f,.20f},
               {70.89f,.36f},{71.074f,.76f},{71.25f,.48f},{71.59f,.32f},
               {71.89f,.63f},{72.25f,.17f},{72.5f,.17f},{73.f,.47f}});
    }
    float impact()const{
        float a=part(t*2.f+.0001f);
        return curve(a,{{0,0},{.131f,.64f},{.279f,.85f},{.53f,.641f},{.764f,1},{.893f,.62f},{1,0}});
    }
};
enum Chair:int { MAJOR, REED, CORNET, BASS, HELICON, SLIDE, BARITONE };
struct Personnel {
    float x,z,yaw,height,girth;
    M hair;
};
// Each boot has a clear strip of dry deck. The leader stands nearest the
// lemonade cart. The bass drummer turns to show the painted calfskin head.
constexpr Personnel orchestra[]={
    {-6.149f,6.773f,-71.f,1.008f,.927f,{175,160,132,HAIR}},
    {-6.899f,6.767f, 27.f,.934f,.886f,{67,37,27,HAIR}},
    {-7.563f,6.787f, 32.f,.974f,1.084f,{54,35,27,HAIR}},
    // Stagger the two largest instruments. The painted rim of the
    // calfskin head must pass in front of the helicon's entire lower bow.
    {-8.109f,6.801f,-63.f,1.028f,1.096f,{94,66,42,HAIR}},
    {-9.379f,6.902f, 19.f,1.016f,1.03f,{43,31,25,HAIR}},
    {-10.125f,6.800f, 32.f,1.054f,.87f,{132,78,47,HAIR}},
    {-10.723f,6.785f, 21.f,.947f,1.079f,{118,102,82,HAIR}}
};
inline Paintbox complexion(int id){
    Paintbox p;
    static constexpr V colours[]={
        {188,118,79},{221,154,110},{201,122,76},{174,105,68},
        {133,75,48},{207,137,84},{195,115,74},{231,166,126},
        {214,140,89},{157,91,53},{188,128,87},{199,130,83}
    };
    p.base={colours[id%12],SKIN};
    p.blush={p.base.rgb*V(1.01f,.70f,.70f),SKIN};
    p.dark={p.base.rgb*V(.61f,.47f,.46f),SKIN};
    p.pale={mix(p.base.rgb,V(254,207,153),.48f),SKIN};
    return p;
}
struct Bandman {
    const Cue& c;Carve k;Chair chair;
    Personnel figure;
    March bar;
    Frame suit,feet;
    Head head;
    float g,w,yaw,breath,phase;
    M cloth,lapel,hem;
    Bandman(const Cue& c,Carve lod,Chair chair):c(c),k(lod),chair(chair),figure(orchestra[chair]),bar(c),
            suit(),feet(),head{lod,Frame(),complexion(chair),{}}{
        phase=float(chair)*.614f;g=figure.height;w=figure.girth;
        bool leader=chair==MAJOR;
        float rock=sinf(tau*(c.pose+.013f*float(chair)));
        float stroke=bar.beatLift;
        float pulse=chair==CORNET?bar.tongue():bar.accent;
        float sway=rock*(leader?1.75f:.68f)+.32f*sinf(phase+c.pose*2.71f);
        float tilt=leader?-2.7f+stroke*2.1f:chair==BASS?-3.2f+stroke*.7f:-1.2f+pulse*.65f;
        float dip=(leader?.011f:chair==BASS?.0072f:.0057f)*(stroke-.5f);
        yaw=figure.yaw+(leader?2.4f*rock:.77f*rock);
        breath=.0029f*sinf(3.65f*c.t+phase)+.0029f*pulse;
        feet=Frame({figure.x,.16f,figure.z},figure.yaw);
        suit=Frame(feet(.006f*rock,.851f*g+dip,.009f),yaw,tilt,sway);
        // A delayed nod follows each downbeat. The conductor makes a
        // small visual pickup to the trombone before the second clause.
        float nod=sinf(4*pi*(c.pose-.032f-.008f*float(chair)));
        float answer=span(69.67f,69.96f,70.12f,70.37f,c.pose);
        float headYaw=yaw;
        if(leader)headYaw+=6.f+5.8f*answer;
        if(chair==BASS)headYaw+=31.f+1.7f*rock;
        if(chair==CORNET)headYaw-=5.f;
        if(chair==HELICON)headYaw-=11.f;
        if(chair==REED)headYaw-=5.f;
        float pitch=leader?2.6f*nod+3.1f*answer:
                    chair==BASS?-3.2f+1.46f*nod:chair==REED?-8.7f+.85f*nod:2.37f+1.47f*pulse;
        V anchor=body(.001f,.633f,.039f);
        Frame h(anchor,headYaw,pitch,sway-.43f*rock);
        head.q=h.at(h(0,.101f*g+breath,.021f*g));
        head.p.scale=g*(leader?.93f:chair==REED?.91f:.924f);
        head.p.hair=figure.hair;head.p.jaw=lerp(.83f,1.089f,sat((w-.87f)/.23f));
        head.p.length=leader||chair==SLIDE?1.04f:.974f;
        head.p.breadth=lerp(.917f,1.087f,sat((w-.87f)/.23f));
        head.p.hook=leader?1.09f:chair==REED?.60f:chair==BASS?.86f:chair==SLIDE?1.14f:.81f;
        head.p.cheeks=chair==REED?1.15f:w;head.p.age=leader?.93f:chair==REED?.31f:chair==SLIDE?.44f:.71f;
        float blink=bell(part(c.t*.36f+.241f*float(chair)),.258f,.019f);
        bool wind=chair!=BASS&&!leader;
        float breathVal=wind?(chair==CORNET?.64f*bar.sustained()+.26f*pulse:.43f+.23f*pulse):0;
        head.e={leader?-.04f:chair==BASS?.82f:.39f+.055f*sinf(c.t+phase),
                leader?-.2f:chair==REED?.36f:-.02f,blink,leader?.21f+.32f*answer:.11f*nod,
                leader?.33f:.064f,wind?.81f:0,breathVal,leader?.13f:.18f};
        cloth=leader?M(34,58,66,WOOL):M(24,65,82,WOOL);
        lapel=leader?M(157,49,34,VELVET):M(171,48,31,VELVET);
        hem=M(235,219,180,LINEN);
    }
    V body(float x,float y,float z)const{return suit(x*w,y*g,z*(.83f+.17f*w));}
    V clothAt(float a,float y,float off=0.f)const{
        constexpr V sizes[]={
            {.197f,.153f,.152f},{.198f,.153f,.151f},{.183f,.144f,.138f},
            {.157f,.126f,.114f},{.154f,.126f,.110f},{.160f,.129f,.116f},
            {.170f,.133f,.117f},{.182f,.141f,.121f},{.196f,.147f,.126f},
            {.204f,.143f,.118f},{.212f,.128f,.113f},{.222f,.112f,.101f},
            {.188f,.095f,.093f},{.111f,.072f,.076f},{.067f,.064f,.060f}
        };
        V r=through(sizes,15,(y+.095f)/.64f);
        float s=sinf(a),b=cosf(a);
        float d=.0029f*sinf(97*y-2*s)*bell(y,.113f,.077f)+.002f*sinf(13*a+7*y)+off;
        float ribs=breath*sstep(.28f,.47f,y);
        return body((r.x+d)*s,y+ribs,((b>0?r.y:r.z)+d)*b+.015f*sstep(.17f,.49f,y));
    }
    V front(float x,float y,float off=0.f)const{
        float a=asinf(sat(x/.186f,-.98f,.98f));return clothAt(a,y,off);
    }
    V mouth()const{return head.lips()-head.q.z*.0028f;}
    void tunic()const;
    void portrait()const;
    void legs()const;
    void sleeve(int side,V wrist,V pole={})const;
    void grip(int side,V centre,V length,V normal,float radius=.017f,V elbow={})const;
    void keyboardHand(int side,V centre,V pitch,V down,V along,const V* keys,V elbow={})const;
    void conduct()const;
    void bassDrum()const;
    void clarinet()const;
    void cornet()const;
    void trombone()const;
    void helicon()const;
    void euphonium()const;
    void perform()const;
};
} // namespace staff
