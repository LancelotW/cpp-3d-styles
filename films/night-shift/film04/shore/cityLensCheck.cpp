#define SHORE_BLOCK
#define SHORE_SPIRAL
#include "lens.h"
// A geometric check only. Every time is reconstructed in both directions.
int main(){
    int total=0;
    for(int cut=0;cut<12;cut++){
        const auto&take=coast::takes[cut];
        int n=24*take.length;
        auto at=[&](int i){
            auto shot=coast::Shot(cut,float(i));
            return shot.lens(2016,864,block(shot.seconds));
        };
        vector<Camera> prior;
        float speed=0,low=1e8f,high=0,focus=1e8f,far=0,orientation=0;
        for(int i=0;i<n;i++){
            auto cam=at(i);
            float h=cam.p.y-ground(cam.p.x,cam.p.z);
            if(!(h>0.f&&cam.F>0.f&&cam.focus>0.f&&cam.iris>0.f))return 2;
            V target=cam.p+cam.f*cam.focus;
            V projected=cam.project(target);
            if(!(len(projected-V(1008,432,cam.focus))<.03f))return 3;
            if(i){
                V q=prior.back().project(target);
                float drift=len(q-projected);
                if(!std::isfinite(drift))return 4;
                speed=max(speed,drift);
                orientation=max(orientation,float(acos(clip(dot(prior.back().f,cam.f),-1.f,1.f))*(180/PI)));
            }
            low=min(low,h);high=max(high,h);focus=min(focus,cam.focus);far=max(far,cam.focus);
            prior.push_back(cam);++total;
        }
        for(int i=n-1;i>=0;i--){
            auto cam=at(i);const auto&ref=prior[i];
            if(len2(cam.p-ref.p)+len2(cam.r-ref.r)+len2(cam.f-ref.f)!=0||cam.focus!=ref.focus)return 5;
        }
        printf("%-10s %3d frames, height %5.2f to %5.2f cm, focus %5.2f to %6.2f cm, peak drift %5.2f px, turn %4.2f deg\n",
            take.name,n,low,high,focus,far,speed,orientation);
    }
    printf("%d valid camera placements with exact reverse-seek replay.\n",total);
    return total==2112?0:6;
}
