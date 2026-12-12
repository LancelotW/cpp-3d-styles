// WHALE FALL / VIGIL   •   The near eye, between still and below.
#include "housing.h"
#include "passengers.h"
#include <cerrno>
#include <climits>
namespace vigil {
inline V stock(V a){
    // The sensitometry used by the blue-water camera.
    a={max(0.f,a.x),max(0.f,a.y),max(0.f,a.z)};
    float high=max(a.x,max(a.y,a.z));
    float white=.018f+.161f*step(.29f,.93f,high)+.62f*step(.97f,3.45f,high);
    a=lerp(a,V(high),white)*V(1.056f,.942f,1.004f);
    auto curve=[](float x){
        x=x*x/(x+.00168f);
        return sqrtf(cap(x*(1.184f*x+.243f)/(x*(1.168f*x+.697f)+.232f)));
    };
    return {curve(a.x),curve(a.y),curve(a.z)};
}
void frame(const Archive& A,int w,int h,float t,int index){
    Watch time;
    Exposure e(t,w,h);
    Casting animal(e);animal.expose();colony(animal);
    time.lap("skin");
    Caustics sea(e);Shade shade(animal);
    time.lap("sun");
    Grid<V> picture(w,h);
    int unseen=0;
    for(int j=0;j<h;j++)for(int i=0;i<w;i++){
        const auto& k=animal.image(i,j);
        if(k.z>=1e6f){++unseen;picture(i,j)={.001f,.002f,.003f};continue;}
        V sight=e.cam.ray(i+.5f,j+.5f),p=e.cam.p+sight*k.z;
        V view=norm(-sight);
        float energy=sea.light(p);
        V s=shade.at(i,j);
        V colour=k.v>1500?chitin(k,view,s,energy,e):k.v>500?aqueous(k,p,view,s,energy,animal.state,sea):hide(A,k,view,s,energy,e);
        V fog=V(.000898f,.00487f,.00728f)*(.337f+.663f*k.z/501.f);
        colour*=V(.937f,.973f,.99f);
        picture(i,j)=colour+fog;
    }
    time.lap("expose");
    Port port(animal);
    auto open=port.shutter(picture);
    time.lap("shutter");
    picture=port.photograph(open);
    port.drift(picture,sea);
    time.lap("focus");
    if(unseen)std::fprintf(stderr,"unfilled %d\n",unseen);
    vector<unsigned char> samples(size_t(w)*h*3);
    for(int j=0;j<h;j++)for(int i=0;i<w;i++){
        int q=i+j*w;
        float r=sq((i-w*.5f)/w)+sq((j-h*.5f)/w);
        V a=stock(picture.a[q]*(1-.336f*r));
        float d=rnd(uint(q)+uint(index)*0x915b3d9u);
        samples[q*3]=uint8_t(cap(a.x*255.f+d,0.f,255.f));
        samples[q*3+1]=uint8_t(cap(a.y*255.f+d,0.f,255.f));
        samples[q*3+2]=uint8_t(cap(a.z*255.f+d,0.f,255.f));
    }
    if(std::fwrite(samples.data(),1,samples.size(),stdout)!=samples.size())std::exit(1);
    time.end();
}
} // namespace vigil
int main(int argc,char**argv){
    auto integer=[](const char* s){
        char* tail=nullptr; errno=0;long v=std::strtol(s,&tail,10);
        return errno||tail==s||*tail||v<0||v>INT_MAX?-1:int(v);
    };
    if(argc!=7||std::strcmp(argv[1],"vigil")){
        std::fprintf(stderr,"Usage  ./render vigil WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;
    }
    int w=integer(argv[2]),h=integer(argv[3]),frames=integer(argv[4]),first=integer(argv[5]),count=integer(argv[6]);
    if(w<24||h<24||w>7680||h>5120||frames<=0||first<0||count<0||count>frames||first>frames-count)return 2;
    if(!count)return 0;
    vigil::Watch clock;
    vigil::Archive archive;
    clock.lap("markings");
    for(int i=first;i<first+count;i++){
        float t=frames==1?0:float(i)*239.f/(24.f*(frames-1));
        vigil::frame(archive,w,h,t,i);
    }
    return std::fflush(stdout)?1:0;
}
