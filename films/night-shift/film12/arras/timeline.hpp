#pragma once
#include "rider.hpp"
#include "margins.hpp"
#include "../dog/dog.hpp"
namespace arras {
constexpr float gDog=288,stepDog=gDog*4.25f,bead=gDog*.1175f;
constexpr float impact=149.f/24,catchTime=161.f/24,stretchTime=169.f/24;
struct Key {float t,v;};
// A shape-preserving Hermite curve for camera gestures.  Extrema are level.
inline float shape(float t,std::initializer_list<Key> h){
    auto p=h.begin(),e=h.end();
    if(t<=p->t)return p->v;if(t>=e[-1].t)return e[-1].v;
    auto slope=[&](const Key* q){
        if(q==p||q==e-1)return 0.f;
        float a=(q[0].v-q[-1].v)/(q[0].t-q[-1].t),b=(q[1].v-q[0].v)/(q[1].t-q[0].t);
        return a*b<=0?0.f:2*a*b/(a+b);
    };
    auto q=p;while(q[1].t<t)++q;
    float dt=q[1].t-q[0].t,u=(t-q[0].t)/dt;
    return lerp(q[0].v,q[1].v,smooth(u))+dt*u*(1-u)*((1-u)*slope(q)-u*slope(q+1));
}
inline float advance(float t,float a,float b){
    if(t<a)return 0;if(t>=b)return t-.5f*(a+b);
    float u=(t-a)/(b-a);return (b-a)*u*u*u*(1-.5f*u);
}
inline double runPhase(float t){
    struct Tempo{float from,to,rate;};
    static constexpr Tempo times[]={{.28f,1.4f,1.42f},{2.4f,3.12f,1.7f},{3.97f,4.75f,1.31f},
      {4.85f,5.83f,.73f},{6.53f,7.1f,.66f},{7.04f,8.25f,1.68f},{8.66f,9.83f,2.08f},{10.32f,11.26f,1.48f},
      {11.64f,12.28f,1.76f},{12.36f,13.42f,2.02f},{13.8f,14.79f,2.36f},{15.1f,15.63f,2.25f}};
    float prev=2.25f;double from=t*prev;
    for(auto p:times){from+=(p.rate-prev)*advance(t,p.from,p.to);prev=p.rate;}
    return from-.3068*ease(7.47f,15.35f,t);
}
inline float progress(float t){return float(stepDog*runPhase(t));}
struct Track {
    static constexpr int N=18100;std::array<V,N> s;std::array<float,N> dir;
    float start=progress(6.87f),end=progress(8.15f),top=baseY-17;
    float tangent(float q)const{
        if(q<=start)return 0;
        if(q<end){float u=(q-start)/(end-start);return asinf((2*top/(end-start))*sq(sin(pi*u)));}
        if(q<=progress(10.93f)||q>=progress(15.47f))return 0;
        return shape(q,{{progress(10.93f),0},{progress(11.29f),-.16f},{progress(11.81f),-.835f},{progress(12.08f),-1.02f},
            {progress(12.47f),-.58f},{progress(12.82f),.11f},{progress(13.43f),1.005f},{progress(13.62f),1.12f},
            {progress(13.95f),.55f},{progress(14.16f),-.14f},{progress(14.54f),-.82f},{progress(14.8f),-.68f},
            {progress(15.21f),-.08f},{progress(15.47f),0}});
    }
    Track(){
        double x=0,y=0;
        for(int i=0;i<N;i++){
            float a=tangent(i*2);dir[i]=a;s[i]={(float)x,(float)y};V f=polar(tangent(i*2+1),2);
            x+=f.x;y+=f.y;
        }
    }
    V at(float q)const{
        if(q<=start)return {q,0};
        float i=q*.5f;if(i>=N-1)return s.back()+V{q-(N-1)*2,0};
        return lerp(s[int(i)],s[int(i)+1],fract(i));
    }
    float angle(float q) const{
        float i=q*.5f;if(i<0||i>=N-1)return 0;
        return lerp(dir[int(i)],dir[int(i)+1],fract(i));
    }
};
inline const Track ride;
inline V at(float t){return ride.at(progress(t));}
struct ShieldBeat{
    static constexpr float mag=2.087f,floor=-115,addr=1030.f;
    V boss,hit;float x;
    static Horse player(Brush b,float t){
        float q=t-impact,fling=bell(q,0,.076f,.15f,.45f);
        float recoil=fling-.14f*bell(q,.25f,.41f,.49f,.65f);
        return Horse(b,1,Role::Shield,4,t,.518f+q*890/(688*mag),
                     bell(q,-.92f,-.29f,.39f,.95f),bell(q,.10f,.53f,.829f,1.154f)*.956f,
                     bell(q,-.03f,.12f,.57f,.94f),recoil);
    }
    ShieldBeat(Brush b){
        Horse h=player(b,impact);V p=Rider(h).boss;
        x=progress(impact)+addr-p.x*mag;
        boss=V{x,floor}+p*mag;
        hit=boss+V{-35,12};
    }
    void draw(const Brush& world,float t)const{
        V a={x+(impact-t)*890.f,floor};
        auto b=world.sub(a,mag,0,1,739);
        if(b.on({0,-304},634))knight(player(b,t));
    }
};
inline float firstBounce(){return (540.f+sqrt(540.f*540.f+4*920*(228-bead)))/1840.f;}
inline float lastBounce(){return 16.f+(540.f-sqrt(540.f*540.f+4*920*(228-bead)))/1840.f;}
inline float flight(float a,float b,float t,float altitude,float y0=-bead,float y1=-bead){
    float u=clamp((t-a)/(b-a));return lerp(y0,y1,u)-4*altitude*u*(1-u);
}
// The released braid carries the footfalls. At a contact it yields locally;
// two smaller pulses run away along the free length in opposite directions.
// Each pulse is located on the arc of the cord, independent of the camera.
inline float ballLead(float t){
    float z=lastBounce();
    return shape(t,{{8.26f,833},{9.06f,732},{9.79f,474},{10.58f,777},{11.3f,978},
              {12.27f,680},{12.93f,818},{13.75f,712},{14.42f,911},{15.19f,571},
              {15.47f,424},{z,508+245*(z-16)},{16,508}});
}
struct ContactWave {float t,s,force;bool paw;};
inline const std::vector<ContactWave>& footfalls(){
    static const std::vector<ContactWave> strokes=[](){
        std::vector<ContactWave> e;
        constexpr float foot[]={.205f,.085f,.644f,.525f};
        for(int cycle=13;cycle<=25;cycle++)for(int j=0;j<4;j++){
            float lo=8.9f,hi=16.f,beat=cycle+foot[j];
            for(int k=0;k<18;k++){float u=(lo+hi)*.5f;if(runPhase(u)>beat)hi=u;else lo=u;}
            float t=(lo+hi)*.5f;
            auto c=dog::chase(18+t);c.phase=beat+.00031;c.x=0;c.y=0;
            auto p=dog::pose(c);float s=progress(t)+float(p.paw[j].x);
            e.push_back({t,s,(j%2?9.8f:15.2f)*(j<2?1.f:.82f),true});
        }
        for(float t:{9.25f,10.25f,11.55f,12.69f,13.875f,14.94f})e.push_back({t,progress(t)+ballLead(t),10.4f,false});
        return e;
    }();return strokes;
}
inline float dent(float s,float t){
    float free=bell(t,9.88f,10.86f,15.11f,15.49f);
    if(free<.0001f)return 0;
    float sum=0;
    for(auto e:footfalls()){
        float age=t-e.t;if(age<-.01f||age>.77f)continue;
        float rise=ease(-.009f,.038f,age);float r=abs(s-e.s);
        float load=1-ease(e.paw?.061f:.03f,e.paw?.19f:.13f,age);
        float weight=(r<530.f?load*expf(-sq(r/(e.paw?183.f:83.f))):0);
        float phase=(r-age*2856.f)/161.f;
        if(abs(phase)<3.7f){
            float pulse=cos(phase*2.39f)*expf(-sq(phase*.91f));
            weight+=.34f*pulse*sq(ease(.77f,.041f,age));
        }
        sum+=rise*e.force*weight;
    }
    return sum*free;
}
inline V contact(float s,float t){
    V p=ride.at(s);float v=dent(s,t);return v==0?p:p+perp(polar(ride.angle(s)))*v;
}
inline float attitude(float s,float t){
    if(t<=9.88f||t>=15.49f)return ride.angle(s);
    float a=ride.angle(s);float change=(dent(s+158,t)-dent(s-158,t))/316.f;
    return a+.45f*change;
}
struct Movement {
    float t,q,tilt,zoom,roll,bend,shock,duck,catchX;
    V root,sight,ball;X lens;
    ShieldBeat hit;
    Movement(Frame& f,float seconds):t(seconds),hit(Brush(f,{})){
        q=progress(t);root=contact(q,t);
        // The spine spans nearly a shoulder height of running line. As
        // the forefeet decelerate in a trough the pelvis is still coming
        // downhill. Pitch the body along that chord, never at one point.
        float sweep=ride.angle(q-256)-ride.angle(q);
        tilt=attitude(q,t)+std::clamp(.55f*sweep,-.13f,.267f);
        shock=bell(t,impact-.01f,impact+.042f,impact+.068f,impact+.21f);
        bend=bell(t,catchTime-.08f,stretchTime,stretchTime+.01f,7.51f);
        duck=.6f*bell(t,2.52f,2.79f,3.12f,3.36f)+bell(t,6.62f,7.11f,7.95f,8.31f)+.93f*bell(t,9.03f,9.46f,9.87f,10.22f);
        catchX=hit.hit.x+47;
        ball=orb();
        zoom=shape(t,{{0,1},{.255f,1},{.63f,.89f},{1.37f,.541f},{1.99f,.404f},{2.44f,.423f},
             {3.16f,.525f},{3.71f,.464f},{4.38f,.502f},{5.16f,.567f},{5.75f,.665f},{6.29f,.773f},
             {7.13f,.956f},{7.76f,.712f},{8.37f,.557f},{8.89f,.645f},{9.62f,1.021f},{10.23f,.808f},
             {11.13f,.54f},{11.87f,.676f},{12.66f,.576f},{13.46f,.654f},{14.16f,.46f},{14.78f,.645f},
             {15.26f,.865f},{15.7f,1},{16,1}});
        roll=shape(t,{{.25f,0},{1.42f,.011f},{2.18f,-.016f},{3.3f,.022f},{4.26f,-.012f},{5.72f,.017f},
             {6.23f,-.021f},{6.91f,.05f},{7.54f,-.176f},{8.43f,.037f},{9.54f,-.034f},{10.4f,.065f},
             {11.84f,.27f},{12.82f,.024f},{13.62f,-.31f},{14.33f,.159f},{14.76f,.25f},{15.68f,0}});
        float x=shape(t,{{.25f,831},{1.09f,734},{2.12f,812},{3.12f,697},{4.41f,743},{5.35f,775},{6.23f,676},
            {6.94f,836},{7.72f,762},{8.41f,724},{9.74f,825},{10.94f,657},{12.14f,832},{13.62f,685},
            {14.34f,814},{15.1f,753},{15.7f,831}});
        float y=shape(t,{{.25f,792},{1.23f,862},{2.085f,802},{2.78f,844},{3.62f,873},{4.53f,838},{5.14f,817},
             {6.16f,818},{6.85f,626},{7.39f,609},{7.91f,752},{8.52f,769},{9.55f,815},{10.46f,775},
             {11.29f,762},{12.03f,800},{12.75f,648},{13.54f,526},{14.01f,572},{14.75f,813},{15.7f,792}});
        sight={x+8*shock,y-6*shock};V u=polar(roll,zoom*f.px),v=perp(u);
        lens={sight*f.px-u*root.x-v*root.y,u,v};
    }
    V orb()const{
        float a=firstBounce();
        if(t<=a){auto r=dog::matchBall(0,t);return root+V{float(r.x-831),float(r.y-792)};}
        if(t<=impact){
            float dx=shape(t,{{a,508+245*a},{1.47f,985},{2.4f,1183},{3.09f,815},{3.86f,1116},{4.57f,978},{5.18f,586},{5.5f,646},{impact,hit.hit.x-progress(impact)},{impact+.5f,1248}});
            float y=t<=2.25f?flight(a,2.25f,t,385):t<=3.79f?flight(2.25f,3.79f,t,392):
                t<=5.125f?flight(3.79f,5.125f,t,261):flight(5.125f,impact,t,235,-bead,hit.hit.y);
            return {root.x+dx,y};
        }
        if(t<catchTime){
            float u=(t-impact)/(catchTime-impact);
            return {lerp(hit.hit.x,catchX,u)-115*u*(1-u),flight(impact,catchTime,t,45,hit.hit.y,ruleY-bead-16)};
        }
        if(t<7.35f){
            float u=ease(catchTime,stretchTime,t),v=ease(stretchTime,7.35f,t);
            return {lerp(catchX+94*u,at(7.35f).x+661,v),lerp(ruleY-bead-16+109*u,112,v)};
        }
        if(t<8.26f){
            float lead=shape(t,{{stretchTime,382},{7.35f,661},{7.81f,940},{8.26f,833}});
            return {root.x+lead,flight(7.35f,8.26f,t,99,112,ride.top-bead)};
        }
        float z=lastBounce();
        if(t>=z){
            auto p=dog::matchBall(1,t-16);return root+V{float(p.x-831),float(p.y-792)};
        }
        float lead=ballLead(t);
        float h=-(t<9.25f?flight(8.26f,9.25f,t,194):t<10.25f?flight(9.25f,10.25f,t,145):
             t<11.55f?flight(10.25f,11.55f,t,296):t<12.69f?flight(11.55f,12.69f,t,234):
             t<13.875f?flight(12.69f,13.875f,t,202):t<14.94f?flight(13.875f,14.94f,t,327):flight(14.94f,z,t,129));
        V r=contact(q+lead,t);V normal=perp(polar(attitude(q+lead,t)));
        return r-normal*h;
    }
    float front() const{
        if(t<catchTime)return catchX;
        float lead=shape(t,{{catchTime,0},{7.09f,88},{7.39f,423},{7.81f,513},{8.59f,541},{9.64f,331},{10.58f,627},{11.37f,1357},{12.42f,2144}});
        return (t<7.39f?lerp(catchX,ball.x,ease(7.04f,7.39f,t)):ball.x)+lead;
    }
    dog::Cue cue()const{
        auto c=t<.32f?dog::match(0,t):t>15.6f?dog::match(1,t-16):dog::chase(18+t);
        c.x=0;c.y=0;c.g=gDog;
        c.phase=t<.3f||t>15.625f?c.phase:runPhase(t);
        if(duck>.0001f){c.move=dog::Move::Duck;c.u=duck;}
        float worry=bell(t,5.04f,5.85f,6.41f,6.93f);
        float startled=bell(t,6.1f,6.25f,6.38f,6.69f);
        float glint=bell(t,7.96f,8.26f,8.69f,9.1f);
        c.ears=.69f*worry+startled+.65f*glint-.52f*duck;
        c.lift=.16f*worry+.07f*startled;
        c.pitch=-.26f*worry+.12f*duck-.14f*glint;
        c.gaze=-.64f*worry+.27f*duck+.07f*glint;
        if(t>.28f&&t<15.59f){
            V mark=rot(ball-root,-tilt);
            float on=bell(t,.28f,.66f,15.24f,15.59f);
            if(on<.995f){
                auto base=dog::pose(c);auto watch=c;watch.lookAt(mark.x,mark.y);
                auto active=dog::pose(watch);c.pitch+=(active.rig.head-base.rig.head)*on;
                c.gaze+=(active.rig.gaze-base.rig.gaze)*on;
            }else c.lookAt(mark.x,mark.y);
            if(startled>.03f)c.mouth=.44f+.45f*startled;
            if(t>10.63f&&t<14.86f)c.tongue=.79f;
        }
        if(t>6.44f&&t<15.48f){
            auto p=dog::pose(c);
            static constexpr float start[]={.205f,.085f,.644f,.525f},end[]={.375f,.253f,.821f,.697f};
            for(int i=0;i<4;i++){
                float u=fract(c.phase),blend=bell(u,start[i]-.044f,start[i],end[i],end[i]+.045f);
                if(p.planted[i])blend=1;
                float dx=p.paw[i].x,freeHeight=max(0.f,-float(p.paw[i].y));
                V d=rot(contact(q+dx,t)-root,-tilt);
                // A swinging paw must also clear the uphill part of the arc.
                // Preserve the planted contact velocity through both bends.
                float load=min(0.f,d.y*(1-blend)+.32f*freeHeight);
                float fit=max(blend,abs(load)/max(1.f,abs(d.y)));
                c.pad[i]=dog::P{(d.x-dx)*fit/gDog,(d.y*blend+load)/gDog};
            }
        }
        return c;
    }
    dog::Pose run()const{
        auto c=cue();auto p=dog::pose(c);
        if(t<=6.42f||t>=15.59f)return p;
        // On contact the toes roll with the slope of the cord.
        for(int i=0;i<4;i++){
            float dx=p.paw[i].x-c.pad[i].x*gDog;
            float gap=c.pad[i].y*gDog-p.paw[i].y;
            float weight=1-ease(0,42,gap);
            p.rig.leg[i].toe+=std::clamp(ride.angle(q+dx)-tilt,-.59f,.59f)*weight;
        }
        // The tail trails the arc a fraction later than the pelvis.
        // Rotate its individual links without changing their lengths.
        auto base=p.rig.tail[0];
        for(int i=1;i<=4;i++){
            auto prev=base; base=p.rig.tail[i];
            float dx=.5f*gDog*(base.x+prev.x);
            float turn=std::clamp(ride.angle(q+dx)-tilt,-.614f,.713f);
            float flex=(.458f+.038f*i)*ease(15.59f,15.39f,t);
            p.rig.tail[i]=p.rig.tail[i-1]+dog::rotate(base-prev,turn*flex);
        }
        p.tailTip=p.c.at(p.rig.tail[4]);return p;
    }
};
}
