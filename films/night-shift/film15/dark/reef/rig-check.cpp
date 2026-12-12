#include "reef.h"
#include <cstdio>
namespace checks {
struct Sink:dark::Scene{
    using dark::Scene::Scene;
    V hit=0;
    float gap=40.f,high=-40.f;
    int faces=0,filter=-1;
    void clear(){gap=40.f;high=-40.f;faces=0;}
    void triangle(const dark::Vertex&a,const dark::Vertex&b,const dark::Vertex&c,const dark::Mat&m)override{
        if(filter>=0&&m.tag!=reef::code(reef::collar,filter)&&m.tag!=reef::code(reef::jawplate,filter))return;
        for(auto& v:{a,b,c}){
            float d=v.p.y-dark::bed(v.p.x,v.p.z);
            if(d<gap){gap=d;hit=v.p;}
            high=max(high,d);
        }faces++;
    }
};
bool armSeat(float time){
    bool good=true;
    auto p=dark::whale(time);
    Sink s(Camera(836,550,V(0,8,-6),V(0,0,-1),.395f),time,dark::CITY,.75f);
    printf("Pectoral in water at %.4f seconds\n",time);
    for(int side:{-1,1}){
        s.filter=-1;
        s.clear();reef::paddle(s,side);
        printf("  Side %d, forelimb min %.2f mm max %.2f mm, %d faces\n",side,s.gap*1000,s.high*1000,s.faces);
        s.clear();reef::scapula(s,side);
        printf("  Scapula min %.2f mm max %.2f mm, %d faces\n",s.gap*1000,s.high*1000,s.faces);
        good&=s.gap<=.0001f&&s.high>.001f;
        int all=0,visible=0,supported=0;float high=-1e6f;
        for(int j=0;j<4;j++){
            int n=reef::digitSize[j];
            printf("  Ray %d:", j);
            for(int i=0;i<n;i++){
                int id=3311+77*j+5*i+side;
                s.filter=id;
                s.clear();
                reef::digits(s,side);
                float gap=s.gap;
                printf(" %+.2f",1000*gap);
                visible+=s.high>.0001f;supported+=gap<=.0001f;
                high=max(high,gap);all++;
            }
            printf(" mm\n");
        }
        good&=all==22&&all==visible&&all==supported;
        printf("  %d pieces, %d supported, %d above the sediment. Max base clearance %.2f mm.\n",all,supported,visible,1000*high);
    }
    return good;
}
inline V r(const cetus::Pose&p,int i,int side,float u){return reef::rib(p,i,u,side);}
bool fall(){
    bool good=true;
    constexpr int steps=36;
    for(int side:{-1,1})for(int i=0;i<14;i++){
        if(!reef::tipped(i,side))continue;
        int count=0;float low=1e6f,high=0,tip=-1e6f,velocity=0,t0=0,t1=0,deep=1.e6f;
        V last=0;
        for(int k=0;k<1248;k++){
            float s=87.f+k/96.f;
            auto p=dark::whale(s);float q=reef::releasedRib(p,i,side);
            if(q<=0||q>=1)continue;
            if(!count)t0=s;
            t1=s;
            float length=0;V a=r(p,i,side,0.f);
            if(count)velocity=max(velocity,len(a-last)*96.f);
            last=a;
            for(int j=1;j<=steps;j++){
                V b=r(p,i,side,j/float(steps));length+=len(a-b);a=b;deep=min(deep,b.y-reef::soil(b));
            }
            low=min(low,length);high=max(high,length);
            tip=max(tip,a.y-reef::soil(a));count++;
        }
        good&=count>32&&tip<.022f&&deep>-.033f&&high-low<.00005f;
        printf("Lowest centre %.2f mm. ",deep*1000);
        printf("Rib %d side %+d, %.3f to %.3f, %d samples. Max tip %.2f mm, arc %.3f–%.3fm. Deformation %.2f%%. Max detach rate %.3f m/s on compressed clock.\n",
                i,side,t0,t1,count,tip*1000,low,high,(high-low)/low*100,velocity);
    }
    return good;
}
}
int main(){bool valid=checks::fall();valid&=checks::armSeat(156.5f);return !valid;}
