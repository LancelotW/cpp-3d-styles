#include "../camera.h"
#include "skin.h"
#include "../../dark/reef/anchors.h"
#include <limits>
using namespace cetus;
struct Lowest{
    float d=1000,at=-1;
    int i=-1,j=-1;
    void see(float q,float when,int a=0,int b=0){
        if(d>q){d=q;at=when;i=a;j=b;}
    }
};
inline float col(V p){return len(p);}
void living(){
    Lowest baby,hand,tail,head,rib,waterMother,waterYoung,apex,leeward;
    float low=100,high=-100,small=100,big=-100;
    for(int f=0;f<blue::frames[blue::BREATH];f++){
        float s=161+f/24.f;
        auto a=blue::swimmer(s,false),b=blue::swimmer(s,true);
        float arc=0,minor=0;
        V l=a.spine(-7),l2=b.spine(-7);
        for(int i=0;i<=64;i++){
            float x=-7+13.43f*i/64.f;
            V v=a.spine(x),q=b.spine(x);
            arc+=col(v-l);minor+=col(q-l2);l=v;l2=q;
            waterMother.see(-a.skin(x,0,-1).y,s,i);
            waterYoung.see(-b.skin(x,0,-1).y,s,i);
            for(int k:{-1,1}){
                for(int j=0;j<=8;j++){
                    float angle=PI*j/8.f;
                    V skin=b.skin(x,angle,k);
                    if(len2(skin-a.root)<sq(3.5f))baby.see(a.distance(skin),s,i,k*j);
                }
                if(i>22)continue;
                for(int j=0;j<=2;j++){
                    float u=j*.5f,span=i/22.f;
                    V fin=b.fin(k,span,u,j==1?-1:0);
                    V finA=a.fin(k,span,u,j==1?1:0);
                    hand.see(a.distance(fin),s,i,k);
                    leeward.see(b.distance(finA),s,i,k);
                    tail.see(a.distance(b.fluke(k,span,u,-1)),s,i,k);
                    apex.see(-finA.y,s,i,k);
                }
            }
        }
        low=min(low,arc);high=max(high,arc);
        small=min(small,minor);big=max(big,minor);
    }
    auto report=[](const char*s,Lowest t){
        printf("%-20s % .4fm at %6.3fs at index %d %d\n",s,t.d,t.at,t.i,t.j);
    };
    report("Calf/torso",baby);report("Calf fin/torso",hand);report("Calf tail/torso",tail);
    report("Mother fin/calf",leeward);report("Water/crown",waterMother);report("Water/calf",waterYoung);
    report("Air/adult fin",apex);
    printf("Spine length adult %.3f..%.3f, calf %.3f..%.3f\n",low,high,small,big);
}
bool contact(){
    Lowest a,b;
    for(int frame=98;frame<199;frame++){
        float s=50+frame/24.f;
        auto p=dark::whale(s);
        float gapA=1000,gapB=1000;
        for(int i=0;i<=90;i++){
            float x=-4.f+5.f*i/90.f,t=i/90.f;
            for(int j=0;j<=8;j++){
                V v=p.skin(x,PI-j*.033f,-1);
                V w=p.fin(-1,t,j/8.f,-1);
                gapA=min(gapA,v.y-dark::bed(v.x,v.z));
                gapB=min(gapB,w.y-dark::bed(w.x,w.z));
            }
        }
        if(gapA<=.002f&&a.at<0)a.see(gapA,s,frame);
        if(gapB<=.002f&&b.at<0)b.see(gapB,s,frame);
    }
    printf("Trunk touch %.3fs Fin %.3fs\n",a.at,b.at);
    return abs(a.at-54.60f)<.055f&&abs(b.at-56.10f)<.055f;
}
void ribs(){
    for(int frame=70;frame<=190;frame+=5){
        float s=87+frame/24.f;
        auto p=dark::whale(s);
        printf("%3d [%5.3f] ",frame,p.loss);
        for(int i=0;i<14;i++){
            int outside=0;
            for(int j=0;j<14;j++){
                float u=.188f+.052f*j;
                auto r=reef::ribFrame(p,i,u,-1);
                auto v=r.p-p.axis(Z)*r.r;
                if(p.loss<.284f){
                    V centre=p.spine(v.x);
                    v=mix(v,centre,(1-ss(.105f,.284f,p.loss))*.319f);
                }
                outside+=p.distance(v)>.007f;
            }
            printf("%3d",outside);
        }
        printf("\n");
    }
}
int main(int argc,char**argv){
    if(argc==1||string(argv[1])=="living")living();
    if((argc==1||string(argv[1])=="contact")&&!contact())return 1;
    if(argc==1||string(argv[1])=="ribs")ribs();
}
