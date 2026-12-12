// Run inside sea with sh verify.sh. Isolate the marine geometry, materials,
// shutter and HDR water. Use the actual camera and daylight clock. A
// neutral sky and unoccluded sun keep this a small deterministic test.
#include "../camera.h"
#include "../raster.h"
#include "../cloud/bank.h"
#include <cstring>
#include <ctime>
struct Weather:vesuvio::Day{
    explicit Weather(const Stage&g):vesuvio::Day(g){}
    V sky(V n)const{return mix(horizon,high,ss(0.f,.77f,n.y));}
};
inline float sunshine(V,V){return 1.f;}
#include "sea.h"
using namespace littoral;
namespace audit {
const char*names[]={"coast","terrace","tree","run","surge"};
constexpr int first[]={7,24,47,57,71},duration[]={192,168,240,192,216};
inline bool valid(V v){return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);}
void expect(bool ok,const char*name){
    if(!ok){fprintf(stderr,"Failed test: %s\n",name);std::abort();}
}
void titles(){
    int count=0;
    for(int i=53;i<=178;i++){
        float t=i/191.f,s=7+i/24.f;
        Camera c=camera(COAST,1998,1080,s,t);
        Stage g(c,s,COAST,t,79500);
        Fleet fleet(g);
        Vessel(g,fleet.ships.front()).make();
        c.w=531;c.h=124;c.cx-=88;c.cy-=842;
        Raster r(c);
        r.draw(g);
        for(auto&hit:r.image.a)count+=hit.id!=0;
    }
    printf("Coast 53–178, expanded caption box x88..618 y842..965. Rig contacts %d px.\n",count);
    expect(!count,"caption");
}
void stroke(){
    int wet=0,dry=0;
    for(int i=0;i<87;i++){
        float s=57+i/24.f,t=i/191.f;
        Stage g(camera(RUN,1998,1080,s,t),s,RUN,t,0);
        Fleet fleet(g);auto&b=fleet.ships.front();
        Field sea(s);Breakers breakers(fleet,s);
        for(int side:{1,-1})for(int j=0;j<3;j++){
            Stroke o(b,s,j,side);
            V a=b.to(o.blade);
            float p=fr(oarBeat(s,j,side));
            V w=sea.low(a.x,a.z,1.f);
            float white=0,light=1,tide=0;
            breakers.hulls(a,w,white,light);breakers.shore(a,w,white,tide);
            float relative=a.y-(w.y+.078f*sq(w.y));
            expect(abs(len(o.blade-o.pin)-2.48f)<.0001f,"pivot to tip length");
            if(p>.075f&&p<.47f){expect(relative<0,"power stroke");wet++;}
            if(p>.625f&&p<.91f){expect(relative>0,"return stroke");dry++;}
        }
    }
    printf("Run 0–86, six oars. %d immersed power stroke and %d dry return samples.\n",wet,dry);
}
uint64_t exercise(int shot,int i,int width=281){
    int w=width,h=int(roundf(w*1080.f/1998.f));
    float t=i/float(duration[shot]-1),s=first[shot]+i/24.f;
    Stage g(camera(shot,w,h,s,t),s,shot,t,168000);
    seaGeometry(g);
    for(auto&t:g.faces){
        for(auto p:{t.a,t.b,t.c}){
            expect(valid(p.p)&&valid(p.n)&&std::isfinite(p.u+p.v),"vertex");
            expect(len2(p.p)<sq(1200.f),"near-field geometry");
        }
        expect(valid(t.m.c),"albedo");
    }
    Frame f(w,h);Weather sky(g);
    if(shot==RUN||shot==SURGE){
        g.lum({-.12f,2.7f,9.7f},{8.f,4.1f,.6f},.055f,3.71f);
        g.box({0,2.7f,10.f},{2.7f,1.6f,.4f},M(V(2.8f,1.1f,.31f),LUMEN));
    }
    Raster raster(g.cam);
    raster.draw(g);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        RayHit q=raster.image(x,y);
        if(!q.id)continue;
        auto&face=g.faces[q.id-1];
        float z=1/q.iz,u=q.u*z,v=q.v*z,r=1-u-v;
        f.z(x,y)=z;
        V ray=g.cam.ray(x+.5f,y+.5f);
        Texel m{g.cam.p+ray*z,un(face.a.n*r+face.b.n*u+face.c.n*v),-un(ray),face.m.c,
            face.a.u*r+face.b.u*u+face.c.u*v,face.a.v*r+face.b.v*u+face.c.v*v,
            z/g.cam.F,g.s,face.m};
        if(face.m.paint)face.m.paint(m);
        expect(valid(m.n)&&valid(m.c)&&std::isfinite(m.rough+m.thin),"material");
        f.color(x,y)=m.c;
    }
    seaLayer(f,g,sky);liftShutter(f,g);
    uint64_t hash=1469598103934665603ULL;
    int wet=0;
    for(int i=0;i<w*h;i++){
        float z=f.z[i];V p=f.color[i];
        expect(std::isfinite(z)&&z>0&&z<=FAR&&valid(p),"radiance and depth");
        if(z<FAR-1)wet++;
        for(float q:{z,p.x,p.y,p.z}){
            U bits;std::memcpy(&bits,&q,sizeof(q));
            hash=(hash^bits)*1099511628211ULL;
        }
    }
    if(shot!=TREE)expect(wet>w,"visible water or vessel");
    printf("%-8s %3d   %6zu faces    %016llx\n",names[shot],i,g.faces.size(),
           (unsigned long long)hash);
    return hash;
}
}
int main(int argc,char**argv){
    using namespace audit;
    if(argc==2&&string(argv[1])=="contacts"){titles();stroke();return 0;}
    uint64_t A=exercise(COAST,31),B=exercise(RUN,13);
    for(int i:{0,11,22,39,48,58,116,177,191})exercise(COAST,i);
    for(int i:{0,53,114,167})exercise(TERRACE,i);
    exercise(TREE,156);
    for(int i:{0,7,17,34,46,60,71,85,90,111,158,191})exercise(RUN,i);
    for(int i:{0,37,117,129,146,177,189,196,208,215})exercise(SURGE,i);
    expect(exercise(RUN,13)==B,"run replay");
    expect(exercise(COAST,31)==A,"coast replay");
    puts("All finite. Both out-of-order replays identical.");
}
