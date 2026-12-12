#pragma once
#include "trades.h"
namespace capua {
inline void linen(Texel&t){
    float a=t.u,b=t.v;int id=t.m.seed;
    float width=t.m.a,length=t.m.b;
    float thread=noise(a*94.f,b*137.f,id),wear=fb(a*4.39f,b*3.85f,id);
    float fray=ss(.461f,.88f,wear+.19f*thread);
    float seam=min(tooth(a/.39f)*.39f,abs(length-b));
    float edge=ss(.008f,.001f,seam)*ss(.014f,.00031f,t.pixel);
    V dye=t.c;
    if(width>.001f){
        float xy=a/width;
        float column=tooth(xy);
        float aa=max(.001f,t.pixel*.86f/width);
        float shade=ss(.171f+aa,.158f-aa,column);
        float outer=ss(.027f+aa,.008f-aa,abs(column-.257f));
        float rim=ss(.007f+t.pixel,.001f,abs(length-b-.049f));
        float stain=sat(shade*.91f+outer+rim*.87f);
        dye=mix(t.c,t.m.seed%2==0?rgb(155,48,32):rgb(74,101,94),stain*(.88f-.45f*fray));
    }
    float shadow=ss(.056f,.015f,abs(length-b));
    t.c=dye*(.935f+.203f*(wear-.46f))*(1-.151f*edge-.09f*shadow);
    if(t.pixel<.008f){
        float x=fabsf(fr(a*262.f)-.5f),y=fabsf(fr(b*231.f)-.5f);
        float yarn=ss(.0042f,.00064f,t.pixel);
        t.c*=1+((x+y-.5f)*.321f+.19f*(thread-.5f))*yarn;
        t.n+=V((x-.5f)*.19f,(y-.5f)*.086f,0)*yarn;
    }
    t.thin=.53f-.18f*shadow;
}
struct Sailcloth{
    Stage&g;
    V a,b,pull;
    int seed;
    float w,l,time,wind,phase,blast;
    Sailcloth(Stage&g,V a,V b,V pull,int seed):g(g),a(a),b(b),pull(pull),seed(seed),w(len(a-b)),l(len(pull)),time(g.s+2.18f*h(seed,8)),wind(gale(g)),phase(h(seed,41)*TAU),blast(gust(g,(a+b)*.5f)){}
    V sail(float u,float v,bool hanging=false)const{
        float r=4*u*(1-u),q=4*v*(1-v);
        float x=u*w,y=v*l;
        V out=un(cross(b-a,pull));
        if(dot(out,Y)<0)out=-out;
        float p=4.16f*time-4.64f*y+2.61f*x+phase;
        float wrinkles=.029f*sinf(16.61f*x+.83f*y+.67f*sinf(p))+.017f*cosf(27.48f*x-1.88f*y+.18f*p);
        float s=.054f*sinf(p)+.063f*sinf(5.41f*x+2.161f*time)+.037f*sinf(3.74f*y+3.31f*time);
        V p0=mix(a,b,u)+pull*v;
        if(hanging){
            float sway=wind*(.129f*sin(2.573f*time+phase)+.16f);
            float flap=.12f*sinf(4.41f*time-3.88f*y+3.18f*x)+.058f*cosf(p*1.71f);
            p0+=out*(v*l*(sway+flap*wind)+wrinkles*.871f+v*s);
            p0-=Y*(.053f*r-.085f*v*v*sway+.041f*r*v*sinf(p));
            p0+=un(b-a)*(.043f*v*cosf(p*.753f));
        }else{
            float slack=.094f*r+.139f*q;
            float billow=wind*(r*.71f+q*.41f)*s;
            p0+=out*(-slack+billow+wrinkles*(.31f+.62f*q));
            p0+=Y*(.014f*q*sinf(5.7f*time+phase));
        }
        if(blast>0){
            float angle=blast*(1.04f+.131f*sinf(18.6f*time+x*3.6f+4.09f*y));
            if(hanging){
                V displacement=p0-mix(a,b,u);
                // The cords stay put and the body of the blind snaps
                // toward the water, pivoting around the sewn heading.
                V ref=un(displacement);
                V dir=un(ref*(1-.747f*blast)+V(.089f*angle,.154f*angle,-sinf(angle)));
                p0=mix(p0,mix(a,b,u)+dir*(l*v+.033f*r),ss(0,.62f,blast));
            }else p0+=V(.114f,.409f+.113f*cosf(p*2.7f),-.174f)*angle*(r+.28f*q)*q;
        }
        return p0;
    }
    void spread(V c,float stripe=0,int detail=0,bool hanging=false,bool hem=false){
        int n=detail>=2?max(22,int(w*20.43f)):detail?15:5;
        int m=detail>=2?max(12,int(l*12.37f)):detail?10:4;
        M cloth(c,LINEN,seed,stripe,l,(stripe>.001f||detail>=2)?linen:nullptr);
        auto vtx=[&](float u,float v){
            V point=sail(u,v,hanging);
            V right=sail(u+.002f,v,hanging)-sail(u-.002f,v,hanging);
            V edge=sail(u,v+.002f,hanging)-sail(u,v-.002f,hanging);
            return PN{point,un(cross(right,edge)),u*w,v*l};
        };
        vector<PN>grid((n+1)*(m+1));
        for(int y=0;y<=m;y++)for(int x=0;x<=n;x++)grid[y*(n+1)+x]=vtx(float(x)/n,float(y)/m);
        for(int y=0;y<m;y++)for(int x=0;x<n;x++){
            int i=y*(n+1)+x;
            PN A=grid[i],B=grid[i+1],C=grid[i+n+2],D=grid[i+n+1];
            g.facet(A,B,C,cloth);g.facet(A,C,D,cloth);
        }
        if(detail>=2||hem){
            RNG r(key(seed,1341));
            M line(c*.83f,LINEN,seed);
            auto edge=[&](float u){
                V base=sail(u,1,hanging);
                float wave=.087f*sinf(4.46f*time+u*w*3.69f);
                float length=.179f+.024f*sinf(u*w*12.4f+.54f*sinf(time*3.69f));
                if(hanging)return base-Y*.019f;
                return base-Y*(length-.021f*wave)+un(pull)*(.044f+wave*wind);
            };
            for(int i=0;i<n;i++){
                float u0=float(i)/n,u1=(i+1.f)/n;
                V A=grid[m*(n+1)+i].p,B=grid[m*(n+1)+i+1].p;
                V C=edge(u1),D=edge(u0);
                g.quadUV(A,B,C,D,cloth,u0*w,l-.167f,w/n,.167f);
                g.wire(C,D,detail>=2?.0073f:.021f,line);
                if(detail>=2){
                    for(int j=0;j<6;j++){
                        V p=mix(C,D,r());
                        V d=V(.014f*sinf(time*6+u0*w*8),-r(.005f,.043f),.007f*wind);
                        g.wire(p,p+d,r(.0007f,.0027f),line);
                    }
                }
            }
        }
    }
};
inline void washline(Stage&g,V a,V b,int seed,int n,int detail){
    RNG r(key(seed,121));
    M cord(rgb(134,94,51),ROPE,seed);
    float span=len(b-a),sag=.23f+.031f*span;
    auto where=[&](float u){return mix(a,b,u)-Y*(4*u*(1-u)*sag)+Z*(u*(1-u)*.119f*gale(g));};
    V last=a;
    for(int i=1;i<=18;i++){
        V q=where(i/18.f);g.wire(last,q,.017f,cord);last=q;
    }
    V colors[]={rgb(213,193,153),rgb(203,187,157),rgb(156,72,43),rgb(95,127,133),rgb(232,213,175)};
    for(int k=0;k<n;k++){
        float left=(k+.11f+r(.0f,.27f))/n,right=left+r(.481f,.71f)/n;
        float len=r(.64f,1.392f);
        V p=where(left),q=where(right),drop=V(.029f,-len,.093f);
        Sailcloth(g,p,q,drop,seed+7*k).spread(colors[r.i(5)],k%3==2?.38f:0.f,detail,true);
        if(detail>0)for(V t:{p,q})g.cyl(t-Y*.09f,t+Y*.043f,.014f,cord,5);
    }
}
}
