#include "set.h"
using namespace thief;
inline void check(bool value,const char*msg){
    if(value)return;
    fprintf(stderr,"FAILED %s\n",msg);std::exit(3);
}
inline float moving(const Camera&a,const Camera&b){
    V p=b.p+b.f*b.focus;
    auto q=a.project(p);
    return len(flat(V(q.x-1008,0,q.y-432)));
}
int main(){
    int count=0;
    for(int id:{0,8,9,10,11}){
        auto&take=coast::takes[id];int n=take.length*24;
        auto lens=[&](int k){
            Shot a(id,k);auto b=block(a.seconds);
            Camera c=Take(a).lens(2016,864,b);
            if(id==9&&k<43){
                auto o=shoreBlocking(a.seconds);auto old=a.lens(2016,864,o);
                check(len2(c.p-old.p)+len2(c.f-old.f)==0.f&&c.F==old.F,"early refuge camera");
                check(len2(b.crabs[0].p-o.crabs[0].p)+len2(b.shells[1].p-o.shells[1].p)==0.f,"run into refuge");
            }
            if(a.seconds>gone+.25f)check(!b.shells[0].visible,"cap reappeared");
            if(id==8)check(b.crabs[0].home==shoreBlocking(a.seconds).crabs[0].home,"handover");
            check(c.p.y>ground(c.p.x,c.p.z)&&c.focus>.001f&&c.F>0&&c.iris>0,"lens off set");
            check(abs(dot(c.r,c.u))+abs(dot(c.f,c.r))+abs(dot(c.f,c.u))<.0001f,"lens basis");
            check(len(c.project(c.p+c.f*c.focus)-V(1008,432,c.focus))<.014f,"lens centre");
            return c;
        };
        vector<Camera> tape;
        float delta=0,focus=0,pan=0;
        int frame=0;
        for(int i=0;i<n;i++){
            Camera q=lens(i);
            if(i){
                auto& prev=tape.back();
                auto d=moving(prev,q);
                if(d>delta){frame=i;delta=d;}
                pan=max(pan,acosf(clip(dot(prev.f,q.f),-1.f,1.f))*(180.f/PI));
                focus=max(focus,abs(q.focus-prev.focus));
            }
            tape.push_back(q);
        }
        for(int i=n-1;i>=0;i--){
            auto a=lens(i);auto&b=tape[i];
            check(len2(a.p-b.p)+len2(a.f-b.f)+len2(a.r-b.r)==0&&a.F==b.F&&a.focus==b.focus,"reverse seek");
        }
        count+=n;
        printf("%-8s  %3d placements, reverse seek exact. Peak target travel %.2f px at %d, turn %.3f degrees, focus change %.3f cm.\n",take.name,n,delta,frame,pan,focus);
    }
    check(count==912,"replacement count");
    for(float s:{68.81f,69.28f,70.22f,71.91f,79.23f,83.86f,87.88f}){
        int id=s<72?9:s<79?10:11;Shot shot(id,(s-coast::takes[id].start)*24);
        auto b=block(s);auto c=Take(shot).lens(2016,864,b);Stage g(c,s);environment(g,b);
        auto m=wash::tide.row(-13.72f);
        printf("Waterline over old cap position at %.3f s   z %.3f cm.  Wave height term %.3f.\n",s,m.edge,m.run);
        if(s<72)check(m.run<.01f&&m.edge>4.35f,"breaker in return");
        if(s>87)check(m.edge<-.41f,"late tide has not covered impression");
    }
    printf("%d placements passed. The first 43 frames of the original refuge run retain their exact camera, shell and crab paths.\n",count);
}
