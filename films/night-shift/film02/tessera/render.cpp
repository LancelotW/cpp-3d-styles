#include "light.h"
#include "shutter.h"
#include "air.h"
#include <chrono>
namespace solaire {
static void focus(Frame&b,float target,float blur){
    int w=b.w,h=b.h;
    vector<float>r(w*h);vector<V>out(w*h);
    float maxRadius=min(39.f,w*.023f);
    for(int i=0;i<w*h;i++)r[i]=min(maxRadius,abs(b.inv[i]-1/target)*blur*w);
    struct Acc {V rgb;float w;void add(V c,float v){rgb+=c;w+=v;}};
    vector<Acc>d(max(w,h)+3);
    // A variable six-sided iris, integrated by three fractional line sweeps.
    for(int pass=0;pass<3;pass++){
        int dx=pass==2?-1:1,dy=pass==0?0:1,st=dx+dy*w;
        auto line=[&](int x,int y){
            int count=min(dx>0?w-x:x+1,dy>0?h-y:w);
            if(count<=0)return;
            std::fill(d.begin(),d.begin()+count+1,Acc{V{},0});
            int start=x+y*w;
            for(int i=0,j=start;i<count;i++,j+=st){
                float length=r[j]*(pass?.438f:.511f);
                int q=int(length);float a=length-q;
                int first=max(0,i-q),last=min(count,i+q+1);
                float f=1.f/(1+2*length);
                V c=b.rgb[j]*f;
                d[first].add(c,f);d[last].add(-c,-f);
                if(first>0){d[first-1].add(c*a,f*a);d[first].add(-c*a,-f*a);}
                if(last<count){d[last].add(c*a,f*a);d[last+1].add(-c*a,-f*a);}
            }
            Acc sum{V{},0};
            for(int i=0,j=start;i<count;i++,j+=st){
                sum.add(d[i].rgb,d[i].w);out[j]=sum.rgb/max(.00001f,sum.w);
            }
        };
        if(pass){for(int x=0;x<w;x++)line(x,0);for(int y=1;y<h;y++)line(dx>0?0:w-1,y);}
        else for(int y=0;y<h;y++)line(0,y);
        out.swap(b.rgb);
    }
}
struct Negative{
    static constexpr int N=65536;
    float curve[N];
    Negative(){
        for(int i=0;i<N;i++){
            float v=i*(9.f/N);
            float aces=(v*(2.51f*v+.03f))/(v*(2.43f*v+.59f)+.14f);
            curve[i]=4.f+250.5f*powf(sat(aces),1/2.23f);
        }
    }
    unsigned char operator()(float a,float grain)const{
        float f=max(0.f,min(N-1.003f,(N/9.f)*a));
        int i=int(f);return static_cast<unsigned char>(min(255.f,max(0.f,lerp(curve[i],curve[i+1],f-i)+grain)));
    }
};
static const Negative film;
void print(const Frame&b,const Scene&s,const Stage&a){
    int w=s.width,h=s.height;float kx=float(b.w)/w,ky=float(b.h)/h;
    vector<unsigned char> buf(w*h*3);
    for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++){
        float u=(x+.5f)*kx-.5f,v=(y+.5f)*ky-.5f;
        float ur=u-b.w*.5f,vr=v-b.h*.5f;
        float r2=(ur*ur+vr*vr)/(b.w*b.w);
        u-=ur*(.018f*r2);v-=vr*(.018f*r2);
        V q=b.pixel(u,v)*.41f;
        q+=(b.pixel(u-.434f*kx,v+.162f*ky)+b.pixel(u+.434f*kx,v-.162f*ky)
           +b.pixel(u-.162f*kx,v-.434f*ky)+b.pixel(u+.162f*kx,v+.434f*ky))*.1475f;
        q*=a.cam.expose*(.903f-.322f*r2);
        float d=.21f*(q.x+q.z)+.58f*q.y;
        q=mix(q,white*d,.043f);
        float grain=hash(x,y,18u);
        buf[i++]=film(q.x,grain);buf[i++]=film(q.y,grain);buf[i++]=film(q.z,grain);
    }
    if(fwrite(buf.data(),1,buf.size(),stdout)!=buf.size())std::exit(9);
}
// Bloom from the exposed Fresnel in the wide. Integrate just the hot
// amber highlights recorded in the lens, before the shutter and the iris.
// A turned or obscured beacon cannot put light onto the negative.
static void filament(Frame& b,const Lens& l,const Stage& a){
    if(a.shot!=5||a.light<.005f)return;
    V p=l.view(a.signal);if(p.z<.01f)return;
    V c=l.screen(p);
    float r=.046f*l.f/p.z;
    float sum=0,area=0;
    for(int y=max(0,int(c.y-r));y<=min(b.h-1,int(c.y+r));y++)
        for(int x=max(0,int(c.x-r));x<=min(b.w-1,int(c.x+r));x++){
            if(sq(x-c.x)+sq(y-c.y)>r*r)continue;
            V q=b.rgb[x+y*b.w];
            sum+=sat(.466f*(q.x-.72f))*sat(2.36f*(q.y-q.z));
            area+=1;
        }
    float flux=sum/max(1.f,area);if(flux<.025f)return;
    for(int y=max(0,int(c.y-5*r));y<=min(b.h-1,int(c.y+5*r));y++)
        for(int x=max(0,int(c.x-5*r));x<=min(b.w-1,int(c.x+5*r));x++){
            float d=(sq(x-c.x)+sq(y-c.y))/(r*r);
            float halo=.27f*expf(-.739f*d)+.071f*expf(-.235f*d);
            b.rgb[x+y*b.w]+=V(1,.383,.033)*(halo*flux);
        }
}
static void render(const string&shot,int w,int h,float t){
    static const Venetian tile;
    bool log=std::getenv("TIMING")!=nullptr;
    auto start=std::chrono::steady_clock::now(),last=start;
    auto mark=[&](const char*part){
        if(!log)return;
        auto now=std::chrono::steady_clock::now();
        fprintf(stderr,"%s %.1f | ",part,std::chrono::duration<double,std::milli>(now-last).count());last=now;
    };
    Stage a=blocking(shot,t);
    Scene s;s.width=w;s.height=h;s.eye=a.cam.eye;s.look=a.cam.look;s.shot=shot;
    s.faces.reserve(a.shot==0?420000:915000);
    hall(s,a);addActors(s,t);
    if(log)fprintf(stderr,"%s %.3fs %zu tris | ",shot.c_str(),t,s.faces.size());
    mark("geo");
    Sunshine sunmap(s,a);mark("sun");Ground ground(s,a);mark("floor");
    Lighting lights{s,a,sunmap,ground,tile};
    Arcade arcade(s);lights.arcade=&arcade;mark("bounce");
    int fw=int(w*.565f),fh=int(h*.565f),gw=int(w*.315f),gh=int(h*.315f);
    Frame mirror(fw,fh),door(gw,gh);
    Lens fl=Lens(fw,fh,a.cam).floorMirror();
    exposeFacets(mirror,s,fl,FLOOR_VIEW);lights.light(mirror,fl,FLOOR_VIEW);
    lights.floor=&mirror;mark("reflections");
    if(a.cam.look.z<a.cam.eye.z){
        Lens dl=Lens(gw,gh,a.cam).doorMirror();
        exposeFacets(door,s,dl,DOOR_VIEW);lights.light(door,dl,DOOR_VIEW);lights.glazing=&door;
    }
    mark("glass");
    Frame liftMirror(max(64,int(w*.214f)),max(48,int(h*.214f)));
    if((a.shot==8||a.shot==9)&&a.lift<.997f){
        Lens lm(liftMirror.w,liftMirror.h,a.cam);lm=lm.doorMirror();lm.eye.z+=2*8.969f;
        exposeFacets(liftMirror,s,lm,LIFT_VIEW);lights.light(liftMirror,lm,LIFT_VIEW);
        focus(liftMirror,.73f,.023f);
        lights.liftReflection=&liftMirror;
    }
    mark("lift");
    float oversample=w<1200?1.355f:1.267f;
    int rw=int(w*oversample+.5f),rh=int(h*oversample+.5f);
    Lens l(rw,rh,a.cam);Frame b(rw,rh);
    exposeFacets(b,s,l,DIRECT);mark("raster");
    lights.light(b,l,DIRECT);mark("light");
    shafts(b,l,a,sunmap,arcade);
    motes(b,l,a,sunmap,arcade);mark("air");
    filament(b,l,a);
    shutter(b,s,a,l);mark("shutter");
    focus(b,a.cam.focus,a.cam.blur);mark("iris");
    print(b,s,a);mark("print");
    if(log)fprintf(stderr,"total %.3f s\n",std::chrono::duration<double>(last-start).count());
}
}
int main(int argc,char**argv){
    using namespace solaire;
    if(argc!=7){std::fprintf(stderr,"./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    string id=argv[1];int w=atoi(argv[2]),h=atoi(argv[3]),total=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    float t0=startTime(id);
    if(t0<0||w<32||h<32||total<1||first<0||count<0||first+count>total)return 3;
    for(int i=first;i<first+count;i++)render(id,w,h,t0+i/24.f);
}
