#pragma once
#include "sun.h"
#include "../milo/together.h"
#include "airpath.h"

namespace water::pool {
constexpr float waterHit=milo::landfall;
constexpr float capTime=101.86f,hairTime=102.42f;
inline bool jumpShot(Shot s){return s==TWO||s==FOAM||s==AIR;}
inline V landing(int dad){return dad?V(-6.635f,0,.343f):V(-6.725f,0,-.315f);}
inline float hlen(V p){return sqrtf(p.x*p.x+p.z*p.z);}
inline V around(float theta){return V(cosf(theta),0,sinf(theta));}
inline V flat(V a){return {a.x,0,a.z};}
inline float window(float t,float a,float b,float c,float d){return ramp(a,b,t)*ramp(d,c,t);}
inline V normXZ(V a){return flat(a)/std::max(.00001f,hlen(a));}
inline float sideOf(int dad){return dad?1.f:-1.f;}

// Radial Green function for an impulse on deep water. Decompose the
// displaced patch into concentric modes, advance each at its own speed,
// then reconstruct in metres. k is angular wavenumber, not cycles/metre.
// The late capillary packet and long fast swell share a single clock.
struct Rings {
    static constexpr int modes=198,points=752;
    static constexpr float dk=.574f,dr=.0078125f;
    struct Kernel {
        float table[modes][points];
        float omega[modes];
        Kernel(){
            for(int m=0;m<modes;m++){
                float k=(m+.5f)*dk;
                omega[m]=sqrtf(k*(9.80665f+.0000731f*k*k));
                for(int i=0;i<points;i++)table[m][i]=float(::j0(double(i*dr*k)));
            }
        }
    };
    float height[points]{},slope[points]{};
    V centre;
    float reach=0.f;
    void start(V p){
        centre=p;reach=0.f;
        std::fill(height,height+points,0.f);
    }
    void send(float t,float scale,float amplitude,float velocity){
        if(t<=.0f||t>6.4f)return;
        static const Kernel waves;
        reach=std::max(reach,std::min(5.7f,scale*5.61f+t*2.72f+.128f));
        float rise=ramp(.0f,.051f,t);
        for(int m=0;m<modes;m++){
            float k=(m+.5f)*dk;
            float q=k*scale;if(q>5.2f)break;
            float energy=scale*dk*q*expf(-.50f*q*q-(.337f+.00136f*k*k)*t);
            float w=waves.omega[m];
            float coeff=energy*rise*(amplitude*cosf(w*t)+velocity*sinf(w*t)/w);
            for(int i=0;i<points;i++)height[i]+=waves.table[m][i]*coeff;
        }
    }
    void ready(){
        for(int i=1;i<points-1;i++)slope[i]=(height[i+1]-height[i-1])*(.5f/dr);
        slope[0]=slope[points-1]=0;
    }
    inline float h(float r)const{
        if(r>=reach)return 0.f;
        if(r<=0.f)return height[0];
        float k=r*(1.f/dr);int i=int(k);k-=i;
        // A cubic keeps the slope of the normal field continuous as the
        // successive short waves pass between two samples of the kernel.
        float a=lerp(height[i],height[i+1],smooth01(k));
        float b=dr*k*(1.f-k)*((1.f-k)*slope[i]-k*slope[i+1]);
        return (a+b)*ramp(reach,reach-.246f,r);
    }
};

// A second chart of the same jump. Keep only the anatomical landmarks
// that can force the free surface, seed the wake or intercept a ray.
struct Impact {
    struct Push {
        V centre,along,across;
        float height=0,w=0,h=0,reach=0;
        void set(V a,V b,float radius){
            height=0;
            float min=std::min(a.y,b.y),max=std::max(a.y,b.y);
            if(max<-3.81f*radius||min>2.51f*radius)return;
            if(a.y<b.y)std::swap(a,b);
            float range=std::max(.0001f,a.y-b.y);
            V start=mix(a,b,clip((a.y-radius*1.23f)/range));
            V stop=mix(a,b,clip((a.y+radius*1.871f)/range));
            centre=flat((start+stop)*.5f);
            along=normXZ(b-a);
            if(hlen(along)<.9f)along=X;
            across=cross(Y,along);
            w=radius*1.69f+hlen(stop-start)*.525f;
            h=radius*1.281f;
            reach=sqr(2.79f*w);
            height=.285f*radius*ramp(-3.81f*radius,-.114f*radius,max)*ramp(2.51f*radius,.741f*radius,min);
        }
        inline float value(V p,float phase)const{
            if(height<=.0f)return 0.f;
            V v=p-centre;
            if(v.x*v.x+v.z*v.z>reach)return 0.f;
            float d2=sqr(dot(along,v)/w)+sqr(dot(across,v)/h);
            if(d2>9.f)return 0.f;
            float d=sqrtf(d2+.00001f);
            float edge=bell((d-.89f)*2.1f);
            float fine=sinf(6.543f*d-phase)*bell((d-1.06f)*.94f);
            return height*(edge+.294f*fine-.191f*bell(d*1.49f));
        }
    };
    struct Character {
        milo::Jumper posed;
        Ports ports;
        Push arms[4];
        V origin,crown,sternum;
        V joint[2],foot[2],contact[2];
        float breach,radius,body;
        Rings fall,exit;
    };
    Character swimmers[2];
    bool active=false;
    Shot shot=TWO;
    float t=0,age=0,sideA=0,sideB=0;
    void set(const Cue& c){
        active=jumpShot(c.shot);shot=c.shot;
        if(!active)return;
        t=c.t;age=t-waterHit;
        auto pair=milo::jumpAt(t);
        auto landingPose=milo::jumpAt(waterHit);
        for(int j=0;j<2;j++){
            auto &a=swimmers[j];
            auto &p=a.posed=j?pair.dad:pair.milo;
            a.origin=landing(j);a.crown=p.head;a.sternum=p.shoulder;
            a.breach=t-(j?hairTime:capTime);
            a.radius=j?.119f:.093f;a.body=j?.224f:.138f;
            a.ports.get(c,t,j);
            for(int k=0;k<2;k++){
                const auto& r=a.ports;
                a.joint[k]=r.shoulder[k];
                a.foot[k]=p.sole[k];
                a.contact[k]=flat((j?landingPose.dad:landingPose.milo).sole[k]);
                if(shot==AIR) {
                    a.arms[k*2].set(r.shoulder[k],r.elbow[k],j?.061f:.042f);
                    a.arms[k*2+1].set(r.elbow[k],r.palm[k],j?.043f:.031f);
                }
            }
            a.fall.start(a.origin);
            // The two soles, hips and shoulders make separate waves. The
            // reverse impulse is the pinching shut of the air cavity.
            a.fall.send(age-.004f,j?.109f:.081f,j?-.077f:-.041f,j?.574f:.327f);
            a.fall.send(age-(j?.065f:.039f),j?.202f:.139f,j?-.244f:-.135f,j?.94f:.67f);
            a.fall.send(age-(j?.146f:.103f),j?.152f:.101f,j?.137f:.073f,j?1.45f:.947f);
            a.fall.send(age-(j?.287f:.231f),j?.065f:.048f,j?-.088f:-.045f,j?-.622f:-.39f);
            a.fall.ready();
            a.exit.start(flat(p.head));
            float q=a.breach;
            a.exit.send(q+.186f,j?.164f:.126f,j?.037f:.025f,j?.45f:.289f);
            a.exit.send(q-.071f,j?.103f:.086f,j?-.064f:-.036f,j?.26f:.173f);
            a.exit.send(q-.193f,j?.197f:.121f,j?.083f:.047f,j?.25f:.191f);
            a.exit.send(q-.422f,j?.173f:.143f,j?-.058f:-.037f,j?-.191f:-.115f);
            a.exit.send(q-.777f,j?.135f:.111f,j?.024f:.014f,j?.087f:.064f);
            a.exit.ready();
        }
    }
    inline float plunge(V p,const Character& a,int j)const{
        if(age<=0)return 0.f;
        V v=p-a.origin;
        float r2=v.x*v.x+v.z*v.z;
        if(r2>sqr(a.fall.reach+.248f))return 0.f;
        float r=sqrtf(r2+.000001f);
        float distortion=(v.x*v.z*.69f+.193f*(v.z*v.z-v.x*v.x))/(r+.018f);
        float d=r+.143f*distortion-.056f*v.x*ramp(.8f,.04f,age);
        float h=a.fall.h(d);
        if(age>.99f||r>1.18f)return h;
        if(age<.148f&&r<.398f){
            float stop=window(age,.0f,.022f,.061f,.148f);
            for(V point:a.contact){
                V f=p-point+X*(.0165f+.028f*ramp(.007f,.07f,age));
                float rho=sqrtf(.773f*f.x*f.x+f.z*f.z);
                float crest=(j?.046f:.033f)+.611f*age;
                h+=stop*(j?.054f:.034f)*(bell((rho-crest)/.031f)-.91f*bell(rho/(crest*.794f)));
            }
        }
        // The free surface draws down behind the ankles. Air sucked into
        // the cavity collapses inwards after the shoulders are through.
        V q=v-X*((j?.12f:.093f)*ramp(.01f,.34f,age));
        float rho=hlen(q);
        float open=window(age,.001f,.086f,j?.169f:.128f,j?.331f:.244f);
        float sheath=(j?.183f:.129f)+.059f*ramp(.036f,.17f,age);
        float voidAt=bell(rho/(sheath*.89f));
        float lip=bell((rho-sheath)/(.053f+.043f*age));
        h+=open*((j?.121f:.083f)*lip-(j?.207f:.147f)*voidAt);
        float wake=ramp(.058f,.239f,age)*ramp(1.17f,.43f,age);
        float a0=cloud(10.8f*v.x+age*2.11f,13.2f*v.z-age*3.15f,87+51*j)-.5f;
        h+=(j?.137f:.080f)*a0*wake*bell(rho/(.28f+.416f*age));
        return h;
    }
    inline float returnUp(V p,const Character&a,int j)const{
        float q=a.breach;if(q<-.52f)return 0;
        V v=p-a.crown;
        float rho=sqrtf(v.x*v.x+v.z*v.z+.000001f);
        if(rho>3.9f)return 0;
        float r=rho+.131f*(v.x*v.z)/(rho+.09f);
        float h=a.exit.h(r);
        if(rho>.991f)return h;
        // A little water travels upwards over each crown. It drains
        // through a sloping collar and the hollow closes at the neck.
        float b=window(q,-.362f,-.027f,.085f,.456f);
        float radius=a.radius+.028f+.212f*std::max(.0f,q);
        float mound=bell((rho-radius)/(.052f+.037f*b));
        // Water is first pushed up as a broad, shallow hump. Only as the
        // top of the head arrives does it spill into an annular crest.
        float spill=ramp(-.213f,-.146f,q);
        float crest=(j?.049f:.033f)*b*spill*mound;
        float cushion=window(q,-.347f,-.212f,-.188f,-.121f);
        h+=cushion*(j?.013f:.0091f)*bell(rho/(a.radius*1.68f));
        h+=crest-b*spill*bell(rho/(a.radius*.77f))*(j?.053f:.038f);
        V arm=p-a.sternum;
        const auto&f=a.posed;
        float off=arm.x*f.right.x+arm.z*f.right.z;
        float fw=arm.x*f.front.x+arm.z*f.front.z;
        float vdist=sqrtf(sqr(off/(a.body+.043f))+sqr(fw/(j?.163f:.103f)));
        float close=ramp(.097f,.287f,q)*ramp(3.1f,1.46f,vdist);
        float swell=(j?.021f:.014f)*close;
        h+=swell*bell(2.61f*(vdist-.89f));
        float drift=cloud(11.32f*v.x+1.11f*q,9.97f*v.z-1.69f*q,119+j*51)-.5f;
        h+=(swell+crest)*1.24f*drift;
        // Repeated hand sculling makes much smaller transverse ripples.
        float exhale=ramp(.21f,.684f,q);
        float beat=(j?8.57f:9.81f)*q;
        float ripple=exhale*.011f*sinf((j?24.7f:29.3f)*r-beat+j+.71f*drift);
        h+=ripple*ramp(.99f,.161f,rho)*ramp(.034f,.177f,rho);
        for(int arm=0;arm<4;arm++)h+=a.arms[arm].value(p,beat*1.427f+arm*.814f);
        return h;
    }
    inline float value(V p)const{
        if(!active)return 0.f;
        float h=0;
        for(int j=0;j<2;j++){
            const auto&a=swimmers[j];
            h+=plunge(p,a,j);
            if(shot==AIR)h+=returnUp(p,a,j);
        }
        return h;
    }
    inline float foam(V p,float pixel)const{
        if(!active||age<0)return 0.f;
        float a=0;
        for(int j=0;j<2;j++){
            auto& body=swimmers[j];
            V v=p-body.origin-X*(.105f+.141f*age);
            float t=age;
            float radius=(j?.219f:.148f)+ramp(.03f,.51f,t)*.116f+t*.227f;
            if(shot==AIR){v=p-body.crown;t=body.breach+.188f;radius=(j?.17f:.127f)+t*.175f;}
            if(t<=.0f||v.x*v.x+v.z*v.z>4.89f*radius*radius)continue;
            float r=hlen(v),d=r/std::max(.009f,radius);
            float g=cloud(v.x*7.81f-1.74f*t,v.z*8.85f+2.13f*t,353+13*j);
            float b=cloud((v.x+.048f*g)*24.8f+1.31f*t,(v.z-.037f*g)*32.83f-.98f*t,439);
            float grit=cloud(v.x*141.8f+3.38f*t,v.z*132.7f-2.93f*t,442);
            float noise=(g-.5f)*.473f+(b-.5f)*.394f+(grit-.5f)*.215f*ramp(.022f,.006f,pixel);
            float sum;
            if(shot==AIR){
                float front=bell((d-.84f+noise)*3.41f);
                sum=front*(.54f+.71f*noise)*ramp(.037f,.344f,t)*expf(-1.128f*std::max(.0f,t-.36f));
            }else{
                float lip=bell((d-.79f+noise)*3.8f);
                float centre=ramp(1.44f,.33f,d+noise)*ramp(.029f,.267f,t);
                sum=(.92f*lip+.78f*centre)*ramp(.0f,.059f,t)*expf(-1.18f*std::max(0.f,t-.52f));
            }
            float broken=clip(.84f+1.51f*(b-.5f)+.78f*(grit-.5f)*ramp(.027f,.007f,pixel));
            a=1.f-(1.f-a)*(1.f-clip(sum)*broken);
        }
        return a;
    }
};
}
