#pragma once
#include "whalebone.h"
namespace gill {

// The ridge the visitor crosses is on the left shoulder of the garden.
// A foot finds the actual pitted surface. The carapace is supported over
// a much wider footprint and does not bob over every small exposed pore.
inline float smoothed(const Calcite& b,float x,float z){
    float h=0,w=0;
    for(int k=-4;k<=4;k++)for(int j=-4;j<=4;j++){
        float v=(5-abs(j))*(5-abs(k));
        h+=b.height(x+j*.206f,z+k*.226f)*v;w+=v;
    }
    return h/w;
}
inline V vert(const Calcite& b,float x,float z){
    float dx=smoothed(b,x-.85f,z)-smoothed(b,x+.85f,z);
    float dz=smoothed(b,x,z-.85f)-smoothed(b,x,z+.85f);
    return unit({dx,1.7f,dz});
}
inline float hermite(float t,float a,float b,float x,float y,float dx,float dy){
    float u=sat((t-a)/(b-a));
    return mix(x,y,sstep(u))+(b-a)*u*(u-1)*((u-1)*dx+u*dy);
}
struct Scuttle {
    // Time here runs from zero at the start of DRIFT. Travel slows, stops
    // to pick a floc, and is briefly and violently reversed by the tail fan.
    float t,z,x;
    float speed,step,pick,fetch,probe,munch,load,curl,jump,kick,settle,gather;
    V p,up,tail,near,base;
    const Calcite& rock;
    static float course(float t){
        if(t<1.26f)return 7.13f-7.68f*t;
        if(t<2.55f)return hermite(t,1.26f,2.55f,-2.5468f,-13.61f,-7.68f,-7.86f);
        if(t<3.47f)return hermite(t,2.55f,3.47f,-13.61f,-19.46f,-7.86f,-5.41f);
        if(t<4.35f)return hermite(t,3.47f,4.35f,-19.46f,-22.41f,-5.41f,0);
        if(t<6.53f)return -22.41f-.127f*ss(4.84f,5.44f,t);
        if(t<6.798f)return hermite(t,6.53f,6.798f,-22.537f,-17.87f,0,8.28f);
        return hermite(t,6.798f,7.64f,-17.87f,-16.14f,8.28f,-.41f)-.41f*max(0.f,t-7.64f);
    }
    static float crossTrack(float z){
        return -18.03f-4.49f*ss(-13.86f,-4.21f,z)-.57f*bell((z+13.f)*.512f)
               -.17f*sinf((z+22.f)*.72f);
    }
    static V facing(float z){
        return unit({crossTrack(z+.36f)-crossTrack(z-.36f),0,.72f});
    }
    explicit Scuttle(float time,const Calcite& b):t(time),rock(b){
        z=course(t);
        speed=(course(t+.012f)-course(t-.012f))/.024f;
        x=crossTrack(z)-.638f*ss(6.49f,6.97f,t);
        step=(7.13f-z)/1.46f;
        float w=ss(.54f,4.7f,-speed);
        pick=bump(4.05f,4.43f,4.966f,t);
        probe=bump(5.047f,5.42f,5.899f,t);
        munch=bump(4.66f,5.13f,5.49f,t)+bump(5.65f,5.86f,6.33f,t);
        fetch=ss(4.287f,4.465f,t)*(1-ss(4.914f,5.03f,t));
        load=bump(6.18f,6.417f,6.581f,t);
        curl=bump(6.475f,6.606f,6.842f,t);
        kick=ss(6.493f,6.755f,t);
        jump=ss(6.383f,6.593f,t)*(1-ss(6.83f,7.61f,t));
        settle=bump(7.42f,7.62f,7.87f,t);
        gather=ss(6.375f,6.532f,t)*(1-ss(7.03f,7.535f,t));
        base={x,smoothed(b,x,z),z};
        V n=vert(b,x,z);
        float yaw=-.043f-.11f*ss(2.66f,4.38f,t)+.078f*munch-.069f*load
           +.287f*ss(6.441f,6.822f,t)-.292f*ss(7.29f,8.91f,t);
        V f=unit(flatten(turn(facing(z),Y,yaw),n));
        near=unit(cross(f,n));
        float walk=.029f*w*sinf(TAU*step+.56f);
        float roll=.031f*sinf(3.43f*t)+walk-.143f*curl+.084f*jump;
        float pitch=.044f+walk+.012f*sinf(t*2.31f)+.126f*pick+.114f*probe-.139f*load-.194f*curl-.073f*jump+.12f*settle;
        float altitude=1.501f+.032f*w*sinf(TAU*step*2+.45f)+.022f*sinf(t*3.8f)
             -.11f*pick-.079f*probe-.10f*load+2.31f*jump+.794f*curl-.164f*settle;
        p=base+n*altitude+near*(.041f*sinf(TAU*step)*w);
        tail=unit(f*cosf(pitch)+n*sinf(pitch));
        up=unit(cross(near,tail));
        near=turn(near,tail,roll);up=unit(cross(near,tail));
    }
    V at(float along,float high,float broad)const{return p+tail*along+up*high+near*broad;}
    V eye(int side)const{
        float flick=.082f*bump(5.94f,6.239f,6.65f,t)+.027f*sinf(3.12f*t+.64f*side);
        return at(-1.168f-flick,.423f+.61f*flick,.512f*side);
    }
    V mark(float x,float z)const{return rock.floor(x,z);}
    V clawFind(bool second=false)const{
        return second?mark(-19.29f,-24.14f):mark(-19.44f,-24.78f);
    }
    V place(int i,int side,float z0)const{
        V f=facing(z0),l=unit(cross(f,Y));
        float k=i==0?-1.058f:i==1?.061f:1.609f;
        float d=i==0?.998f:i==1?1.305f:1.192f;
        V at=V(crossTrack(z0)-.638f*ss(6.49f,6.97f,t),0,z0)+f*k+l*(d*side+.449f);
        return mark(at.x,at.z);
    }
    V foot(int i,int side)const{
        V x;
        float lift;
        if(t<6.78f){
            // Adjust the last stride of each leg *before* setting it down.
            // The torso can lean through a pinch without dragging the six
            // points at which it is braced on the stone.
            float shift=.316f*i+(side>0?.521f:0);
            const float goal=(7.13f+22.41f)/1.46f+shift;
            float last=floorf(goal+.227f),fit=last+.273f-goal;
            float change=last+clip(goal-last,.031f,.497f)-goal;
            float k=min(goal,step+shift);
            k+=change*ss(goal-1.44f,goal,k);
            auto rockAt=[&](float cycle){
                float from=7.13f-1.46f*(cycle+.273f-shift);
                return place(i,side,from+1.24f*fit*ss(last-2,last,cycle));
            };
            float f=frac(k),j=floorf(k);
            x=mix(rockAt(j),rockAt(j+1),ss(.543f,.998f,f));
            lift=bump(.543f,.766f,.999f,f);
        }else{
            // The limbs are bunched against the body during the tail flip.
            // Touch down in two alternating tripods and take one wary step.
            float base=-16.14f+.089f*sinf(i*2.33f+.64f*side);
            float stepAt=7.718f+.539f*float((i%2==0)==(side>0))+.047f*i;
            x=mix(place(i,side,base),place(i,side,base-.568f),ss(stepAt,stepAt+.424f,t));
            lift=.636f*bump(stepAt,stepAt+.183f,stepAt+.424f,t);
        }
        x+=near*(side*.092f*lift);
        x.y=rock.height(x.x,x.z)+.006f;
        x+=up*(lift*.272f);
        V folded=at(-.128f+.59f*i,-.858f-.16f*i,side*.686f);
        float delay=.018f*float((i%2==0)==(side>0))+.008f*i;
        float off=ss(6.375f,6.532f,t)*(1-ss(7.021f+delay,7.507f+delay,t));
        return mix(x,folded,off);
    }
    // Six flexible abdominal somites, the second shield deeper than its
    // neighbours. A travelling contraction folds the fan under the body.
    struct Axis{V p,x,y,z;V at(float a,float b,float d)const{return p+x*a+y*b+z*d;}};
    std::array<Axis,7> abdomen()const{
        constexpr float lengths[6]={.548f,.793f,.74f,.568f,.568f,.824f};
        constexpr float bends[6]={.185f,.175f,-.061f,-.271f,-.391f,-.303f};
        constexpr float flex[6]={.114f,.418f,.921f,1.413f,1.783f,2.298f};
        std::array<Axis,7> axes;
        V at0=at(.962f,.043f,0);
        for(int i=0;i<6;++i){
            float d=.008f*i;
            float close=bump(6.439f+d,6.561f+d,6.817f+d,t);
            float swing=.041f*sinf(t*3.02f-i*.78f)+.016f*sinf(t*5.05f-i*1.7f);
            float a=bends[i]+swing-close*flex[i]+.16f*load+.097f*jump+.081f*settle+.064f*pick+.061f*probe;
            float b=.075f*sinf(t*1.75f-i*.51f)+.184f*jump*ss(.3f,5.f,i);
            V x=unit(tail*cosf(a)+up*sinf(a)+near*b);
            V y=unit(up*cosf(a)-tail*sinf(a));
            V n=cross(x,y);
            axes[i]={at0,x,y,n};
            at0+=x*lengths[i];if(i==5)axes[6]={at0,x,y,n};
        }return axes;
    }
};
} // gill
