// Offline geometry regression. No colour frames or production output.
#define SHORE_BLOCK
#define SHORE_HERMIT
#define SHORE_SPIRAL
#include "lens.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <bit>
using namespace coenobita;
struct Record {
    float worst=0,when=0;int who=-1,count=0;
    void see(float d,float s,int id) {
        count++;
        if(count==1||d>worst){worst=d;when=s;who=id;}
    }
    void report(const char* label) const {
        if(!count)return;
        printf("%s %d samples. Maximum %.6f D on crab %d at %.4f s\n",label,count,worst,who,when);
    }
};
struct Sample {
    V p=0;int n=0;
    void add(V q){p+=q;++n;}
    V get()const{return p/max(1,n);}
};
inline bool valid(V a) {
    return std::isfinite(a.x)&&std::isfinite(a.y)&&std::isfinite(a.z);
}
// Compare a sample of every independent structure, including UVs and
// normals. Avoid addresses, which legitimately change across invocations.
static uint64_t fingerprint(const vector<FilmTri>& a) {
    uint64_t value=a.size();
    for(size_t i=0;i<a.size();i+=31){
        auto& x=a[i];
        for(float h:{x.a.p.x,x.a.p.y,x.a.p.z,x.b.p.x,x.b.p.y,x.b.p.z,
                     x.c.n.x,x.c.n.y,x.c.n.z,x.c.u,x.c.v,x.m.rough,x.m.c.x}){
            value=(value^std::bit_cast<uint32_t>(h))*1099511628211ULL;
        }
    }
    return value;
}
struct Replay {int frame,id;uint64_t value;};
int main(int argc,char**argv) {
    vector<Replay> order;
    int stride=argc>1?max(1,atoi(argv[1])):1;
    int end=argc>2?min(2112,atoi(argv[2])):2112;
    int start=argc>3?max(0,atoi(argv[3])):0;
    int frames=0,animals=0,bad=0,off=0,ungrounded=0,ungripped=0,untouched=0;
    long long coordinates=0;
    Record palm[2],above,below,span,tail,whip;
    Stage g(Camera(2016,864,V(1,2,-8),Y,1.22f),0.f);
    for(int frame=start;frame<end;frame+=stride) {
        int k=0;while(k<11&&frame>=coast::takes[k+1].start*24)k++;
        coast::Shot sh(k,frame-coast::takes[k].start*24);
        float s=sh.seconds;auto b=block(s);g.s=s;g.cam=sh.lens(2016,864,b);
        if((frame%240)==0)fprintf(stderr,"t %.2f s, %d animals\n",s,animals);
        frames++;
        for(const auto& c:b.crabs){
            if(!c.visible)continue;
            g.faces.clear();
            Animal q(g,c);
            bool onscreen=g.visible(c.p+(Y*.24f+c.f()*.117f)*c.D,.866f*c.D);
            if(!onscreen){q.lod=0;off++;}
            q.draw();
            if(g.faces.empty())continue;
            animals++;
            if(frame==94||frame==559||frame==950||frame==1086||frame==1497||frame==1853)
                order.push_back({frame,c.id,fingerprint(g.faces)});
            V origin=c.p,center=q.world(q.B);
            tail.see(len(center-c.attachment)/c.D,s,c.id);
            Sample nail[4],grip[2];
            // The last annulus on each extended flagellum has no UV
            // seam. Test the nearest terminal vertex against the moving
            // shell ridge, including the radius of the whisker itself.
            V ridge;
            bool tapping=false;
            float nearest=99;
            int annulus=q.lod==3?39:q.lod==2?25:16;
            if(k==5&&c.id<4){
                constexpr float first[4]={39.58f,37.429f,37.86f,40.414f};
                constexpr float next[4]={39.99f,38.914f,40.014f,0.f};
                constexpr float turns[4]={.778f,.553f,.242f,.899f};
                constexpr float angles[4]={43.f,43.f,45.f,42.f};
                if(min(abs(s-first[c.id]),abs(s-next[c.id]))<.036f){
                    const auto& home=b.shells[c.id+1];
                    V u=shellwork::Ring(c.id+1,turns[c.id]).point(TAU*angles[c.id]/48.f+.015f*sinf(23*s));
                    ridge=home.at(u*home.D);
                    tapping=true;
                }
            }
            float extent=0;
            for(const auto& t:g.faces){
                int mat=t.m.seed>>16,code=(t.m.seed&65535)-q.code,which=-1;
                bool test=t.m.paint==cuticle;
                if(test&&mat==NAIL) {
                    if(code==230)which=0;
                    if(code==261)which=1;
                    if(code==291)which=2;
                    if(code==322)which=3;
                } else if(test&&mat==PINCER){
                    if(code==530)which=4;
                    if(code==704)which=5;
                }
                if(tapping&&code==annulus&&!test&&(t.m.k==HAIR||t.m.k==CHITIN)){
                    nearest=min(nearest,min(len2(t.a.p-ridge),min(len2(t.b.p-ridge),len2(t.c.p-ridge))));
                }
                const PN* v[]={&t.a,&t.b,&t.c};
                for(const auto* pt:v) {
                    if(!valid(pt->p)||!valid(pt->n)||!std::isfinite(pt->u)||!std::isfinite(pt->v)){
                        if(++bad<7)fprintf(stderr,"nonfinite vertex %.4f id %d coat %d code %d\n",s,c.id,mat,code);
                    }
                    extent=max(extent,len2(pt->p-origin));
                    if(which>=0&&pt->v>.9999f) {
                        if(which<4)nail[which].add(pt->p);
                        else grip[which-4].add(pt->p);
                    }
                }
            }
            if(tapping){
                float distance=sqrtf(nearest)/c.D;
                whip.see(distance,s,c.id);
                if(distance>.006f){
                    untouched++;
                    fprintf(stderr,"whip miss id%d t %.4f error %.6f D\n",c.id,s,distance);
                }
            }
            coordinates+=g.faces.size()*3;
            span.see(sqrtf(extent)/c.D,s,c.id);
            bool shore=c.legs>.999f&&c.emerge>.94f;
            bool climb=c.id==0&&s>23.60f&&s<26.75f;
            if(shore&&!climb){
                float low=10,second=10;
                for(const auto& tip:nail) {
                    if(!tip.n){++bad;continue;}
                    V p=tip.get();
                    float y=(p.y-ground(p.x,p.z))/c.D;
                    if(y<low){second=low;low=y;}
                    else if(y<second)second=y;
                }
                above.see(low,s,c.id);
                below.see(-low,s,c.id);
                if(low>.006f&&++ungrounded<26)
                    fprintf(stderr,"no foot %.4f id%d low %.4f second %.4f above ground, base %.4f twist %.3f\n",s,c.id,low,second,(c.p.y-ground(c.p.x,c.p.z))/c.D,c.twist);
            }
            for(int hand:{0,1}) {
                float w=hand?c.smallWeight:c.bigWeight;
                if(w<.999f)continue;
                V goal=hand?c.tipSmall:c.tipBig;
                float e=grip[hand].n?len(grip[hand].get()-goal)/c.D:99.f;
                palm[hand].see(e,s,c.id);
                if(e>.006f&&++ungripped<26)
                    fprintf(stderr,"grip miss %.4f id%d hand%d error %.4f weight %.3f emerge %.3f\n",s,c.id,hand,e,w,c.emerge);
            }
        }
    }
    int changed=0;
    for(auto it=order.rbegin();it!=order.rend();++it){
        int k=0;while(k<11&&it->frame>=coast::takes[k+1].start*24)++k;
        coast::Shot sh(k,it->frame-coast::takes[k].start*24);
        auto b=block(sh.seconds);auto& c=b.crabs[it->id];
        g.faces.clear();g.cam=sh.lens(2016,864,b);g.s=sh.seconds;
        Animal q(g,c);
        if(!g.visible(c.p+(Y*.24f+c.f()*.117f)*c.D,.866f*c.D))q.lod=0;
        q.draw();
        if(fingerprint(g.faces)!=it->value)++changed;
    }
    printf("Geometry replay in reverse order, %zu poses tested, %d changes.\n",order.size(),changed);
    printf("At the master lens, %d frames, %d posed animals (%d outside the lens at reduced detail).\n",frames,animals,off);
    printf("%lld triangle corners including position, normal and UV, %d invalid or missing records.\n",coordinates,bad);
    printf("Unsupported ashore %d, missed grips %d, missed taps %d. Shore test excludes the climb inside the prize.\n",ungrounded,ungripped,untouched);
    palm[0].report("Major claw");
    palm[1].report("Minor claw");
    if(whip.count)whip.report("Queue antenna against the next whorl");
    above.report("Signed sand clearance of the lowest walking toe");
    below.report("Toe penetration");
    span.report("Radius from ground anchor");
    tail.report("From thorax to shell attachment");
    return bad||ungrounded||ungripped||untouched||changed?1:0;
}
