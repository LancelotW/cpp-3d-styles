#pragma once
#include "stage.h"
namespace solaire {
// Coloured glass and broken limestone aggregate in a fine lime matrix.
// A seamless cast with a mip pyramid keeps tiny chips still when the dolly moves.
struct Venetian {
    static constexpr int n=1024;
    std::array<vector<V>,8> mip;
    Venetian(){
        auto&raw=mip[0];raw.resize(n*n);
        Rand r(7282);
        for(int j=0;j<n;j++)for(int i=0;i<n;i++){
            float k=.76f+.34f*r()+.14f*r();
            raw[j*n+i]=V(.819,.905,.892)*k;
        }
        constexpr V glass[]={
            {2.5,1.64,1.29},{2.87,2.36,1.98},{.28,.31,.24},{.54,.56,.54},
            {.78,.88,.86},{1.74,1.40,1.13},{.34,.52,.5},{1.5,1.25,.98},{.95,1.14,1.10},
            {2.1,1.73,1.49},{.66,.76,.84},{1.1,1.02,.87},{4.12,2.82,1.69},{.19,.24,.20}
        };
        for(int k=0;k<83000;k++){
            float x=r()*n,y=r()*n;
            float a=r(.3f,1.34f)+3.5f*pow4(r()),b=a*r(.35f,.96f);
            if(k<2500){a*=1.76f;b*=1.72f;}
            float phase=r()*tau,cs=cosf(phase),sn=sinf(phase);
            V colour=glass[r.pick(14)]*r(.84f,1.15f);
            float cham=r(1.05f,1.43f),slope=r(-.72f,.68f);
            for(int j=int(y-a);j<=y+a+1;j++)for(int i=int(x-a);i<=x+a+1;i++){
                float u=((i-x)*cs+(j-y)*sn)/a,v=((j-y)*cs-(i-x)*sn)/b;
                float d=max(max(abs(u),abs(v+slope*u*.18f)),(abs(u)+abs(v))/cham);
                if(d>1)continue;
                V&cell=raw[(j&(n-1))*n+(i&(n-1))];
                cell=mix(cell,colour*(.91f+.15f*r()-.21f*step(.6f,1.f,d)),.83f);
            }
        }
        // Tiny crescent scratches from older passes, occasional pairs of
        // long scuffs and the chipped bright edge of a quartz inclusion.
        for(int i=0;i<146;i++){
            float x=r(0,n),y=r(0,n),radius=r(27,208),ang=r(0,tau),sweep=r(.193f,1.26f);
            int turns=1+r.pick(3);float pale=r(.862f,1.13f);
            for(int t=0;t<turns;t++){
                float a=radius+t*r(.45f,2.83f);
                int len=int(a*sweep*1.8f);
                for(int k=0;k<len;k++){
                    float f=float(k)/len,th=ang+sweep*f;
                    int u=int(x+cosf(th)*a+n)&(n-1),v=int(y+sinf(th)*a+n)&(n-1);
                    float s=sinf(f*pi);
                    auto&q=raw[u+v*n];q*=1+(pale-1)*s*r(.58f,1.04f);
                }
            }
        }
        for(int k=1;k<8;k++){
            int m=n>>k;
            auto&b=mip[k];const auto&a=mip[k-1];b.resize(m*m);
            for(int j=0;j<m;j++)for(int i=0;i<m;i++){
                auto p=&a[j*4*m+i*2];b[j*m+i]=(p[0]+p[1]+p[m*2]+p[m*2+1])*.25f;
            }
        }
    }
    V sample(float x,float y,int k)const{
        int m=n>>k;
        x*=m;y*=m;int i=floori(x),j=floori(y);
        float u=x-i,v=y-j;const auto&a=mip[k];
        int i0=i&(m-1),i1=(i+1)&(m-1),j0=(j&(m-1))*m,j1=((j+1)&(m-1))*m;
        return mix(mix(a[j0+i0],a[j0+i1],u),mix(a[j1+i0],a[j1+i1],u),v);
    }
    V sample(V p,float footprint)const{
        float u=(.871f*p.x+.189f*p.z)*.739f,v=(.871f*p.z-.189f*p.x)*.739f;
        float d=max(.0f,min(6.99f,log2f(max(1.f,footprint*616.f))));
        int i=int(d);return mix(sample(u,v,i),sample(u,v,i+1),d-i);
    }
};
struct Coat {
    V al;float metal,rough;
    Coat(Mat m):al(paint(m.hex)),metal(m.metal),rough(m.rough){}
};
inline void terrazzo(Coat&c,const Venetian&tile,V p,float footprint,float swept){
    float x=abs(p.x),z=p.z;
    V base=paint(0x658579);
    float margin=min(4.48f-x,min(z-.39f,8.67f-z));
    float line=min(distline(x-.54f,1.08f),distline(z-.37f,1.08f));
    float gr=.00125f+.30f*footprint;
    float t=step(gr+.002f,gr-.001f,line)*sat(.008f/gr);
    float brass=step(.004f+gr,.004f-gr,abs(margin-.102f));
    float border=step(.124f,.121f,margin)*step(-.002f,.002f,margin);
    base=mix(base,paint(0x315F5D),border);
    base=mix(base,paint(0xD5C19B),.80f*step(.077f,.072f,margin)*step(.023f,.028f,margin));
    if(z>8.991f){
        base=paint(0x386660);
        float edge=min(1.075f-x,min(z-9.037f,11.16f-z));
        base=mix(base,paint(0xD0B789),step(.142f,.13f,edge)*step(.064f,.072f,edge));
        brass=max(brass,step(.008f,.002f,abs(edge-.155f)));
        t=0;
    }
    V chips=tile.sample(p,footprint);
    float age=noise(p.x*2.15f,p.z*2.31f),wear=noise(x*16.55f,z*15.32f);
    float oldWax=(.82f+.20f*age+.16f*wear);
    c.al=base*chips*oldWax*(1-.20f*swept);
    c.al=mix(c.al,V(.196,.194,.132),(.041f+.025f*age)*(1-swept));
    c.al=mix(c.al,paint(0x31352A),.71f*t);
    c.al=mix(c.al,paint(0xCAA569),brass);
    c.metal=.72f*brass;
    c.rough=lerp(.355f,.127f,swept)+.045f*(wear-.5f)+.04f*age+.23f*t;
}
inline void finish(Coat&c,const Mat&m,V p,V n,float small){
    float x=abs(n.x)>.74f?p.z:p.x,y=abs(n.y)>.74f?p.z:p.y;
    switch(m.texture){
    case WALNUT:{
        float j=x*2.17f,board=floorf(j),run=abs(fract(j)-.5f);
        float grain=x+noise(x*2.6f,y*.65f)*.043f+noise(x*11.f,y*1.4f)*.005f+.098f*board;
        float k=noise(grain*37,y*1.5f),l=noise(grain*185.f,y*5.62f),cut=noise(grain*14,y*.96f);
        float a=.43f+.28f*cut+.42f*k+.35f*l+.18f*hash(int(board),41);
        a*=.924f+.14f*small;
        c.al*=a*(1-.28f*step(.492f,.5f,run));
        c.rough+=.07f*(l-.5f);break;
    }
    case BRASS:{
        float k=noise(32*x,3.2f*y),l=noise(98*x,72*y);
        float v=step(.59f,.94f,.48f*k+.36f*l+.16f*small);
        c.al*=(.86f+.12f*l+.08f*small+.08f*k)*(1-.21f*v);
        c.rough+=.108f*v+.074f*(small-.5f);break;
    }
    case FABRIC:case LEATHER:case BRUSH:{
        float k=noise(239*x,207*y);
        c.al*=(.76f+.30f*small+.16f*k);
        c.rough+=.10f*k;break;
    }
    case STONE:case BARK:case PLASTER:{
        float g=noise(5.84f*x,5.42f*y),f=noise(x*38.f,y*(m.texture==BARK?2.81f:46.f));
        c.al*=(.746f+.194f*g+.196f*f+.13f*small);
        if(m.texture==BARK)c.al*=.46f+.89f*f;
        break;
    }
    case ENAMEL:c.al*=.96f+.076f*small;c.rough+=.018f*(small-.5f);break;
    case LEAF:c.al*=.911f+.158f*small;break;
    default:break;
    }
}
}
