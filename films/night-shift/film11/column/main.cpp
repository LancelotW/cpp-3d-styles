#include "negative.h"
#include "insula.h"
#include "flight.h"
#include "breathing.h"
#include "cloud/survey.h"
#ifdef BAY_AUDIT
#include "audit.h"
#endif
struct Cut{const char*name;int first,count;};
const Cut cuts[]={{"coast",7,192},{"terrace",24,168},{"tree",47,240},{"run",57,192},{"surge",71,216}};
static void expose(int shot,int frame,int w,int h){
    float s=cuts[shot].first+frame/24.f,t=float(frame)/(cuts[shot].count-1);
    Timer timer;
    Stage g(camera(shot,w,h,s,t),s,shot,t,840000);
    campania(g);
    timer.mark("town");
    Weather weather(g);
    vesuvio::survey(weather);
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
int main(int argc,char**argv){
    if(argc!=7){fprintf(stderr,"Usage: ./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    string shot=argv[1];
    int id=-1;for(int i=0;i<5;i++)if(shot==cuts[i].name)id=i;
    int w=atoi(argv[2]),h=atoi(argv[3]),total=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    if(id<0||w<48||h<28||total!=cuts[id].count||first<0||count<0||first+count>total)return 2;
    for(int k=0;k<count;k++)expose(id,first+k,w,h);
    return 0;
}
#endif
