#pragma once
// Orthographic tracing towards the sun, grounded on an independent plane
// at the height of the town. Since the rays are parallel, projecting a
// roof to this plane also handles the tiles on the tall end of a house.
// The finite penumbra is about one apparent solar diameter at the vent.
struct Umbra {
    Mask light;
    V slope;
    float fraction=0;
    static constexpr float pitch=19.11f;
    static constexpr float originX=-3429.f,originZ=-586.f;
    inline float at(V p)const{
        if(!light.w)return 1.f;
        V q=p-slope*(p.y-19.f);
        float x=(q.x-originX)/pitch,z=(q.z-originZ)/pitch;
        return light.sample(x,z);
    }
    void cast(const Bank& cloud,const Day& day){
        if(day.time<50.05f)return;
        slope=day.sun/day.sun.y;
        light=Mask(389,236);
        V stride=day.sun*43.8f;
        V delta=stride*cloud.inv;
        for(int j=0;j<light.h;j++)for(int i=0;i<light.w;i++){
            V from(originX+i*pitch,19.f,originZ+j*pitch);
            float lead=max(0.f,max((cloud.origin.z-from.z)/day.sun.z,(cloud.origin.y-from.y)/day.sun.y));
            V u=(from-cloud.origin+day.sun*(lead+.116f))*cloud.inv;
            float optical=0;
            while(u.x<cloud.nx-1&&u.y<cloud.ny-1&&u.z<cloud.nz-1&&optical<10.1f){
                if(u.x>=0&&u.z>=0&&u.y>=0){
                    float rho=cloud.read(u).w;
                    if(rho>-.345f)optical+=ss(-.346f,.29f,rho);
                }
                u+=delta;
            }
            light(i,j)=expf(-optical*.926f);
        }
        Mask tmp(light.w,light.h);
        for(int it=0;it<3;it++){
            int n=4;
            for(int j=0;j<light.h;j++)for(int i=0;i<light.w;i++){
                float x=0;
                for(int k=-n;k<=n;k++)x+=light.at(i+k,j);
                tmp(i,j)=x/(2*n+1);
            }
            for(int j=0;j<light.h;j++)for(int i=0;i<light.w;i++){
                float x=0;
                for(int k=-n;k<=n;k++)x+=tmp.at(i,j+k);
                light(i,j)=x/(2*n+1);
            }
        }
        fraction=1.f-at(day.cam.p);
        if(getenv("BAY_CPU"))fprintf(stderr,"shadow-on-roofs %.3f  ",fraction);
    }
};
