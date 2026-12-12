#pragma once
#include "filming.hpp"
namespace pond { namespace procession {
// All travellers use a common 18 second score. Fit the paths once, checking
// swept separation, so a jump can be run backwards or cut across a shot.
inline constexpr float first=74, last=92.f;
inline constexpr int samples=289;
struct Beat {
    float start=0, duration=1;
    V delta{};
    int steps=0;
};
struct Part {
    uint32_t seed=0;
    V initial{};
    float scale=1,tint=0,value=1,bearing=0,occupation=0;
    int count=0;
    bool pair=false;
    Beat action[24]{};
};
struct Tape {
    float minz=1e4f,maxz=-1e4f,minx=1e4f,maxx=-1e4f,spacing=.15f;
    std::array<V,samples> p{};
};
struct Gen {uint32_t key=0; float operator()(){key+=0x9e3779b9u;return rnd(key);} };
inline float progress(const Beat& b,float t){
    float u=(t-b.start)/b.duration;
    return b.steps?0.82f*clamp01(u)+.18f*pulse(0,1,u):hopCoord(u);
}
inline V pathPosition(const Part& p,float t){
    V v=p.initial;
    for(int i=0;i<p.count;i++){
        const auto& b=p.action[i];
        if (t<b.start-.035f)break;
        v+=b.delta*progress(b,t);
    }
    return v;
}
// Local surges pass diagonally down a patch of road. Only animals already
// preparing a leap join it, and the disturbed patch never moves all at once.
struct Surge {float time,x,z,rx,rz,speed,along;};
inline constexpr Surge surges[]={
    {75.69f,-1.2f,5.42f,1.8f,1.8f,.153f,-.21f},
    {77.17f,-.13f,6.49f,2.91f,2.30f,.203f,.11f},
    {78.68f,1.65f,8.14f,2.88f,2.04f,.129f,-.164f},
    {80.04f,-1.71f,5.61f,2.63f,2.26f,.173f,.11f},
    {80.87f,-.75f,10.09f,3.16f,1.89f,.19f,-.127f},
    {81.87f,1.90f,7.79f,1.95f,3.43f,.113f,.19f},
    {83.31f,-.74f,5.56f,1.97f,1.52f,.16f,-.15f},
    {85.39f,1.55f,4.78f,1.72f,1.14f,.11f,.26f},
    {86.85f,1.15f,5.42f,1.37f,1.7f,.14f,.11f},
    {88.63f,-1.34f,5.51f,1.42f,2.20f,.16f,-.103f},
    {90.72f,-.72f,6.03f,1.38f,2.53f,.21f,.18f}
};
inline void chorus(Part& p){
    for(int j=0;j<(int)std::size(surges);j++){
        auto& wave=surges[j];
        V q=pathPosition(p,wave.time)-V(wave.x,0,wave.z);
        float d=sq(q.x/wave.rx)+sq(q.z/wave.rz);
        if(d>1.3f||rnd(p.seed+1131+j*461)>.937f-d*.35f)continue;
        float aim=wave.time+q.x*wave.speed+q.z*wave.along+.34f*(rnd(p.seed+2752+j*751)-.5f);
        int nearest=-1;float delta=1.31f;
        for(int k=0;k<p.count;k++){
            Beat& b=p.action[k];
            if(b.steps)continue;
            float error=fabsf(b.start-aim);
            if(error>delta)continue;
            float lower=k>0?p.action[k-1].start+p.action[k-1].duration+.23f:first-1.f;
            float upper=k<p.count-1?p.action[k+1].start-b.duration-.22f:last;
            if(aim<lower||aim>upper)continue;
            nearest=k;delta=error;
        }
        if(nearest>=0)p.action[nearest].start=aim;
    }
    float x=p.initial.x;
    for(int k=0;k<p.count;k++){
        Beat& m=p.action[k];
        float b=x+m.delta.x;
        for(float lip:{-4.516f,4.516f})if(x<lip&&b>=lip){
            // The curb is just over the height of the animal. Step off it
            // in a short arc, even for travellers otherwise on foot.
            if(m.steps){m.start+=m.duration*.27f;m.duration=.314f;m.steps=0;}
            else m.duration=std::max(m.duration,.296f);
        }
        x=b;
    }
    // A ripple of movement cannot steal the recovery phase of the preceding
    // step. Resolve this here, before fitting paths through the ensemble.
    for(int k=1;k<p.count;k++){
        auto& last=p.action[k-1];auto& cur=p.action[k];
        cur.start=std::max(cur.start,last.start+last.duration+.171f);
    }
}
inline Part prompt(uint32_t seed){
    Gen g{hash32(seed)};
    auto f=[&]{return g();};
    Part part;part.seed=seed;
    float x=-7.15f+11.55f*f();
    float z=3.47f+(f()<.756f?11.68f*f():11.71f+12.2f*f());
    part.initial={x,0,z};
    float age=f();
    part.scale=age<.171f ? .46f+.27f*f():.76f+.44f*f()+.081f*f();
    part.tint=(f()-.5f)*.62f;
    part.value=.51f+.73f*f()+.46f*f();
    if(f()<.048f){part.value*=1.31f;part.tint+=.36f;}
    part.bearing=.26f*(f()-.5f)+.143f*std::sin(z*1.49f+.63f*x);
    float actor=f(),pace=.55f+.96f*f();
    if(actor<.117f)pace*=.53f;
    part.occupation=actor;
    float time=73.16f+1.91f*f();
    while(time<last+.5f&&part.count<24){
        bool walking=f()<(actor<.29f?.79f:actor<.82f?.20f:.034f);
        float angle=part.bearing+.41f*(f()-.5f);
        float dist=0,duration=0,rest=0;
        int steps=0;
        if(walking){
            steps=2+int(6*f());
            duration=steps*(.317f+.25f*f());
            dist=(.043f+.029f*f())*steps*part.scale;
            rest=.13f+1.22f*f()*f();
        }else{
            float effort=.15f+.81f*f();
            duration=(.14f+.202f*effort)*std::sqrt(.42f+.58f*part.scale);
            dist=(.092f+.369f*effort)*(.62f+.38f*part.scale);
            rest=(.33f+2.36f*f()*f()+.62f*f())/pace;
        }
        if(f()<.146f)rest+=1.46f+f()*2.31f;
        if(f()<.23f && time>74.91f) {
            float wave=1.99f+.028f*z+.097f*x;
            float target=first+wave*std::round((time-first)/wave);
            if(fabsf(time-target)<.47f)time=mix(time,target+.27f*(f()-.5f),.75f);
        }
        part.action[part.count++]={time,duration,V(std::cos(angle)*dist,0,std::sin(angle)*dist),steps};
        time+=duration+rest;
    }
    chorus(part);
    part.pair=(actor<.31f && part.scale>1.f && rnd(part.seed+8103)<.173f);
    return part;
}
inline Part littleOne(){
    Part p;
    p.seed=1766;p.initial=V(-1.34f,0,6.25f);
    p.scale=.918f;p.tint=.11f;p.value=1.13f;p.bearing=-.075f;
    p.count=6;
    p.action[0]={75.13f,.29f,V(.25f,0,0),0};
    p.action[1]={77.18f,.36f,V(.38f,0,0),0};
    p.action[2]={80.38f,.28f,V(.13f,0,0),0};
    p.action[3]={83.12f,1.93f,V(.207f,0,-.07f),4};
    p.action[4]={87.56f,.286f,V(.293f,0,-.02f),0};
    p.action[5]={90.53f,1.25f,V(.148f,0,-.037f),3};
    return p;
}
inline Part trio(int i){
    Part p;
    p.seed=1374+i*37;
    p.scale=i==0?1.185f:i==1?.662f:1.017f;
    p.tint=i==0?.039f:i==1?.28f:-.04f;
    p.value=i==0?.816f:i==1?1.38f:.974f;
    p.bearing=i==2?-.053f:.041f;
    p.initial=V(-1.89f-i*.35f,0,3.675f+.226f*i);
    p.pair=i==0;
    auto jump=[&](float time,float d,float dist,float drift){
        p.action[p.count++]={time,d,V(dist,0,drift),0};
    };
    auto amble=[&](float time,float duration,float dist,int steps) {
        p.action[p.count++]={time,duration,V(dist,0,0),steps};
    };
    if(i==0) {
        amble(73.56f,2.86f,.39f,6);jump(77.24f,.281f,.239f,-.014f);
        amble(79.16f,1.71f,.249f,4);amble(81.79f,2.83f,.341f,6);
        jump(85.21f,.286f,.273f,.017f);amble(86.69f,2.01f,.318f,5);
        amble(89.41f,3.19f,.353f,6);
    }else if(i==1) {
        jump(74.41f,.223f,.316f,0);jump(75.17f,.214f,.266f,.029f);
        jump(76.73f,.256f,.312f,.015f);amble(77.73f,2.36f,.213f,6);
        jump(80.39f,.204f,.234f,-.012f);jump(81.44f,.226f,.242f,-.019f);
        jump(84.78f,.237f,.329f,.015f);jump(85.14f,.204f,.229f,-.027f);
        jump(86.80f,.216f,.22f,.011f);jump(87.28f,.26f,.254f,-.025f);
        jump(89.15f,.285f,.301f,.013f);amble(90.20f,1.46f,.169f,4);
    }else{
        jump(74.16f,.271f,.36f,.024f);amble(75.23f,1.63f,.263f,4);
        jump(77.68f,.265f,.331f,.011f);jump(79.25f,.338f,.462f,.015f);
        amble(80.91f,1.89f,.232f,4);jump(82.96f,.274f,.363f,.016f);
        jump(86.22f,.30f,.349f,-.044f);jump(88.58f,.32f,.396f,.03f);
        jump(90.89f,.342f,.419f,.025f);
    }
    return p;
}
// There is a dark culvert in the mountainside, at station +7.12.
// Small groups emerge along the sill, then fan out into the gutter.
inline Part fromPipe(uint32_t seed){
    Gen draw{hash32(seed+124541)};
    Part p;p.seed=seed;
    p.initial=V(-6.43f+1.17f*draw(),0,6.63f+.97f*draw());
    p.scale=.574f+.539f*draw();
    p.tint=.31f*(draw()-.41f);p.value=.92f+.39f*draw();
    p.bearing=.184f*(draw()-.5f);
    float time=73.42f+2.23f*draw(),bend=(p.initial.z-7.12f)*.38f;
    V at=p.initial;
    for(;time<92.13f&&p.count<24;){
        bool hop=draw()<.48f;
        float rest=hop?.52f+1.95f*draw():.22f+1.09f*draw();
        int steps=hop?0:2+int(draw()*4.98f);
        float length=hop?.162f+.21f*draw():steps*.061f*p.scale;
        float duration=hop?.234f+.064f*draw():steps*(.316f+.138f*draw());
        float direction=.184f*(draw()-.5f)+bend*pulse(-5.38f,-4.56f,at.x);
        float drift=length*direction;
        if(at.x< -5.27f)drift=std::clamp(at.z+drift,6.65f,7.59f)-at.z;
        V delta(length,0,drift);
        p.action[p.count++]={time,duration,delta,steps};
        at+=delta;time+=duration+rest;
    }
    chorus(p);return p;
}
// Travellers away from the culvert can be waiting in the weeds on the
// apron at the start of the take. Keep their first movement out of the wall.
inline bool apron(Part& p){
    if(p.initial.x>=-5.27f)return true;
    int i=0;
    while(i<p.count && p.initial.x+p.action[i].delta.x< -5.24f)
        p.initial+=p.action[i++].delta;
    if(i>=p.count)return false;
    auto& b=p.action[i];
    float next=-5.303f+.087f*rnd(p.seed+5555);
    float u=clamp01((next-p.initial.x)/b.delta.x);
    p.initial+=b.delta*u;
    b.delta*=1.f-u;
    b.start+=b.duration*u;
    b.duration=std::max(.128f,b.duration*(1.f-u));
    if(b.steps)b.steps=std::max(1,int(std::round(b.steps*(1.f-u))));
    if(b.delta.x<.025f){p.initial+=b.delta;i++;}
    if(i>=p.count)return false;
    if(i){p.count-=i;for(int k=0;k<p.count;k++)p.action[k]=p.action[k+i];}
    return true;
}
inline void measure(const Part& path,Tape& tape){
    tape=Tape();
    tape.spacing=.075f*path.scale;
    int move=0;V p=path.initial;
    for(int i=0;i<samples;i++){
        float t=first+(last-first)*i/(samples-1);
        while(move<path.count && t>path.action[move].start+path.action[move].duration+.034f)p+=path.action[move++].delta;
        V here=p;
        if(move<path.count)here+=path.action[move].delta*progress(path.action[move],t);
        tape.minx=std::min(tape.minx,here.x);tape.maxx=std::max(tape.maxx,here.x);
        tape.minz=std::min(tape.minz,here.z);tape.maxz=std::max(tape.maxz,here.z);
        tape.p[i]=here;
    }
}
inline bool free(const Tape& q,const std::vector<Tape>& paths) {
    if(q.minz<3.35f||q.maxz>27.9f||q.minx>4.39f||q.maxx< -5.30f)return false;
    // A little breathing room around the first toad under the rising camera.
    if(q.minz<6.99f&&q.maxz>5.72f)for(int i=0;i<1+(samples-1)*16/180;i++){
        V p=q.p[i];
        if(sq(p.x+1.48f)+sq(p.z-6.53f)<.104f||sq(p.x+1.33f)+sq(p.z-6.25f)<.048f)return false;
    }
    for(auto& r:paths) {
        float d=q.spacing+r.spacing;
        if(q.minz>r.maxz+d||r.minz>q.maxz+d||q.minx>r.maxx+d||r.minx>q.maxx+d)continue;
        V a=q.p[0]-r.p[0];
        if(dot(a,a)<d*d)return false;
        for(int i=1;i<samples;i++){
            V b=q.p[i]-r.p[i];
            if(std::min(fabsf(a.x),fabsf(b.x))<d+.08f || a.x*b.x<=0){
                V l=b-a;
                float den=dot(l,l),j=den<1e-8f?0.f:clamp01(-dot(a,l)/den);
                V near=a+l*j;
                if(dot(near,near)<d*d)return false;
            }
            a=b;
        }
    }
    return true;
}
struct Procession {
    std::vector<Part> all;
    Procession(){
        std::vector<Tape> paths;paths.reserve(MaxPopulation);
        all.reserve(MaxPopulation);Tape tape;
        all.push_back(littleOne());measure(all.back(),tape);paths.push_back(tape);
        for(int i=0;i<3;i++){auto actor=trio(i);measure(actor,tape);if(free(tape,paths)){all.push_back(actor);paths.push_back(tape);}}
        for(unsigned j=0;j<580 && all.size()<27;j++){
            Part p=fromPipe(311850u+j);
            measure(p,tape);if(!free(tape,paths))continue;
            all.push_back(p);paths.push_back(tape);
        }
        for(unsigned j=0;j<21600&&all.size()<1287;j++){
            Part p=prompt(j+151206u);if(!apron(p))continue;
            V mid=pathPosition(p,81.34f);
            // A ragged change of density, with families following the same rivulets.
            float curve=mid.z+.51f*std::sin(mid.x*.84f+mid.z*.47f)+.37f*std::sin(mid.x*1.17f-mid.z*.81f);
            float band=field(V(.32f*mid.x,.79f*curve,9.89f))+.113f*std::sin(3.75f*curve+.43f*mid.x);
            if(band<.409f && rnd(j+14823)>.112f)continue;
            if(band<.46f && rnd(j+61109)>.54f)continue;
            measure(p,tape);if(!free(tape,paths))continue;
            all.push_back(p);paths.push_back(tape);
        }
    }
};
inline const Procession& flock(){static const Procession f;return f;}
#ifdef FOREST_READY
// Evaluate the same two triangles that carry the moss and reeds. The bank
// drops away enough for a flat-footed traveller to disappear into the mud.
inline float moss(float x,float z){
    auto sample=[](float i) {
        float t=i/30.f;
        return 5.384f+5.03f*t+4.42f*t*t*t;
    };
    int k=0;while(k<28 && sample(k+1)<x)k++;
    float a=sample(k),b=sample(k+1),c=floorf(z*4.f)*.25f,d=c+.25f;
    float u=clamp01((x-a)/(b-a)),v=clamp01((z-c)*4.f);
    float h=forest::wild::field(a,c)*(1.f-std::max(u,v))+forest::wild::field(b,d)*std::min(u,v);
    h+=u>v?forest::wild::field(b,c)*(u-v):forest::wild::field(a,d)*(v-u);
    float under=pulse(-.14f,.23f,x-forest::wild::nearBank(z));
    return std::max(h,forest::wild::pool(z)-.022f-.074f*under);
}
#endif
inline float curb(float x,float z=0) {
#ifdef FOREST_READY
    if(x>5.384f)return moss(x,z);
#endif
    x=fabsf(x);
    if(x<4.42f)return 0;
    if(x<4.55f)return .085f*pulse(4.42f,4.55f,x);
    if(x<4.746f)return .085f+.011f*pulse(4.55f,4.746f,x);
    if(x<4.802f)return .096f-.073f*pulse(4.746f,4.802f,x);
    if(x<5.114f)return .023f+.038f*clamp01((x-4.802f)/.312f);
    return .061f+.066f*clamp01((x-5.114f)/.270f);
}
inline Life animate(const Part& p,int id,float t) {
    Life a;a.identity=id;a.t=t;a.size=p.scale;a.hue=p.tint;a.value=p.value;a.p=p.initial;
    float phase=TAU*rnd(p.seed+923),freq=4.68f+1.71f*rnd(p.seed+181);
    if(id==1) {
        a.proportions=V(1.014f,.972f,.961f);
        a.dye=V(.937f,.97f,1.016f);
    }
    if(id>1) {
        float family=rnd(p.seed+9733u),form=rnd(p.seed+13551u);
        a.proportions=V(.928f+.149f*rnd(p.seed+43989u),.919f+.186f*form,.842f+.207f*form+.132f*family);
        a.dye=family<.18f?V(.792f,.91f,1.084f):family<.41f?V(.75f,.859f,.72f):
              family<.54f?V(1.212f,.792f,.65f):family<.67f?V(1.13f,1.032f,.817f):V(1.f);
        a.mottling=rnd(p.seed+28711u);
    }
    float ground=-5.f;
    a.breathe=.19f+.74f*sine01(phase+freq*t+.24f*sinf(.69f*t));
    float glance=(id>1&&rnd(p.seed+1467u)<.17f)?.49f:.177f;
    a.yaw=p.bearing+glance*sinf(.59f*t+phase);
    a.pitch=.038f*sinf(1.8f*t+phase)+.053f*std::sin(.54f*t+phase);
    a.bank=.023f*sinf(phase+.73f*t);
    for(int i=0;i<p.count;i++){
        auto& b=p.action[i];
        float dt=t-b.start;
        if(dt<-.57f)break;
        float u=clamp01(dt/b.duration);
        if(!b.steps && dt>=-.04f && dt<.127f) {
            a.takeoff=a.p;a.takeoff.y=curb(a.p.x,a.p.z);
            a.push=dt;a.duration=b.duration;
        }
        if(!b.steps && dt>=0.f && dt<b.duration)ground=mix(curb(a.p.x,a.p.z),curb(a.p.x+b.delta.x,a.p.z+b.delta.z),u);
        a.p+=b.delta*progress(b,t);
        if(dt>b.duration+.51f)continue;
        float turn=bell(-.42f,-.03f,b.duration+.07f,b.duration+.47f,dt);
        a.yaw=mix(a.yaw,std::atan2(b.delta.z,b.delta.x),turn);
        if(b.steps) {
            a.walk=bell(-.28f,.089f,b.duration-.061f,b.duration+.189f,dt);
            a.stride=len(b.delta)*1000.f/(a.size*b.steps);
            a.step=TAU*b.steps*progress(b,t)+.67f*phase;
            a.sway=a.walk*std::sin(a.step);
            a.bank+=.102f*a.sway;
            a.pitch+=.052f*a.walk*sinf(2*a.step-.6f);
            a.p.z+=.0044f*a.walk*std::cos(a.step);
            a.yaw-=.086f*a.sway;
            a.lift+=2.42f*a.walk*std::abs(sinf(a.step));
            a.squat+=.11f*a.walk;
        } else {
            float air=std::max(0.f,dt*(b.duration-dt));
            a.p.y+=4.77f*air;
            leapState(a,dt,b.duration);
            a.p+=V(-.005f*a.squat+.0033f*a.thump,0,0);
        }
    }
    a.terrain=curb(a.p.x,a.p.z);
    a.p.y+=ground< -4.f?a.terrain:std::max(a.terrain,ground);
    if(a.p.x< -5.16f) a.value*=mix(1.f,.119f,pulse(-5.16f,-5.77f,a.p.x));
#ifdef FOREST_READY
    if(a.p.x>5.316f) {
        float x=a.p.x,z=a.p.z;
        float blend=pulse(5.316f,5.467f,x);
        a.dx=std::clamp((curb(x+.053f,z)-curb(x-.053f,z))/.106f,-1.84f,.77f)*blend;
        a.dz=std::clamp((curb(x,z+.053f)-curb(x,z-.053f))/.106f,-.66f,.66f)*blend;
        float f=cosf(a.yaw),g=sinf(a.yaw);
        a.pitch+=atanf(a.dx*f+a.dz*g)*(.94f-.57f*a.air);
        a.bank-=atanf(a.dz*f-a.dx*g)*(.78f-.47f*a.air);
        a.value*=1.f-.34f*blend;
        float swim=pulse(-.28f,.05f,x-forest::wild::nearBank(z));
        a.p.y=mix(a.p.y,a.terrain,swim);
    }
#endif
    a.lift+=.54f*(a.breathe-.47f)+3.1f*a.drive-7.4f*a.squat-5.78f*a.thump;
    float close=std::remainder(t+phase,5.27f+phase*.48f);
    a.rightBlink=blink(close,.92f);a.leftBlink=blink(close+.021f,.95f);
    if(id==1){a.leftBlink=blink(t-74.62f,1.25f);a.rightBlink=blink(t-74.64f,1.25f);}
    a.basis();return a;
}
inline int resolution(float diameter){
    if(diameter>390)return 2;
    if(diameter>224)return 1;
    if(diameter>103)return 0;
    if(diameter>59)return -1;
    if(diameter>22)return -2;
    return -3;
}
inline Life hitch(const Life& carrier,int id){
    Life p=carrier;p.identity=id;
    p.size*=.675f;
    p.value*=1.14f;p.hue+=.16f;
    p.p=carrier.world(V(-10.f,39.69f,1.22f));
    p.pitch=carrier.pitch-.055f+.022f*sinf(3.61f*p.t);
    p.yaw+=.051f+.047f*sinf(p.t*1.81f);p.bank=carrier.bank*.68f;
    p.breathe=.41f+.28f*sinf(p.t*5.74f+id*1.12f);
    p.leftBlink=p.rightBlink=blink(std::remainder(p.t+id*.813f,6.42f),1.11f);
    p.air=p.walk=p.flight=p.drive=p.kick=p.brace=0;
    p.push=-1.f;p.duration=0;p.landing=-1.f;
    p.squat=.47f;p.lift=-.14f;p.basis();return p;
}
inline void cast(Scene& s){
    auto& all=flock().all;
    int passenger=1300;
    int counts[6]={},air=0,walking=0,n=0;
    for(int i=0;i<(int)all.size();i++){
        const Part& p=all[i];int id=i+1;
        int rider=p.pair?passenger++:0;
        V here=pathPosition(p,s.time);
        if(here.x< -6.56f)continue;
#ifdef FOREST_READY
        if(here.x>5.384f){
            if(here.z>21.98f||here.x>forest::wild::nearBank(here.z)+.245f)continue;
            here.y=curb(here.x,here.z);
        }
#else
        if(here.x>5.39f)continue;
#endif
        float pad=.19f*p.scale;
        if(!s.visible(here+V(0,.08f,0),.077f+pad))continue;
        Life& a=occupants[id];a=animate(p,id,s.time);
        if(!s.visible(a.p+V(0,.03f,0),.147f*a.size))continue;
        lastPose[id]=animate(p,id,s.time-1.f/48.f);
        float depth=std::max(.06f,dot(a.p-s.cam.p,s.cam.f));
        float diam=.141f*a.size*s.cam.focal/depth;
#ifdef WATER_READY
        if(diam>8.2f) {
            for(int k=0;k<p.count;k++){
                const Beat& b=p.action[k];
                if(b.steps)continue;
                float start=b.start,end=start+b.duration;
                if(s.time>=end&&s.time<end+.42f) {
                    V hit=pathPosition(p,end)+V(.042f*p.scale,0,.032f*p.scale);
                    if(std::abs(hit.x)<4.49f)water::impact(hit,end,.53f*p.scale*pulse(8.2f,11.7f,diam));
                }
                if(i==0 && s.time>=start&&s.time<start+.56f) {
                    V hit=pathPosition(p,start)+V(-.048f*p.scale,0,.043f*p.scale);
                    water::impact(hit,start,.72f*p.scale);
                }
            }
        }
#endif
        float choose=diam;
        if(s.shot=="goodnight"){
            // Hold topology for this fixed telephoto throughout the last take.
            float nominal=dot(pathPosition(p,86.64f)-s.cam.p,s.cam.f);
            choose=.135f*a.size*(1.98f*s.w)/std::max(.07f,nominal);
            choose*=mix(.72f,.98f,pulse(3.81f,7.45f,nominal));
        }
        int lod=resolution(choose);
        if(i!=0&&lod>0&&depth>.97f)lod=0;
        if(id==1 && s.shot=="pilgrims" && s.time<76.54f){
            // Hold the leading animal's topology through its whole first leap
            // and the front part of the pull away, at every preview size.
            lod=2;
            Life quiet=animate(p,id,74.06f);quiet.breathe=.49f;
            closePerformer(s,a,lastPose[id],quiet,id);
        } else {
            Sculpt sc{s,a,id,lod};
            body::sculpt(sc);limbs::sculpt(sc);
        }
        if(rider&&rider<MaxPopulation-1){
            auto& passenger=occupants[rider];passenger=hitch(a,rider);lastPose[rider]=hitch(lastPose[id],rider);
            Sculpt male{s,passenger,rider,std::min(0,resolution(.68f*diam))};body::sculpt(male);limbs::sculpt(male);
        }
        V c(a.p.x,0,a.p.z);
        float h=pulse(.00f,.16f,a.airborne());
        if(std::abs(a.p.x)<4.5f)s.contact(c,a.size*(.061f+.024f*h),a.size*(.049f+.026f*h),.9f-.76f*h);
        ++counts[lod+3];++n;air+=a.air>.2f;walking+=a.walk>.1f;
    }
    if(std::getenv("POND_TRACE"))fprintf(stderr,"%zu travellers, %d in frame, %d flying, %d walking, levels %d %d %d %d %d %d\n",all.size(),n,air,walking,counts[0],counts[1],counts[2],counts[3],counts[4],counts[5]);
}
}}
