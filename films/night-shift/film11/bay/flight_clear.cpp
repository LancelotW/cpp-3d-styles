// The centre of each moving bird is compared with other birds and a
// vertical depth map of the actual city geometry at quarter-frame steps.
// This is a trajectory test, not a collision solver for individual feathers.
#include "camera.h"
#include "flight.h"
#include "insula.h"
int main(){
    bool good=true;
    for(int shot:{TERRACE,TREE}){
        int first=shot==TERRACE?24:47,n=shot==TERRACE?168:240;
        float t=shot==TERRACE?30.31f:49.731f;
        Stage g(camera(shot,1480,800,t,(t-first)*24/(n-1)),t,shot,(t-first)*24/(n-1),550000);
        campania(g);
        SunMap wall;
        wall.init(V(0,0,74),Y,171,3512,g);
        float minSeparation=FAR,minHeight=FAR,nearest=FAR;
        int pairA=-1,pairB=-1,low=-1,checks=0,heights=0,roost=0;
        for(int k=0;k<4*n;k++){
            g.s=first+k/96.f;g.t=k/float(4*(n-1));g.cam=camera(shot,1480,800,g.s,g.t);
            auto all=avis::flightplan(g);
            for(auto&a:all){
                if(g.s<a.start)continue;
                V pos=a.location(g.s);
                for(auto&b:all){
                    if(a.id>=b.id||g.s<b.start)continue;
                    float d=len(pos-b.location(g.s));
                    checks++;
                    if(d<minSeparation){minSeparation=d;pairA=a.id;pairB=b.id;}
                }
                V q=wall.project(pos);
                if(q.x<0||q.y<0||q.x>=wall.size||q.y>=wall.size)continue;
                float height=wall.z.at(int(q.x),int(q.y));
                if(height< -99)continue;
                float gap=pos.y-height;
                if(a.perched()&&g.s<a.start+.112f){
                    roost++;nearest=min(nearest,gap);continue;
                }
                heights++;
                if(gap<minHeight){minHeight=gap;low=a.id;}
            }
        }
        printf("%s at 96 Hz, %d pair samples, closest centres %d and %d at %.3f m\n",
            shot==TERRACE?"terrace":"tree",checks,pairA,pairB,minSeparation);
        printf("%d flight samples above scenery from 112 ms after lift, closest centre %d at %.3f m\n",heights,low,minHeight);
        if(roost)printf("%d launch samples from the ridge, closest centre %.3f m above tiles\n",roost,nearest);
        if(minSeparation<.851f||minHeight<.376f||nearest<.011f)good=false;
    }
    return good?0:1;
}
