#include "../forest.hpp"
#include "../../director.hpp"
#include "../../raster.hpp"
#include <ctime>
int main(int argc,char**argv){
    double t0=clock();int n=0;
    for(int idx:{0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17}){
        if(argc>1&&std::string(argv[1])!="all"&&director::shotId(argv[1])!=idx)continue;
        auto cut=director::cuts[idx];
        int count=idx==3||idx==6||idx==10?27:idx==1?18:9;
        if(argc>2)count=(idx==3||idx==10||(idx==6&&argc>3))?int((cut.end-cut.at)*24):count*2;
        int sumvis=0,sumob=0,glowMax=0;
        for(int i=0;i<count;i++){
            ++n;
            Scene s;s.w=480;s.h=200;director::block(s,idx,i,float(count));
            photography::Film film;film.init(s.cam,s.w,s.h,false,V(),V());
            s.renderData=&film;
            s.submit=[](Scene&s,const Tri&tri){((photography::Film*)s.renderData)->raster(tri,s.object);};
            forest::build(s);
            glowMax=std::max(glowMax,int(s.glows.size()));
            for(auto&car:s.car){
                int total=0,hits=0,flag=0;float at=0;
                for(float x:{-.64f,0.f,.64f})for(float y:{.35f,.76f,.99f})for(float z:{-1.72f,0.f,1.62f}){
                    if(y>.86f&&z!=0)continue;
                    V w=car.point(x,y,z),p=s.cam.project(w);
                    int a=int(p.x),b=int(p.y);if(a<0||b<0||a>=s.w||b>=s.h||p.z<.2f)continue;
                    total++;int k=b*s.w+a;
                    if(film.inv[k]*(p.z-.04f)>1){hits++;auto m=film.g[k].m;flag=m.kind*100+m.tag;at=1/film.inv[k];}
                }
                if(hits>0)printf("%s %6.2f %c n=%d/%d hit=%d depth %.1f  Wstation %.1f\n",cut.shot,s.time,car.red?'R':'W',hits,total,flag,at,s.car[0].station);
                sumvis+=total;sumob+=hits;
            }
            if(idx==13||idx==14){
                V p=s.cam.project(pond::focus(s.time));int x=int(p.x),y=int(p.y);
                if(p.z>0&&x>=0&&y>=0&&x<s.w&&y<s.h){
                     ++sumvis;if(film.inv[y*s.w+x]*(p.z-.003f)>1){++sumob;printf("%s %f blocked traveller\n",cut.shot,s.time);}
                }
            }
            if(!i)fprintf(stderr,"%-10s submitted %zu   visible %zu   glows %zu\n",cut.shot,film.ntri,film.drawn,s.glows.size());
        }
        fprintf(stderr,"%-10s blocked %d/%d rays, glows peak %d\n",cut.shot,sumob,sumvis,glowMax);
    }
    fprintf(stderr,"%d views took %.2f cpu sec\n",n,(clock()-t0)/CLOCKS_PER_SEC);
}
