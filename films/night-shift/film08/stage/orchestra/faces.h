#pragma once
#include "phrasing.h"

namespace orchestra { namespace shop {

struct Section {float y,x,z,off;};

// A pearwood blank, turned first, then cut back at the temples and at the
// lower lip. The chin and mandible follow the same blank.
inline constexpr Section carving[]={
    {-.139f,.014f,.017f,.036f},{-.131f,.044f,.048f,.038f},
    {-.116f,.066f,.072f,.028f},{-.092f,.079f,.085f,.021f},
    {-.064f,.090f,.095f,.015f},{-.035f,.103f,.102f,.009f},
    {-.011f,.108f,.101f,.006f},{.015f,.106f,.097f,.005f},
    {.043f,.107f,.103f,.003f},{.074f,.101f,.109f,.001f},
    {.107f,.094f,.104f,-.003f},{.134f,.077f,.086f,-.007f},
    {.157f,.046f,.062f,-.009f},{.166f,.009f,.012f,-.012f}
};
inline Section sampleRing(float h){
    int k=0;while(k<12&&carving[k+1].y<h)++k;
    Section a=carving[k],b=carving[k+1];
    float t=clamp1((h-a.y)/(b.y-a.y));
    auto tangents=[&](float Section::*field) {
        auto L=carving[std::max(0,k-1)],R=carving[std::min(13,k+2)];
        float v0=(b.*field-L.*field)*(b.y-a.y)/(b.y-L.y),v1=(R.*field-a.*field)*(b.y-a.y)/(R.y-a.y);
        return lerp(a.*field,b.*field,t*t*(3-2*t))+t*(1-t)*((1-t)*v0-t*v1);
    };
    return {h,tangents(&Section::x),tangents(&Section::z),tangents(&Section::off)};
}
inline void loft(Basis root,const Section* rings,int count,int n,M m,float width,
                 int seed,float rough=.016f,bool skin=false){
    struct Vertex{V pos,norm;};
    auto angle=[&](float v){
        float az=tau*v;
        return az-(skin?.507f*sinf(az):0.f);
    };
    auto at=[&](int j,float a)->Vertex{
        Section r=rings[j];
        Section lo=rings[std::max(0,j-1)],hi=rings[std::min(count-1,j+1)];
        float x=sinf(a),z=cosf(a);
        V t=root.vec((hi.x-lo.x)*width*x,hi.y-lo.y,(hi.z-lo.z)*z+(hi.off-lo.off));
        V v=root.vec(r.x*width*z,0,-r.z*x);
        V p=root(r.x*width*x,r.y,r.z*z+r.off);
        V norm=unit(cross(t,v));
        if(dot(norm,root.vec(x,0,z))<0)norm=-norm;
        return {p,norm};
    };
    for(int j=0;j<count-1;++j){
        auto a=at(j,0),b=at(j+1,0);
        for(int k=1;k<=n;++k) {
            float t=angle(k/float(n));
            auto c=at(j+1,t),d=at(j,t);
            M stain=m*(1+rough*rs(seed*13+j,k*33));
            if(skin){
                float az=angle((k-.5f)/n);
                float z=cosf(az);
                float x=(rings[j+1].x+rings[j].x)*width*.5f*sinf(az);
                float y=(rings[j+1].y+rings[j].y)*.5f;
                if(z>.27f&&y>-.082f&&y<.018f) {
                    // Rub vermilion into the wood and let the glaze
                    // disappear into the temples.
                    float xx=(std::abs(x)-.062f)/.032f,yy=(y+.034f+.005f*sinf(az*3))/ .021f;
                    float flush=expf(-xx*xx-yy*yy);
                    stain=color(stain,M(184,64,43,SKIN),.535f*flush);
                }
                if(y<-.081f)stain=stain*(.961f+.025f*z);
            }
            smooth(a.pos,b.pos,c.pos,a.norm,b.norm,c.norm,stain);
            smooth(c.pos,d.pos,a.pos,c.norm,d.norm,a.norm,stain);
            a=d;b=c;
        }
    }
    for(int k:{0,count-1}){
        auto ring=rings[k];
        V base=root(0,ring.y,ring.off);
        V a=at(k,0).pos;
        for(int j=1;j<=n;j++) {V b=at(k,angle(j/float(n))).pos;tri(a,b,base,m);a=b;}
    }
}

inline float faceWidth(const Member& a){return (a.woman?.952f:1.f)*(a.i==4?.945f+.106f*rnd(a.i,186):.902f+.191f*rnd(a.i,186));}
inline float frontAt(const Member& a,float x,float h) {
    Section r=sampleRing(h);
    float v=x/(r.x*faceWidth(a));
    return r.off+r.z*sqrtf(std::max(0.f,1-v*v));
}
inline V relief(const Member&a,const Basis& h,float x,float y,float rise=0.f){
    return h(x,y,frontAt(a,x,y)+rise);
}

inline void glassEyes(const Member& a,const Beat& b,const Player& p,float side) {
    const auto& h=p.face;
    float spacing=(.042f+.004f*rs(a.i,93))*side;
    float height=.013f+.0023f*side*rs(a.i,94);
    float open=(1-b.blink)*(.91f+.089f*rs(a.i,12));
    float radius=(a.woman?.0216f:.0195f);
    float arc=.0096f*open;
    float right=std::clamp(dot(p.eyes,h.l)*.018f+(a.i==4?.00131f*b.eyes:.0f),-.0082f,.0082f);
    float up=std::clamp(dot(p.eyes,h.u)*.013f+.00123f*b.eyes,-.0037f,.0037f);
    V r=unit(h.l-h.f*(.411f*side)),u=h.u,d=unit(h.f+h.l*(.411f*side));
    V centre=relief(a,h,spacing,height,.0017f);
    egg(centre-d*.0039f,{radius+.0068f,.0165f,.0064f},color(a.face,mouth,.29f),r,u,10,4);
    auto stern=[&](float x,float y,float z){return centre+r*x+u*y+d*z;};
    if(open>.10f){
        // Cut an almond out of a painted socket. The cornea has little depth.
        for(int j=0;j<8;++j){
            float x0=-1.f+.25f*j,x1=x0+.25f;
            auto lid=[&](float x,float sign){
                float f=1-x*x;
                return stern(radius*x,sign*f*arc-.0012f*side*x,.002f+.0018f*f);
            };
            quad(lid(x0,-1),lid(x0,1),lid(x1,1),lid(x1,-1),sclera);
        }
        V pupilAt=stern(right,up,.0048f);
        egg(pupilAt,{.00762f,.00876f*open,.0029f},iris,r,u,a.near?10:7,4);
        egg(pupilAt+d*.0019f,{.00518f,.00632f*open,.0021f},pupil,r,u,8,4);
        if(a.near)egg(pupilAt-r*.0016f+d*.0043f+u*.00257f,{.0017f,.0018f,.0013f},gut,r,u,6,3);
    }
    wire(stern(-radius,.001f*side,.0022f),stern(0,arc*1.87f+.0004f,.0073f),
         stern(radius,-.0011f*side,.0022f),a.woman?.00199f:.00162f,color(a.hair,pitch,.42f),6);
    if(a.near) {
        wire(stern(-radius*.82f,-.0041f,.002f),stern(.0003f,-.016f,.0045f),
             stern(radius*.84f,-.005f,.0022f),.0012f,color(a.face,mouth,.27f),5);
    }
    float brow=.0367f+.0045f*rs(a.i,496);
    float lift=bell(18.17f,18.63f,19.56f,20.21f,b.time)+.72f*bell(26.33f,26.6f,26.81f,27.15f,b.time);
    brow+=lift*(side>0?.012f:.004f);
    V A=relief(a,h,.019f*side,brow-.0021f,.0058f);
    V M0=relief(a,h,.043f*side,brow+.0108f,.0079f);
    V B=relief(a,h,.071f*side,brow+.0003f,.0051f);
    ribbon(A,M0,B,a.woman?.0034f:.0065f,.0014f,a.hair*.78f,4,5);
    bool specs=(a.i==0||a.i==5||a.i==13||a.i==22||a.i==26||a.i==31);
    if(specs){
        V ring=centre-u*.0053f+d*.0189f-h.l*(.007f*side);
        loop(ring,r*.0345f,u*.0277f,.00183f,brass,22);
        line(ring+r*(.0345f*side),h(.109f*side,.002f,-.017f),.00167f,brass);
        if(side>0)wire(h(-.014f,.012f,.126f),h(0,.029f,.15f),h(.014f,.012f,.126f),.002f,foil,7);
    }
}
inline void nose(const Member& a,const Basis& h){
    float reach=(a.woman?.044f:.058f)+rnd(a.i,13)*(a.woman?.009f:.016f);
    float span=(a.woman?.0162f:.022f)*(.91f+.23f*rnd(a.i,174));
    float dy=a.woman?.006f:-.001f;
    if(a.style==3||a.i==5||a.i==23) { span*=1.157f;reach*=.847f;dy+=.005f; }
    if(a.style==7||a.i==0) { span*=.913f;reach*=1.082f;dy-=.0031f; }
    Section shape[]={
        {-.048f+dy,.006f,.010f,.121f},{-.041f+dy,span*.90f,reach*.36f,.109f+reach*.43f},
        {-.035f+dy,span,reach*.50f,.106f+reach*.52f},
        {-.021f+dy,span*.79f,reach*.47f,.101f+reach*.48f},
        {.014f,.0113f,reach*.30f,.095f+reach*.28f},{.0475f,.0071f,.008f,.093f}
    };
    loft(h,shape,6,a.near?13:8,color(a.face,rose,.105f),1,a.i*23);
    for(float sign:{-1.f,1.f}){
        h.oval(sign*span*.81f,-.036f+dy,.117f,span*.57f,.0097f,.0142f,color(a.face,rose,.205f),8,4);
        h.oval(sign*span*.74f,-.0426f+dy,.128f,.0048f,.0023f,.003f,mouth,7,3);
    }
}
inline void coiffure(const Member& a,const Beat& b,const Basis& h) {
    bool old=(a.style==6||a.style==5)&&!a.woman,lead=a.i==4;
    bool receding=a.i==5||a.i==12||a.i==22||a.i==28||a.i==35||a.i==39;
    bool wave=!a.woman&&(a.style==0||a.style==1||a.i==25);
    bool parted=!a.woman&&a.style==3;
    int n=lead?54:(a.near?34:20),bands=lead?14:a.near?9:7;
    M colour=a.hair*(lead?1.15f:1.f);
    float fringe=.077f+.042f*old+.011f*rs(a.i,44);
    float part=(a.woman?-.41f:.39f)+.17f*rs(a.i,431);
    if(a.i!=4&&a.woman&&a.i%2==0)part=.36f;
    if(parted)part=-.08f;
    if(wave)fringe-=.017f;
    if(receding) {
        // A few polished crowns are bare. Their silvered side hair is
        // brushed back over the ears, never across the top of the head.
        for(float s:{-1.f,1.f}) {
            V side=h.l*s;
            V A=h(.099f*s,.053f,.027f),B=h(.105f*s,.039f,-.045f),C=h(.059f*s,-.029f,-.081f);
            ribbon(A,B,C,.0163f,.032f,colour*.91f,6,7);
            ribbon(A-h.u*.061f,A+h.u*.058f,C+h.u*.111f,.0069f,.018f,colour,7,7);
            for(int j=0;j<11;++j) {
                float c=j/10.f;
                V p0=A+h.u*(.067f*c-.065f)+side*.004f;
                V p1=B+h.u*(.119f*c-.044f)+side*.024f;
                V p2=C+h.u*(.106f*c-.008f)-h.f*.012f;
                wire(p0,p1,p2,.0017f,colour*(1.f+.45f*rnd(j,a.i+411)),6);
            }
            for(int j=0;j<3;++j) {
                V P=h((.029f+.022f*j)*s,.014f,-.093f+j*.009f);
                egg(P,{.039f,.072f,.021f},colour,h.l,h.u,8,4);
            }
        }
        if(a.near) for(int j=0;j<4;++j) {
            float x=.014f*j-.023f;
            wire(h(-.084f,.123f,x),h(-.019f,.194f,x-.025f),h(.064f,.138f,x-.044f),
                 .00102f,colour*1.24f,8);
        }
        return;
    }
    // Broad locks are driven away from a hand-cut parting and gathered
    // towards the crown. Fine strands catch the same raised ridges.
    auto point=[&](float phi,float v,float lift=0.f) {
        float roll=sinf(phi-part),bend=sinf(v*3.14159f);
        float sweep=phi+((parted?.017f:.21f)+(wave?.78f:.59f)*roll)*bend+.169f*v;
        float x=sinf(sweep),z=cosf(sweep);
        float front=cosf(phi),side=sinf(phi);
        float line=fringe+.009f*sinf(phi*3+.61f)-.045f*std::abs(side)
             -.158f*clamp1((.634f-front)*.86f);
        if(a.woman)line+=.015f*cosf(2.f*phi+.89f)*sm(.3f,.87f,front);
        if(wave)line-=.016f*cosf(4*phi-1.12f)*sm(.19f,.87f,front);
        if(parted)line+=.016f*sinf(phi*2.f+.72f)*sm(.2f,.87f,front);
        float y=lerp(line,.1658f,v);
        Section form=sampleRing(y);
        float ridge=.0027f*cosf((a.woman?12.f:9.f)*phi+.52f*sinf(3*phi+v));
        float body=.0102f+.006f*bend+(a.woman?.003f:.0f);
        if(wave)body+=.011f*bend+.003f*sinf(phi*4+float(a.i));
        if(parted)body-=.0027f;
        float curl=(body+ridge+lift)*(1-.45f*v*v*v);
        float depth=cosf(phi-part);
        if(depth>.98f)curl-=.004f*sm(.98f,1.f,depth);
        float puff=(a.woman?.015f:.011f)*v+.014f*bend*std::max(0.f,front);
        return h((form.x*faceWidth(a)+curl)*x,y+puff,(form.z+curl)*z+form.off-.012f*v*v);
    };
    auto normal=[&](V p){
        V v=p-h.o;
        return unit(h.vec(dot(v,h.l),.835f*(dot(v,h.u)-.048f),dot(v,h.f)+.007f));
    };
    for(int j=0;j<n;++j){
        float az=tau*j/n,bz=tau*(j+1)/n;
        V lastA=point(az,0),lastB=point(bz,0);
        quad(point(az,0,-.016f),lastA,lastB,point(bz,0,-.016f),colour*.91f);
        for(int k=1;k<=bands;++k) {
            float u=k/float(bands);
            V nowA=point(az,u),nowB=point(bz,u);
            // Use one family of varnish values from part to nape, allowing
            // the comb marks to survive a shallow-focus lens.
            M yarn=colour*(.99f+.096f*rs(a.i,j*7)+.017f*rs(j,k));
            V x=normal(lastA),y=normal(lastB),z=normal(nowB),w=normal(nowA);
            smooth(lastA,lastB,nowB,x,y,z,yarn);
            smooth(lastA,nowB,nowA,x,z,w,yarn);
            lastA=nowA;lastB=nowB;
        }
        tri(lastA,lastB,h(0,.182f,-.024f),colour);
    }
    if(wave) {
        for(int j=0;j<4;++j) {
            float az=(j-1.65f)*.34f;
            V c=point(az,.398f,.002f);
            V end=point(az+.021f,.02f,.001f);
            V x=point(az+.146f,.141f,.022f);
            ribbon(c,x,end,.0134f,.002f,colour*(.92f+.067f*j),6,6);
            wire(c+h.u*.006f,x+h.f*.014f,end,.0018f,colour*1.44f,6);
        }
    }
    if(parted)for(float k:{-1.f,1.f}){
        V tip=h(k*.099f,-.049f,.031f),v=h(k*.108f,.019f,.036f);
        ribbon(point(k*1.39f,.27f),v,tip,.019f,.0087f,colour,5,6);
    }
    if(a.woman) {
        float height=lead?.124f:a.style==2?.062f:.084f;
        h.oval(.001f,height,-.106f,.089f,.082f,.084f,colour*.88f,15,8);
        // One plait coils continuously round the knot.
        for(int j=0;j<(a.near?3:1);++j) {
            float sz=1.f-j*.19f;
            V centre=h(0,height,-.124f-.018f*j);
            loop(centre,h.l*(sz*.073f),h.u*(sz*.069f),.015f,colour*(.916f+j*.067f),a.near?24:14,0,tau,true);
        }
        if(!lead&&a.style==2) {
            for(float side:{-1.f,1.f}) {
                V A=point(.91f*side,.54f),B=h(.114f*side,.091f,.098f),D=h(.109f*side,.011f,.027f);
                ribbon(A,B,D,.017f,.009f,colour*1.02f,7,7);
                wire(A+h.u*.014f,B+h.f*.018f,D,.00181f,colour*1.53f,7);
                for(int j=0;j<3;++j) {
                    V pin=h((.101f-.002f*j)*side,.034f+j*.013f,-.012f*j);
                    egg(pin,{.0052f,.0055f,.0052f},j==1?brass:gut,h.l,h.u,7,3);
                }
            }
        }
        if(a.near){
            rod(h(-.089f,height-.04f,-.157f),h(.101f,height+.061f,-.136f),.0022f,brass,6);
            h.oval(.101f,height+.061f,-.136f,.008f,.008f,.008f,gut,9,4);
            h.oval(.097f,height+.058f,-.135f,.0056f,.0054f,.0058f,foil,7,3);
        }
    }
    // A few locks lift from the hairline. All the others lie close to it.
    int hairs=lead?153:a.near?72:21;
    for(int j=0;j<hairs;++j) {
        float a0=tau*(j+.437f*rnd(a.i,j+107))/hairs;
        float start=.085f*rnd(j,a.i+180);
        float travel=(a.near?.78f:.58f)+.132f*rnd(a.i,111+j);
        float shade=.83f+.725f*rnd(j,a.i+144);
        float radius=(j%9==0?.00159f:.00076f)*(.86f+.31f*rnd(j,a.i+119));
        M yarn=colour*shade;
        int steps=lead?10:a.near?7:4;
        V last=point(a0,start,.0002f);
        for(int k=1;k<=steps;++k) {
            float u=float(k)/steps;
            float shift=.015f*sinf(u*6+a0*5);
            float lift=.0016f+((j%13==1)?.008f:.0011f)*sinf(3.14159f*u);
            V next=point(a0+shift,start+u*travel,lift);
            line(last,next,radius*(1.f-.38f*u),yarn);
            last=next;
        }
        if(a.near&&j%7==1) {
            V A=point(a0,.01f),B=point(a0+.046f,.22f,.003f);
            V tip=mix(A,B,.5f)+h.vec(.009f*sinf(a0),.01f+.009f*rnd(a.i,j+330),.009f*cosf(a0));
            wire(A,tip,B,.00054f,yarn*1.17f,5);
        }
    }
    (void)b;
}
inline void head(const Member& a,const Beat& b,const Player& p) {
    const Basis& h=p.face;
    Section shaped[36];int n=0;
    for(int j=0;j<13;++j) {
        int div=(j>=3&&j<=6)?(a.i==4?5:a.near?3:2):1;
        for(int k=0;k<div;++k)shaped[n++]=sampleRing(lerp(carving[j].y,carving[j+1].y,k/float(div)));
    }
    shaped[n++]=carving[13];
    loft(h,shaped,n,a.i==4?54:a.near?34:18,a.face,faceWidth(a),a.i,.016f,true);
    for(float side:{-1.f,1.f}){
        h.oval(.101f*side,-.026f,.0f,.024f,.038f,.022f,color(a.face,rose,.114f),10,5);
        h.oval(.115f*side,-.024f,.014f,.011f,.021f,.009f,color(a.face,mouth,.36f),8,4);
        if(a.woman){
            h.oval(.112f*side,-.061f,.012f,.0106f,.0109f,.0108f,cuff,8,4);
            h.oval(.109f*side,-.056f,.021f,.0028f,.003f,.0025f,foil,6,3);
        }
        glassEyes(a,b,p,side);
    }
    nose(a,h);
    bool wind=a.job>=Flute&&a.job<=Tuba;
    float lip=wind?.0155f:lerp(.022f,.031f,rnd(a.i,126));
    V l=relief(a,h,-lip,-.074f,.0021f),r=relief(a,h,lip,-.0755f,.0021f);
    V middle=relief(a,h,.002f,-.070f,.0075f);
    if(a.woman||wind)
        ribbon(l,middle+h.u*.0016f,r,.00346f,.0021f,color(a.face,mouth,.63f),5,5);
    wire(l,middle,r,.00186f,mouth,7);
    if(a.near)wire(l+h.u*.0052f,middle+h.u*.0047f,r+h.u*.005f,.00112f,color(a.face,mouth,.38f),5);
    if(!a.woman&&(a.i==0||a.style==3||a.style==6||a.i==28||a.i==5||a.i==39)) {
        for(float side:{-1.f,1.f}) {
            auto a1=relief(a,h,side*.003f,-.055f,.007f),
                 a2=relief(a,h,side*.027f,-.055f,.022f),
                 a3=relief(a,h,side*.041f,-.081f,.008f);
            if(a.i==5||a.i==39||a.style==3) {
                a3=relief(a,h,side*.062f,-.041f,.012f);
                a2=relief(a,h,side*.043f,-.075f,.024f);
            }
            ribbon(a1,a2,a3,.0119f,.0039f,a.hair*.69f,7,6);
            wire(a1+h.u*.006f,a2+h.u*.006f,a3,.00123f,a.hair*1.23f,5);
        }
    }
    if(a.i==22||a.i==12||a.i==35) {
        for(int j=-3;j<=3;++j) {
            V root=relief(a,h,.012f*j,-.096f,.003f);
            V bottom=h(j*.007f,-.159f+.0038f*j*j,.073f);
            V middle=h(j*.016f,-.125f,.117f);
            ribbon(root,middle,bottom,.012f,.0032f,a.hair*(.76f+.18f*rnd(a.i,j+38)),5,5);
            wire(root,middle+h.f*.017f,bottom,.00171f,a.hair*1.24f,6);
        }
    }
    if(a.near)for(int j=0;j<12;++j){
        float x=.033f+.043f*rnd(a.i,511+j),h0=-.027f+.12f*rnd(a.i,530+j);
        if(j%2)x=-x;
        V a0=relief(a,h,x,h0,.00094f),a1=relief(a,h,x+.0016f,h0+.0042f,.00089f);
        line(a0,a1,.00039f,a.face*(.855f+.24f*rnd(j,a.i+59)));
    }
    coiffure(a,b,h);
}
} }
