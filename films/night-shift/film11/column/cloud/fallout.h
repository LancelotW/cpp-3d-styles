#pragma once
#include "transport.h"

namespace vesuvio {
// The fine ash released from the leeward side of the rising column
// occupies a much larger volume than the turbulent heads. Follow each
// release into the high wind, diluting its suspended ash as the parcel spreads.
struct Fallout {
    static constexpr int nx=99,ny=78,nz=72,layer=nx*ny;
    static constexpr V cell={89.f,68.f,75.f},origin={486.f,676.f,4960.f};
    static constexpr V inverse={1.f/89.f,1.f/68.f,1.f/75.f};
    static constexpr V outer={9200.f,5900.f,10268.f};
    vector<float> field;
    Pic plate;
    float sx=0,sy=0;
    inline float sample(V q)const{
        int a=q.x,b=q.y,c=q.z;
        return lerpCube(field.data()+a+b*nx+c*layer,nx,layer,q.x-a,q.y-b,q.z-c);
    }
    void emit(V p,V width,float amount,float lean){
        V centre=(p-origin)*inverse,r=width*inverse;
        int k0=max(0,int(centre.z-r.z)),k1=min(nz-1,int(centre.z+r.z+1));
        int j0=max(0,int(centre.y-r.y)),j1=min(ny-1,int(centre.y+r.y+1));
        for(int z=k0;z<=k1;z++)for(int y=j0;y<=j1;y++){
            float dz=(z-centre.z)/r.z,dy=(y-centre.y)/r.y;
            float x0=centre.x+dy*lean*r.x-.284f*r.x*dz;
            float value=1.f-dz*dz-dy*dy;
            if(value<=0)continue;
            float xw=r.x*sqrtf(value);
            int i0=max(0,int(x0-xw)),i1=min(nx-1,int(x0+xw+1));
            float* row=field.data()+z*layer+y*nx;
            for(int i=i0;i<=i1;i++){
                float d=max(0.f,value-sq((i-x0)/r.x));
                row[i]+=amount*d*d;
            }
        }
    }
    void release(float s){
        for(int i=0;i<38;i++){
            RNG g(774571u+1781u*i);
            float lateral=g(.178f,1.62f);
            float offset=g(-1410.f,1160.f);
            float phase=g(0,TAU),curve=g(.68f,1.31f);
            float weight=g(.38f,1.24f);
            float start=g(2.99f,6.65f),stop=start+g(1.408f,5.13f);
            float stream=g(.632f,1.26f),gravity=g(.57f,1.29f);
            if(i%4==2)stream*=.603f;
            for(int j=0;j<51;j++){
                float birth=start+.118f*j;
                if(birth>=stop||s<=birth)break;
                float age=s-birth;
                float cap=ss(3.1f,8.59f,birth);
                float u=phase+birth*curve;
                float x0=918.f+123.f*birth+lateral*(109.f+2028.f*cap)+122.f*sinf(u);
                float x=x0+(574.f+293.f*lateral)*stream*age+79.f*sq(age);
                float z=6910.f+offset*(.36f+.719f*cap)+148.f*sinf(u*1.64f)+81.f*age;
                float y=rise(birth)-227.f-cap*(316.f+224.f*lateral)+145.f*cosf(u);
                y-=gravity*(63.f*age+63.f*sq(age));
                float mass=weight*ss(0.f,.68f,age)*ss(5.73f,3.6f,age)*ss(.0f,.31f,birth-start)*ss(0.f,.25f,stop-birth);
                if(mass<.0001f||y<514.f)continue;
                V widths(167.f+54.f*age,186.f+92.f*age,269.f+81.f*age);
                float spread=1.f/(1.f+.37f*age+.11f*age*age);
                float surge=.721f+.369f*cosf(.84f*sinf(u*2.91f)+2.34f*u);
                float tilt=-.74f-1.26f*ss(0.f,3.3f,age);
                emit(V(x,y,z),widths,mass*spread*surge,tilt);
            }
        }
    }
    V integrate(const Day& day,const Fog& ash,V d,float jitter)const{
        if(d.x<=.025f||d.z<.17f||d.y<.056f)return 0;
        V begin=(origin-day.cam.p);
        V end=(outer-day.cam.p);
        float first=max(begin.x/d.x,max(begin.y/d.y,begin.z/d.z));
        float last=min(end.x/d.x,min(end.y/d.y,end.z/d.z));
        if(first>=last)return 0;
        float s=day.time-47.369f;const auto& grains=dust();
        V eye=(day.cam.p-origin)*inverse,dir=d*inverse;
        float mass=0,moment=0,warm=0;
        for(float t=first+94.f*jitter;t<last;t+=94.f){
            V u=eye+dir*t;
            if(u.x<0||u.y<0||u.z<0||u.x>nx-1.001f||u.y>ny-1.001f||u.z>nz-1.001f)continue;
            float rho=sample(u);
            if(rho<=.00022f)continue;
            V p=day.cam.p+d*t;
            V a((p.x+.642f*p.y-720.f*s)*.0211f,(p.y+.19f*p.x+134.f*s)*.0247f,(p.z-s*84.f)*.0087f);
            Quartet flow=grains.curl(a);
            Lift tint=grains.powder(rotateCloud(a)*1.927f+flow.xyz()*1.41f);
            float val=rho*clip(1.f+2.093f*flow.w+1.46f*tint.rough,.07f,3.34f);
            mass+=val;
            moment+=t*val;
            warm+=tint.light*val;
        }
        if(mass<=.001f)return 0;
        float range=moment/mass;
        float light=ash.shadow(day.cam.p+d*range);
        float tau=mass*.092f;
        float opacity=tau/(1.f+tau);
        return {range,opacity,(warm/mass)*(.37f+.63f*light)};
    }
    explicit Fallout(const Day& day,const Fog& ash){
        if(day.shot!=TREE||day.time<=50.413f)return;
        field.resize(layer*nz);release(day.time-47.369f);
        const Camera& c=day.cam;
        int w=min(c.w,927),h=max(2,int(roundf(float(c.h)*w/c.w)));
        sx=float(w)/c.w;sy=float(h)/c.h;
        plate=Pic(w,h);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V d=un(c.ray((x+.5f)/sx,(y+.5f)/sy));
            plate(x,y)=integrate(day,ash,d,.22f+.56f*::h(x,y,351));
        }
        vector<float>().swap(field);
    }
    inline V over(float x,float y,float depth,V air)const{
        if(!plate.w)return air;
        V q=plate.sample(x*sx-.5f,y*sy-.5f);
        if(q.y<=.00012f)return air;
        V haze=mix(V(.061f,.058f,.064f),V(.294f,.216f,.149f),q.z);
        return mix(air,haze,q.y*ss(-489.f,634.f,depth-q.x));
    }
};
}
