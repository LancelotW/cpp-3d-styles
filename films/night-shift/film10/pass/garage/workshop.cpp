// Single-car studio inspection, independent of the location lighting and motion blur.
// From garage, sh snap study 1560 650 1 4 1.27 -5.51 0 .564 -.23 1.407
#include "garage.hpp"
// The studio uses the shared film buffer, without the location probe or shadow pass.
V env(V,float);
namespace forest {
inline bool cutout(int,float,float,float,Mat&,V&){return true;}
inline V sky(const Scene&,V r){return env(r,.192f);}
}
namespace pond {inline V hero(float){return V();}}
#include "../raster.hpp"
#include <chrono>
using namespace std;
using namespace garage;
using Timer=std::chrono::steady_clock;
float elapsed(Timer::time_point start){return chrono::duration<float>(Timer::now()-start).count();}
struct Frame{
    int x,y; vector<unsigned char> out;
    Frame(int x,int y):x(x),y(y){out.resize(3*x*y);}
    void put(int i,V a){for(int k=0;k<3;k++){float q=max(0.f,a[k]);
        q=1.f-1.f/powf(1+.94f*q,1.25f);
        out[3*i+k]=std::clamp(int(255.f*powf(q,1.f/2.21f)),0,255);
    }}
    void save(){fwrite(out.data(),1,out.size(),stdout);}
};
V env(V r,float rough){
    float x=r.x,y=r.y,z=r.z;
    float edge=.011f+rough*.25f;
    V sky=mix(V(.015f,.017f,.022f),V(.53f,.614f,.696f),sm(.044f,.95f,y));
    sky+=V(2.9f,3.3f,3.52f)*range(y,.42f,.565f,edge)*sm(-.3f,.01f,z+x);
    sky+=V(1.54f,1.23f,1.02f)*range(y,.14f,.266f,edge)*sm(.37f,.786f,x);
    sky+=V(2.6f,2.86f,3.21f)*range(x-.266f*z,-.42f,-.388f,edge)*sm(-.3f,.04f,y);
    sky+=V(.533f,.678f,.86f)*range(y,-.125f,-.073f,edge);
    sky+=V(.041f,.043f,.05f)*sm(-.194f,-.847f,y);
    return sky;
}
int main(int argc,char** argv){
    if(argc<11||atoi(argv[1])<=0||atoi(argv[2])<=0||(atoi(argv[3])!=0&&atoi(argv[3])!=1)){
        fprintf(stderr,"usage: workshop width height car[0,1] eyeX eyeY eyeZ targetX targetY targetZ lens [time opening lamps brake mode]\n");
        return 2;
    }
    Scene s;s.w=atoi(argv[1]);s.h=atoi(argv[2]);int id=atoi(argv[3]);
    s.cam.p={float(atof(argv[4])),float(atof(argv[5])),float(atof(argv[6]))};
    V look={float(atof(argv[7])),float(atof(argv[8])),float(atof(argv[9]))};
    s.cam.focal=atof(argv[10])*s.w;
    s.cam.f=norm(look-s.cam.p);s.cam.r=norm(cross(oy,s.cam.f));s.cam.u=norm(cross(s.cam.f,s.cam.r));
    s.cam.w=s.w;s.cam.h=s.h;s.cam.nearZ=.003f;
    s.car[id].red=id;
    s.time=argc>11?atof(argv[11]):65.f;
    auto& c=s.car[id];c.spin=-.23f;
    c.pop=argc>12?atof(argv[12]):1;c.lights=argc>13?atof(argv[13]):.3f;
    c.brake=argc>14?atof(argv[14]):0;
    int mode=argc>15?atoi(argv[15]):0;
    photography::Film g;g.init(s.cam,s.w,s.h,false,V(),oy);
    s.renderData=&g;s.submit=[](Scene& s,const Tri& t){static_cast<photography::Film*>(s.renderData)->raster(t,s.object);};
    s.object=id+1;
    Timer::time_point start=Timer::now();
    Coach car(s,c);car.finish();
    float tm=elapsed(start);
    fprintf(stderr,"tri %zu / %zu in %.2fms. ",g.drawn,g.ntri,tm*1000);
    Frame pic(s.w,s.h);int covered=0;
    for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){
        int k=j*s.w+i;float d=1/g.inv[k];
        V r=s.cam.r*((i+.5f-.5f*s.w)/s.cam.focal)+s.cam.u*((.5f*s.h-j-.5f)/s.cam.focal)+s.cam.f;
        V p=s.cam.p+r*d,view=-norm(r);
        if(g.inv[k]<=0){
            V v=mix(V(.113f,.138f,.161f),V(.273f,.291f,.315f),sat(view.y*1.8f+.45f));
            if(view.y>0){V q=s.cam.p-view*(s.cam.p.y/view.y);
                float ao=sm(1.43f,.42f,abs(q.x))*sm(2.552f,1.19f,abs(q.z)),foot=bell((abs(q.z)-car.axle)/.26f)*bell((abs(q.x)-car.beam)/.2f);
                v*=max(.043f,(1-.913f*ao)*(1-.96f*foot));
            }
            pic.put(k,v);continue;
        }
        auto& a=g.g[k];covered++;
        V n=norm(a.n); if(dot(n,view)<0)n=-n;
        Mat m=a.m;Hit hit;hit.p=p;hit.object=id+1;hit.n=n;hit.view=view;hit.depth=d;hit.pixel=d/s.cam.focal;
        hit.r=ox;hit.f=oz;hit.x=p.x;hit.station=p.z;
        surface(s,hit,m,n);
        float nv=sat(dot(n,view)),graz=pow(1-nv,5);
        V ref=2*nv*n-view;
        V diffuse=V(.129f,.139f,.159f)+V(.391f,.453f,.54f)*sat(n.y+.13f)+
                  V(.75f,.771f,.791f)*sat(dot(n,norm({-1,.7f,-.45f})))+V(.6f,.5f,.412f)*sat(dot(n,norm({1,.49f,.713f})));
        float gloss=1.f-.75f*m.rough;
        V f=mix(V(.019f+.024f*m.coat),m.base,m.metal);f=mix(f,V(1.f),graz);
        V color=diffuse*m.base*(1-.74f*m.metal)+env(ref,m.rough)*f*gloss+m.emit;
        color*=.919f+.081f*sat((p.y-.06f)*2);
        if(mode==1)color=(n+1)*.45f;
        if(mode==2)color=m.base;
        if(mode==3){float h=m.tag;color={rnd((int)h),rnd((int)h+99),rnd((int)h*7)};}
        pic.put(k,color);
    }
    fprintf(stderr,"shaded %d in %.1fms, total %.1fms\n",covered,(elapsed(start)-tm)*1000,elapsed(start)*1000);
    pic.save();
}
