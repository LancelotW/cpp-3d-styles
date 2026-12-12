#include "waterlight.h"
#include "grains.h"
#include "alert.h"

namespace littoral {
inline void take(int index,int w,int h,bool wide=false){
    Timer clock;
    water.seek(wide?0:index);
    coast::Take shot(wide?1:2,index);
    float s=shot.seconds;
    front.clock(s);
    auto b=block(s);
    auto cam=shot.lens(w,h,b);
    Stage g(cam,s);
    wash::tide.build(wide?min(s,12.f):20.f);
    wash::foliage.build(s);
    wash::shoreline(g,b);
    if(getenv("SKYTIME"))fprintf(stderr,"\n%.3fs #%d  ",s,index);
    clock.mark("forecast");
    coast::StageFloor floor;
    coast::pressure(floor.pressure,s);
    coast::ejecta(g,floor);
    if(wide)coast::displacedGrains(g);
    coast::clasts::scatter(g);
    coast::amphipod(g);
    sift(g);
    clock.mark("shore");
    coast::Exposure shutter(cam);
    shutter.registerPart(g.faces.size(),0);
    for(auto&c:b.crabs)if(c.visible){
        watcher(g,c);shutter.registerPart(g.faces.size(),c.id+1);
    }
    int hero=0;
    for(auto&sh:b.shells)if(sh.visible){
        if(sh.id==5)hero=g.faces.size();
        spiral(g,sh);shutter.registerPart(g.faces.size(),sh.id+6);
    }
    if(getenv("SKYTIME"))fprintf(stderr,"%zu triangles ",g.faces.size());
    clock.mark("company");
    shoal.setup(g,hero);
    dress(g,hero,b.shells[5]);
    moving.assemble(g,hero,b.shells[5].at(honey::massCentre));
    SunMap key;key.init(V(7.6f,.4f,3.27f),sunlight,31.f,935,g);
    clock.mark("keel");
    int samples=2;if(auto x=getenv("SHORE_SAMPLES"))samples=std::clamp(atoi(x),1,3);
    Frame frame(w,h);Footing shade;
    coast::develop(g,frame,floor,samples,&shutter,&shade);
    clock.mark("develop");
    shelter(frame,cam,shutter,s);
    shutter.roll(frame,shot,b,cam);clock.mark("exposure");
    if(!getenv("WASH_BED")){
        if(s<=8.39f)surfLayer(frame,cam,s,b);
        else if(s<9.03f){
            Frame old=frame;
            surfLayer(old,cam,s,b);
            paint(frame,cam,s,b,shade,key);
            float turn=ss(8.39f,9.03f,s);
            for(int i=0;i<w*h;i++)frame.color[i]=mix(old.color[i],frame.color[i],turn);
        }else paint(frame,cam,s,b,shade,key);
    }
    clock.mark("wash");
    coast::finish(frame,cam);clock.mark("lens");
    if(wide)coast::filmTitle(frame.color,s);
    writeFrame(frame.color);
    if(getenv("SKYTIME"))fprintf(stderr,"\n");
}
}
int main(int argc,char**argv){
    if(argc<5)return 2;
    const string shot=argv[1];
    int w=atoi(argv[2]),h=atoi(argv[3]);
    if(w<8||h<4)return 2;
    if(shot=="--study"||shot=="--wide"){
       for(int i=4;i<argc;++i){
           int frame=atoi(argv[i]);
           if(frame<0||frame>=144)return 2;
           littoral::take(frame,w,h,shot=="--wide");
       }
       return 0;
    }
    if(argc!=7||(shot!="windfall"&&shot!="beach"))return 2;
    int n=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    if(n!=144||first<0||count<0||count>n||first>n-count)return 2;
    for(int j=0;j<count;j++)littoral::take(first+j,w,h,shot=="beach");
    return 0;
}
