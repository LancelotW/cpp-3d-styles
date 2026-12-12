#include "emulsion.h"
#include "decapod.h"
#include "floc.h"
#include "shutter.h"
#include <ctime>
#include <climits>
#include <charconv>
namespace gill {
void take(Take q,const Calcite& bone){
    float start=now();auto ticks=clock();
    Camera camera=photograph(q,bone);
    Glass glass(q,camera);
    bone.draw(glass);bone.bloomDebris(glass);bone.encrust(glass);float a=now();
    colony(glass,bone);visitor(glass,bone);Floc(glass,bone).draw();float b=now();
    Lens lens(glass);lens.expose();float d=now();
    if(!getenv("GILL_STILL")&&!lens.pinhole)Motion(glass,bone).sweep(lens.photo);
    lens.output();float e=now();
    if(getenv("GILL_TIME"))fprintf(stderr,"%4d  %.3f sec  %.3f cpu  bone %.3f  colony %.3f  optics %.3f  out %.3f   %lld spans + %lld facets   %.2f mm field\n",
        q.frame,e-start,double(clock()-ticks)/CLOCKS_PER_SEC,a-start,b-a,d-b,e-d,glass.lines,glass.triangles,camera.field);
}
}

namespace {
using gill::Shot;
struct Slate {Shot shot;int count;};
bool parseShot(std::string_view name,Slate& slate){
    if(name=="bloom")slate={gill::BLOOM,240};
    else if(name=="breathe")slate={gill::BREATHE,288};
    else if(name=="drift")slate={gill::DRIFT,216};
    else return false;
    return true;
}
int number(std::string_view part){
    if(part.empty())return -1;
    int value;
    const char* end=part.data()+part.size();
    auto [p,err]=std::from_chars(part.data(),end,value);
    return err==std::errc{}&&p==end?value:-1;
}
int usage(){
    std::fprintf(stderr,"Usage: ./render bloom|breathe|drift WIDTH HEIGHT TOTAL FIRST COUNT\n"
                        "       ./render --study WIDTH HEIGHT SHOT:FRAME [SHOT:FRAME ...]\n");
    return 1;
}
} // namespace

int main(int argc,char** argv){
    using namespace gill;
    if(argc<5)return usage();
    int w=number(argv[2]),h=number(argv[3]);
    if(w<1||h<1||1LL*w*h>INT_MAX/3)return usage();
    Slate slate;
    struct Request{Shot shot;int first,count,total;};
    std::vector<Request> requests;
    if(std::string_view(argv[1])=="--study"){
        // A list of discontinuous stills can share the same carved rib.
        for(int i=4;i<argc;++i){
            std::string_view line=argv[i];
            auto split=line.find(':');
            if(split==line.npos||!parseShot(line.substr(0,split),slate))return usage();
            int frame=number(line.substr(split+1));
            if(frame<0||frame>=slate.count)return usage();
            requests.push_back({slate.shot,frame,1,slate.count});
        }
    }else{
        if(argc!=7||!parseShot(argv[1],slate))return usage();
        int total=number(argv[4]),first=number(argv[5]),count=number(argv[6]);
        if(total<1||first<0||count<1||count>total||first>total-count)return usage();
        requests.push_back({slate.shot,first,count,total});
    }
    // A proof and a production frame start from the same clock arithmetic,
    // including identical floating-point contraction at the half-frame.
    float a=now();
    Calcite bone;
    if(getenv("GILL_TIME"))fprintf(stderr,"rib %.3f sec\n",now()-a);
    for(auto request:requests)for(int i=request.first;i<request.first+request.count;++i)
        take({w,h,i,request.total,request.shot},bone);
    return std::fflush(stdout)==0?0:3;
}
