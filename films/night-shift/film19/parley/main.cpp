#include "actors.hpp"
#include "river.hpp"
#include "action.hpp"
#include "surface.hpp"
#include <charconv>
namespace court {
using namespace ford;
inline void picture(const View& v) {
    sandstone=march::gauze;
    Pair live(v);
    shore::back(v);
    current::river(v,live);
    shore::edge(v);
    action::far(v,live);
    muster::back(v);
    action::stage(v,live);
    liquid::release(v,live);
    mirrors::oldReflection(v);
    muster::front(v);
    action::near(v,live);
    shore::front(v);
    if(v.shot==Shot::tremor)wing::paint(v,shore::perch(v.t),shore::perchAngle(v.t));
    if(v.shot==Shot::regalia){
        auto f=crowns::feather(v.t);
        wing::paint(v,f.perch,f.angle);
    }
}
inline void scene(const View& v) {
    picture(v);
    mirrors::through(v,picture);
}
}
int main(int argc,char**argv){
    using namespace ford;
    if(argc!=7){fprintf(stderr,"render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    int id=0;while(id<21&&std::string_view(argv[1])!=names[id])id++;
    auto read=[](const char* s){
        int v=0;
        const char* end=s+std::strlen(s);
        auto result=std::from_chars(s,end,v);
        return result.ec==std::errc{}&&result.ptr==end?v:-1;
    };
    int w=read(argv[2]),h=read(argv[3]),n=read(argv[4]),f=read(argv[5]),k=read(argv[6]);
    if(id>=21||w<1||w>8192||h<1||h>8192||n!=24*(seconds[id+1]-seconds[id])||f<0||f>=n||k<1||k>n-f)return 3;
    const char* q=getenv("FORD_SS");
    int ss=q?std::clamp(read(q),1,4):3;
    for(int i=f;i<f+k;i++){
        auto start=std::chrono::steady_clock::now();
        auto v=rostrum::at(Shot(id),i);
        begin(v,w,h,ss);
        court::scene(v);
        auto made=std::chrono::steady_clock::now();
        if(!expose())return 4;
        auto finish=std::chrono::steady_clock::now();
        if(getenv("FORD_CLOCK")){
            fprintf(stderr,"%s %04d  %7.3f s  %d×%d @%d  draw %.3f   press %.3f\n",
                 names[id],i,v.t,w,h,ss,std::chrono::duration<double>(made-start).count(),
                 std::chrono::duration<double>(finish-made).count());
        }
    }
    return fflush(stdout)?5:0;
}
