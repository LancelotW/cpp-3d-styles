#pragma once
#include "hills.h"
#include "axis.h"
namespace vesuvio {
// Film-clock velocities compress the separate thrust, convective rise,
// overshoot and gravity spreading of a Plinian plume. The gas parcels,
// dense jets and collapsing load never inherit a common expanding shape.
constexpr V vent(980.f,1450.f,6550.f);
struct Grain {
    V p,v;        // Position relative to the vent, velocity in m / film s
    float age,mass,charge,loft,inertia;
    float ballast,rain; // Specific load and progress of separation in the lee
    int family;
};
struct Fountain{
    int frame=0;
    vector<Grain> grains;
    const Eddies& e;
    static constexpr float dt=1.f/24.f;
    Fountain():e(eddy()){grains.reserve(1080000);}
    void release(int k){
        if(k<13)return;
        float t=(k-13)*dt;
        float onset=ss(0,.119f,t+.045f),first=ss(1.76f,.49f,t);
        float power=.843f+.24f*noise(t*1.81f,11,549)+.163f*first;
        RNG r(key(k,45913));
        int count=3640+int(first*1110);
        for(int i=0;i<count;i++){
            float dt0=dt*r();
            int family=r.test(.116f+.238f*first)?1:r.test(.181f)?2:0;
            int nozzle=r.i(37);
            RNG tube(key(nozzle,851));
            float phi=family==1?TAU*(nozzle+tube(.03f,.91f))/37+.192f*t+r(-.039f,.039f):r(0,TAU);
            float a=cosf(phi),b=sinf(phi);
            float q=sqrtf(r());
            float chord=.5f+.34f*sinf(5*phi+.84f*t)+.16f*cosf(2*phi-t*3.187f);
            float u=r();
            float radius=(31.f+105.f*q)*(.72f+.49f*chord);
            V p(radius*a+38.f*sinf(.968f*t),r(-38,2),radius*b*.781f);
            float core=(.874f+.239f*(1-q))*power;
            float velocity=core*(1030.f+351.f*chord+211.f*u);
            V radial=V(a,0,b),side=V(-b,0,a);
            V v=radial*(27.f+186.f*q)*(.673f+.759f*chord)+side*(108.f*(chord-.46f));
            float mass=(.23f+.904f*chord)*r(.043f,1.17f)*onset*(1.f+.41f*first);
            v.y=velocity;
            float charge=clip(.102f+.49f*chord+.38f*r()+.079f*first,0,1);
            if(family==1){
                // Long, subvertical ejecta curtains. Their turning points
                // are deliberately separate from the head of the gas plume.
                float bearing=tube(187.f,949.f);
                v=radial*(bearing*r(.94f,1.061f))+side*r(-24,24);
                v.y=(tube(417.f,1462.f)+r(-51.f,41.f))*(.818f+.267f*first);
                p+=radial*tube(21.f,96.f);
                mass*=.14f+.712f*first;charge=tube(.24f,.97f);
                float jet=tube(.126f,.692f),width=tube(.121f,.514f);
                mass*=.18f+1.6f*ss(width,.04f,abs(t-jet));
            }else if(family==2){
                v=radial*r(177.f,617.f)+side*r(-41.f,51.f)+Y*r(61.f,326.f);
                float gully=ss(-.34f,1.14f,cosf(9.f*phi+1.31f)+.641f*sinf(6.f*phi));
                mass*=.474f+1.127f*gully;
                v*=.923f+.34f*gully;
                charge=r(.15f,.64f);
            }
            if(mass<.001f)continue;
            float inertia=r(0.f,1.f);
            if(!family){
                v.x+=69.f*sinf(5.f*phi-1.27f*t);
                v.z+=59.f*cosf(2.f*phi-.623f*t);
                v.y*=.821f+.31f*inertia;
                // A tilted break in the rim lets the first, much darker
                // packet through before the full cross-section opens.
                float tip=ss(1.13f,.017f,t);
                float tongue=.48f-.296f*a+.131f*b+.239f*sinf(3.f*phi+3.2f*t);
                v.y*=1.f+tip*(.58f*tongue-.29f);
                v.x+=tip*(152.f-438.f*t+68.f*b);
                v.z+=tip*(83.f*a-99.f*b);
                mass*=1.f+tip*(.49f+.7f*tongue);
                float wake=1.f-tip;
                float eject=ss(5.61f,6.76f,t)*ss(8.94f,7.32f,t);
                float tear=eject*ss(.21f,.91f,-a-.129f*b+.137f*inertia);
                v.x+=wake*(83.f*sinf(t*3.83f)+105.f*cosf(2.17f*t)-651.f*tear);
                v.z-=wake*(83.f*sinf(t*2.66f)+146.f*tear);
                v.y*=1.f-.211f*tear;
                mass*=1.f+.734f*tear;
            }
            grains.push_back({p+v*dt0,v,dt0,mass,charge,0.f,inertia,h(k,i,48304),0.f,family});
        }
    }
    void advance(int k){
        float t=(k-13)*dt;
        size_t n=0;
        const auto& mountain=slopes();
        for(auto b:grains){
            const float pwr=b.charge;
            V& p=b.p;V& v=b.v;
            b.age+=dt;
            if(b.family){
                if(b.age>7.92f&&b.family==2)continue;
                V at=p+vent;
                float soil=mountain.at(at.x,at.z)-vent.y;
                vec d=e.field((p+V(-87*t,-111*t,154*t))*.0037f);
                if(b.family==1){
                    v.y-=dt*(791.f+151.f*pwr);
                    v.x+=dt*(53.f*d.x-.125f*v.x);
                    v.z+=dt*(61.f*d.z-.171f*v.z);
                    p+=v*dt;
                    if(p.y<soil+19&&v.y<0){
                        b.family=2;v.y=72.f-abs(v.y)*.024f;p.y=soil+20.f;
                        b.mass*=.86f;
                    }
                }else{
                    float h=p.y-soil;
                    V dir=un(V(p.x,0,p.z));
                    // Integrate the slope-relative vertical displacement.
                    // Heavy dust takes the topography with it. Only the
                    // lightest class can overshoot the lip of a ravine.
                    float deep=ss(.01f,.976f,b.ballast);
                    V drift=dir*(197.f+177.f*pwr+71.f*d.y+123.f*deep)+V(d.x*142.f,0,d.z*112.f);
                    v.x+=dt*(drift.x-v.x)*1.04f;
                    v.z+=dt*(drift.z-v.z)*.861f;
                    float lift=10.f+37.f*pwr+111.f*sq(b.inertia)+19.f*abs(d.x);
                    v.y+=dt*((lift-h)*3.85f-2.99f*v.y+119.f*d.x+76.f*d.w);
                    p+=v*dt;
                    float slope=mountain.at(vent.x+p.x,vent.z+p.z)-vent.y;
                    p.y+=clip(slope-soil,-16.f,15.f)*ss(172,29,h);
                    if(p.y<slope+5.f){
                        p.y=slope+5.f;
                        v.y=max(9.f,-.132f*v.y);
                    }
                    b.mass*=1.f-dt*(.082f+.179f*ss(3,7.92f,b.age));
                }
            }else{
                float H=max(-63.f,p.y);
                float h=ss(0,3190,H);
                float wind=65.f*sinf(t*1.56f-H*.00216f);
                V cn(H*.052f+h*wind,0,69.f*sinf(t*1.17f-H*.0016f));
                V axis=V(p.x,0,p.z)-cn;
                float radius=sqrtf(len2(axis)+.0001f);
                V dir=axis/radius,side(-dir.z,0,dir.x);
                float r=radius/(138.f+.221f*H);
                float rim=ss(.674f,1.73f,r);
                float open=ss(1851.f+447.f*b.inertia,3169.f+416.f*b.inertia,H+282.f*pwr);
                b.loft=max(b.loft,open);
                float fan=b.loft;
                float drift=ss(3100,4060,H);
                V point=p+V(-211*t,-527*t,113*t);
                vec fog=e.field(point*V(.00157f,.00134f,.00181f));
                vec curl=e.field((point+v3(fog)*171.f)*.00329f);
                float pull=1.13f-.46f*rim;
                float draft=(1176.f+323.f*(pwr-.42f)+285.f*(b.inertia-.46f)-.084f*H)*(1.f-.371f*rim);
                float roll=(123.f*pull+78.f*pwr)*min(1.76f,r+.22f);
                float overturn=sinf(t*3.387f-H*.00378f+.713f*dir.x-.326f*dir.z);
                float late=ss(.89f,2.84f,t)*ss(151,1149,H);
                roll+=late*(171.f*overturn+76.f*(pwr-.29f));
                draft+=128.f*late*ss(.63f,1.41f,r)*overturn;
                V chimney=dir*roll+side*(91.f+121.f*fog.z+44.f*curl.w)+
                    V(33.f+62.f*h,draft,23.f);
                V surge=V(116.f*fog.w+57.f*curl.z,171.f*fog.x+77.f*curl.y,85.f*fog.z+77.f*curl.w);
                V lower=(chimney-v)*1.193f+surge*(1.1f+.91f*b.inertia);
                float speed=(959.f+371.f*pwr+158.f*fog.y-.022f*radius)*(.53f+.687f*b.inertia);
                float crosswind=331.f+184.f*drift+52.f*curl.x;
                float advect=ss(4.41f,9.9f,t);
                V out(dir.x*speed+crosswind+126.f*advect,0,dir.z*speed*.529f-36.f+74.f*fog.w);
                out+=side*(128.f*fog.z+46.f*curl.x);
                float level=3123.f+1013.f*(pwr-.41f)+887.f*(b.inertia-.443f)-.034f*radius+134.f*dir.x+176.f*fog.z;
                level+=fan*(168.f*sinf(.00167f*p.x+.00071f*p.z-.53f*t)+96.f*cosf(.0021f*p.z+.17f*t));
                V upper=(out-v)*(1.461f-.521f*b.inertia)+surge*.978f;
                upper.y=(level-H)*1.662f-1.32f*v.y+surge.y*1.54f;
                // Cooler loads lose altitude while their finer streaks
                // remain aloft. No parcels are respawned in the crown.
                upper.y-=ss(4.01f,7.26f,b.age)*ss(.58f,.172f,pwr)*336.f;
                // Turn over the lee rim. With only a radial spread the
                // early load in this sector piles up atop a single front.
                // Shear from the crosswind lifts its lighter underside and
                // peels the upper sheet towards the oblique eye.
                float lee=ss(695.f,2369.f,p.x)*ss(-1246.f,585.f,p.z+.109f*p.x);
                float bank=clip((H-3311.f)*.00148f,-1.f,1.f);
                float grip=2.f*b.inertia-1.f;
                upper.x+=lee*(-152.f+178.f*bank+114.f*curl.x);
                upper.y+=lee*(154.f+176.f*grip+276.f*fog.w+94.f*curl.x);
                upper.z+=lee*(-143.f-309.f*bank-201.f*grip+247.f*curl.w+137.f*fog.y);
                // The heavy end of the distribution rains from the lee.
                // Once the particle has decoupled it cannot join the updraft
                // a second time. The wind sorts it into oblique curtains.
                if(fan>.65f && b.ballast>.627f){
                    float grain=ss(.626f,.919f,b.ballast);
                    float sector=ss(.01f,.73f,dir.x+.262f*fog.x+.179f*dir.z);
                    float since=ss(2.78f,4.33f,b.age+.36f*fog.x+.37f*b.ballast);
                    b.rain=max(b.rain,sector*grain*since);
                }
                if(b.rain>.001f){
                    V fall(327.f+147.f*dir.x+73.f*fog.z,
                        -369.f-271.f*b.inertia-103.f*fog.x,82.f*dir.z-147.f);
                    upper=mix(upper,(fall-v)*1.792f+surge*.231f,b.rain);
                }
                v+=mix(lower,upper,fan)*dt;
                p+=v*dt;
                if(p.y< -140.f||p.x>16540.f||p.x< -11340.f)continue;
            }
            grains[n++]=b;
        }
        grains.resize(n);
        release(k);
    }
    void seek(int target){
        if(target<frame){frame=0;grains.clear();}
        while(frame<target){advance(++frame);}
    }
    static const vector<Grain>& expose(int frame){
        static Fountain source;source.seek(frame);return source.grains;
    }
};
}
