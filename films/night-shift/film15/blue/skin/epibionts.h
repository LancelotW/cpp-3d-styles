#pragma once
#include "colony.h"
namespace cetus {

// The secondary barnacles use the calcified wall of a Coronula as their
// substratum. The ears are paired, collapsed tubes. The current acts on
// their soft ends, never on the attachment point or on the hard host.
template<class Rig>
inline void conchoderma(Rig&rig,V foot,V away,V wall,V current,float length,int id){
    const Pose&p=rig.p;
    V along=un(away*.73f+wall*.79f+current*.172f);
    V x=un(cross(away,wall)),y=un(cross(along,x));
    float curl=(h(id,85)-.5f)*.29f;
    float flow=.106f+.055f*sinf(1.617f*p.s+TAU*h(id,53))+.034f*sinf(3.23f*p.s+.83f*id);
    if(p.mode==BED)flow*=.04f;
    auto at=[&](float t){
        return foot+(along*(t-.037f)+x*(curl*t*t)+y*(.067f*sinf(.93f*PI*t))+
                     current*(t*t*flow))*length;
    };
    int ns=rig.macro?18:10;
    int nr=14;
    auto width=[&](float t){
        float stalk=.056f+.014f*bell((t-.044f)/.09f)+.006f*sinf(41.7f*t+.31f*id);
        float head=.094f*ss(.264f,.629f,t)*ss(.94f,.741f,t);
        return (head+stalk)*ss(.969f,.872f,t);
    };
    rig.sheet(nr,ns,[&](int i,int j){
        float v=.969f*i/nr,theta=TAU*j/ns;
        float a=cosf(theta),b=sinf(theta),w=width(v);
        float hinge=bell((v-.743f)/.184f)*bell(a/.146f)*ss(-.3f,.91f,b);
        float swell=w*(1+.044f*cosf(5*theta+1.39f*v)-.194f*hinge);
        V pos=at(v)+(x*a+y*(b*(.748f+.087f*v)))*(swell*length);
        return Vertex{pos,0,{v,a,b}};
    },Ink(MANTLE,1,id),true);
    for(int k:{-1,1}){
        int rows=8,cols=8;
        rig.sheet(rows,cols,[&](int i,int j){
            float v=i/float(rows),theta=TAU*j/cols;
            float u=v*.34f;
            V c=at(.704f+u)+x*(k*length*(.063f+.068f*ss(.0f,.76f,v)))+
                y*(length*(-.029f+.037f*sinf(v*PI)+.071f*v*v));
            float w=(.062f-.021f*v+.013f*bell((v-.743f)/.157f))*ss(.998f,.826f,v);
            float a=cosf(theta),b=sinf(theta);
            V pos=c+(x*(k*a)+y*(b*.648f-.364f*ss(.35f,.994f,b)*bell(a/.74f)))*(w*length);
            return Vertex{pos,0,{v,a,b}};
        },Ink(AURICLE,k,id),true);
    }
}

// The flattened, inconspicuous amphipods stay tucked under an edge.
// Five pairs of bent grasping feet turn inwards against the skin.
template<class Rig>
inline void cyamid(Rig&rig,const Mooring&m,float length,int id){
    const Pose&p=rig.p;
    float du,dv;BedPoint site=m.frame(p,du,dv);
    if(dot(site.n,un(rig.g.cam.p-site.p))<-.22f)return;
    float angle=TAU*h(id,341);
    V x=site.along*cosf(angle)+site.across*sinf(angle);
    V y=site.across*cosf(angle)-site.along*sinf(angle);
    V n=site.n;
    V centre=site.p+n*(length*.029f);
    auto pt=[&](float a,float b,float z){return centre+(x*a+y*b+n*z)*length;};
    constexpr int ns=8,nr=16;
    rig.sheet(nr,ns,[&](int i,int j){
        float q=float(i)/nr,angle=TAU*j/ns;
        float v=sinf(angle),u=cosf(angle);
        float b=.52f-.16f*q;
        float w=sqrtf(max(0.f,q*(1-q)))*b*(.92f+.11f*cosf(PI*i));
        V pos=pt(q-.5f,u*w,w*(.352f*v+.186f));
        return Vertex{pos,0,{q,u,v}};
    },Ink(CYAMID,1,id),true);
    if(!rig.macro&&rig.pixels(site.p,length/p.scale)<9.f)return;
    for(int k:{-1,1})for(int j=0;j<5;j++){
        float a=j<2?-.37f+.16f*j:.017f+.157f*(j-2);
        float s=k*(j<2?.291f:.334f);
        float swing=.21f*a-.041f;
        V joint[4]={pt(a,s*.416f,.063f),pt(a+swing,s,.091f),
                    pt(a+1.38f*swing,s*1.19f,.029f),pt(a+swing,s*.912f,-.054f)};
        rig.sheet(3,4,[&](int i,int t){
            float angle=TAU*t/4;
            float radius=(.032f-.006f*i)*length;
            V axis=un(joint[min(3,i+1)]-joint[max(0,i-1)]),crosswise=un(cross(axis,x));
            V q=joint[i]+(crosswise*cosf(angle)+cross(axis,crosswise)*sinf(angle))*radius;
            return Vertex{q,0,{float(j)*.186f,-.4f,-.694f}};
        },Ink(CYAMID,k,id),true);
    }
}

template<class Rig,class Surface>
inline void tenants(Rig&rig,const Recruit&b,const BedPoint&bed,float du,float dv,float rad,const Surface& wallFoot){
    const auto&m=b.m;
    if(m.field!=WING||m.side>0||rig.p.live()||b.radius<.015f||rig.p.loss>.43f)return;
    float life=ss(.43f,.071f,rig.p.loss);
    float px=rig.pixels(bed.p,rad/rig.p.scale);
    int id=b.id;
    V current=un(rig.p.axis(V(.823f,.143f,-.74f)));
    if((rig.macro||px>5.f)&&b.radius>.024f){
        int count=0;
        float arc=0;
        if(abs(m.u-.551f)<.0001f){count=2;arc=.073f;}
        if(abs(m.u-.634f)<.0001f){count=4;arc=-2.228f;}
        if(abs(m.u-.775f)<.0001f){count=2;arc=.216f;}
        if(abs(m.u-.8801f)<.0001f){count=2;arc=-.417f;}
        for(int j=0;j<count;j++){
            int branch=id+31*j;
            float theta=arc+.419f*j+.063f*h(id,j,17);
            V away=bed.along*cosf(theta)+bed.across*sinf(theta);
            float level=3.04f+1.261f*h(id,j,73);
            V foot=wallFoot(theta,level)-away*(rad*.051f);
            float size=rad*(.542f+.606f*h(branch,157))*life*(j==0?1.f:.837f);
            if(!rig.macro)size*=ss(5.f,11.f,px);
            conchoderma(rig,foot,away,bed.n,current,size,branch);
        }
    }
    if(!rig.macro)return;
    int number=(h(id,376)<.36f)?3:1;
    float theta=TAU*h(id,141);
    for(int j=0;j<number;j++){
        int lodger=id+43*j;
        float angle=theta+.276f*j+.113f*h(lodger,163);
        float r=b.radius*(1.217f+.481f*h(lodger,197));
        Mooring site=m.shift(cosf(angle)*r/du,sinf(angle)*r/dv);
        float length=(.0061f+.0073f*h(lodger,47))*life*rig.p.scale;
        cyamid(rig,site,length,lodger);
    }
}
}
