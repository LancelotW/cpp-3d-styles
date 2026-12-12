#pragma once
#include "bivalve.h"
#include "quarry.h"

namespace reef {
struct Field{float h;V d;};
// Value and derivative from the same physical grain. Derivatives here are
// per lattice interval. A second material layer can grow on the raised lip
// of a pit without using the camera, its distance or screen coordinates.
inline Field volume(V p,int seed){
    int i=int(floorf(p.x)),j=int(floorf(p.y)),k=int(floorf(p.z));
    float a=p.x-i,b=p.y-j,c=p.z-k;
    float x=a*a*(3-2*a),y=b*b*(3-2*b),z=c*c*(3-2*c);
    U t=key(i,j,k)+U(seed)*0x369dea0fu;
    U sx=key(1,0,0),sy=key(0,1,0),sz=key(0,0,1);
    struct Lattice{
        uint64_t name;
        float r[8];
    };
    // Only integer-addressed corner values are reused. Interpolation,
    // derivatives and all displacement still run at the sampled position.
    // The tag covers all 32 bits and a separate high bit for validity.
    static Lattice history[2048]={};
    auto& cell=history[t>>21];
    const uint64_t exact=uint64_t(t)+1u;
    if(cell.name!=exact){
        cell=Lattice{exact,{hash(t),hash(t+sx),hash(t+sy),hash(t+sx+sy),
                       hash(t+sz),hash(t+sz+sx),hash(t+sz+sy),hash(t+sz+sx+sy)}};
    }
    float A=cell.r[0],B=cell.r[1],C=cell.r[2],D=cell.r[3];
    float E=cell.r[4],F=cell.r[5],G=cell.r[6],H=cell.r[7];
    float l=mix(A,B,x),r=mix(C,D,x),l2=mix(E,F,x),r2=mix(G,H,x);
    float s=mix(l,r,y),s2=mix(l2,r2,y);
    return {mix(s,s2,z),V(6*a*(1-a)*mix(mix(B-A,D-C,y),mix(F-E,H-G,y),z),
                 6*b*(1-b)*mix(r-l,r2-l2,z),6*c*(1-c)*(s2-s))};
}
inline V skew(V a){
    return V(.895f*a.x+.24f*a.y-.376f*a.z,.03f*a.x+.81f*a.y+.589f*a.z,.448f*a.x-.534f*a.y+.721f*a.z);
}
inline V unskew(V a){
    return V(.895f*a.x+.03f*a.y+.448f*a.z,.24f*a.x+.81f*a.y-.534f*a.z,-.376f*a.x+.589f*a.y+.721f*a.z);
}
struct BloomField{float frost,oil,iron,life;};
inline BloomField succession(float bank,float pool,float cloth,float fine,float salt,float up){
    float bare=.517f*(bank-.5f)+.578f*(pool-.5f)+.314f*(cloth-.5f)+.209f*(fine-.5f);
    float crust=ss(.031f,.151f,bare+.07f*(up-.5f));
    float iron=ss(-.015f,-.207f,bare+.21f*(cloth-fine));
    float oily=ss(.436f,.661f,.417f*(1-bank)+.476f*(1-pool)+.212f*salt+.207f*(.3f-up));
    float cover=ss(-.031f,.138f,bare-.052f+.205f*(pool-salt));
    return {crust,oily,iron,cover};
}
struct Bore{
    float well,collar;V normal;
};
inline Bore pores(V p,float pixel,int seed){
    int i=int(floorf(p.x)),j=int(floorf(p.y)),k=int(floorf(p.z));
    U v=mixhash(key(i,j,k)+U(seed));
    float radius=.068f+float(v&255u)*.000565f;
    V c(.261f+.464f*float((v>>8)&255u)/255.f,.267f+.453f*float((v>>16)&255u)/255.f,
        .274f+.454f*float((v>>24)&255u)/255.f);
    V d=p-(V(i,j,k)+c);
    float basic=len2(d);
    if(basic>sq(.369f+pixel))return {0,0,0};
    float a=.762f+.0183f*float((v>>11)&31u);
    float b=.871f+.0127f*float((v>>23)&31u);
    float c0=1.163f/a;
    V ratio(a,b,c0);
    d*=ratio;
    float r2=len2(d);
    if(r2>sq(radius+pixel+.11f))return {0,0,0};
    float r=sqrtf(max(1.e-8f,r2));
    float w=max(.0164f,.63f*pixel);
    float d0=r-radius;
    float q=ss(.027f+w,-.024f-w,d0);
    float rim=ss(.081f+w,.023f-w,d0)*(1-.826f*q);
    float opacity=.43f+.565f*float((v>>9)&31u)/31.f;
    return {q*opacity,rim*opacity,d*ratio*(-(.753f*q-.396f*rim)*opacity/max(.01f,r))};
}
inline float dirtPlane(V v){
    return v.y-.0143f*v.x-.03575f*v.z;
}
inline void mineral(const Scene&s,const Hit&hit,Mat&m,V&n){
    int layer=kind(m.tag),seed=seedOf(m.tag);
    V p=hit.p;
    float aged=old(s.pose),wear=ss(.138f,.948f,s.loss);
    float seasons=ss(96.f,102.f,s.s);
    float years=(.733f+.267f*aged)*seasons;
    float pixel=hit.pixel*(1+.93f*(1.f-abs(dot(hit.n,hit.view))));
    V warped=skew(p);
    // Salts bleed along pores. Skin initially leaves a darker,
    // lipid-rich stain. Later deposits have broader, lighter islands.
    auto A=volume(p*3.197f+V(.417f,9.81f,-17.463f),702);
    auto B=volume(warped*11.39f+V(.711f,.223f,-.611f)*A.h,748);
    auto C=volume(p*42.18f+V(1,2.07f,.771f)*B.h,463);
    float lag=ss(.009f,.002f,pixel);
    float grainScale=ss(.0036f,.00052f,pixel);
    float silk=ss(.00168f,.00029f,pixel);
    float salt=noise(p.x*17.71f+p.y*7.7f,p.z*21.83f-p.y*11.7f,seed+37);
    Field D={.5f,0},E={.5f,0};
    if(lag>.0001f)D=volume(warped*147.f+V(.911f,1.731f,.647f)*C.h,331);
    if(grainScale>.0001f)E=volume(p*543.623f+V(.73f,.11f,.77f)*C.h,918);
    float fine=mix(.5f,D.h,lag),grit=mix(.5f,E.h,grainScale);
    float upper=sat(.11f+.847f*n.y);
    auto g=succession(A.h,B.h,C.h,fine,salt,upper);
    float clean=.636f+.117f*years;
    V chalk=m.base*(clean*(.863f+.312f*B.h));
    V fat=mix(rgb(82,64,44),rgb(152,119,84),.38f+.492f*A.h);
    V rust=mix(rgb(70,62,45),rgb(134,115,91),.246f+.694f*C.h);
    V darkmat=mix(rgb(44,43,37),rgb(89,86,61),.307f+.481f*B.h);
    float amber=ss(.344f,.621f,salt+.26f*(A.h-.5f));
    float oil=.227f+.277f*(1-wear)+.183f*g.oil;
    V c=mix(chalk,fat,oil*(1-.481f*years));
    c=mix(c,rust,g.iron*(.33f+.477f*wear));
    c=mix(c,darkmat,(.206f+.494f*years)*g.oil*(1-.316f*g.frost));
    float core=.329f*(salt-.5f)+.436f*(C.h-.5f)+.296f*(fine-.5f)+.221f*(grit-.5f);
    c*=1.f+core;
    // Minute elliptical access holes and softened calcareous edges.
    float hollow=0,fleck=0,groove=0,cut=0;
    V bump=A.d*.024f+unskew(B.d)*.057f+C.d*.104f+unskew(D.d)*(.199f*lag)+E.d*(.163f*grainScale);
    if(lag>.001f){
        auto hole=pores(p*91.1f+V(.189f,.343f,.117f)*(C.h-.5f)+unskew(D.d)*.075f+E.d*(grainScale*.034f),pixel*91.1f,163);
        float extent=ss(.0079f,.0017f,pixel)*(.15f+.85f*ss(.326f,.721f,.24f*C.h+.504f*B.h+.359f*fine));
        hollow=hole.well*extent;
        fleck=hole.collar*extent;
        bump+=hole.normal*(.798f*extent);
        float fibre=hit.uv.y*.678f+hit.uv.z*.934f;
        float grain=fb(hit.uv.x*8.61f+1.7f*C.h,fibre*124.f+B.h*1.44f+.39f*fine,seed+83);
        float narrow=ss(.671f,.917f,grain+.16f*(D.h-.5f));
        float track=abs(C.h+.132f*fine+.085f*B.h-.593f);
        float seam=ss(.072f,.006f,track)*ss(.32f,.57f,1-salt);
        groove=lag*max(narrow*.826f,.673f*seam);
        bump-=C.d*(seam*.184f*lag);
        c*=1.f+lag*(.379f*(grain-.493f)-.344f*groove);
    }
    if(grainScale>.001f){
        auto pore=pores(warped*359.6f+D.d*.087f+E.d*.064f,pixel*359.6f,191);
        hollow+=pore.well*grainScale*(.57f+.29f*g.iron);
        fleck+=pore.collar*grainScale*.84f;
        bump+=unskew(pore.normal)*(.62f*grainScale);
        float porespace=abs(.213f*B.h+.723f*D.h+.161f*grit-.53f);
        cut=ss(.054f,.008f,porespace)*ss(.63f,.326f,C.h)*grainScale;
        c*=1-.587f*cut;
        if(silk>.0001f){
            float dust=noise((p.x+.791f*p.y)*1401.f,(p.z-.716f*p.y)*1482.6f,seed+93);
            c*=1+silk*.473f*(dust-.489f);
        }
    }
    float density=ss(.26f,.667f,.56f*B.h+.44f*C.h);
    float maturity=(.48f+.58f*wear)*(.59f+.78f*density);
    if(layer==broken){
        c*=V(.827f,.731f,.648f);
        float exposed=ss(.451f,.721f,fine+.387f*(grit-.46f));
        c*=.291f+.809f*exposed;
        bump+=D.d*(.427f*lag);
        maturity=1.24f;
    }
    if(layer==joint||layer==collar){
        float cartilage=ss(.23f,.646f,fine+.21f*B.h);
        c=mix(c,rgb(158,143,114),.233f*cartilage);
    }
    c*=max(.147f,1-.804f*sat(hollow)*maturity+.163f*sat(fleck));
    float coverage=(g.frost*.543f+g.life*.398f)*(.128f+.872f*years);
    float yellow=ss(.469f,.677f,B.h-.236f*salt+.241f*(grit-.14f));
    V film=mix(rgb(184,182,164),rgb(207,181,104),yellow*.846f);
    V rose=rgb(182,148,126);
    film=mix(film,rose,ss(.658f,.884f,A.h+.077f*salt)*.513f);
    film*=.726f+.341f*C.h+.32f*(fine-.5f)+.256f*(grit-.5f);
    c=mix(c,film,sat(coverage)*(1-.47f*sat(hollow)));
    float whisk=ss(-.05f,.18f,fine*.47f+.81f*C.h-.551f-.193f*salt)*g.life;
    float bleach=ss(.342f,.781f,.291f*A.h+.611f*C.h+.34f*fine-.13f*grit)*years;
    c=mix(c,rgb(219,210,181)*(.916f+.18f*grit),.413f*whisk*bleach);
    if(layer==jawplate&&p.z<-1.669f){
        float shell=ss(.317f,.692f,.38f*B.h+.609f*C.h+.119f*grit);
        c=mix(c,rgb(226,218,191)*(.814f+.22f*grit),years*(.09f+.262f*shell));
    }
    float height=dirtPlane(p);
    float basal=ss(.155f,.001f,height+.049f*(B.h-.5f));
    float fall=ss(.419f,.922f,n.y+.16f*(C.h-.5f)+.13f*(fine-.5f));
    float hold=ss(.311f,.737f,.389f*A.h+.521f*B.h+.34f*C.h-.261f*g.frost);
    float layerWeight=years*(.188f+.453f*aged);
    float cap=sat((fall*(.091f+.743f*hold)+.656f*basal)*layerWeight);
    V silt=mix(rgb(87,83,70),rgb(153,137,111),.184f+.573f*B.h+.203f*salt);
    silt*=.813f+.357f*C.h+.31f*(fine-.5f)+.449f*(grit-.5f);
    c=mix(c,silt,cap);
    c*=1-.273f*basal;
    if(aged>.5f&&p.z< -1.63f&&p.x<-.376f){
        float limestone=ss(-1.64f,-2.38f,p.z)*ss(-.39f,-.972f,p.x);
        float mottled=ss(.194f,.761f,.291f*A.h+.462f*B.h+.361f*C.h);
        float film=limestone*(.21f+.263f*mottled)*ss(-.296f,.734f,n.y);
        V white=mix(rgb(193,190,169),rgb(229,221,201),.5f*C.h+.37f*B.h+.127f*fine);
        c=mix(c,white,film);
    }
    n=un(n+(bump-n*dot(n,bump))*(1-.21f*coverage));
    m.base=c;
    m.sheen=.114f+.093f*g.oil+.062f*(1-wear)+.057f*coverage;
    m.rough=.653f-.188f*amber*(1-cap)-.081f*g.oil;
}
inline void surface(const Scene&s,const Hit&hit,Mat&m,V&n){
    int layer=kind(m.tag);
    if(layer>=shaft&&layer<=collar){mineral(s,hit,m,n);borings(s,hit,m,n);return;}
    if(layer==mussel||layer==nacre){glaze(s,hit,m,n);return;}
    if(layer==limpet||layer==mat){
        V u=hit.uv,p=hit.p;
        int id=seedOf(m.tag);
        float fine=ss(.0021f,.00024f,hit.pixel);
        float a=atan2f(u.y+1e-6f,u.x);
        auto body=volume(p*169.11f,id);
        if(layer==limpet){
            float tone=h(id,317);
            float ray=cosf(a*(8+int(11*tone))+.951f*body.h);
            float hoop=sin(33.31f*u.z+body.h*1.77f);
            float peak=ss(.327f,.048f,u.z+.117f*body.h);
            float wear=.283f*ss(.623f,.873f,body.h)+.163f*peak;
            m.base=mix(m.base,rgb(225,213,191),wear);
            m.base*=.862f+.251f*body.h+.137f*ray+.17f*fine*hoop;
            V t=un(cross(V(.86f,.07f,.57f),n));
            n=un(n+t*(.084f*ray+.058f*fine*hoop));
        }else{
            float shag=noise(p.x*451.3f+p.y*192.7f,p.z*439.1f-p.y*331.3f,id);
            m.base*=.882f+.331f*body.h+.281f*fine*(shag-.53f)-.227f*sq(u.z);
            V b=body.d*(.133f+.195f*fine);
            n=un(n+b-n*dot(b,n));
        }
        return;
    }
    if(layer==fibre||layer==bristle||layer==gillstem){
        float halo=1.f-abs(dot(n,hit.view));
        m.base*=.933f+.201f*halo;
        return;
    }
    if(layer==sediment){
        V p=hit.p,tilt=skew(p);
        float fine=ss(.0058f,.0006f,hit.pixel);
        auto a=volume(tilt*22.63f,788),b=volume(p*104.76f+V(.55f,.31f,.732f)*a.h,567);
        V c=mix(rgb(107,92,72),rgb(178,161,134),.183f+.471f*a.h+.216f*b.h);
        float chalk=ss(.26f,.74f,hit.uv.y+.447f*(b.h-.471f));
        c=mix(c,rgb(218,212,184)*(.82f+.338f*b.h),chalk*.942f);
        float d=noise(284.f*tilt.x-118.f*tilt.z,319.f*tilt.y+71.f*tilt.z,86);
        V bump=unskew(a.d)*.064f+b.d*(.213f*fine+.128f);
        c*=.873f+.271f*b.h+.216f*(d-.5f)*fine;
        if(fine>.0001f){
            auto g=volume(p*572.61f,81);
            c*=1.f+.611f*(g.h-.51f)*fine;
            bump+=g.d*(.313f*fine);
        }
        float deposition=ss(.0006f,.005f,hit.uv.x+.0032f*(b.h-.5f)+.0019f*(a.h-.5f));
        float glazed=ss(.194f,.518f,a.h+.451f*b.h);
        float alpha=deposition*(.492f+.431f*glazed);
        if(alpha<.987f){
            Mat host=m;host.tag=int(shaft)*stride+seedOf(m.tag);
            V before=n;
            Hit base=hit;base.uv=V(.324f*p.x+.71f*p.y,p.z+.31f*p.x,.264f*p.y-.99f*p.x);
            mineral(s,base,host,before);
            m.base=mix(host.base,c,alpha);
            n=un(mix(before,n+bump-n*dot(n,bump),alpha));
        }else{
            m.base=c;
            n=un(n+bump-n*dot(n,bump));
        }
        return;
    }
    if(layer==rind){
        V p=hit.p;auto d=volume(p*47.35f,518);
        m.base*=.321f+.594f*d.h;
        n=un(n+d.d*.29f);
    }
}
}
