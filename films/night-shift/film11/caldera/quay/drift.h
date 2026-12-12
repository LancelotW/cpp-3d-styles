#pragma once
#include "board.h"
#include "flight.h"
#include "../breathing.h"
namespace quay {
// The travelling plume is still off to the east. A little of the finest
// dust comes down in gusts, mixing with grit lifted off the landing. No
// shower of lapilli here. Stage points and flight are in world metres.
struct Leeward{
    Frame& frame;
    const Stage& scene;
    const Weather& sky;
    const Camera& cam;
    float t;
    Leeward(Frame& f,const Stage&g,const Weather& w):frame(f),scene(g),sky(w),cam(g.cam),t(g.s-57.f){}
    inline void puff(V p,V wind,float across,float high,float pressure,int seed,V pigment)const{
        V a=cam.project(p),b=cam.project(p+wind);
        if(a.z<1.f||pressure<.002f)return;
        float mag=cam.F/a.z;
        float w=mag*across,h=mag*high;
        if(w<1.f||h<.79f)return;
        int left=max(0,int(a.x-w-h-1)),right=min(cam.w-1,int(a.x+w+h+1));
        int top=max(0,int(a.y-w-h-1)),bottom=min(cam.h-1,int(a.y+w+h+1));
        if(right<left||bottom<top)return;
        V d=b-a;d.z=0;d=un(d);
        float drift=t*(.289f+hypotf(wind.x,wind.z)*.245f);
        for(int j=top;j<=bottom;j++){
            float y=j+.5f-a.y;
            for(int i=left;i<=right;i++){
                float x=i+.5f-a.x;
                float u=(x*d.x+y*d.y)/w,v=(x*d.y-y*d.x)/h;
                if(abs(v)>1.27f||abs(u)>1.218f)continue;
                float coarse=fb(u*1.86f-drift,v*1.86f-drift*.16f,seed);
                float q=sq(u)+sq(v+(coarse-.5f)*.417f);
                if(q>1.28f)continue;
                float visible=ss(a.z-.68f*high,a.z+.611f*high,frame.z(i,j));
                if(visible<=.001f)continue;
                float grains=fb(u*7.917f-drift*1.82f+coarse,v*5.922f+drift*.39f,seed+116);
                float edge=sat((1.219f+.8f*(grains-.5f)-q)*.843f);
                float alpha=(.26f+.983f*ss(.171f,.71f,coarse+.416f*(grains-.5f)))*edge*edge;
                frame.color(i,j)=mix(frame.color(i,j),pigment,sat(pressure*alpha*visible));
            }
        }
    }
    void footsteps(){
        capua::Airborne opaque(frame,scene,sky);
        V dirty=mix(V(.297f,.229f,.163f),V(.112f,.116f,.13f),ss(1.f,7.f,t));
        auto stir=[&](float contact,V spot,int seed,float strength){
            float d=t-contact;if(d<0||d>.85f)return;
            float lift=min(1.f,d*3.127f);
            float amp=strength*ss(0,.087f,d)*ss(.847f,.197f,d);
            V air=V(.931f,.153f,-1.871f);
            V b=spot+air*(.674f*d);
            puff(b+Y*(.033f+lift*.08f),air,.131f+d*.694f,.051f+d*.216f,.164f*amp,seed,dirty);
            if(d>.449f)return;
            RNG r(key(seed,712));
            for(int i=0;i<19;i++){
                V v=Y*r(.19f,1.869f)+R*r(-.728f,.491f)+D*r(-.611f,1.699f);
                V s=r(-.073f,.073f)*R+r(-.109f,.083f)*D;
                float radius=r(.0015f,.008f);
                bool sun=r.test(.21f);
                V p=spot+s+v*d-Y*(4.905f*d*d);
                if(p.y<spot.y)continue;
                opaque.fleck(p,v-Y*(9.81f*d),radius,sun?dirty*2:dirty*.154f,.568f*strength);
            }
        };
        for(auto step:leadLeft)stir(step.a,at(step.wide,.011f,step.along),213+int(step.a*100),.649f);
        for(auto step:leadRight)stir(step.a,at(step.wide,.011f,step.along),921+int(step.a*100),.693f);
        stir(.75f,at(.305f,.008f,-1.676f),358,.72f);
        stir(1.f,at(.658f,.008f,1.774f),374,1.251f);
        for(int i=0;i<28;i++){
            const Route&r=people[i];
            float beat=r.tempoAt(i+2);
            float contact=(floorf(t/beat+h(i+2,96)*.991f)-h(i+2,96)*.991f)*beat;
            if(h(i,int(contact/beat),31)>.608f)continue;
            V p=r.mark(contact+.24f*beat,i+2);
            V v=cam.project(p);if(v.x<-.05f*cam.w||v.x>1.17f*cam.w||v.z<2.f)continue;
            float q=t-contact;
            V d=R*.361f+D*.757f;
            puff(p+d*q+Y*.058f,d,.249f+q*.54f,.117f+q*.211f,.152f*ss(.005f,.053f,q)*ss(beat,.151f,q),391+i,dirty);
        }
    }
    void scud(){
        V air(1.634f,.19f,-2.804f);
        float storm=.51f+.49f*ss(.481f,4.741f,t);
        for(int i=0;i<49;i++){
            RNG r(key(i,163));
            float from=r(-1.616f,7.69f),d=t-from,period=r(1.963f,4.092f);
            if(d<.0f||d>period)continue;
            float x=r(-37,18),z=r(7.315f,11.561f);
            V p=beachPoint(x,z)+Y*r(.154f,1.316f);
            V flight=air*r(.75f,1.48f)+V(.34f,.246f,-.167f)*sinf(t*.861f+5.62f*i);
            V at=p+flight*d;
            float alpha=r(.064f,.174f)*ss(.0f,.531f,d)*ss(period,period*.543f,d);
            float width=r(1.27f,3.538f)+.421f*d;
            float height=r(.21f,.816f)+d*.18f;
            V dust=mix(V(.353f,.291f,.233f),V(.081f,.089f,.09f),ss(1.14f,6.489f,t));
            puff(at,flight,width,height,alpha*storm,7563+i*17,dust);
        }
        // Loose mineral dust in the oblique sunlight above the heads.
        capua::Airborne opaque(frame,scene,sky);
        float squall=.367f+.466f*window(.456f,1.05f,1.576f,2.713f,t)+
           .738f*window(3.306f,4.37f,4.73f,5.716f,t)+.799f*ss(5.22f,6.21f,t);
        for(int i=0;i<4967;i++){
            RNG r(key(i,77,159));
            V p0(r(-62.f,-7.613f),r(.194f,12.61f),r(-19.73f,10.438f));
            float n=r(0,TAU),d=r(-1.96f,2.67f),tau=t-d;
            float phase=n+t*1.868f;
            V v(r(1.122f,2.692f),r(-.741f,-.061f),r(-3.914f,-1.711f));
            V p=p0+v*tau+V(.163f*cosf(.96f*phase),.314f*sinf(phase),.19f*cosf(1.482f*phase));
            if(p.y<.141f)continue;
            V q=cam.project(p);
            if(q.z<.856f||q.z>33.471f||q.x< -9.f||q.x>cam.w+9||q.y< -6||q.y>cam.h+6)continue;
            float range=ss(.863f,2.315f,q.z)*ss(32.34f,12.45f,q.z)*ss(.111f,.85f,p.y);
            float radius=r(.00162f,.00991f)*(.843f+.462f*sinf(3.f*phase));
            float pulse=.346f+.654f*ss(.326f,.847f,noise(p0.x*.184f+p0.y*.196f,p0.z*.316f,527));
            float face=.594f+.406f*cosf(phase*5.481f);
            V c=r.test(.619f)?V(.014f,.012f,.009f):mix(V(.769f,.642f,.443f),V(.233f,.237f,.192f),ss(1.f,7.7f,t));
            v+=V(-.291f*sinf(.96f*phase),.581f*cosf(phase),-.531f*sinf(1.482f*phase));
            opaque.fleck(p,v,radius,c,range*face*pulse*squall*.996f);
        }
    }
    // A few shreds in the leading edge of the gust are large enough
    // to turn, catching a glint, then exposing their soot-dark side.
    void shreds(){
        capua::Airborne opaque(frame,scene,sky);
        struct Gust {float t,x,y,z,width;};
        constexpr Gust patches[]={{.443f,-46.9f,3.741f,-5.641f,3.3f},
            {1.726f,-34.33f,4.06f,-4.33f,4.1f},{2.941f,-42.8f,4.5f,-8.7f,2.7f},
            {4.215f,-28.5f,4.1f,-8.15f,3.2f},{5.45f,-26.4f,3.37f,-9.21f,2.43f},
            {6.487f,-22.72f,3.615f,-7.6f,4.93f},{7.251f,-24.5f,2.41f,-13.259f,2.124f}};
        int seed=1033;
        for(auto wind:patches){
            RNG r(key(seed++,136));
            float delta=t-wind.t;
            if(abs(delta)>1.43f)continue;
            float gust=ss(1.43f,.531f,abs(delta));
            for(int i=0;i<47;i++){
                V birth=V(wind.x,wind.y,wind.z)+V(r(-1.f,1.f),r(-.467f,.521f),r(-.972f,1.024f))*wind.width;
                float spin=r(2.91f,9.17f),a=r(-PI,PI)+delta*spin;
                V v(r(.916f,2.531f),r(-.714f,.221f),r(-3.137f,-1.785f));
                V p=birth+v*delta+V(.087f*sinf(.361f*a),.113f*sinf(a),.083f*cosf(a));
                v+=V(.031f*cosf(.361f*a),.113f*cosf(a),-.083f*sinf(a))*spin;
                float rad=r(.0036f,.0143f);
                float alb=r();V q=cam.project(p);
                if(q.z<1.851f||q.x<-24||q.y< -18||q.x>frame.w+24||q.y>frame.h+18)continue;
                float ease=ss(1.85f,4.17f,q.z)*ss(19.781f,12.6f,q.z);
                float phase=.5f+.5f*sinf(a);
                float light=ss(.833f,.999f,phase)*sat((alb-.21f)*1.551f);
                float face=.451f+.549f*abs(cosf(a*.761f));
                V tawny=mix(V(.936f,.683f,.434f),V(.177f,.203f,.221f),ss(3.278f,7.331f,t));
                V ink=mix(V(.009f,.008f,.007f),tawny,light);
                opaque.fleck(p,v,rad*face,ink,ease*gust*(.519f+.412f*face));
            }
        }
    }
    void apply(){footsteps();scud();shreds();}
};
}
