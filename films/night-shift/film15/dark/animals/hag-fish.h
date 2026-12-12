#pragma once
#include "hag-school.h"
namespace animals::sleeve {
// Body frames parallel-transported through a knot. Every animal is partway
// through a different abdominal roll. The pale line and tail follow it.
struct Length {
    Axes f;
    float height,width;
    V speed;
};
struct Ribbon {
    static constexpr int n=nodes*2;
    const Eel& e;
    Length table[n+1];
    Ribbon(const Eel&e,const Basin*g):e(e){
        auto world=[&](V p){return g?g->world(p):p;};
        V before=Y;
        for(int i=0;i<=n;i++){
            float t=i/float(n);
            V p=world(e.pos(t)),a=un(world(e.pos(t+.012f))-world(e.pos(t-.012f)));
            if(abs(dot(before,a))>.998f)before=abs(a.x)<.92f?X:Z;
            V c=un(cross(a,before));
            V b=un(cross(c,a));
            before=un(b+Y*(e.id==9?.0015f:.018f));
            float phi=.24f*sinf(4.76f*t+.643f*e.phase+e.seed)+.317f*sinf(7.31f*t-e.seed)
                    +.088f*sinf(14.338f*t-e.seed+.876f*e.phase);
            if(e.id==9)phi+=.48f*sinf(1.921f*e.t+t*3.44f);
            V up=b*cosf(phi)+c*sinf(phi),across=c*cosf(phi)-b*sinf(phi);
            float swell=.986f+.029f*sinf(11.52f*t-.719f*e.phase)
                       +.015f*sinf(19.672f*t+e.seed)+.009f*sinf(48.77f*t+.35f*e.phase);
            float throat=1.f+.037f*arc(t,.046f,.135f,.226f,.381f)*sinf(.812f*e.phase-14.31f*t);
            V velocity=(i&1)?(e.drift[i/2]+e.drift[i/2+1])*.5f:e.drift[i/2];
            table[i]={{p,a,up,across},depth(t)*swell*e.R*throat,breadth(t)*swell*e.R,velocity};
        }
    }
    Length get(float x)const{
        float u=sat(x)*n;int j=min(n-1,int(u));u-=j;
        const auto &l=table[j],&r=table[j+1];
        const auto&a=l.f;const auto&b=r.f;
        return {{mix(a.p,b.p,u),un(mix(a.a,b.a,u)),un(mix(a.b,b.b,u)),un(mix(a.c,b.c,u))},
            mix(l.height,r.height,u),mix(l.width,r.width,u),mix(l.speed,r.speed,u)};
    }
    V bend(float u)const{
        return (get(u+.016f).f.a-get(u-.016f).f.a)*(e.R/(.032f*e.L));
    }
};
inline V tissue(const Basin*g,V p,float allowance=0){
    if(!g)return p;
    V q=g->local(p);
    float y0=g->bed(q)-.00037f+allowance,y1=g->roof(q)-allowance;
    p.y=max(y0,min(y1,p.y));
    return p;
}
inline void skin(Scene&s,const Basin*g,const Ribbon&b,int level){
    const Eel&e=b.e;
    int nx=level==3||e.id==9?103:level==2?73:level?49:24;
    int ny=level==3?32:level==2?24:level?18:12;
    Mat m(e.pigment,.752f,MANTLE+e.id,.296f,.049f);
    V drift[105],curl[105];Length at[105];float us[105];
    for(int i=0;i<=nx;i++){
        float f=i/float(nx),u=f-.075f*sinf(TAU*f);
        us[i]=u;at[i]=b.get(u);drift[i]=at[i].speed;curl[i]=b.bend(u);
    }
    net(s,nx,ny,m,[&](float f,float v){
        int i=int(f*nx+.5f);const auto&a=at[i];
        float u=us[i],theta=TAU*v;
        theta-=.387f*sinf(2.f*theta)*ss(.638f,.813f,u);
        float c=cosf(theta),k=sinf(theta);
        float bend=dot(curl[i],a.f.b*c+a.f.c*k);
        // Loose skin concertinas on the inside of a loaded bend. Turning
        // outward, the same folds are drawn almost completely smooth.
        float folds=.025f*sinf(u*291.38f+.87f*e.seed+2.177f*c)*ss(.081f,.427f,bend);
        float arris=.012f*sinf(theta*3+u*22.617f+.347f*e.phase);
        float deform=1.f+folds+arris-.216f*ss(.412f,1.094f,bend);
        float h=a.height*c*deform;
        float z=a.width*k*deform;
        h+=.035f*e.R*ss(.14f,.39f,u)*ss(.918f,.741f,u)*q8(max(0.f,c));
        z*=1.f-.047f*gaussian((c+.231f)*12.64f)*ss(.036f,.094f,u);
        // The two low folds become a single rounded blade without a
        // seam, flaring from the same skin as the core of the tail.
        float skirt=(c>0?.036f:.103f)*ss(.307f,.482f,u)*ss(.976f,.863f,u);
        float web=(c>0?.46f:.539f)*ss(.789f,.944f,u)*tailRound(u);
        float seam=q8(q4(c));
        h+=e.R*(web+skirt)*seam*c*(1.f+.025f*sinf(181.f*u+e.seed));
        z+=.098f*e.R*web*seam*c*sinf(.86f*e.phase-11.93f*u);
        V p=tissue(g,a.f.at(0,h,z));
        return Point{p,V(u,c,k)};
    },true,false,drift);
}
inline void muzzle(Scene&s,const Basin*g,const Ribbon&b,int level){
    const auto&e=b.e;
    const float R=e.R;
    Axes n=b.get(0).f;
    s.velocity=e.drift[0];
    V flesh=mix(e.pigment,rgb(161,123,114),.288f);
    Mat lip(flesh,.743f,ORAL,.279f,.129f);
    Mat well(rgb(32,19,27),.241f,ORAL,.48f,.028f);
    // Median nasal slit and its raised soft funnel. There is no pair of
    // eyes, no jaw and no ring of hard lamprey-like teeth on this muzzle.
    net(s,5,level>1?20:11,lip,[&](float u,float v){
        float phi=TAU*v,x=-.092f-.072f*sinf(PI*u)+.183f*u;
        float y=(.059f+.096f*u)*cosf(phi);
        float z=(.138f+.131f*u)*sinf(phi);
        return Point{tissue(g,n.at(x*R,y*R,z*R)),V(u,y,z)};
    });
    s.ball(n.at(-.078f*R),n.a*(R*.022f),n.b*(R*.071f),n.c*(R*.162f),well,12,6);
    Axes mouth=b.get(.024f).f;
    V c=mouth.at(0,-R*.42f);
    s.ball(c,mouth.a*(R*.33f),mouth.b*(R*.137f),mouth.c*(R*.251f),well,level>1?16:9,7);
    if(level>1){
        net(s,6,18,lip,[&](float u,float v){
            float phi=TAU*v;
            float x=(.301f+.191f*u)*cosf(phi),z=(.197f+.167f*u)*sinf(phi);
            float y=-.526f-.071f*sinf(u*PI)+.19f*u;
            y+=.046f*cosf(phi)+.009f*sinf(phi*7.f+.456f);
            return Point{tissue(g,mouth.at(R*x,R*y,R*z)),V(u,x,z)};
        });
    }
    // Four nasal and four labial barbels. The longer outer pair crumple on
    // contact with the sediment and spring forwards as the animal rises.
    static constexpr V starts[4]={
        {.028f,.089f,.109f},{.068f,-.042f,.146f},{.401f,-.215f,.348f},{.837f,-.234f,.443f}};
    static constexpr V goals[4]={
        {-.837f,.227f,.537f},{-.635f,-.22f,.811f},{-.477f,-.562f,.976f},{.093f,-.449f,1.241f}};
    for(int side:{-1,1})for(int j=0;j<4;j++){
        float phase=e.seed+2.931f*e.t+.577f*side+1.921f*j;
        float wave=.121f*sinf(phase),flick=.104f*cosf(1.423f*phase);
        V a=starts[j],d=goals[j];d+=V(.077f*cosf(phase),wave,flick);
        d=mix(a,d,.829f+.256f*h(79,j+6*e.id,side));
        V m=mix(a,d,.312f)+V(-.056f,.120f+wave*.31f,.156f);
        V o=mix(a,d,.759f)+V(.046f-.123f*flick,-.027f+flick,.139f+.73f*wave);
        auto point=[&](float u){
            V q=curve(a,m,o,d,u);
            return tissue(g,n.at(q.x*R,q.y*R,q.z*R*side),.00022f);
        };
        Mat filament(mix(e.pigment,rgb(169,139,124),.314f+.207f*h(e.id,side,j)),.74f,TENDRIL,.299f,.263f);
        float thick=R*(j>1?.074f:.056f);
        thread(s,level>1?9:5,level>1?7:5,filament,point,[&](float u){
            return thick*(1-.653f*u-.219f*ss(.811f,1.f,u))*(1.f+.143f*sinf(PI*u));
        },n.b);
    }
}
// Grit picks up on the mucous sheath where a flank has dragged through
// silt. Its amount depends on contact history and eases off after the turn.
inline void grains(Scene&s,const Ribbon&b){
    const auto&e=b.e;
    RNG r(key(e.id,476,19));
    bool cast=s.shadow;s.shadow=false;
    int count=31+int(e.L*44.f);
    for(int j=0;j<count;j++){
        float u=r(.047f,.855f),angle=r(.667f,2.821f)*(r.test(.5f)?1.f:-1.f);
        float c=cosf(angle),z=sinf(angle),x=u*nodes;
        int i=int(x);
        float coat=mix(e.silt[i],e.silt[i+1],x-i);
        float radius=r(.000294f,.000823f)*(.151f+.898f*coat);
        V tint=mix(rgb(92,78,61),rgb(189,164,127),r());
        if(radius<.00019f)continue;
        auto h=b.get(u);Axes a=h.f;
        V n=un(a.b*c+a.c*z),side=cross(a.a,n);
        V point=a.at(0,c*h.height,z*h.width)+n*(.21f*radius);
        float pixel=s.projected(point)*radius;
        if(pixel<.291f||!s.visible(point,.002f))continue;
        s.velocity=h.speed;
        s.ball(point,a.a*(1.213f*radius),side*(radius*.883f),n*(.681f*radius),
               Mat(tint,.221f,ORAL,.527f,.043f),5,3);
    }
    s.shadow=cast;
}
inline void animal(Scene&s,const Basin*g,const Eel&e,int minLod=0){
    auto world=[&](V p){return g?g->world(p):p;};
    V center=world((e.low+e.high)*.5f);float size=len(e.high-e.low)*.583f+e.R;
    bool seen=s.visible(center,size);
    if(!seen&&len(s.cam.p-center)>3.61f+size)return;
    float px=s.projected(center)*e.R;
    int level=seen?max(minLod,px>26.f?3:px>10.f?2:px>3.8f?1:0):0;
    if(seen&&s.shot==dark::PULSE)level=e.R>.014f||e.id>=12?3:2;
    Ribbon b(e,g);
    s.velocity=e.velocity;
    skin(s,g,b,level);
    if(g&&level>=2)grains(s,b);
    if(level>=1&&s.visible(b.table[0].f.p,e.R*2.76f))muzzle(s,g,b,level);
    s.velocity=0;
}
}
