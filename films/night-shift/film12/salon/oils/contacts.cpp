// Proofs in the painting's native units. Sample the same polygonal bands
// used for the five fingers. Negative gaps show deliberate overlap in
// projection, for example the thumb in front of the lacquer.
#include "../../dog/dog.hpp"
#include "oils.hpp"
#include "../base.hpp"
#include "../cues.hpp"
namespace oils::test {
struct Silhouette {
    std::vector<V> band;
    void from(const Hand& h,int id) {
        auto tool=Hand::form(id<4?h.digit(id):h.thumb());
        auto push=[&](V p) {
            V q=p-h.pivot;
            q.x*=h.reach();
            band.push_back(h.pivot+rotate(q,h.angle()));
        };
        for(const auto& s:tool.shape)push(s.p-s.n);
        for(auto i=tool.shape.rbegin();i!=tool.shape.rend();++i)push(i->p+i->n);
    }
    double gap(V centre,double radius)const{
        V prev=band.back();
        double closest=1.e10;
        for(V p:band){
            V t=p-prev;
            double h=dot(t,t);
            V q=prev+t*(h>1.e-10?sat(dot(centre-prev,t)/h):0.);
            closest=std::min(closest,dot(centre-q,centre-q));
            prev=p;
        }
        return std::sqrt(closest)-radius;
    }
};
struct Event {
    double dist=1.e8;
    int f=-1;
    void see(double d,int n){if(d<dist){dist=d;f=n;}}
    void report(const char* what)const{
        std::printf("%-28s %+7.3f  (frame %d)\n",what,dist,f);
    }
};
int check(bool detail){
    Event firstFree,lastApproach,wag,release,take,thumbNose,border,grip,firstTouch;
    for(bool arrival:{false,true})for(int frame=0;frame<(arrival?240:216);++frame){
        Cues c;c.setup(arrival?"return":"freedom",frame,1920,1080);
        Hand h(c.open,c.sec);Silhouette shape[5];
        double d=1.e10,mins[5];
        for(int id=0;id<5;id++){
            shape[id].from(h,id);
            mins[id]=shape[id].gap({c.ball.x,c.ball.y},c.rad);
            d=std::min(d,mins[id]);
            if(id)for(auto p:shape[id].band)
                border.see(std::min({p.x-804.,1046.-p.x,p.y-757.,1042.-p.y}),frame);
        }
        if(arrival){
            if(frame<201)lastApproach.see(d,frame);
            if(frame==201)firstTouch.see(d,frame);
            if(frame==204)take.see(d,frame);
            thumbNose.see(shape[4].gap({c.p.nose.x,c.p.nose.y},c.g*.04),frame);
            if(frame>=221)grip.see(mins[4],frame);
        }else{
            if(frame>60)firstFree.see(d,frame);
            if(frame==60)release.see(d,frame);
            if(frame>=78&&frame<=157){
                for(int i=0;i<=120;++i){
                    double u=i/120.;
                    int j=std::min(3,int(u*4.));auto& q=c.p.rig.tail;
                    auto pt=c.p.at(cubic(q[std::max(0,j-1)],q[j],q[j+1],q[std::min(4,j+2)],u*4.-j));
                    double r=c.g*(.0057+.0351*std::pow(1.-u,1.37));
                    if(pt.x>1170.||pt.y>1140.||pt.y<640.)continue;
                    for(auto& digit:shape)wag.see(digit.gap({pt.x,pt.y},r),frame);
                }
            }
        }
        if(detail){
            if((!arrival&&frame>=27&&frame<=70)||(arrival&&frame>=171&&frame<=223))
                std::printf("%2d  %7.3f  sphere (%4.0f,%3.0f)  fingers %+6.2f %+6.2f %+6.2f %+6.2f  thumb %+6.2f\n",frame,c.sec,c.ball.x,c.ball.y,mins[0],mins[1],mins[2],mins[3],mins[4]);
            if(arrival&&frame%3==0&&frame>75&&frame<160){
                auto a=c.cam.proj({380,294}),b=c.cam.proj({380,151}),q=c.cam.proj({329,703});
                std::printf("%2d  %7.3f  eyes (%4.0f,%3.0f)  crown (%4.0f,%3.0f)  posy (%4.0f,%3.0f)\n",
                frame,c.sec,a.x,a.y,b.x,b.y,q.x,q.y);
            }
        }
    }
    release.report("Release");firstFree.report("Closest after release");
    wag.report("Closest tail");lastApproach.report("Closest before return");
    firstTouch.report("First contact on return");take.report("Weight transferred");grip.report("Thumb seated over ball");
    thumbNose.report("Thumb to nose");border.report("Front layer margin");
    return release.dist>0.||firstFree.dist<0.||wag.dist<0.||lastApproach.dist<0.
        ||firstTouch.dist>0.||take.dist>0.||grip.dist>0.||thumbNose.dist<0.||border.dist<0.;
}
}
int main(int argc,char**){return oils::test::check(argc>1);}
