#pragma once
#include "autumn_leaf.h"
#include "polisher_motion.h"
#include <array>

namespace october {
namespace storm {

struct Particle {
    V rest,skid;
    float enter,air,runout,apex,reach,radius,blade,roll,side,twirl,
          phase,rate,orbit,rise,lean,curl,speed,bank,tilt,glide;
    int seed,pigment,species;
    bool inRetreat;
};
struct Drift {float x,z,dx,dz;};
constexpr Drift drifts[]={
    {-1.534,1.162,.971,.567},{1.623,1.522,.773,.591},
    {-.717,2.781,.447,.498},{.884,3.285,.653,.596},
    {-1.763,3.547,.737,.436},{2.161,2.677,.975,.762},
    {-2.827,2.151,.39,.921},{3.041,2.063,.319,.673},
    {-1.986,4.705,.828,.519},{1.961,4.515,1.081,.824},
    {-3.101,4.255,.196,1.35},{.847,5.56,.581,.765},
    {-1.119,6.147,.991,.698},{1.216,7.18,1.141,.796},
    {.066,1.083,.693,.654},{-.956,3.243,.488,.44},
    {.473,2.811,.549,.532},{.186,4.147,.835,.518}
};
struct Burst {int n;float first,last;};
constexpr Burst squalls[]={
    {48,47.07,47.412},{193,47.304,47.969},{248,47.715,48.483},
    {208,48.105,49.015},{46,48.932,49.414},
    {295,49.331,49.933},{296,49.686,50.386},{139,50.216,50.946},{77,50.843,52.234}
};
inline int palette(Rng&r){
    constexpr int colours[]={
        0xde750f,0xd85c12,0xce340c,0xca2c0c,0xf59412,0xe6a815,0xe1a318,
        0xf4931c,0xe9a82c,0xbf4911,0xd8520c,0xa5430e,0x9e3213,0xe2330d,
        0x8c451b,0x943321,0xad5816,0xbaa124,0xe8b62f,0xa84f10,0xd78926,
        0x763921,0x99501c,0xd1290a,0xda9d28,0xf0bb32,0xc88528,0xa9a236};
    return tint(colours[r.i(28)],r.f(.829f,1.142f),r.pm()*5);
}
inline float clamp(float a,float lo,float hi){return std::min(hi,std::max(lo,a));}
inline V landing(Rng&r){
    V p;
    if(r.f()<.581f){
        auto k=drifts[r.i(int(sizeof(drifts)/sizeof(Drift)))];
        float theta=r.f(0,tau),d=.167f+1.11f*std::pow(r.f(),.688f);
        p=V(k.x+d*k.dx*std::cos(theta),.003,k.z+d*k.dz*std::sin(theta));
    }else {
        float z=.389f+7.891f*std::pow(r.f(),1.349f);
        float extent=lerp(1.877f,3.24f,ease(z,.317f,2.85f));
        p=V(extent*r.pm(),.003,z);
    }
    p.x=clamp(p.x,-3.275f,3.294f);p.z=clamp(p.z,.266f,8.427f);
    // The machine recoils into its own little island in the mess.
    V v=p-V(0,p.y,3.4);float dist=length(v);
    if(dist<.438f)p+=norm(v)*(.438f-dist+r.f(.003,.095));
    return p;
}

struct Deposit {
    // A small height field, rebuilt in first-contact order. Each curled leaf
    // bears part of the next one. A ridge never floats above an empty cell.
    static constexpr int w=174,h=206;
    std::array<float,w*h> top{};
    void lay(Particle&a){
        int x=std::max(4,std::min(w-5,int((a.rest.x+3.68f)*22.4f)));
        int z=std::max(4,std::min(h-5,int(a.rest.z*22.4f)));
        auto cell=[&](int i,int j)->float&{return top[(z+j)*w+x+i];};
        float c=cell(0,0),l=cell(-1,0),r=cell(1,0),f=cell(0,-1),b=cell(0,1);
        float support=(.73f*c+.0675f*(l+r+f+b));
        a.rest.y=.0038f+std::min(.154f,support);
        a.bank=clamp((r-l)*4.291f,-.327f,.327f);a.tilt=clamp((b-f)*4.494f,-.359f,.359f);
        float h0=support+.007f+a.radius*(.038f+.296f*a.curl);
        float width=a.radius*(a.species==0?.91f:.728f)*22.4f;
        for(int j=-3;j<=3;j++)for(int i=-3;i<=3;i++){
            float rr=(i*i+j*j)/(width*width);
            if(rr>1.21f)continue;
            cell(i,j)=std::max(cell(i,j),h0*(1-.296f*rr));
        }
    }
};

inline std::vector<Particle> build(){
    std::vector<Particle> out;out.reserve(1610);
    Rng r(0x58a14162U);
    int id=0;
    for(auto burst:squalls)for(int j=0;j<burst.n;j++,id++){
        Particle a{};
        a.seed=9731+id*631;
        a.pigment=palette(r);
        float kind=r.f();
        a.species=kind<.628f?0:kind<.741f?1:kind<.919f?2:3;
        a.radius=r.f(.055f,.116f)*((a.species==0)?.971f:1.169f);
        a.enter=lerp(burst.first,burst.last,(r.f()+j)/burst.n);
        a.rest=landing(r);
        a.side=sign(a.rest.x);
        a.roll=r.f(-.163f,.174f);a.blade=r.f(-pi,pi);
        a.curl=r.f(.057f,.576f);
        a.reach=r.f(.15f,.55f);
        a.glide=r.f(.768f,1.191f);
        a.rise=r.f()<.208f?r.f(.055f,.261f):r.f(.586f,1.092f);
        if(id<18){a.rise=r.f(.044f,.273f);a.rest.z=r.f(2.3,4.32);}
        a.air=a.glide*(.462f+.239f*a.rest.z+.563f*a.rise+r.f(-.18f,.459f));
        a.air=clamp(a.air,.558f,54.059f-a.enter);
        if(id<18)a.air=.31f+.244f*a.rest.z;
        a.runout=r.f(.348f,.957f);
        a.apex=r.f(.023f,.216f)*(1.273f-.38f*a.rise);
        a.skid=V(r.pm()*.254f+.114f*a.side,0,a.reach);
        a.skid.z=std::min(a.skid.z,a.rest.z*.394f);
        a.speed=r.f(2.981f,5.796f);
        a.twirl=(r.i(3)+1)*tau*(r.pm()<0?-1:1);
        a.orbit=r.f(.347f,1.088f);
        float fall=a.enter-47.0f;
        float hand=a.enter<49.29f?1.f:-1.f;
        float branch=r.f()<.242f?pi:0;
        a.phase=hand*(-fall*3.844f-.47f*std::sin(5.24f*fall))+branch+r.pm()*.689f;
        if(r.f()<.278f)a.phase+=r.f(-pi,pi);
        a.rate=r.f(3.19f,5.197f)*hand;
        a.lean=r.f(-.426f,.489f);
        a.inRetreat=automatic64::pose(a.enter+a.air-.23f).z<a.rest.z+.361f;
        out.push_back(a);
    }
    std::stable_sort(out.begin(),out.end(),[](const auto&a,const auto&b){
        return a.enter+a.air+a.runout < b.enter+b.air+b.runout;});
    Deposit pile;for(auto&a:out)pile.lay(a);
    return out;
}
inline const std::vector<Particle>&flecks(){static const auto all=build();return all;}

struct Flight {V p;float yaw,pitch,roll,curl;};
// Across the lintel the stream is pinched by the live opening of both
// sliding panes. Leave one curled blade radius of room at the jambs.
inline V threshold(V p,float t,float r){
    if(p.z<-.692f||p.z>.713f)return p;
    float cuff=window(p.z,-.692f,-.156f,.257f,.713f);
    float edge=std::max(.064f,float(automatic64::entry(t))*1.668f-.036f-1.336f*r);
    p.x=lerp(p.x,clamp(p.x,-edge,edge),cuff);
    p.y=lerp(p.y,std::min(p.y,2.621f-r*1.35f),cuff);
    return p;
}
#include "turbine.h"
inline Flight travel(const Particle&a,float t,const automatic64::Pose&m){
    float age=t-a.enter,elapsed=age-a.air;
    float u=sat(age/a.air),v=sat(elapsed/a.runout);
    float x1=a.phase,flutter=x1+age*(8.947f+2.187f*a.orbit),pre=ease(age,-.77f,.031f);
    float turn=1-ease(u,.807f,1.f);
    float whorl=a.rate*age;
    float phi=x1+whorl*(1.0f-.279f*u)+.404f*std::sin(x1+whorl*.634f);
    // The leading shear layer turns clockwise at the lintel. The denser
    // second gust rolls the other way under it, then spreads across the floor.
    float ex=ease(u,0,.41f),spread=ease(u,.187f,.983f);
    float nose=a.enter-47.05f;
    float cx=.246f*std::sin(nose*3.4f+.4f)+ex*(.387f*std::sin(4.14f*age+1.317f*nose));
    float xJet=cx+a.orbit*(.943f+1.115f*ex)*std::cos(phi)+.168f*std::sin(flutter*.416f);
    float yJet=1.274f+.266f*std::sin(nose*2.591f+age*1.564f)
         +(.749f+.35f*ex)*a.orbit*std::sin(phi)+ex*.58f+.129f*std::cos(flutter);
    float opening=std::max(.05f,float(automatic64::entry(a.enter))*1.632f-a.radius);
    if(age<.14f)xJet=lerp(clamp(xJet,-opening,opening),xJet,ease(age,.025,.14));
    float x=lerp(xJet,a.rest.x-a.skid.x,spread)+.198f*std::sin(flutter+.461f)*std::sin(u*pi);
    float y=std::max(.067f,yJet*a.rise+.098f+.083f*std::sin(1.15f*flutter));
    y=std::min(y,2.505f+.996f*ex);
    float restHeight=a.rest.y;
    y=lerp(y,restHeight,std::pow(u,2.618f));
    // A little axial drag at the tail of a stroke turns flight into a skid.
    float slide=u*(1.76f-.76f*u);
    float z=(a.rest.z-a.skid.z)*slide+.168f*std::sin(phi*1.127f)*std::sin(u*pi);
    z=std::max(.021f*u,z);
    if(age<0){
        float approach=sat(1+age/.77f);
        float drift=1-approach;
        z=-a.speed*(-age);
        x+=drift*(1.56f*std::sin(x1*4.79f)+.774f*std::sin(whorl));
        y=lerp(-.037f,y,pre);
    }
    V p=threshold(V(x,y,z),t,a.radius);
    float bounce=0,impact=0;
    if(elapsed>=0){
        float run=1-sq(1-v);
        p=a.rest-a.skid*(1-run);
        float h=u;
        if(v<.532f){h=v/.532f;bounce=4*h*(1-h);}
        else if(v<.831f){h=(v-.532f)/.299f;bounce=.348f*4*h*(1-h);}
        else {h=(v-.831f)/.169f;bounce=.096f*4*h*(1-h);}
        p.y+=a.apex*bounce;
        p.x+=.059f*std::sin(v*7.93f)*std::sin(pi*v);
    }
    // Feed the flow over the shell and make the low front split around the
    // two brushes. Airborne leaves can glance off the hood without popping.
    float off=p.z-float(m.z),d2=sq(p.x)+sq(off*.91f);
    if(d2<.69f*.69f&&p.y<.71f){
        float d=std::sqrt(d2);
        if(elapsed<0){
            float shell=.033f+.482f*ease(d,.488f,.087f);
            float knock=std::max(0.f,shell-p.y);
            p.y+=knock;
            impact=sat(knock*3.42f);
            p.x+=a.side*.119f*impact;
        }
    }
    // Clearance for the machine's first retreat, then a small dusty wake as
    // it gives up and drives away. Lateral displacement is permanent.
    float wake=0,scrape=0;
    if(a.rest.z>.919f&&std::abs(a.rest.x)<.792f&&t>48.264f){
        float dest=a.rest.z,dist=std::abs(a.rest.x);
        float pass=0;
        if(dest<=3.37f){
            float trailZ=std::min(3.4f,float(t>55.1?3.4f:m.z));
            if(a.inRetreat&&a.enter+a.air<52.12f&&dest>1.34f)
                pass=ease(trailZ,dest-.651f,dest-.08f)*ease(elapsed,-.459f,.14f);
        } else if(t>69.22f){
            pass=ease(float(m.z),dest-.838f,dest-.05f)*ease(t,69.303f,69.847f);
        }
        float shift=std::max(0.f,.582f+a.lean*.209f-dist);
        wake=4*pass*(1-pass)*sat(shift*3.993f);
        p.x+=a.side*pass*shift;
        p.z+=pass*(.133f+.179f*a.lean)*sat(shift*4.f);
        p.y+=wake*(a.apex*.663f+.022f);
        if(pass>.001f)p.y-=(restHeight-.004f)*pass*sat(shift*3.41f);
        if(dest<3.327f&&dest>2.692f&&t>57.55f&&std::abs(p.x)<.57f){
            float v=ease(t,57.58f+a.orbit*.037f,57.94f+.148f*a.orbit),w=4*v*(1-v);
            float margin=1-ease(std::abs(p.x),.22f,.60f);
            p.y+=w*margin*(.028f+.174f*a.apex);
            p.x+=a.side*v*margin*.085f;p.z-=v*margin*.126f;
            scrape=w*margin;
        }
    }
    float f=turn*(age<0?pre:1.f);
    float yaw=a.blade+(1-u)*(-a.rate*a.air*.611f)+.61f*std::sin(flutter*.536f)*f
             +.98f*(1-v)*a.lean+.38f*std::sin(pi*v)+a.side*(1.27f*wake+.492f*scrape);
    float pitch=a.tilt+a.roll*.58f+f*(.397f+.863f*std::sin(flutter))+
                 .646f*bounce*std::sin(5.14f*v+x1)+.41f*impact+.62f*wake-.38f*scrape;
    float roll=a.bank+a.roll+a.twirl*(1-ease(u,-.139f,.945f))+
                 f*.675f*std::cos(flutter*1.131f)+bounce*(.764f+.331f*a.lean)+.582f*impact-.954f*wake;
    float curl=a.curl+f*.239f*std::sin(flutter*1.57f)+.194f*bounce+.315f*impact+.224f*wake;
    if(t>60.34f)jet(p,yaw,pitch,roll,curl,t,a.seed);
    return {p,yaw,pitch,roll,curl};
}

inline void flights(Scene&s,float t){
    auto m=automatic64::pose(t);
    auto before=automatic64::pose(t-exposureStep),after=automatic64::pose(t+exposureStep);
    for(const auto&a:flecks()){
        if(t<a.enter-.77f)continue;
        Flight f=travel(a,t,m);
        float d2=dot(f.p-s.eye,f.p-s.eye);
        int detail=d2<.942f?1:0;
        if(d2<1.47f&&a.species&&a.seed%7==1)detail=2;
        if(d2<.513f&&a.seed%9==2)detail=2;
        float floor=f.p.z<-.17f?-.018f:f.p.z<.187f?.008f:.001f;
        auto mark=s.faces.size();
        Blade(s,f.p,a.radius,f.yaw,f.pitch,f.roll,f.curl,a.pigment,a.seed,detail,a.species,floor).draw();
        if((t<54.78f&&f.p.y>.041f)||(t>57.53f&&t<58.20f)||(t>60.34f&&t<71.90f&&std::abs(f.p.x)<.83f)){
            V v=(travel(a,t+exposureStep,after).p-travel(a,t-exposureStep,before).p)*128.f;
            shutter(s,mark,v);
        }
    }
}

// A handful of leaves in the core of the jet carry all the way past the
// camera. They continue behind the dolly and fall just short of the lift.
struct NearMiss {float when,x,y,dx,dy,duration,size;int c;};
constexpr NearMiss flyers[]={
    {48.735,-.312,1.607,-1.21,.314,1.442,.116,0xca4a0b},
    {48.884,.172,1.614,1.295,.526,1.439,.091,0xe79a11},
    {49.178,-.195,1.389,.468,-.712,1.618,.088,0xd6270b},
    {49.392,.352,1.555,1.924,-.125,1.552,.112,0xc1670b},
    {49.566,-.16,1.681,-.59,1.039,1.893,.079,0xda8319},
    {50.837,.248,1.53,.69,.21,1.436,.122,0x9f3108},
    {51.012,-.156,1.481,-.39,-.72,1.579,.093,0xde5308},
    {51.114,-.336,1.723,-1.937,.782,1.591,.101,0xe79809},
    {51.359,.19,1.679,1.474,.713,1.582,.089,0xb82209},
    {51.695,-.327,1.493,-1.114,.35,1.547,.123,0xc4730f},
    {52.08,.244,1.66,.747,.723,1.785,.106,0xb63a0b}
};
inline Flight skim(const NearMiss&a,int index,float t){
        float from=t-a.when,age=from+a.duration;
        float phase=index*1.72457f+age*6.84f;
        float near=ease(from,-.642f,-.171f);
        float k=unit(from,.061f,.983f);
        float d=sign(a.x);
        float z=8.03f+from*(8.03f/a.duration);
        float x=lerp(.988f*std::sin(phase*.682f)+.217f*std::cos(phase),a.x+a.dx*from,near);
        float y=lerp(1.555f+.846f*std::cos(phase*.613f+1.29f),a.y+a.dy*from,near);
        if(from>0){
            z=lerp(8.03f,8.587f,1-sq(1-unit(from,0,.23f)));
            x=a.x+a.dx*from*(1-std::min(.74f,from*.669f));x=lerp(x,d*(1.661f+.427f*std::cos(phase-6.84f*from)),ease(k));
            y=lerp(a.y+a.dy*from,.006f,ease(k))+.131f*std::sin(k*2*pi)*std::sin(pi*k);
        }
        float hand=index%2==0?1.f:-1.f;
        float rest=hand*tau*std::round((index*1.72457f+(a.duration+.983f)*6.84f)/tau)+.074f;
        float roll=lerp(hand*phase,rest,ease(k,.69f,1.f));
        float pitch=lerp(.72f+.71f*std::sin(phase*1.392f),.02f,ease(k,.77f,1.f));
        float yaw=lerp(index*.457f+age*2.761f,index*.457f+(a.duration+.983f)*2.761f,ease(k,.87f,1.f));
        if(k>=1){roll=.074f;pitch=.02f;}
        return {threshold(V(x,y,z),t,a.size),yaw,pitch,roll,.216f+.174f*std::sin(phase)*(1-k)};
}
inline void closePass(Scene&s,float t){
    int index=0;
    for(const auto&a:flyers){
        ++index;
        if(t-a.when+a.duration<-.616f)continue;
        auto f=skim(a,index,t);
        int lod=length(s.eye-f.p)<2.0f?3:1;
        auto mark=s.faces.size();
        Blade(s,f.p,a.size,f.yaw,f.pitch,f.roll,f.curl,a.c,67124+index*73,lod).draw();
        if(t<a.when+.994f)shutter(s,mark,velocity(t,[&](float u){return skim(a,index,u).p;}));
    }
}
} // storm
inline void gale(Scene&s,float t){
    if(t<46.27f||s.shot=="passenger")return;
    storm::flights(s,t);storm::closePass(s,t);
}
} // october
