#pragma once
#include "spiralDebris.h"
namespace shellwork {
inline float motes(float x,float y,int seed,float radius){
    int i=int(floorf(x)),j=int(floorf(y));float a=h(i,j,seed);
    float u=fr(x)-.15f-.7f*h(i,j,seed+1),v=fr(y)-.15f-.7f*h(i,j,seed-1);
    return a*ss(sq(radius*1.4f),sq(radius*.47f),u*u+v*v);
}
inline float score(float u,float v,int seed,float aa){
    // Parallel sweep scratches in a short irregular field, interrupted along their length.
    float w=v+noise(6*u,8*v,seed)*.013f;
    float q=abs(fr(w*27.f)-.5f);
    float lit=ss(.062f+aa,.003f,q);
    return lit*ss(.56f,.84f,noise(u*14.3f,w*81.6f,seed+41))*ss(.31f,.68f,noise(7*u,7*v,seed+4));
}
inline void bluePolymer(Texel&x){
    int zone=int(x.m.a);
    bool disc=zone==1||zone==3,inside=zone==2||zone==3;
    float u=x.u,v=x.v;
    float aa=x.pixel/max(.1f,x.m.b);
    float r=disc?sqrtf(u*u+v*v):.49f;
    float cloud=fb(7.35f*u,8.21f*v,572),old=fb(u*28.f,v*32.f,1831);
    float broad=noise(u*4.f,v*6.f,981);
    float grain=noise(u*430.f,v*439.f,636)-.5f;
    float alk=noise(u*129.f+grain*.22f,v*117.f,1547);
    float ridge=.5f+.5f*cosf(180.f*u+.15f*v);
    float wear=disc?ss(.367f,.49f,r):ss(.065f,.035f,min(v-.067f,.372f-v));
    float edge=disc?ss(.397f,.467f,r):ss(.46f,.99f,ridge);
    float nick=ss(.63f,.89f,alk+(.72f*old+.19f*cloud+.31f*edge-.69f));
    float scrape=score(u*.78f+v*.64f,v*.78f-u*.64f,248,aa*17)
                +score(u*.97f-v*.24f,v*.97f+u*.24f,42,aa*13)*.78f;
    float pocks=motes(135.f*u,135.f*v,40,.157f);
    float salt=ss(.62f,.93f,old*.33f+cloud*.27f+alk*.31f+grain*.28f+.14f*wear+.12f*edge);
    float chalk=sat(.16f*wear*old+.17f*nick+.82f*scrape+.45f*pocks+.37f*salt);
    V base=mix(rgb(3,65,182),rgb(11,122,251),sat(.23f+.28f*cloud+.37f*broad+.11f*old+.047f*grain));
    if(zone==4)base*=.825f;
    if(!inside&&!disc){
        // Sun-bleached flutes with ink-dark valleys and fine dirt in the lower seam.
        float band=ss(.078f,.10f,v)*ss(.358f,.323f,v);
        base*=1+(.29f*ridge-.19f)*band;
        float black=ss(.0085f,.0015f,abs(v-.072f))*(.29f+.56f*old);
        base*=1-black;
    }
    if(disc)base*=1+.038f*sinf(r*646.f+old*1.7f)+.075f*ss(.38f,.44f,r);
    if(inside){
        base*=zone==3?.34f:.55f;chalk*=.36f;
        // The internal flash is polished by grit, the roof carries heavy wet silt.
        float dark=ss(.53f,.79f,.31f*broad+.41f*old+.28f*alk+.14f*grain+.099f*wear);
        base=mix(base,rgb(64,49,31),dark*.73f);
    }
    base=mix(base,rgb(154,197,236),chalk*.64f);
    base=mix(base,rgb(203,183,138),salt*.40f);
    float grime=ss(.67f,.87f,.37f*cloud+.42f*old+.21f*alk+.11f*wear);
    base=mix(base,rgb(100,79,48),grime*.76f);
    x.c=base*(1+.083f*grain);
    if(!inside)x.m.e+=V(.0004f,.0032f,.0134f)*(.86f+.14f*ridge);
    float bump=ss(.010f,.0011f,aa);
    V tangent=ortho(x.n),b=cross(x.n,tangent);
    x.n=un(x.n+bump*(tangent*(.065f*grain+.023f*(old-.5f)+.105f*scrape)+b*(.043f*(alk-.5f)+.08f*nick)));
    x.m.rough=clip(.338f+.063f*old+.19f*chalk+.08f*grime-.08f*cloud,.24f,.69f);
}
struct CapPoint{float r,d,f;};
static constexpr int flutes=90;
inline float torn(float a,float t,float k){return expf(-k*(1-cosf(a-t)));}
inline V capPoint(float a,CapPoint q,int mode=0){
    float c=cosf(a),s=sinf(a),d=q.d;
    float ridge=ss(-.60f,.78f,cosf(flutes*a+.12f*d));
    float r=q.r+q.f*(ridge*.0109f-.0017f);
    float dent=torn(a,2.125f,38.f)+.65f*torn(a,5.92f,93.f);
    float bend=ss(.165f,.442f,r);
    r+=bend*(.0025f*sinf(3*a+.19f)+.0018f*cosf(5*a-.64f)-(.014f+.009f*cosf(17*d))*dent);
    d+=bend*(.0021f*sinf(4*a)+.0033f*cosf(7*a)*ss(.29f,.07f,q.d)+.005f*dent);
    if(mode==4){
        float flap=torn(a,1.297f,102.f),end=torn(a,1.594f,291.f);
        r+=.048f*flap+.016f*end+.0022f*sinf(11*a);
        d-=.010f*flap+.007f*end+.0038f*sinf(6*a);
    }
    return {r*c,r*s,-d};
}
}
#include "spiralTangle.h"
namespace shellwork {
inline void capMesh(Stage&g,const Mount&m,const vector<CapPoint>&curve,float start,float end,int n,
                    M mat,int mode,bool closeEnds=false){
    int k=curve.size();
    vector<Row> all;
    all.reserve(k);
    bool disc=mode==1||mode==3;
    for(int j=0;j<k;++j){
        Row row(n+1);
        auto q=curve[j];
        for(int i=0;i<=n;++i){
            float a=mix(start,end,i/float(n));
            if(mode==4){
                float fray=.009f*sinf(141*q.d+31*q.r)+.018f*cosf(q.d*61.f+start)+.43f*(q.d-.023f);
                a+=fray*(ss(4.1f,.001f,float(i))-ss(4.1f,.001f,float(n-i)));
            }
            V p=capPoint(a,q,mode);
            float ds=PI/(n*1.52f);
            V dd=capPoint(a+ds,q,mode)-capPoint(a-ds,q,mode);
            V dw=0;
            if(j>0)dw+=un(p-capPoint(a,curve[j-1],mode));
            if(j<k-1)dw+=un(capPoint(a,curve[j+1],mode)-p);
            V norm=un(cross(dw,dd));
            row[i]={m.at(p),m.spin(norm),disc?p.x:a*.5f,disc?p.y:q.d};
        }
        all.push_back(std::move(row));
    }
    mat.a=mode;
    for(int i=1;i<k;++i)connect(g,all[i-1],all[i],mat);
    if(closeEnds){
        M rip(rgb(92,148,210),PLASTIC,140,.48f,.14f);
        for(int col:{0,n}){
            V p=0;
            for(int j=0;j<k;++j)p+=all[j][col].p;
            p=p/float(k);
            for(int j=1;j<k;++j)g.tri(p,all[j-1][col].p,all[j][col].p,rip);
        }
    }
}
inline void screw(Stage&g,const Mount&m,M mat,int level){
    // Two-start moulded screw with breaks at the vents and a little run-out at each end.
    int slices=level>2?74:level==2?46:25;
    mat.a=2;
    for(int start=0;start<2;++start)for(int j=0;j<3;++j){
        float a0=PI*start+TAU*j/3+.032f,a1=a0+TAU/3-.095f;
        Row prev;
        for(int k=0;k<=slices;++k){
            float q=k/float(slices),a=mix(a0,a1,q);
            float d=.102f+.068f*(j+q),ramp=ss(0,.13f,min(q,1-q));
            V radial(cosf(a),sinf(a),0);
            Row line;
            for(int l=0;l<5;++l){
                float h=l*PI*.25f;
                V normal=-radial*sinf(h)+Z*cosf(h);
                V pt=radial*(.468f-.029f*ramp*sinf(h))-Z*(d-.013f*cosf(h));
                line.push_back({m.at(pt),m.spin(normal),a*.5f,d});
            }
            if(k)connect(g,prev,line,mat);
            swap(prev,line);
        }
    }
}
inline void capDressing(Stage&g,const Mount&m,int level,float wet){
    if(level<1)return;
    RNG rng(165213);
    int n=level>=3?243:level==2?124:50;
    for(int i=0;i<n;++i){
        float a=rng(0,TAU);
        V rad(cosf(a),sinf(a),0),normal,at;
        float r=mix(.0013f,.0083f,q4(rng()));
        if(i%5==0){
            float R=.461f*sqrtf(rng());
            at=capPoint(a,{R,.394f,0});normal=-Z;
        }else{
            float d=i%4==1?rng(.074f,.105f):i%4==2?rng(.317f,.361f):rng(.066f,.355f);
            float rib=ss(.072f,.107f,d)*ss(.352f,.321f,d);
            at=capPoint(a,{.489f,d,rib});normal=rad;
        }
        if(i%13==0&&level>=2&&wet>.12f)bead(g,m.at(at),m.spin(normal),r*m.d*1.51f,1.14f,wet,level);
        else fragment(g,m.at(at+normal*.0008f),m.spin(normal),r*m.d,rng(.82f,1.54f),rng,level);
    }
    for(int j=0;j<8&&level>=2;++j){
        float angle=.39f+j*.815f+.17f*rng(),d0=rng(.077f,.32f);
        for(int i=0;i<17;++i){
            float a=angle+rng(-.042f,.042f);V normal(cosf(a),sinf(a),0);
            float d=d0+.009f*(a-angle)+rng(-.008f,.008f);
            V p=capPoint(a,{.490f,d,1});
            fragment(g,m.at(p),m.spin(normal),m.d*rng(.0013f,.0047f),rng(.9f,1.7f),rng,level);
        }
    }
}
inline void cap(Stage&g,const Mount&m,int level,float wet){
    M mat(rgb(5,83,217),PLASTIC,42,.343f,wet,bluePolymer);mat.b=m.d;
    int n=flutes*(level==4?8:level==3?6:level==2?4:level==1?3:2);
    int n2=max(48,level==4?252:level==3?180:level==2?126:72);
    // Outer profile, including rolled underside and smooth shoulders above the gripping lands.
    capMesh(g,m,{{.466f,.072f,0},{.471f,.068f,0},{.485f,.067f,0},{.491f,.070f,0},{.493f,.075f,0},
        {.493f,.082f,0},{.490f,.085f,.11f},{.490f,.092f,.80f},{.490f,.100f,1},{.489f,.170f,1},
        {.489f,.244f,1},{.488f,.315f,1},{.488f,.335f,.88f},{.488f,.344f,.39f},{.488f,.349f,0},
        {.488f,.361f,0},{.487f,.368f,0},{.483f,.378f,0},{.475f,.386f,0},{.467f,.391f,0},{.452f,.394f,0}},
        0,TAU,n,mat,0);
    // The injection gate and the faint concentric relief of the die. Deliberately unbranded.
    capMesh(g,m,{{.452f,.394f,0},{.441f,.395f,0},{.436f,.394f,0},{.434f,.392f,0},{.429f,.392f,0},
        {.426f,.394f,0},{.411f,.395f,0},{.348f,.395f,0},{.310f,.394f,0},{.276f,.394f,0},{.148f,.393f,0},
        {.04f,.392f,0},{.024f,.391f,0},{.018f,.388f,0},{.012f,.389f,0},{.009f,.394f,0},{0,.396f,0}},0,TAU,n2,mat,1);
    capMesh(g,m,{{.466f,.072f,0},{.464f,.079f,0},{.464f,.152f,0},{.462f,.29f,0},{.460f,.336f,0},
        {.455f,.349f,0},{.442f,.354f,0},{.425f,.353f,0},{.419f,.348f,0},{.416f,.326f,0},
        {.412f,.319f,0},{.406f,.318f,0},{.399f,.321f,0},{.397f,.347f,0},{.391f,.352f,0}},0,TAU,n2,mat,2);
    capMesh(g,m,{{.391f,.352f,0},{.376f,.354f,0},{.348f,.355f,0},{.321f,.355f,0},{.291f,.355f,0},
        {.229f,.355f,0},{.155f,.355f,0},{.05f,.354f,0},{.027f,.353f,0},{.022f,.35f,0},{0,.348f,0}},0,TAU,n2,mat,3);
    vector<CapPoint> seal{{.463f,.006f,0},{.469f,.001f,0},{.489f,0,0},{.497f,.004f,0},
        {.499f,.009f,0},{.499f,.043f,0},{.497f,.052f,0},{.492f,.055f,0},{.479f,.056f,0},
        {.468f,.052f,0},{.463f,.006f,0}};
    capMesh(g,m,seal,1.579f,4.714f,n2/2,mat,4,true);
    capMesh(g,m,seal,4.858f,TAU+1.349f,n2/2,mat,4,true);
    // Several snapped links remain along the tamper ring, others are still anchored.
    for(int i=0;i<24;++i){
        float a=TAU*i/24.f+.012f;
        if((a>1.28f&&a<1.59f)||(a>4.71f&&a<4.85f))continue;
        float low=.048f+.012f*float(i%4==0);
        V nor(cosf(a),sinf(a),0),tang(-sinf(a),cosf(a),0);
        M bridge(rgb(12,83,185),PLASTIC,23,.36f,wet);
        g.block(m.at(capPoint(a,{.478f,(low+.079f)*.5f,0})),m.spin(nor)*(.016f*m.d),m.spin(tang)*(.021f*m.d),m.z*((.079f-low)*m.d),bridge);
    }
    if(level>0)screw(g,m,mat,level);
    capDressing(g,m,level,wet);
    sealDamage(g,m,level);
}
}
