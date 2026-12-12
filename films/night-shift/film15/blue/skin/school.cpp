#include "../camera.h"
#include "skin.h"
using namespace cetus;
struct Test {
    float least=1000;
    V q=0;
    int frame=0,k=0,i=0,j=0;
    void see(float d,V point,int f,int side,int row,int column){
        if(d<least){least=d;q=point;frame=f;k=side;i=row;j=column;}
    }
    void report(const char*name)const{
        printf("%s: %+6.3f m, t%.3f f%03d; side %d, part %02d:%02d P(%+.3f %+.3f %+.3f)\n",name,least,161+frame/24.f,frame,k,i,j,q.x,q.y,q.z);
    }
};
V finSkin(const Pose& p,int side,float t,float chord,float face){
    if(t<Axilla::span)return Axilla(p,side,chord,face).line(t);
    return p.fin(side,t,chord,face);
}
struct Axis{
    V p;
    float r;
};
int main(){
    Test seen[6],local[6];
    for(int f=0;f<408;f++){
        float s=161+f/24.f;
        Pose mother=blue::swimmer(s,false),calf=blue::swimmer(s,true);
        vector<Axis> fin;
        for(int i=0;i<=31;i++){
            for(int k:{-1,1})for(int j=0;j<6;j++){
                float t=i/31.f,u=(j+.45f)/6.f;
                V a=finSkin(mother,k,t,u,1),b=finSkin(mother,k,t,u,-1);
                V q=(a+b)*.5f;
                float r=len(a-q);
                fin.push_back({q,max(.007f,r)});
            }
        }
        for(auto&x:local)x=Test();
        auto test=[&](V q,int idx,int k,int i,int j){
            float d=mother.distance(q);
            local[idx].see(d,mother.local(q),f,k,i,j);
            if(idx<=2){
                float best=2.f;
                for(const Axis&a:fin){
                    float u=len2(q-a.p);
                    if(u<sq(best+a.r))best=sqrtf(u)-a.r;
                }
                local[idx+3].see(best,mother.local(q),f,k,i,j);
            }
        };
        for(int k:{-1,1}){
            for(int i=0;i<=29;i++){
                float t=i/29.f;
                for(int j=0;j<=6;j++){
                    float phi=TAU*j/7.f;
                    float u=.5f-.5f*cosf(phi),v=j<4?1:-1;
                    V hand=finSkin(calf,k,t,u,v),lobe=calf.fluke(k,t,u,v);
                    test(hand,1,k,i,j);test(lobe,2,k,i,j);
                }
            }
            for(int i=0;i<=37;i++){
                float x=mix(-7.f,6.48f,i/37.f);
                for(int j=0;j<7;j++){
                    V v=calf.skin(x,PI*j/6.f,k);
                    test(v,0,k,i,j);
                }
            }
        }
        for(int i=0;i<6;i++)if(local[i].least<seen[i].least)seen[i]=local[i];
    }
    const char*names[]={"Body against torso","Fin against torso","Tail against torso","Body against fin","Fin against fin","Tail against fin"};
    bool ok=true;
    for(int i=0;i<6;i++){
        seen[i].report(names[i]);
        if(seen[i].least<0.f)ok=false;
    }
    return ok?0:1;
}
