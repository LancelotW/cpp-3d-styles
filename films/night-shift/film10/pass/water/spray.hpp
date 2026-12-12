#pragma once
#include "showers.hpp"
namespace water {

// Sample the historical wheel poses, including slip. Wakes separate from the
// body as it turns. Water in mid-air never rotates with the current chassis.
struct Trail {
    struct Pose:Basis {float speed,load,water;};
    static constexpr int Hz=100,N=168;
    std::array<Pose,N> samples;
    void init(const Scene &s,int id){
        for(int i=0;i<N;i++){
            float t=s.time-i*(1.f/Hz);
            Car c=drive(t,id);
            auto &p=samples[i];
            p.p=c.p;p.f=c.f;p.r=c.r;p.u=c.u;
            p.speed=c.speed;
            p.load=.85f+.21f*c.brake+.55f*std::abs(c.steer);
            float lane=c.x+.14f;
            p.water=.70f+.34f*noise(lane*1.7f,c.station*1.4f,71)+.23f*noise(lane*.66f,c.station*.54f,104);
            if(std::abs(c.station-paving.rumble)<2.42f&&c.x<0)p.water+=.42f;
        }
    }
    Pose get(float age)const{
        float q=age*Hz;int i=std::clamp(int(q),0,N-2);float t=one(q-i);
        auto &a=samples[i],&b=samples[i+1];
        Pose p;
        p.p=mix(a.p,b.p,t);p.r=mix(a.r,b.r,t);p.f=mix(a.f,b.f,t);p.u=mix(a.u,b.u,t);
        p.speed=mix(a.speed,b.speed,t);p.load=mix(a.load,b.load,t);p.water=mix(a.water,b.water,t);
        return p;
    }
};
// Each outside tread groove releases a thin fan in the curved air under the
// sill. Life, position and the phase of each roll depend on emission time.
// The fine beads separate rapidly from the heavier water still in the sheet.
inline void streamers(Air &air,Vapor &mist,const Trail &trail,uint32_t seed,int side,bool rear,
                      float center,float axle,float width){
    Scene &s=air.s;
    const auto &now=trail.samples[0];
    V eye=now.local(s.cam.p);
    float near=ramp(18.f,3.1f,len(eye))*ramp(2.f,-1.1f,eye.z);
    if(near<.03f||now.speed<1.f)return;
    int count=rear?6:3;
    constexpr int rate=394;
    int last=int(std::floor(s.time*rate));
    for(int lane=0;lane<count;lane++){
        uint32_t batch=scramble(seed+lane*8793u+7972u);
        float cut=roll(batch+7);
        float origin=(lane+.35f)/count;
        float strand=side*width*(.70f*origin-.18f);
        float dragTime=.025f+.034f*roll(batch+9);
        float limit=(.157f+.061f*cut)*(rear?1.f:.69f);
        float phase=TAU*roll(batch+4);
        for(int j=0;j<=int(limit*rate);j++){
            int serial=last-j;
            uint32_t h=scramble(batch+uint32_t(serial)*8963u);
            float t=(s.time*rate-serial-.52f*unorm(h))/rate;
            if(t<.0005f)continue;
            auto pose=trail.get(t);
            float emit=s.time-t;
            float wave=std::sin(48.3f*emit+phase+.56f*std::sin(129.3f*emit));
            float pulse=.58f+.4f*wave+.19f*std::sin(131.4f*emit+.3f*phase);
            float mass=near*pose.load*pose.water*ramp(2.f,25.f,pose.speed)*ramp(limit,.036f,t);
            if(mass*pulse<.013f)continue;
            float drag=std::exp(-t/dragTime),travel=dragTime*(1-drag);
            float out=(.021f+.109f*origin+.029f*wave)*pose.speed;
            float rise=(.050f+.158f*cut+.024f*wave)*pose.speed;
            float down=9.81f*dragTime;
            float swirl=17.71f*t+.53f*wave+phase;
            float rollRadius=(.06f+.12f*cut)*ramp(.006f,.15f,t);
            float x=center+strand+side*(out*travel+rollRadius*std::sin(swirl));
            float y=.014f+(rise+down)*travel-down*t+rollRadius*.55f*std::cos(swirl);
            if(y<.0007f)continue;
            V p=pose.point(x,y,axle-.08f+pose.speed*.047f*travel);
            if(!s.visible(p,.132f))continue;
            V view=s.cam.p-p;
            float range=len(view);
            if(range<.16f)continue;
            V scene=air.scatter(p,view/range,true);
            float dim=1/(1+3.8f*max3(scene));
            float concentration=mass*pulse*dim*(rear?1.f:.62f);
            float radius=.006f+.19f*t+.007f*(1-wave);
            V axis=pose.f*(.009f+.96f*pose.speed/rate)-pose.r*(side*out*drag/rate)-pose.u*(((rise+down)*drag-down)/rate);
            V glow=scene*.72f+V(.088f,.151f,.228f);
            mist.puff(p,axis,radius,glow,.157f*concentration,roll(h+31));
            int grains=1+int(4*roll(h+34));
            for(int k=0;k<grains;k++){
                uint32_t r=scramble(h+2171u*k);
                float scatter=(.011f+.41f*t)*(.47f+sq(roll(r+18)));
                float u=unorm(r)-.5f,v=roll(r+1)-.5f;
                V at=p+pose.r*(u*scatter*2)+pose.u*(v*scatter*1.7f)+pose.f*((roll(r+2)-.50f)*.11f);
                if(y+v*scatter*1.7f<=0)continue;
                V velocity=pose.dir({side*out*drag+u*.44f,(rise+down)*drag-down+v*.47f,pose.speed*.047f*drag});
                float rad=.000161f+.00071f*sq(roll(r+9));
                float flicker=roll(r+14);
                V catchLight=(scene*.78f+V(.255f,.422f,.647f))*(concentration*(.73f+9.3f*sq(flicker)));
                air.streak(at,velocity,rad,catchLight,.006f+.11f*sq(roll(r+63)),air.softness(range)*.63f,.017f+.028f*flicker);
            }
        }
    }
}
inline void atomise(Air &air,Vapor &mist,int id){
    Scene &s=air.s;
    if(s.time>(id?58.45f:59.2f))return;
    Trail trail;trail.init(s,id);
    V behind=s.car[id].local(s.cam.p);
    float wake=ramp(-5.f,-21.f,behind.z);
    bool wide=s.shot=="bridges"||s.shot=="bend"||s.shot=="outside";
    bool detail=s.shot=="rubber"||s.shot=="inches"||s.shot=="breath";
    for(int side:{-1,1})for(int rear=0;rear<2;rear++){
        float center=side*(id?.758f:.747f);
        float axle=(rear?-1.f:1.f)*(id?1.22f:1.20f);
        float width=(rear?(id?.253f:.235f):(id?.225f:.215f));
        uint32_t seed=cell(id+1,rear+1,421481u+17827u*(side+1));
        // A low density of atomised water, convected outward by two vortices.
        // Larger and older parcels hold the wake as the camera pans off a car.
        float rate=(rear?137.f:95.f),life=rear?1.49f:.72f;
        int recent=int(std::floor(s.time*rate));
        for(int j=0;j<=int(rate*life);j++){
            int serial=recent-j;
            uint32_t h=scramble(seed+uint32_t(serial)*17713u);
            float age=(s.time*rate-serial-unorm(h))/rate;
            if(age<=0)continue;
            auto c=trail.get(age);
            if(c.speed<.62f)continue;
            float mass=ramp(.7f,22.f,c.speed)*c.load*c.water;
            float normal=age/life;
            float speed=one(c.speed/31.f);
            float fan=1-std::exp(-9.f*age);
            float lift=(.096f+.34f*roll(h+51))*(rear?1.f:.44f);
            float curl=std::sin(13.7f*age+7.9f*(s.time-age)+side+2*id);
            float wave=std::sin(54.f*(s.time-age)+1.57f*side+rear);
            float x=center+side*((roll(h+9)-.45f)*width+fan*speed*(.07f+.52f*roll(h+41))+.21f*age+.048f*curl);
            float y=.026f+lift*fan*speed+age*(.154f+.133f*roll(h+63))+.052f*fan*curl;
            float z=axle-.147f+fan*speed*(.416f*roll(h+11)-.14f);
            V p=c.point(x,y,z)+V(.28f,.01f,.090f)*age;
            float r=(.032f+.100f*fan+.291f*age)*(.81f+.55f*roll(h+3));
            if(!s.visible(p,r+.5f))continue;
            float density=(rear?.059f:.033f)*mass*ramp(1.f,.08f,normal)*(.81f+.35f*wave+.52f*roll(h+38));
            if(density<.0008f)continue;
            V lamp=air.scatter(p,norm(s.cam.p-p),true);
            V axis=c.f*(.085f+c.speed/rate*1.1f+.23f*age)+c.r*(side*.035f*fan)-c.u*.071f*fan;
            float farBoost=wide?2.61f:1.11f;
            float energy=max3(lamp);
            V scattered=lamp*(1.07f/(1+.49f*energy))+V(.009f,.016f,.025f);
            float torn=wake*ramp(.042f,.32f,age);
            if(torn>.004f){
                // The coarser water leaves rolling gaps in the wake. Keep
                // those eddies in world space while the lens pans through.
                V wind=V(.28f,.22f,.090f)*s.time;
                float eddy=turbulence((p-wind)*V(3.8f,5.7f,3.8f),394);
                float fold=turbulence((p-wind)*V(1.31f,2.83f,1.31f),424);
                float gather=ramp(.274f,.731f,.63f*eddy+.37f*fold);
                density*=mix(1.f,.164f+2.06f*gather,torn);
                r*=mix(1.f,.626f+.404f*roll(h+98),torn);
                p+=c.u*(torn*.143f*(eddy-.39f))+c.r*(torn*.197f*(fold-.5f));
            }
            mist.puff(p,axis,r*(wide?1.21f:1.f),scattered,density*farBoost*(wide?1.f:.83f),roll(h+121),torn);
            // Heavier droplets outlive the coherent sheets. Their last
            // separated highlights hang briefly in the receding wake.
            if(rear&&torn>.04f){
                float d=dot(p-s.cam.p,s.cam.f);
                float loft=torn*ramp(4.f,15.f,d)*ramp(1.16f,.46f,age)*ramp(.002f,.043f,density);
                if(loft<.02f)continue;
                float blur=air.softness(d)*.78f;
                for(int k=0;k<10;k++){
                    uint32_t b=scramble(h+72989u*k);
                    V offset(unorm(b)-.5f,roll(b+11)-.5f,roll(b+3)-.5f);
                    V q=p+c.dir(offset)*(r*1.92f);
                    V v=c.dir(V(.41f*side,.44f-.92f*age,0)+offset*.79f)+V(.28f,0,.09f);
                    float radius=.000283f+.000581f*roll(b+9);
                    float flash=1.43f+14.68f*fifth(roll(b+12));
                    V glow=(V(.128f,.187f,.241f)+scattered*2.91f)*(loft*flash);
                    air.streak(q,v,radius,glow,.14f+.43f*roll(b+86),blur,.012f);
                }
            }
        }
        if(wide||s.time>58.04f)continue;
        streamers(air,mist,trail,seed,side,rear,center,axle,width);
        // Tread jets. Stokes drag makes the small ejecta hang and the heavier
        // ballistic drops overtake them. Angular bundles break up the fans.
        float events=(rear?18380.f:8920.f)*(detail?1.34f:1.f);
        float span=rear?.395f:.235f;
        recent=int(std::floor(s.time*events));
        for(int j=0;j<=int(events*span);j++){
            int serial=recent-j;
            uint32_t h=scramble(seed+uint32_t(serial)*362437u+1820071u);
            float age=(s.time*events-serial-unorm(h))/events;
            if(age<0)continue;
            auto c=trail.get(age);
            if(c.speed<1)continue;
            float mass=ramp(1,17,c.speed)*c.load*c.water;
            float lane=roll(h+15),u=roll(h+8),v=roll(h+4);
            float size=roll(h+17);
            float tau=.016f+.081f*sq(size);
            float drag=std::exp(-age/tau),travel=tau*(1-drag);
            float emit=s.time-age;
            float band=std::sin(60.9f*emit+3.412f*lane+side+id);
            float aim=(lane<.18f?-.26f:.80f)+.52f*band+.42f*(u-.5f);
            float elevation=.057f+.26f*sq(v)+.024f*band;
            if(!rear)elevation*=.86f;
            float vy=c.speed*elevation;
            float vx=c.speed*(.015f+.155f*u)*aim*side;
            float vz=c.speed*(.034f+.167f*sq(v)-.066f*roll(h+12));
            float x=center+width*(lane-.5f)+travel*vx;
            float y=.014f+(vy+9.81f*tau)*travel-9.81f*tau*age;
            if(y<=.0004f)continue;
            float z=axle-.097f-.062f*v+travel*vz;
            V p=c.point(x,y,z)+V(.31f,0,.063f)*age;
            if(!s.visible(p,.069f))continue;
            V view=s.cam.p-p;
            float d2=norm2(view);
            if(d2<.025f)continue;
            float radius=.000179f+.00103f*sq(size);
            if(sq(radius*s.cam.focal)<.0018f*d2*sq(air.unit))continue;
            view/=std::sqrt(d2);
            V light=air.scatter(p,view);
            float q=roll(h+27);
            float intensity=(2.5f+8.3f*q*q+59.f*fifth(sq(q)))*mass;
            intensity*=ramp(span,.42f*span,age)*ramp(.12f,.38f,std::sqrt(d2));
            V vel=c.dir({vx*drag,(vy+9.81f*tau)*drag-9.81f*tau,vz*drag})+V(.31f,0,.063f);
            float blur=air.softness(dot(p-s.cam.p,s.cam.f));
            float glint=roll(h+154);
            if(glint>.59f){
                // A rolling facet is bright for only part of the shutter.
                float duty=.009f+.128f*sq(roll(h+183));
                V flash=light*V(.94f,1.18f,1.37f)+V(.044f,.092f,.15f);
                air.streak(p,vel,radius*.58f,flash*(intensity*.60f),duty,blur*.73f,.007f+.026f*roll(h+186));
            } else {
                air.streak(p,vel,radius,light*intensity,.19f+.45f*roll(h+28),blur+.41f*air.unit,.024f+.073f*roll(h+181));
            }
        }
    }
}
inline void exhaust(Air &air,Vapor &mist){
    Scene &s=air.s;
    if(s.shot!="again")return;
    auto &c=s.car[1];
    constexpr float rate=235.f;
    int recent=int(std::floor(s.time*rate));
    for(int side:{-1,1})for(int j=0;j<328;j++){
        int index=recent-j;
        uint32_t h=cell(index,side,1592);
        float age=(s.time*rate-index-unorm(h))/rate;
        if(age<0)continue;
        float t=s.time-age;
        float pulse=std::max(bell((t-70.819f)/.172f),bell((t-71.977f)/.205f));
        float wobble=std::sin(38*t+.68f*side)+.48f*std::sin(105*t+side);
        float speed=.92f+.27f*wobble+pulse*3.94f;
        float travel=.255f*(1-std::exp(-age/.255f))*speed;
        float r=(.017f+.075f*travel+.129f*age)*(.76f+.48f*roll(h+9));
        float x=.538f+side*.071f+r*(.74f*roll(h+12)-.37f)-.067f*age;
        float y=.197f-.039f*travel+.219f*age*age+.13f*r*wobble+.47f*r*(roll(h+6)-.5f);
        V p=c.point(x,y,-2.213f-travel);
        float density=(.0037f+.039f*pulse)*ramp(1.13f,.11f,age)*ramp(.020f,.082f,age)*(.59f+.78f*roll(h+3));
        V L=air.scatter(p,norm(s.cam.p-p),true)*.26f+V(.079f,.106f,.139f);
        mist.puff(p,c.f*(.014f+r*.44f)-c.u*(r*.24f),r,L,density);
    }
}
inline void atmosphere(Scene &s){
    Air air(s);
    if(s.time<59.22f||s.shot=="again"){
        Vapor vapor(s);
        if(s.time<59.22f)for(int i=0;i<2;i++)atomise(air,vapor,i);
        exhaust(air,vapor);
        vapor.finish();
    }
    rain(air);
    splash(air);
}
}
