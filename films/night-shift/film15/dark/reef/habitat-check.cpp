#include "congregation.h"
#include "quarry.h"
#include "offshoots.h"
#include <algorithm>
#include <cstdio>
using namespace reef;
namespace audit {
// The independent raster samples every submitted valve in plan. Compare
// the result with the sparse ray query used to plant the scavengers' toes.
struct Tide {
    static constexpr int W=289,H=102; static constexpr float pitch=.0181f;
    static constexpr float x0=-2.163f,z0=-1.422f;
    float top[H][W];
    float low=100.f,high=-100.f;
    int samples=0;
    float units=1.f/pitch;
    Tide(){
        for(int j=0;j<H;j++)for(int i=0;i<W;i++)top[j][i]=dark::bed(x0+pitch*i,z0+pitch*j);
    }
    void begin(const Settler&s){
        low=100.f;high=-100.f;
    }
    void point(V a){
        float f=a.y-dark::bed(a.x,a.z);low=min(f,low);high=max(f,high);
    }
    void test(V a,V b,V c){
        point(a);point(b);point(c);
        int ix0=std::max(0,int(ceilf((min(a.x,min(b.x,c.x))-x0)*units)));
        int iz0=std::max(0,int(ceilf((min(a.z,min(b.z,c.z))-z0)*units)));
        int ix1=std::min(W-1,int(floorf((max(a.x,max(b.x,c.x))-x0)*units)));
        int iz1=std::min(H-1,int(floorf((max(a.z,max(b.z,c.z))-z0)*units)));
        if(ix1<ix0||iz1<iz0)return;
        float det=(b.z-c.z)*(a.x-c.x)+(c.x-b.x)*(a.z-c.z);
        if(abs(det)<1.0e-16f)return;
        for(int j=iz0;j<=iz1;j++)for(int i=ix0;i<=ix1;i++){
            float x=x0+pitch*i,z=z0+pitch*j;
            float u=((b.z-c.z)*(x-c.x)+(c.x-b.x)*(z-c.z))/det;
            float v=((c.z-a.z)*(x-c.x)+(a.x-c.x)*(z-c.z))/det;
            if(u>=0&&v>=0&&u+v<=1.f){
                top[j][i]=max(top[j][i],c.y+(a.y-c.y)*u+(b.y-c.y)*v);samples++;
            }
        }
    }
    void triangle(const Vertex&a,const Vertex&b,const Vertex&c,const Mat&){test(a.p,b.p,c.p);}
    void quad(V a,V b,V c,V d,V,V,V,V,const Mat&){test(a,b,c);test(a,c,d);}
    int check(float time){
        float worst=0;int fail=0,under=0,scaffold=0;
        for(int j=0;j<H;j++)for(int i=0;i<W;i++){
            float x=x0+pitch*i,z=z0+pitch*j;
            float foil=bedTop(x,z,time),expected=top[j][i],height=dark::bed(x,z);
            if(expected>height+.00005f)scaffold++;
            if(foil+.00002f<expected)under++;
            float delta=abs(foil-expected);
            worst=max(worst,delta);
            if(delta>.0002f)fail++;
        }
        printf("%d ray comparisons. %d on the valves. %d misses, %d over 0.2 mm, %.4f mm maximum deviation.\n",W*H,scaffold,under,fail,worst*1000.f);
        return fail;
    }
};
int shellRun(float seconds){
    int shot=seconds<141.f?dark::VAULT:seconds<151.f?dark::PARISH:dark::CITY;
    auto&grid=town();
    Tide gauge;
    int current=0,both=0,above=0,far=0,hidden=0,dropped=0,twin=0,single=0;
    float worst=0,pit=0;
    V marker;
    for(auto&q:grid.list){
        if(!emerged(q,shot))continue;
        auto site=specimen(q,shot,seconds);
        current++;
        both+=!site.f.single;
        gauge.begin(q);
        valves(gauge,site.f,site.lod,site.color);
        if(gauge.low>.0001f){if(above<6)printf("  site %d, R %.4f, single %d, chipped %d. Side-up %.4f, lowest %.3f mm.\n",q.id,q.radius,site.f.single,site.f.chipped,dot(q.N,site.f.w),1000*gauge.low);above++;twin+=!site.f.single;single+=site.f.single;}
        if(gauge.low>.0005f)far++;
        if(gauge.low>worst){worst=gauge.low;marker=q.p;}
        if(gauge.high<0)hidden++;
        if(gauge.high<-.0005f)dropped++;
        pit=min(pit,gauge.high);
    }
    printf("%s at %.4fs. %d valve sites, %d paired. %d sites detached by >0.1 mm, %d by >0.5 mm. %d entirely beneath seabed (%d by >0.5 mm).\n",dark::shots[shot],seconds,current,both,above,far,hidden,dropped);
    printf("Unsupported singles %d, paired %d.\n",single,twin);
    printf("Extreme seabed clearances %.4f mm, %.4f mm. Highest (%+.3f,%+.3f,%+.3f).\n",worst*1000,pit*1000,marker.x,marker.y,marker.z);
    return gauge.check(seconds)+above;
}
}
int main(){
    int bad=0;
    for(float t:{103.75f,143.208333f,156.5f})bad+=audit::shellRun(t);
    auto&list=rib_garden::outliers();auto&generated=satellites();
    float e=0;
    for(int i=0;i<int(min(list.size(),generated.size()));i++){
        auto&a=list[i];auto&b=generated[i];
        e=max(e,max(abs(a.u-b.u),abs(a.v-b.v)));
    }
    printf("Shared handoff of %zu primary and %zu outlying individuals. Largest position delta against macro include %.7f mm.\n",rib_garden::plants().size(),generated.size(),e);
    return bad||generated.size()!=list.size()||e>.00001f;
}
