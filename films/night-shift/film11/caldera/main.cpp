#include "negative.h"
#include "insula.h"
#include "flight.h"
#include "breathing.h"
#include "quay/landing.h"

#ifdef BAY_AUDIT
#include "audit.h"
#endif
struct Cut{const char*name;int first,count;};
const Cut cuts[]={{"coast",7,192},{"terrace",24,168},{"tree",47,240},{"run",57,192},{"surge",71,216}};
static void expose(int shot,int frame,int w,int h){
    if(shot==RUN){atLanding(frame,w,h);return;}
    float s=cuts[shot].first+frame/24.f,t=float(frame)/(cuts[shot].count-1);
    Timer timer;
    Stage g(camera(shot,w,h,s,t),s,shot,t,840000);
    campania(g);
    timer.mark("town");
    Weather weather(g);

    timer.mark("atmosphere");
    seaGeometry(g);
    timer.mark("boats");
    if(getenv("SKYTIME")||getenv("BAY_CPU"))fprintf(stderr,"%.3fs %zu faces %zu lamps  ",s,g.faces.size(),g.lights.size());
    // Capture the instantaneous silhouettes on the roof and sails.
    // For the eye the same birds are exposed over a finite time below.
    size_t staticCount=g.faces.size();
    for(const auto& bird:avis::flightplan(g))bird.pose(g,g.s);
#ifdef BAY_AUDIT
    inspection::model(g);
#endif
    baylight::Summer light(g,weather);
    g.faces.resize(staticCount);
    baylight::summer=&light;
    timer.mark("maps");
    int aa=2;if(auto a=getenv("BAY_AA"))aa=std::clamp(atoi(a),1,3);
    widescreen::Plate plate(g,weather);
    plate.resolve(aa);timer.mark("surface");
    if(shot==TREE)vector<FilmTri>().swap(g.faces);
    seaLayer(plate.f,g,weather);timer.mark("sea");
    capua::Airborne air(plate.f,g,weather);
    air.ember();air.haze();timer.mark("smoke");
    weather.composite(plate.f);timer.mark("weather");
    plate.blend();
    littoral::liftShutter(plate.f,g);
    air.shimmer();air.spindrift();air.particles();
    avis::air(plate.f,g,weather);timer.mark("life");
#ifdef BAY_AUDIT
    inspection::frame(plate.f,g.s);
#endif
    baylight::summer=nullptr;
    plate.write();
    if(getenv("SKYTIME")||getenv("BAY_CPU"))fputc('\n',stderr);
}
#ifndef BAY_NO_ENTRY
static int number(const char* text){
    int n=0;
    auto end=text+std::char_traits<char>::length(text);
    auto parsed=std::from_chars(text,end,n);
    return parsed.ec==std::errc()&&parsed.ptr==end?n:-1;
}
int main(int argc,char**argv){
    if(argc<7){
        fprintf(stderr,"Usage: ./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");
        return 2;
    }
    string shot=argv[1];
    int id=-1;
    for(int i=0;i<5;i++)if(shot==cuts[i].name)id=i;
    int w=number(argv[2]),h=number(argv[3]),total=number(argv[4]);
    if((id!=TREE&&id!=SURGE&&id!=RUN)||w<48||h<28||w>16000||h>16000||total!=cuts[id].count)return 2;
    if(string(argv[5])=="--frames"){
        for(int k=6;k<argc;k++){
            int frame=number(argv[k]);
            if(frame<0||frame>=total)return 2;
            expose(id,frame,w,h);
        }
    }else{
        if(argc!=7)return 2;
        int first=number(argv[5]),count=number(argv[6]);
        if(first<0||first>=total||count<0||count>total-first)return 2;
        int step=1;
        if(const char* a=getenv("CALDERA_STEP"))step=std::clamp(number(a),1,total);
        for(int k=0;k<count;k+=step)expose(id,first+k,w,h);
    }
    return std::fflush(stdout)==0?0:1;
}
#endif
