#pragma once
#include "studio.h"
namespace milo {
// Bare feet remain on the plank between transfers. The centre of mass
// travels through a contact without stopping there. Coordinates below
// are for the ankle projected onto the top surface, at real film frames.
struct Mark {int at,which;float x,z,yaw;};
inline constexpr Mark promenade[]={
    {777,0,-15.054f,-.080f,-3},{791,1,-14.737f,.072f,4},
    {800,0,-14.289f,-.065f,-5},{807,1,-13.833f,.061f,4},
    {814,0,-13.366f,-.059f,-5},{821,1,-12.898f,.062f,3},
    {828,0,-12.432f,-.058f,-4},{835,1,-11.969f,.060f,4},
    {842,0,-11.496f,-.061f,-4},{849,1,-11.031f,.059f,4},
    {856,0,-10.566f,-.060f,-3},{863,1,-10.115f,.062f,5},
    {870,0,-9.675f,-.067f,-4},{878,1,-9.336f,.077f,4},
    {887,0,-9.326f,-.076f,-5},
    // Left foot goes back first. The other steps round it. He never
    // advertises his retreat by breaking into a run.
    {1154,0,-9.627f,-.119f,-14},{1162,1,-9.428f,-.218f,-127},
    {1170,0,-9.952f,.076f,-176},{1177,1,-10.392f,-.069f,-184},
    {1184,0,-10.868f,.062f,-176},{1191,1,-11.338f,-.057f,-183},
    {1198,0,-11.816f,.061f,-177},{1205,1,-12.286f,-.059f,-185},
    {1212,0,-12.760f,.066f,-175},{1219,1,-13.220f,-.062f,-184},
    {1226,0,-13.697f,.064f,-176},{1233,1,-14.167f,-.063f,-184},
    {1240,0,-14.645f,.069f,-177},{1248,1,-15.042f,.042f,-261},
    {1256,0,-15.068f,-.102f,-348}
};
inline constexpr int nMarks=int(sizeof(promenade)/sizeof(Mark));
inline Basis flat(const Mark&m,float y=10.f){return place({m.x,y,m.z},m.yaw);}
inline Basis rollFoot(V o,float yaw,float pitch,float bank=0,float scale=1){
    Basis a=place(o,yaw,pitch,bank);
    float pivot=pitch<0?.132f:-.038f;
    Basis ground=place(o,yaw);
    a.o+=ground.f*(pivot*scale)-a.f*(pivot*scale)+Y*(abs(a.r.y)*.031f*scale);
    return a;
}
struct Plant {Basis foot;float load=1;float swing=0;};
inline Plant deckFoot(float f,int i){
    int past=-1,next=-1;
    for(int j=0;j<nMarks;j++){
        if(promenade[j].which!=i)continue;
        if(promenade[j].at<=f)past=j;
        else{next=j;break;}
    }
    if(past<0)return {flat(promenade[i])};
    const auto&a=promenade[past];
    if(next<0)return {flat(a)};
    const auto&b=promenade[next];
    float start=next==15?1147.f:next==16?1155.5f:float(promenade[next-1].at);
    // He has already committed a foot to the retreat when the audience
    // catches up. Hold on that heel, then turn over the ball of the foot.
    Mark from=a;
    if(past==15){
        from.yaw-=55.f*step(1157,1162,f);
        V o=flat(a)(0,0,.110f)-flat(from).f*.110f;
        from.x=o.x;from.z=o.z;
    }
    if(f<=start)return {flat(from)};
    float u=sat((f-start)/(b.at-start));
    float w=ease(u),lift=sinf(pi*u),clearance=.065f;
    float pitch=-23.f*gauss(u,.225f,.185f)+10.f*gauss(u,.815f,.161f);
    pitch*=step(0,.18f,u)*step(1,.865f,u);
    float yaw=blend(from.yaw,b.yaw,soft(.028f,.94f,u));
    V ground{blend(from.x,b.x,w),10.f,blend(from.z,b.z,w)};
    if(next==15){clearance=.061f;pitch*=.32f;ground.z-=.039f*lift;}
    if(next==16){clearance=.053f;pitch*=.62f;ground.x+=.052f*lift;ground.z-=.012f*lift;}
    if(next==17){ground.z+=.063f*lift;pitch*=.71f;}
    if(next>=28){clearance=.054f;pitch*=.63f;}
    if(next==28)ground.z-=.149f*lift;
    if(next==29)ground.z-=.091f*lift;
    ground.y+=clearance*lift*(.77f+.23f*lift);
    return {rollFoot(ground,yaw,pitch,side(i)*lift*2.8f),1-step(0,.09f,u)*step(1,.91f,u),lift};
}
inline float routeAt(int j){
    const auto&l=promenade[max(0,j-1)],&r=promenade[j];
    if(j==15)return (r.x+promenade[13].x)*.5f;
    return (l.x+r.x)*.5f;
}
inline float speedAt(int k){
    if(k<=0||k>=nMarks-1||k==14||k==15)return 0;
    return (routeAt(k+1)-routeAt(k-1))/(promenade[k+1].at-promenade[k-1].at);
}
struct Tempo {float x,weight,swing,twist,amount,phase;};
inline Tempo travel(float f){
    if(f>=887&&f<=1147)return {-9.331f,0,0,0,0,0};
    int j=0;
    while(j+1<nMarks&&f>=promenade[j+1].at)j++;
    if(j==nMarks-1)return {routeAt(j),0,0,0,0,0};
    const auto&a=promenade[j],&b=promenade[j+1];
    float at=j==14?1147.f:float(a.at),dt=b.at-at;
    float q=sat((f-at)/dt),s=side(a.which);
    float x=herm(routeAt(j),routeAt(j+1),dt*speedAt(j),dt*speedAt(j+1),q);
    float amount=step(783,804,f)*step(888,867,f)+step(1159,1178,f)*step(1258,1236,f);
    float shift=s*sinf(q*pi);
    float swing=s*cosf(q*pi);
    return {x,shift*amount,shift,swing*amount,amount,q};
}
inline void fitLegs(Pose&p,const Plant *feet,float softKnee=.00095f){
    auto&m=p.m();
    for(int i=0;i<2;i++){
        const Basis&q=feet[i].foot;V ankle=q(0,m.ankle,0);
        V root=p.hip(side(i)*m.halfHip,0,0);
        float clearance=sqrtf(max(.003f,sq(m.leg-softKnee)-sq(root.x-ankle.x)-sq(root.z-ankle.z)));
        p.hip.o.y=min(p.hip.o.y,ankle.y+clearance-(root.y-p.hip.o.y));
    }
    for(int i=0;i<2;i++){
        float s=side(i);
        V knee=unit(p.hip.f*.55f+feet[i].foot.f*.45f+p.hip.r*(s*.058f));
        standLeg(p,i,feet[i].foot,knee,feet[i].load);
    }
}
} // namespace milo
#include "trial.h"
