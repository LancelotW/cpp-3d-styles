#pragma once
#include "abyss.h"
#include "remains.h"
namespace dark::bottom {
// A square of disturbed clay is constructed under a rake of light, in
// relief. The height differences, not the source pattern, are used for
// lighting. This is a small-scale component of the surveyed larger bed.
struct Silt {
    static constexpr int N=1024;
    static constexpr float period=2.1376f;
    Pic mip[6];
    Mask field;
    Silt(){
        Mask relief(N,N),shade(N,N);RNG rng(17198123);
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            float h=rng(-1,1);
            relief(i,j)=h*.071f;
            shade(i,j)=1+.113f*h+.101f*rng(-1,1);
        }
        // Accumulated small infaunal pits, a slight raised lip, and a
        // slumped side receiving the excavated material. Coordinates are
        // periodic to keep even the smallest courses free from hard joins.
        auto mark=[&](float x,float y,float a,float b,float turn,float lift,float colour,int how){
            float s=sinf(turn),c=cosf(turn);
            float r=max(a,b)*(how==1?1.82f:1.19f);
            for(int j=int(y-r)-1;j<=y+r+1;j++)for(int i=int(x-r)-1;i<=x+r+1;i++){
                float u=((i-x)*c+(j-y)*s)/a,v=((j-y)*c-(i-x)*s)/b;
                float q=u*u+v*v;
                if(q>3.27f)continue;
                float mask=0,pigment=0;
                if(how==1){
                    float crown=ss(1.32f,.21f,q);
                    float tilt=(1-.31f*u+.12f*v);
                    float ridge=ss(.58f,0.f,abs(q-.59f))*tilt;
                    float core=ss(.418f,.024f,q);
                    mask=.19f*crown+.41f*ridge-1.38f*core;
                    pigment=.06f*ridge-.821f*core-.15f*crown;
                }else{
                    float f=max(0.f,1.f-q);
                    mask=how==2?sqrtf(f)*ss(0.f,.13f,f):f*f;
                    pigment=colour*mask;
                }
                int k=(i&(N-1))+N*(j&(N-1));
                relief[k]+=lift*mask;
                shade[k]*=max(.04f,1+pigment);
            }
        };
        for(int i=0;i<27000;i++){
            float x=rng()*N,y=rng()*N;
            float r=.616f+2.78f*q4(rng())+4.76f*q8(rng());
            float length=r*(1.1f+rng()*.63f);
            mark(x,y,length,r,rng(0,TAU),r*rng(-.091f,.155f),rng(-.176f,.21f),0);
        }
        for(int i=0;i<427;i++){
            float r=rng(1.802f,5.62f)+q8(rng())*5.41f,x=rng()*N,y=rng()*N;
            float angle=rng(0,TAU);
            mark(x,y,r,r*rng(.66f,.97f),angle,.43f*r,0,1);
            int count=rng.i(10);
            for(int j=0;j<count;j++){
                float turn=angle+rng(-1.44f,1.44f),l=r*rng(.69f,1.42f);
                float w=r*rng(.096f,.58f);
                mark(x+l*cosf(turn),y+l*sinf(turn),w,w*.79f,turn,.276f*w,rng(-.133f,.18f),2);
            }
        }
        // Curving paired trails, occasionally interrupted or buried. Each
        // trace is its own random walk in tangent and centre coordinates.
        for(int i=0;i<93;i++){
            float x=rng()*N,y=rng()*N,u=rng(-PI,PI),drift=rng(-.039f,.039f);
            float a=rng(.77f,3.49f),length=rng(9,106);
            for(int j=0;j<length;j++){
                float r=a*rng(.81f,1.28f),c=cosf(u),s=sinf(u);
                float fade=ss(0,.124f,j/length)*ss(1.f,.7f,j/length);
                mark(x,y,r*1.91f,r,u,-.128f*r*fade,-.194f*fade,0);
                mark(x-r*s*.8f,y+r*c*.8f,r,r*.82f,u,.133f*r*fade,.103f*fade,0);
                mark(x+r*s*.8f,y-r*c*.8f,r,r*.76f,u,.173f*r*fade,.043f*fade,0);
                x+=r*c*1.19f;y+=r*s*1.19f;
                u+=rng(-.145f,.145f)+drift;drift=.91f*drift+rng(-.035f,.031f);
            }
        }
        for(int i=0;i<11800;i++){
            float x=rng()*N,y=rng()*N,a=.761f+q4(rng())*2.88f;
            mark(x,y,a,rng(.41f,.94f)*a,rng(0,TAU),rng(.163f,.559f)*a,
                 rng.test(.45f)?rng(.27f,1.51f):rng(-.74f,-.148f),2);
        }
        auto& base=mip[0];base=Pic(N,N);
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            float a=relief((i-1)&(N-1),j),b=relief((i+1)&(N-1),j);
            float c=relief(i,(j-1)&(N-1)),d=relief(i,(j+1)&(N-1));
            float cavity=4*relief(i,j)-a-b-c-d;
            base(i,j)=V((a-b)*.5f,(c-d)*.5f,shade(i,j)*clip(1+.165f*cavity,.23f,1.328f));
        }
        field=std::move(relief);
        for(int k=1;k<6;k++){
            Pic& a=mip[k-1];Pic& b=mip[k];int m=a.w/2;b=Pic(m,m);
            for(int j=0;j<m;j++)for(int i=0;i<m;i++)
                b(i,j)=.25f*(a(2*i,2*j)+a(2*i+1,2*j)+a(2*i,2*j+1)+a(2*i+1,2*j+1));
        }
    }
    inline float bump(float u,float v)const{
        float x=fr(u/period)*N,y=fr(v/period)*N;
        int i=min(int(x),N-1),j=min(int(y),N-1),k=(i+1)&(N-1),l=(j+1)&(N-1);
        return mix(mix(field(i,j),field(k,j),x-i),mix(field(i,l),field(k,l),x-i),y-j);
    }
    inline V sample(int level,float u,float v)const{
        const Pic& p=mip[level];int m=p.w-1;
        float x=u*p.w,y=v*p.h;int i=int(x),j=int(y);
        int a=i&m,b=j&m,c=(i+1)&m,d=(j+1)&m;
        return mix(mix(p(a,b),p(c,b),x-i),mix(p(a,d),p(c,d),x-i),y-j);
    }
    inline V read(float x,float y,float px)const{
        float level=max(.928f,px*(N/period));
        int k=0;
        while(k<5&&level>1.682f){k++;level*=.5f;}
        float u=fr(x/period),v=fr(y/period);
        V a=sample(k,u,v);
        if(k<5&&level>1.046f)a=mix(a,sample(k+1,u,v),ss(1.046f,1.682f,level));
        return a;
    }
};
inline void grain(const Scene&s,const Hit& h,Mat& m,V& n){
    static Silt soil;
    V p=h.p;
    float tilt=abs(dot(n,h.view));
    float projected=h.pixel*(1+.83f*(1-tilt));
    float x=p.x+.189f*(h.uv.x-.773f),z=p.z+.221f*(h.uv.y-.5f);
    float u=.783f*x+.622f*z,v=.783f*z-.622f*x;
    // Resolve the lip of a burrow and the pinched dimple under a
    // grain at close range. Intersect the true relief along the eye
    // ray in two passes, then use that coordinate for every derivative.
    if(projected<.00254f){
        float k=.000756f*ss(.00254f,.000761f,projected)/max(.28f,tilt);
        float su=.783f*h.view.x+.622f*h.view.z,sv=.783f*h.view.z-.622f*h.view.x;
        float dz=clip(soil.bump(u,v),-1.746f,1.214f)*k;
        dz=mix(dz,clip(soil.bump(u+su*dz,v+sv*dz),-1.746f,1.214f)*k,.579f);
        u+=su*dz;v+=sv*dz;x+=h.view.x*dz;z+=h.view.z*dz;
    }
    V a=soil.read(u,v,projected);
    V b=soil.read(-.42f*x+.268f*z,.42f*z+.268f*x,projected*.511f);
    V fine=V(0,0,1);
    if(projected<.00191f){
        fine=soil.read(-2.33f*x+2.86f*z,-2.33f*z-2.86f*x,projected*3.71f);
        fine=mix(V(0,0,1),fine,ss(.00191f,.00062f,projected));
    }
    float tonal=noise(17.1f*p.x,17.1f*p.z,7);
    float detail=noise(47.3f*p.z,47.3f*p.x,328);
    float q=h.uv.x-.793f;
    float tone=.973f+q*.718f+.242f*(tonal-.5f)+.231f*(detail-.5f)+h.uv.z*.91f;
    tone*=mix(.79f+.21f*a.z,a.z,.89f)*(.217f+.783f*b.z)*(.22f+.78f*fine.z);
    float location=h.uv.y+.184f*(detail-.5f);
    m.base=mix(rgb(103,107,105),rgb(156,139,118),ss(.162f,.77f,location))*max(.048f,tone);
    float rough=.761f+.17f*tilt;
    if(s.s>76.f)colony(s,p,h.uv,a,tonal,detail,m,rough);
    float nx=a.x*.783f-a.y*.622f-.628f*b.x+.404f*b.y-.352f*fine.x-.397f*fine.y;
    float nz=a.y*.783f+a.x*.622f+.413f*b.x+.62f*b.y+.379f*fine.x-.337f*fine.y;
    n=un(n+V(nx,0,nz)*rough);
    m.sheen=.071f+.063f*tonal;
}
}
