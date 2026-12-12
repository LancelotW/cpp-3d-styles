#pragma once
#include "lamps.h"
namespace dark {
// A frustum of participating water. Store the integral IN FRONT of each
// sample so slender bodies and fine translucent anatomy intersect it at
// their own depth. The end of a beam is set by the lamp's shadow plate.
struct BodyWater {
    vector<Pic> table;
    int W,H,N,step;
    float end;
    void integrate(const Gate& s){
        step=max(5,s.w/168);W=s.w/step+2;H=s.h/step+2;N=32;
        end=max(3.18f,s.lens.lit*2.84f);
        table.reserve(N+1);
        for(int i=0;i<=N;i++)table.emplace_back(W,H);
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            V ray=s.cam.ray(i*step+.5f,j*step+.5f);
            float dl=len(ray);
            V v=ray/dl,total=0;
            float before=0;
            for(int k=1;k<=N;k++){
                float far=end*sq(k/float(N)),mid=.5f*(before+far);
                V point=s.cam.p+ray*mid;
                V src=0;
                for(const Source& a:s.lights){
                    float gain=a.voidLight(point);
                    if(gain<=0)continue;
                    V l=a.p-point;
                    float d=len(l),mu=dot(v,l)/d;
                    float scatter=.015f+.013f*sq(mu);
                    src+=a.color*transport(d+mid*dl)*(gain*scatter);
                }
                total+=src*(dl*(far-before))*V(.009f,.0145f,.0185f);
                table[k](i,j)=total;before=far;
            }
        }
    }
    inline V read(int x,int y,float z)const{
        float u=x/float(step),v=y/float(step);
        if(z>=end)return table[N].sample(u,v);
        float q=sqrtf(z/end)*N;int k=min(N-1,int(q));
        return mix(table[k].sample(u,v),table[k+1].sample(u,v),q-k);
    }
};
}
