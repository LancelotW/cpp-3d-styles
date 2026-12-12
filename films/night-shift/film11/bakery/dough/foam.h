#pragma once
// Air trapped beneath the gluten sheet lifts a continuous film in the oven.
// Some of those bubbles split along the thin side. A torn face of crumb sees
// the hollows from inside. Scale is in centimetres in the unfolded dough.
namespace baker::dough {
struct Blister {
    float h=0,du=0,dv=0,curve=0,hole=0,rim=0;
    Blister operator+(const Blister&o)const{
        return {h+o.h,du+o.du,dv+o.dv,curve+o.curve,hole+o.hole,rim+o.rim};
    }
    Blister operator*(float t)const{return {h*t,du*t,dv*t,curve*t,hole*t,rim*t};}
};
struct Crumb{
    static constexpr int N=512;
    static constexpr float extent=9.16f,pitch=extent/N,pixels=N/extent;
    std::array<std::vector<Blister>,4> stages;
    static int ix(int x,int y){return (x&(N-1))+N*(y&(N-1));}
    Crumb(){
        auto& base=stages[0];base.resize(N*N);
        Sequence g{794928};
        auto lift=[&](float i,float j,float rad,float ratio,float angle,bool blown){
            float c=cosf(angle),s=sinf(angle),slope=g(.55f,1.08f);
            float inv=1/rad,aspect=inv/ratio;
            float a=g(-.179f,.191f),b=g(-.168f,.227f),skew=g(-.176f,.29f),offset=g(.09f,.48f);
            float mouth=g(.327f,.637f),thin=g(.08f,.36f);
            float lead=g(.43f,.926f),crinkle=g(.82f,1.26f);
            int r=int(1.5f*rad+2.8f);
            for(int y=int(j)-r;y<=int(j)+r;y++)for(int x=int(i)-r;x<=int(i)+r;x++){
                float ux=x-i,uy=y-j;
                float u=(ux*c+uy*s)*inv,v=(uy*c-ux*s)*aspect;
                if(u*u+v*v>2.33f)continue;
                float noise=random2(x&(N-1),y&(N-1),40201);
                float gill=v+a*u+b*sq(u)+.047f*noise;
                float l=len(u*(1+.217f*gill),gill*(1+skew*u))+.047f*noise;
                float centre=smooth(1.f,.066f,l);
                float air=smooth(1.113f,.81f,l)*max(0.f,1.f-sq(l*.85f));
                float thinLip=smooth(.85f,.414f,l)-.94f*smooth(.61f,.426f,l);
                float mouthDist=len((u-offset)*crinkle,(gill+.067f*u)*.74f)+.059f*noise;
                float hollow=blown?smooth(mouth+.177f,mouth-.068f,mouthDist)*smooth(1.07f,.81f,l):0;
                float arc=smooth(.221f,.023f,fabsf(l-.926f))*smooth(-.447f,.618f,lead*u-.326f*v);
                float pop=blown?bell((mouthDist-mouth-.077f)*6.f)*smooth(.9f,.6f,l):0.f;
                float shape=(.381f*air-.076f*arc+.081f*thinLip+.097f*pop-.647f*hollow);
                float h=pitch*rad*shape*slope*(1+thin*v+.069f*noise);
                Blister& p=base[ix(x,y)];
                if(fabsf(h)>fabsf(p.h))p.h=h;
                p.curve=max(p.curve,max(0.f,(.38f*centre+.69f*air-.742f*hollow))*(.96f+.263f*v));
                p.hole=max(p.hole,hollow);
                p.rim=max(p.rim,arc+.457f*pop);
            }
        };
        // Daughters near a larger blister share the direction of stretch.
        for(int i=0;i<181;i++){
            float x=g(0,N),y=g(0,N),r=g(i<57?7.7f:3.61f,i<57?17.25f:8.1f);
            float ratio=g(.486f,.897f),angle=g(-pi,pi);
            lift(x,y,r,ratio,angle,g.q()<.336f);
            int n=1+int(10*sq(g.q()));
            for(int k=0;k<n;k++){
                float h=g(-pi,pi),offset=r*g(.91f,2.78f);
                float a=r*g(.168f,.49f)+1.f;
                lift(x+cosf(h)*offset,y+sinf(h)*offset,a,g(.356f,.922f),
                     angle+g(-.688f,.671f),g.q()<.38f);
            }
        }
        for(int i=0;i<1399;i++){
            float r=1.31f+sq(g.q())*3.91f;
            lift(g(0,N),g(0,N),r,g(.41f,.97f),g(-pi,pi),g.q()<.39f);
        }
        for(int y=0;y<N;y++)for(int x=0;x<N;x++){
            auto&p=base[ix(x,y)];
            p.du=(base[ix(x+1,y)].h-base[ix(x-1,y)].h)*(.5f*pixels);
            p.dv=(base[ix(x,y+1)].h-base[ix(x,y-1)].h)*(.5f*pixels);
        }
        for(int i=1;i<4;i++){
            int n=N>>i;auto& hi=stages[i-1];auto& lo=stages[i];lo.resize(n*n);
            for(int y=0;y<n;y++)for(int x=0;x<n;x++){
                auto*p=hi.data()+4*n*y+2*x;
                lo[n*y+x]=(p[0]+p[1]+p[2*n]+p[2*n+1])*.25f;
            }
        }
    }
    [[gnu::always_inline]] Blister fetch(float u,float v,int i)const{
        int n=N>>i;
        float x=u*(n/extent)-.5f,y=v*(n/extent)-.5f;
        float fx=floorf(x),fy=floorf(y),a=x-fx,b=y-fy;
        int x0=int(fx)&(n-1),x1=(x0+1)&(n-1);
        int y0=n*(int(fy)&(n-1)),y1=n*((int(fy)+1)&(n-1));
        auto&tile=stages[i];
        return (tile[y0+x0]*(1-a)+tile[y0+x1]*a)*(1-b)+
               (tile[y1+x0]*(1-a)+tile[y1+x1]*a)*b;
    }
    Blister read(float u,float v,float f)const{
        float m=f*pixels;
        if(m<1.12f)return fetch(u,v,0);
        float l=min(2.999f,log2f(m/1.12f));int i=int(l);
        return fetch(u,v,i)*(1+i-l)+fetch(u,v,i+1)*(l-i);
    }
};
inline const Crumb& airPockets(){static const Crumb c;return c;}
}
