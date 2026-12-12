#pragma once
#include "api.hpp"
namespace ford {
// The artist can put a lens anywhere on the page and expose a single leaf.
// The same press is used by the assembled camera.
inline void begin(const View& v,int width=2048,int height=1312,int samples=3,C ground=sugar){
    cam=v;timeL=v.t;
    if(page.W!=width||page.H!=height||page.ss!=samples)page.create(width,height,samples);
    page.alpha=256;page.top=0;page.bot=page.h;
    br=v.camera();page.flood(ground);
}
struct Press {
    std::array<float,512*512> tooth;
    std::vector<uint8_t> rgb;
    Press(){for(unsigned k=0;k<tooth.size();k++)tooth[k]=float((hash(k*7812937u+31212317u)>>8)*0x1p-23-1.);}
    static int fl(float t){int x=int(t);return x-(x>t);}
    float n(float x,float y)const{
        int i=fl(x),j=fl(y);x-=i;y-=j;
        int a=i&511,b=(i+1)&511,k=(j&511)<<9,l=((j+1)&511)<<9;
        float p=tooth[k|a],q=tooth[l|a];
        p+=(tooth[k|b]-p)*x;q+=(tooth[l|b]-q)*x;
        return p+(q-p)*y;
    }
    struct Pigment{
        float r,g,b,m;
        Pigment operator+(Pigment a)const{return {r+a.r,g+a.g,b+a.b,m+a.m};}
        Pigment operator*(float t)const{return {r*t,g*t,b*t,m*t};}
        static Pigment at(C c){return {float(red(c)),float(green(c)),float(blue(c)),float(mask(c))};}
    };
    template<int S>static Pigment pick(float x,float y){
        x=std::clamp(x,0.f,float(page.w-S));y=std::clamp(y,0.f,float(page.h-S));
        int i=int(x),j=int(y);x-=i;y-=j;
        auto ptr=page.raster.data()+j*page.w+i;
        int endCol=min(S,page.w-1-i),endRow=min(S,page.h-1-j);
        auto read=[=](int k){
            auto a=ptr+k*page.w;
            Pigment row=Pigment::at(a[0])*(1.f-x)+Pigment::at(a[endCol])*x;
            for(int l=1;l<S;l++)row=row+Pigment::at(a[l]);
            return row;
        };
        Pigment value=read(0)*(1.f-y)+read(endRow)*y;
        for(int k=1;k<S;k++)value=value+read(k);
        return value*(1.f/(S*S));
    }
    static uint8_t byte(float a){return uint8_t(std::clamp(int(a+.5f),0,255));}
    template<int S>void transfer(const View& v){
        int w=page.W,h=page.H;
        rgb.resize(size_t(w)*h*3);
        float t=v.t;
        // Cross adjacent physical scales of the paper as the lens travels.
        // Neither band slips if the lens holds a fixed point on the painting.
        // The camera passes continuously under the mirror at 105.
        // Register even the tooth of the paper across that exchange of
        // scale. Keep +Y down as the ring turns the young bodies upright.
        double registration=v.calf?1./.48:1.;
        double fieldWidth=v.span*registration;
        P origin=v.world({0,0})*registration;
        if(v.calf)origin.y+=151.+55.84/.48;
        float field=std::log2(float(fieldWidth/2048)),osh=floor(field);
        float f=sm(field-osh),m=1.f/(1.f-.37f*f*(1.f-f));
        float a=(1.f-f)*m,b=f*m;
        float scale=std::exp2(-osh);
        P o=origin*scale;
        float dx=scale*float(fieldWidth/w),ups=std::min(1.3f,2048.f/w);
        float toothScale=std::min(1.f,w/2048.f);
        float gritShift=S*.225f*toothScale;
        float ray=.69f*sin(.113f*t+.46f)+.11f*sin(.87f*t);
        float edge=.34f*cos(.227f*t-1.18f);
        float evening=step(180.,200.,t);
        float youth=step(104.,108.,t)*step(141.,138.,t);
        for(int j=0;j<h;j++){
           float y=float(o.y)+(j+.5f)*dx;
           float V=(2.f*j+1.f)/h-1.f;
           for(int i=0;i<w;i++){
               float x=float(o.x)+(i+.5f)*dx;
               float U=(2.f*i+1.f)/w-1.f;
               auto noise=[&](float s,float q){return a*n(s,q)+b*n(.5f*s,.5f*q);};
               float sizing=noise(.0093f*x+.0031f*y,.0104f*y-.0012f*x);
               float wash=noise(.0374f*x,.061f*y+.013f*x);
               float lobe=noise(.171f*x+.052f*y,.227f*y-.027f*x);
               float rake=noise(.103f*x-.093f*y,.361f*y+.149f*x);
               float fibre=noise(.471f*x+.041f*y,.061f*y-.055f*x);
               float frost=noise(.697f*x-.912f*y,.731f*y+.386f*x);
               float fine=tooth[hash(unsigned(j)*198523u+unsigned(i)*811u)&262143];
               float pressure=gritShift*(.77f*lobe+.46f*rake+.24f*fibre+.37f*frost);
               float nap=gritShift*(.66f*fibre+.49f*wash-.46f*rake+.33f*frost);
               auto p=pick<S>(i*S+pressure,j*S+nap);
               float R=p.r,G=p.g,B=p.b;
               float grey=R*.237f+G*.654f+B*.109f;
               float edgeLight=.73f+.0027f*grey;
               float scumble=4.1f*sizing+5.2f*wash+5.1f*lobe+4.6f*rake+3.f*fibre+5.8f*frost+2.2f*fine;
               float H=.41f+grey*.00261f;
               float vignette=1.028f-.021f*(U*U+.81f*V*V)-.0051f*V;
               float ragged=max(0.f,.48f*rake+.45f*frost+.47f*fibre+.25f*wash-.807f);
               float dry=max(0.f,.63f*lobe+.39f*wash-.53f*fine-.921f)*.42f;
               float density=scumble*edgeLight*ups;
               R+=density*(.774f+.0015f*R)+dry*(216.f-R)-10.2f*ragged;
               G+=density*(.754f+.0015f*G)+dry*(202.f-G)-25.1f*ragged;
               B+=density*(.782f+.0015f*B)+dry*(167.f-B)-32.1f*ragged;
               float air=(1.f-.23f*U-.31f*V)*H;
               R=R*vignette+(3.8f+8.3f*evening-2.4f*youth)*air;
               G=G*vignette+(1.39f+1.86f*evening+1.86f*youth)*air;
               B=B*vignette+(-1.96f-6.88f*evening+5.42f*youth)*air;
               if(p.m>.0f){
                  float n0=noise(.133f*x-.047f*y,.307f*y);
                  float A=U+.32f*V+ray+.058f*n0+.033f*lobe;
                  float E=V-.23f*U+edge+.022f*wash;
                  float flash=1.f/(1.f+28.f*A*A);
                  float fold=1.f/(1.f+77.f*E*E);
                  float breakage=(.54f*rake+.55f*fibre+.43f*frost);
                  float light=p.m*(1.f/255.f)*(-11.7f+52.f*flash+21.6f*fold+19.1f*breakage+8.31f*n0);
                  R+=light*.82f;G+=light*1.05f;B+=light*1.52f;
               }
               auto k=3*(i+j*w);
               rgb[k]=byte(R);rgb[k+1]=byte(G);rgb[k+2]=byte(B);
           }
        }
    }
    const std::vector<uint8_t>& image(const View& v){
       switch(page.ss){case 4:transfer<4>(v);break;case 3:transfer<3>(v);break;case 2:transfer<2>(v);break;default:transfer<1>(v);}
       return rgb;
    }
};
inline Press press;
inline bool expose(){
    auto& out=press.image(cam);return fwrite(out.data(),1,out.size(),stdout)==out.size();
}
}
