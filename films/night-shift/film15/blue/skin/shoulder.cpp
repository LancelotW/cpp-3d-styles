// Inspect the skin across the axilla without illumination or camera effects.
// The microrelief spans both surfaces. A hard boundary would produce a
// systematic step across successive rows in the close side view.
#include "../camera.h"
#include "skin.h"
using namespace cetus;
int main(){
    Stage g=blue::stage(blue::STILL,1824,1200,205.f/215.f);
    Frame f(g.w,g.h);
    Plate plate(g,f);
    Coronula<Plate>(plate,g,g.whales[0]).all();
    plate.flush();
    int count=0;
    double change=0,angle=0;
    float depth=0;
    for(int y=710;y<=1060;y+=15)for(int x=1480;x<g.w;x++){
        auto a=plate.record(x-1,y),b=plate.record(x,y);
        if(a.ink.part()!=HIDE||b.ink.part()!=WING||b.q.x>.022f)continue;
        change+=255.f*abs(sqrtf(f.color(x-1,y).y)-sqrtf(f.color(x,y).y));
        angle+=57.29578f*acosf(clip(dot(f.n(x-1,y),f.n(x,y)),-1.f,1.f));
        depth=max(depth,1000.f*abs(f.z(x-1,y)-f.z(x,y)));
        count++;
    }
    if(count<12)return 2;
    printf("Axilla at STILL 205  %d crossings, mean change %.2f levels, %.2f degrees, maximum z change %.2fmm\n",
           count,change/count,angle/count,depth);
    return change/count<2.5&&angle/count<4.5&&depth<1.5f?0:1;
}
