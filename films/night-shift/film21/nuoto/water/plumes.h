#pragma once
#include "airpath.h"
#include "beads.h"
namespace water::pool {
// The opening in the water closes from both sides. Some of the air is
// pulled down by the moving body, some is trapped at the throat of the
// cavity. After the initial deceleration it rises at a rate determined by
// bubble size. All ages are measured from the actual release exposure.
struct Entrained {
    Beads& b;
    const Impact& hit;
    // The circulation about the edge of each collapsing ring rolls
    // incoming water under itself. Work in a meridional section. Rotate
    // the section about the moving core, then fold over the fine scale
    // with a divergence-free field of small cross currents.
    inline V eddy(V point,int dad,float dt)const{
        float t=hit.age,side=sideOf(dad);
        V source=landing(dad);
        float wet=1.f-expf(-2.85f*dt);
        float stretch=ramp(.137f,2.289f,dt);
        V p=point-source;
        float x=p.x,y=p.y,z=p.z;
        float s=sinf(3.84f*p.y-1.183f*t+dad);
        p.x+=wet*(.097f*s+.073f*sinf(6.373f*z-1.53f*t));
        p.y+=wet*(.077f*sinf(7.82f*x+.817f*t+z*.64f)+.054f*sinf(8.47f*z-1.23f*t+x));
        p.z+=wet*(.098f*cosf(7.61f*y+1.81f*t+.74f*dad)+.092f*sinf(5.1f*x-.693f*t-dad));
        for(int k=0;k<3;k++){
            float h=(k==0?-.427f:k==1?-1.33f:-2.533f)+.112f*s+.076f*stretch;
            if(fabsf(p.y-h)>.873f)continue;
            V axis={.081f+.149f*k+.057f*t,h,side*(.062f+k*.04f)};
            V a=p-axis;
            float r=hlen(a)+.0001f;
            float R=(dad?.284f:.212f)+.057f*stretch;
            float reach=(k==0?.348f:.318f)*(dad?1.f:.831f);
            float flow=(k==0?1.914f:k==1?-1.961f:1.64f)*wet*bell((r-R)/reach)*bell(a.y/(reach*1.37f));
            flow*=ramp(.0f,.119f,r);
            float co=cosf(flow),si=sinf(flow);
            float rho=R+(r-R)*co-a.y*si;
            p=axis+flat(a)*(rho/r)+Y*(co*a.y+(r-R)*si);
        }
        p+=V(.041f*stretch,.017f*wet,side*(.123f*stretch+.106f*s*stretch));
        return source+p;
    }
    inline void bubbles(int dad)const{
        float t=hit.age;
        if(t<.012f||t>4.16f)return;
        float sign=sideOf(dad);
        int n=dad?412:289;
        for(int i=0;i<n;i++){
            Random rng{uint32_t(4353753+1398671*dad+44879*i)};
            float u=(i+rng())/n;
            float family=rng();
            bool closure=family<.262f,lower=family>.819f,leg=family>.92f;
            float radius=dad?.181f:.118f;
            float at=closure?(dad?.206f:.162f)+.541f*u*u:
                (leg?.016f:lower?(dad?.081f:.054f):(dad?.116f:.084f))+.717f*(.48f*u+.52f*u*u);
            float dt=t-at;
            if(dt<=.0f||dt>=3.92f)continue;
            auto path=milo::jumperAt(waterHit+at,dad);
            V source;
            if(closure){
                source=landing(dad)+X*(.091f+.167f*u)-Y*(.027f+.52f*u*u);
            }else if(lower){
                source=mix(path.feet,path.hip,leg?rng(.014f,.414f):rng(.412f,1.f));
                radius*=.718f;
            }else source=mix(path.shoulder,path.head,rng(-.517f,.889f));
            if(source.y>.123f)continue;
            float force=closure?(.951f-.56f*u):(.93f-.714f*ramp(.061f,.563f,at));
            float spread=1.f-expf(-2.73f*dt);
            float plunge=(1.f-expf(-7.813f*dt))*force;
            float shift=force*rng(.242f,.672f)*(closure?.62f:1.f);
            float wide=(.745f+.473f*rng())*(.76f+.24f*cosf(u*12.471f+dad*1.57f));
            float wake=window(dt,.001f,.041f,1.074f,3.494f);
            float depth=clip(-source.y*.713f);
            float fold=.26f+.93f*depth;
            float theta=sign*(1.49f+u*13.54f+4.37f*spread+1.436f*sinf(13.74f*u+dad));
            float flank=rng()<.62f?1.f:-1.f;
            theta+=rng.normal()*.77f+flank*1.707f;
            V axis=around(theta),crossing=cross(axis,Y);
            float extent=radius*(.79f+.517f*spread)*wide;
            V drift=V(.093f+.04f*rng.normal(),-shift,sign*(.07f+.051f*(1.f-depth)))*plunge;
            float roll=6.653f*u+3.84f*spread+1.417f*dad;
            drift+=V(.109f*sinf(roll*1.239f),.064f*cosf(roll*2.47f),.095f*cosf(roll*1.76f))*spread;
            V centre=source+drift+Z*(sign*spread*.054f)+axis*extent;
            float width=(dad?.181f:.132f)*(.73f+wide*.329f)*(.369f+.805f*spread)*rng(.372f,1.416f);
            float volume=(.67f+.33f*wide)*(lower?.513f:closure?.879f:1.f);
            int count=int((dad?1.11f:.951f)*rng(22,64)*(.46f+.68f*force)*volume);
            for(int k=0;k<count;k++){
                float s=rng(),pulse=rng();
                float size=.00042f+.00299f*s*s+.0087f*sqr(fourth(s));
                if(!k&&rng()<.607f*volume)size+=rng(.004f,.021f);
                float rise=std::min(.37f,.036f+.258f*sqrtf(size/.0081f))*rng(.764f,1.24f);
                float height=rise*dt;
                float turn0=theta+(.296f+.784f*spread)*rng.normal();
                V a=around(turn0);
                float expansion=width*(.81f+.191f*fold+.24f*dt);
                V p=centre+(a-axis)*extent;
                p+=expansion*(crossing*rng.normal()+axis*rng.normal()*.78f+Y*(1.73f*rng.normal()));
                p+=Y*height;
                p+=V(.027f*cosf(roll+dt*6.187f+pulse*turn),.015f*sinf(roll*2.198f+dt*7.23f+s*turn),
                     .022f*sinf(roll+dt*7.676f+pulse*turn))*spread;
                float opacity=wake*rng(.417f,.956f);
                V turn=mix(p,eddy(p,dad,dt),.488f+.566f*pulse);
                b.bubble(turn,size,opacity,pulse,t);
            }
            // Unresolved, light-scattering microbubbles stay in the same
            // vortex. These are broad, faint lobes behind the visible air.
            for(int k=0;k<3;k++){
                V v=centre+Y*(.121f*dt)+V(rng.normal(),1.87f*rng.normal(),rng.normal())*width*.811f;
                float r=width*rng(.429f,1.117f);
                float strength=wake*volume*force*rng(.021f,.101f)*ramp(.038f,.176f,-v.y);
                b.drop(mix(v,eddy(v,dad,dt),rng(.56f,1.f)),r,strength,rng(),Beads::FROTH);
            }
        }
    }
    inline void recovery(int dad)const{
        // The lace left by a foot kick and the broader, shorter coils from
        // the wrists on a pull. They run out as the suits shed their air.
        float t=hit.age;
        if(t<.226f||t>4.79f)return;
        constexpr int intervals=263;
        for(int i=0;i<intervals;i++){
            Random seq{uint32_t(4417129+4231*i+dad*1311317)};
            float at=.217f+(3.79f/intervals)*(i+seq());
            float dt=t-at;
            if(dt<0.f||dt>2.16f)continue;
            auto j=milo::jumperAt(waterHit+at,dad);
            Ports ports;ports.get(b.c,waterHit+at,dad);
#ifdef BELLINI_RECOVERY
            // Keep the timed trail attached to the same feet as the kick.
            if(dad)for(int k=0;k<2;k++){
                j.ankle[k]=ports.ankle[k];j.sole[k]=ports.sole[k];
            }
#endif
            for(int k=0;k<4;k++){
                int side=k&1;
                float dir=side?1.f:-1.f;
                Random rng{uint32_t(465809+95161*i+111721*k+dad*1914777)};
                bool leg=k<2;
                V p=leg?mix(j.ankle[side],j.sole[side],rng(.571f,1.16f)):
                        mix(ports.palm[side],ports.fingers[side],rng(.241f,.893f));
                if(p.y>0)continue;
                float beat=(leg?(dad?9.24f:11.21f):(dad?6.72f:7.44f))*at+dad*.674f;
                float swing=.661f+dir*.431f*sinf(beat+(leg?-.47f:.12f));
                float strength=window(dt,0,.034f,.76f,2.127f)*ramp(3.98f,1.23f,at);
                float advection=1.f-expf(-6.813f*dt);
                float fine=leg?.058f:.087f;
                V wake=p-j.front*(fine*advection);
                wake+=j.right*(dir*(.019f+.032f*sinf(beat))*advection);
                float width=(.021f+fine*advection+.053f*dt)*(dad?1.f:.834f);
                int count=int(rng(2.89f,7.87f)*swing*(.638f+.717f*ramp(1.77f,.312f,at)));
                for(int l=0;l<count;l++){
                    float a=rng(),phase=rng();
                    float radius=.00059f+.00329f*a*a+.00419f*fourth(a);
                    float up=dt*(.036f+.228f*sqrtf(radius/.007f))*rng(.791f,1.291f);
                    V v=wake+Y*up+V(rng.normal(),rng.normal(),rng.normal())*width;
                    v+=advection*V(.017f*cosf(beat+6.89f*dt+phase*turn),
                      .013f*sinf(8.42f*dt+beat),.026f*sinf(5.09f*dt+phase*turn+beat));
                    float disturbance=ramp(1.85f,.438f,at)*ramp(.039f,.533f,dt);
                    b.bubble(mix(v,eddy(v,dad,dt),disturbance),radius,strength*rng(.329f,.917f),phase,t);
                }
            }
        }
    }
    inline void exhale(int dad)const{
        float t=hit.t;
        float open=dad?99.31f:100.55f;
        if(t<open||t>open+3.25f)return;
        int n=dad?123:102;
        for(int i=0;i<n;i++){
            Random rng{uint32_t(88387+121031*i+dad*6715811)};
            float u=(i+rng())/n;
            float at=open+u*(dad?1.02f:1.09f);
            float dt=t-at;
            if(dt<0||dt>2.18f)continue;
            float puff=dad?
                .871f*bell((u-.171f)/.181f)+1.21f*bell((u-.438f)/.143f)+.704f*bell((u-.821f)/.123f):
                .923f*bell((u-.215f)/.182f)+.774f*bell((u-.741f)/.203f);
            if(rng()>puff+.061f)continue;
            Ports port;port.get(b.c,at,dad);
            float release=1.f-expf(-8.67f*dt);
            float curl=turn*(u*2.47f+.48f*dt);
            float speed=dad?.262f:.149f;
            V push=port.forward*(speed*(.841f+.179f*sinf(curl)))+
                port.right*((dad?.103f:-.073f)+.041f*sinf(1.817f*curl));
            V p=port.lips+push*release;
            int count=dad?int(rng(4.1f,11.83f)):int(rng(2.4f,5.84f));
            for(int j=0;j<count;j++){
                float f=rng(),s=rng();
                float scale=dad?1.f:.716f;
                float size=scale*(.00061f+.00426f*s*s+.00561f*fourth(s));
                if(!j&&rng()<.473f)size+=scale*rng(.005f,.022f)*puff;
                if(!j&&(i==16||i==57||i==84)&&dad)size+=.015f;
                float amount=clip(dt*29.f);
                float v=(.15f+.21f*sqrtf(size/.009f))*rng(.76f,1.31f);
                V zone=p+Y*(std::min(.45f,v)*dt+.056f*release);
                float radius=.006f+(.061f*release+.058f*dt)*scale;
                float phase=turn*f+11.73f*dt;
                zone+=radius*(port.right*(cosf(phase)*.487f+.63f*rng.normal())+
                      port.forward*(.317f*sinf(phase)+.604f*rng.normal())+Y*(.69f*rng.normal()));
                float energy=amount*ramp(2.18f,1.2f,dt)*rng(.61f,.99f);
                b.bubble(zone,size,energy,f,t);
            }
        }
    }
    // A handful of slow air pockets drift past the glass. These are far
    // enough in front of the swimmers to slide across the cobalt marks
    // with their own parallax as the camera rises.
    void nearLens()const{
        struct Pocket{V location;int count;float width;};
        constexpr Pocket pockets[]={
            {{-3.13f,-2.89f,-1.91f},9,.171f},{{-3.81f,-3.371f,.86f},12,.219f},
            {{-2.46f,-1.87f,-1.83f},6,.084f},{{-3.17f,-1.81f,.226f},7,.148f},
            {{-3.72f,-3.64f,-1.74f},8,.22f}
        };
        float t=hit.t-99.5f;
        for(int i=0;i<5;i++){
            auto&f=pockets[i];
            for(int k=0;k<f.count;k++){
                Random rng{uint32_t(5312291+77173*i+19841*k)};
                float u=rng(),phase=rng()*turn;
                float r=.00083f+.00432f*u*u;
                V p=f.location+V(rng.normal(),rng.normal()*1.367f,rng.normal())*f.width;
                p+=V(.089f,.087f+.19f*u,-.007f)*t;
                p+=V(.017f*sinf(3.76f*t+phase),.012f*cosf(6.281f*t-phase),.032f*sinf(7.02f*t+phase));
                b.bubble(p,r,rng(.18f,.47f),rng(),t);
            }
        }
    }
    void run()const{
        if(hit.age<.001f)return;
        if(b.c.shot==FOAM)nearLens();
        for(int actor=0;actor<2;actor++){
            bubbles(actor);
            recovery(actor);
            exhale(actor);
        }
    }
};
} // namespace water::pool
