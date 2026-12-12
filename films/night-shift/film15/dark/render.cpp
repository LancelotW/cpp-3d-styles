#include <charconv>
#include <cstring>
#include <limits>
#include "optics.h"
#include "bench.h"
#include "contact.h"
#include "snow.h"
#include "surge.h"
#include "peel.h"
#include "girdle.h"
#include "sweep.h"
namespace dark {
void expose(int id,int width,int height,float t){
    Bench test;
    auto lens=dive(id,width,height,t);
    Gate s(lens,id,t);deploy(s);test.mark("ready");
    s.carcass();test.mark("whale");
    bottom::build(s);test.mark("floor");
    if(id>=WINTER){
        s.object=REEF;s.shadow=true;s.velocity=0;
        succession(s,lens.shutter);test.mark("reef");
    }
    if(id>=SCENT){
        s.object=ANIMAL;s.shadow=true;s.velocity=0;
        articulate(s);animals::build(s);test.mark("animals");
    }
    if(test.on)fprintf(stderr,"[%zu:%zu] ",s.view.faces,s.faces);
    s.view.fine.canopy(s.plate);
    Shelter ao;ao.gather(s);
    s.view.fine.substrate(s.plate);test.mark("shade");
    BodyWater water;water.integrate(s);test.mark("water");
    Pic image(width,height);
    for(int y=0,k=0;y<height;y++)for(int x=0;x<width;x++,k++){
        float z=s.plate.z[k];V output;
        if(z<FAR){
            V ray=s.cam.ray(x+.5f,y+.5f);
            V p=s.cam.p+ray*z;
            const Record& r=s.data[k];
            V n=un(s.plate.n[k]),w=-un(ray);
            if(dot(n,w)<0)n=-n;
            Mat mat(s.plate.color[k],s.plate.sheen[k],r.tag,r.rough,r.trans);
            if(r.object==WHALE){
                mat.rough=mix(.59f,.245f,mat.sheen);
                if(mat.sheen>.9f)mat.rough=.124f;
            }
            Hit hit{p,n,w,r.uv,z,z/s.cam.F,r.tag};
            output=enlighten(s,hit,mat,n,r.object,ao.read(x,y,z),k);
        }
        image[k]=output+water.read(x,y,z);
    }
    test.mark("light");
    if(s.view.fine.count){
        if(test.on)fprintf(stderr,"{%d} ",s.view.fine.count);
        s.view.fine.integrate(s,image,[&](int x,int y,int k,const Hit& h,Mat m,int part){
            return enlighten(s,h,m,h.n,part,ao.read(x,y,h.z),k)+water.read(x,y,h.z);
        });
        test.mark("filament");
    }
    surge::Pool silt;silt.expose(s,image);peel::expose(s,image);test.mark("silt");
    shutter(s,image);test.mark("shutter");
    snow::expose(s,image);silt.dust(s,image);test.mark("snow");
    if(!getenv("DARK_SHARP"))develop(image);
    test.mark("gate");
    print(s,image);test.mark("finish");
    test.end();
}
}
int main(int argc,char**argv){
    if(argc!=7){fprintf(stderr,"render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    int shot=-1;for(int i=0;i<8;i++)if(dark::shots[i]==string(argv[1]))shot=i;
    auto integer=[](const char* q){
        int value=0;
        const char* end=q+std::strlen(q);
        auto number=std::from_chars(q,end,value);
        return number.ptr==end&&number.ec==std::errc()?value:-1;
    };
    int w=integer(argv[2]),h=integer(argv[3]),n=integer(argv[4]),first=integer(argv[5]),count=integer(argv[6]);
    if(shot<0||w<8||h<8||n<=0||first<0||count<0||count>n||first>n-count)return 2;
    if(size_t(w)*h>size_t(std::numeric_limits<int>::max()/3))return 2;
    for(int i=first;i<first+count;i++)dark::expose(shot,w,h,n==1?.5f:i/float(n-1));
    return fflush(stdout)||ferror(stdout)?3:0;
}
