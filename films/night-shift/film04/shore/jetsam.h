#pragma once
#include "floor.h"
namespace coast {
namespace clasts {
// A stone is a squashed granular ellipsoid with small cellulated pits.
// Each piece of coral consists of overlapping, pierced, forked mineral tubes.
inline V color(float seed){
    if(seed<.34f)return mix(rgb(132,91,67),rgb(235,198,158),seed/.34f);
    if(seed<.64f)return mix(rgb(119,98,81),rgb(194,182,145),(seed-.34f)/.3f);
    return mix(rgb(196,167,133),rgb(251,242,210),(seed-.64f)/.36f);
}
inline void coralSkin(Texel&t){
    V p=t.p,n=t.n;
    float x=(p.x+.681f*p.y)*9.7f,y=(p.z-.376f*p.y)*9.76f;
    float chaff=noise(4.14f*x,4.41f*y,t.m.seed);
    float layer=fb(x*.226f+.75f*p.y,y*.431f-p.y*2.74f,t.m.seed+4);
    float pores=fb(1.48f*x-.38f*chaff,1.76f*y,t.m.seed-17);
    float rust=ss(.56f,.72f,layer);
    float detail=ss(.037f,.013f,t.pixel);
    float u=fr(x+.213f*chaff+.262f*floorf(y))-.5f;
    float v=fr(y+.17f*pores)-.5f;
    float dist=sq(u)+sq(v);
    float pit=ss(.14f,.027f,dist)*ss(.18f,.74f,pores);
    float rim=ss(.226f,.139f,dist)*ss(.063f,.131f,dist);
    float rib=sinf(atan2f(v,u)*11)*ss(.166f,.046f,dist);
    t.c*=.79f+.297f*layer+.16f*chaff;
    t.c*=1+detail*(.197f*rim+.164f*rib-.849f*pit);
    t.c=mix(t.c,t.c*V(.71f,.413f,.279f),rust*.687f);
    t.n=un(n+V(u+.3f*p.y,pores-.5f,v)*(detail*(.5f*rim-.612f*pit))+
        V(chaff-.5f,pores-.57f,layer-.5f)*.39f);
}
inline void woodSkin(Texel&t){
    float u=t.u,v=t.v;
    float mottled=fb(5.97f*u,v*2.18f,t.m.seed);
    float fine=noise(14.1f*u,27.7f*v,t.m.seed+14);
    float point=noise(u*72.2f,v*18.6f,t.m.seed+5);
    float ridge=ss(.27f,.08f,tooth(v*11.5f+.412f*mottled));
    float slim=ss(.059f,.011f,t.pixel);
    float lace=ss(.65f,.872f,fine)*ss(.24f,.55f,mottled);
    float wet=surfWet(t.p,t.s);
    t.c*=.613f+.587f*mottled+slim*(.143f*ridge+.167f*point);
    t.c=mix(t.c,rgb(199,147,76),lace*slim*.363f);
    t.c*=1-.296f*wet;
    t.n=un(t.n+V(fine-.53f,mottled-.48f,point-.53f)*(.16f+.28f*slim));
    t.m.wet=wet*.68f;
}
inline void stone(Stage&g,V p,V dir,float a,float b,float high,U seed,bool coral,V color){
    if(!g.visible(p,a*1.7f))return;
    RNG rng(seed);
    V v=cross(dir,Y);
    M m(color,coral?CORAL:ROCK,seed,coral?.731f:.524f,surfWet(p,g.s)*.73f,coral?coralSkin:woodSkin);
    float sideLen=max(a,b);
    bool distant=abs(p.x)>20.f||p.z < -13.f;
    int n=distant?10:sideLen<.21f?12:sideLen<.43f?19:25,N=n/2+2;
    float skew=rng(-.23f,.245f);
    for(int j=0;j<N;j++){
        auto vert=[&](int i,int h){
            float theta=TAU*i/n;
            float sn=sinf(theta),cs=cosf(theta);
            float q=h/float(N),y=(-.43f+2.013f*q);
            float r=cosf(y),H=sinf(y);
            V normal=un(dir*(cs*r/a)+v*(sn*r/b)+Y*(H/high));
            float knot=noise(cs*r*1.3f+H*.71f,sn*r*1.102f-H*1.76f,seed+13)-.5f;
            float scuff=noise(cs*r*4.18f+H*.571f,sn*r*3.88f-H*3.24f,seed)-.5f;
            V pos=p+dir*(r*cs*a*(1+skew*sn)+a*skew*H)+v*(r*sn*b)+Y*(high*H);
            pos+=normal*((coral?.216f:.119f)*knot+.127f*scuff)*min(a,high);
            V N=un(normal+dir*(.189f*scuff)+v*(.113f*knot)+Y*(.196f*scuff));
            return PN{pos,N,i/float(n),q};
        };
        PN l=vert(0,j),h=vert(0,j+1);
        for(int i=1;i<=n;i++){
            PN a=vert(i,j),b=vert(i,j+1);
            g.facet(l,h,a,m);g.facet(a,h,b,m);l=a;h=b;
        }
    }
}
inline void pumice(Stage&g,V p,float radius,U seed){
    if(!g.visible(p,radius*1.81f))return;
    RNG rng(seed);
    V u=horizon(rng()*TAU),v=cross(u,Y);
    V albedo=color(rng(.52f,.99f));
    stone(g,p,u,radius,radius*rng(.426f,.791f),radius*rng(.29f,.48f),seed+4,true,albedo);
    int cnt=1+rng.i(4);
    for(int i=0;i<cnt;i++){
        V dir=un(u*rng(-1,1)+v*rng(-1,1));
        V st=p+(u*rng(-.66f,.61f)+v*rng(-.46f,.46f))*radius;
        float size=radius*rng(.25f,.64f);
        st.y=ground(st.x,st.z);
        stone(g,st,dir,size,size*rng(.423f,.793f),radius*rng(.28f,.62f),seed+i*7,true,albedo*rng(.76f,1.13f));
    }
}
inline void blade(Stage&g,V p,V u,float L,float width,float turn,float twist,float arch,V dye,U seed){
    V r=cross(u,Y);
    if(!g.visible(p+u*(.46f*L),1.27f*L))return;
    const int N=28;
    RNG ran(seed);float curl=ran(.41f,.94f),a=ran()*TAU,offset=ran(-.16f,.164f);
    M m(dye,LEAF,seed,.481f,.14f,woodSkin);
    float breeze=.05f*sinf(g.s*2.18f+a)+.017f*sinf(g.s*4.45f+seed%31);
    auto place=[&](float s,float t){
        float theta=s*turn;
        float f=abs(turn)>.05f?sinf(theta)/turn:s;
        float d=abs(turn)>.05f?(1-cosf(theta))/turn:0.f;
        float wind=breeze*(.24f+.76f*sat(arch))*sq(s);
        V axis=u*cosf(theta)+r*sinf(theta);
        V side=cross(axis,Y);
        float bank=offset+twist*s+.36f*sinf(a+8*s);
        float e=ss(1.03f,.711f,s);
        float membrane=width*e*(.82f+.17f*sinf(s*8+a)+.19f*sinf(s*24));
        V center=p+u*(f*L)+r*(d*L+wind);
        float lift=arch*(.715f*sinf(PI*s)+curl*s*s+.27f*sinf(8.34f*s)*s);
        center.y=ground(center.x,center.z)+p.y+.025f+lift+wind*.391f;
        V w=side*cosf(bank)+Y*sinf(bank);
        V norm=un(Y*cosf(bank)-side*sinf(bank)+w*(t*.319f)+axis*(.171f*sinf(7.1f*s)));
        V q=center+w*(membrane*t)+norm*(membrane*.226f*t*t);
        q.y=max(q.y,ground(q.x,q.z)+.006f);
        return PN{q,norm,s,(t+1)*.5f};
    };
    auto last=place(0,0);PN a0=place(0,-1),b0=place(0,1);
    for(int i=1;i<=N;i++){
        float t=float(i)/N;
        PN mid=place(t,0),A=place(t,-1),B=place(t,1);
        if(ran.test(.055f))A=place(t,-ran(.21f,.72f));
        if(ran.test(.067f))B=place(t,ran(.27f,.64f));
        g.facet(last,a0,A,m);g.facet(A,mid,last,m);g.facet(last,mid,b0,m);g.facet(b0,mid,B,m);
        if(width>.039f){
            g.wire(last.p+last.n*.002f,mid.p+mid.n*.002f,width*ran(.092f,.14f),
                    M(dye*1.34f,WOOD,seed,.62f,.16f));
        }
        if(i>5&&i<N-2&&ran.test(.157f)){
           V edge=ran.test(.5f)?A.p:B.p;
           g.wire(edge,edge+(mid.p-last.p)*1.279f+Y*ran(.013f,.071f),.0037f,M(dye*1.7f,WOOD));
        }
        a0=A;b0=B;last=mid;
    }
}
inline void wrack(Stage&g,float x,float z,float L,float heading,int count,int seed,int fresh=0){
    V p=foundation(x,z);if(!g.visible(p,L*1.6f))return;
    RNG rng(seed);
    for(int i=0;i<count;i++){
       float theta=heading+rng(-.71f,.72f);
       V u=horizon(theta),v=cross(u,Y);
       V dye=fresh?mix(rgb(49,64,24),rgb(127,119,47),rng()):mix(rgb(55,33,15),rgb(174,116,52),rng());
       V base=p+v*rng(-.08f,.07f)*L; base.y=rng(-.021f,.021f);
       float span=L*rng(.493f,1.18f);
       float bend=rng(-1.866f,1.82f);
       float arch=L*rng(.037f,fresh?.591f:.176f);
       if(i==0){arch*=1.41f;span=L;}
       blade(g,base,u,span,L*rng(.012f,.043f),bend,rng(-4.89f,5.71f),arch,dye,seed+i*141);
    }
}
inline void sliver(Stage&g,V p,float radius,float angle,U seed){
    RNG rng(seed);V u=horizon(angle),v=cross(u,Y);
    V c=rng.test(.3f)?mix(rgb(142,63,41),rgb(254,182,133),rng()):mix(rgb(192,158,118),rgb(254,244,217),rng());
    float opening=rng(.34f,.9f);
    int n=13+rng.i(8);
    M m(c,ROCK,seed,.381f,.383f,coralSkin);
    V l=0,h=0;
    for(int i=0;i<=n;i++){
        float a=i/float(n),t=(2*a-1.f)*opening;
        V f=u*cosf(t)+v*sinf(t);
        float tip=.65f+.36f*sinf(a*PI);
        V A=p+f*(radius*.11f)+Y*(.099f*radius);
        V B=p+f*(radius*tip*rng(.87f,1.04f))+Y*(radius*(.46f-.233f*sinf(PI*a)+.123f*sinf(t*14.f)));
        if(i){
            g.quad(A,l,h,B,m);
            g.quad(h,B,B-Y*(radius*.186f),h-Y*(radius*.186f),M(c*.61f,ROCK,seed,.488f,.21f));
            g.wire(A,B,.019f*radius,M(c*1.28f,ROCK));
        }
        l=A;h=B;
    }
}
inline void scatter(Stage&g){
    struct W{float x,z,size,angle;int count,seed,g;};
    const W notes[]={
       {-11.96f,1.56f,1.67f,3.56f,4,91,0},
       {-7.41f,3.99f,1.24f,.51f,2,211,1},
       {-12.98f,-3.31f,1.03f,-2.15f,3,193,0},
       {-5.95f,-4.67f,1.94f,-.36f,3,4,0},
       {1.96f,-3.92f,1.27f,2.29f,2,534,0},
       {8.1f,-5.63f,1.76f,.17f,3,56,1},
       {14.81f,.25f,1.53f,.56f,3,46,0},
       {5.447f,4.42f,2.27f,-2.94f,3,215,0},
       {-16.87f,4.38f,1.51f,3.27f,3,514,0},
       {-19.13f,1.31f,1.469f,-1.074f,4,94,1},
       {-17.34f,-3.94f,2.762f,-2.612f,5,355,1},
       {-13.1f,-8.21f,3.97f,2.61f,7,279,1},
       {-10.92f,-10.11f,3.782f,1.24f,6,229,1},
       {9.3f,-11.31f,4.05f,-1.37f,4,339,0},
       {20.1f,-9.51f,2.75f,1.83f,4,675,0}};
    for(auto&n:notes)wrack(g,n.x,n.z,n.size,n.angle,n.count,n.seed,n.g);
    struct L{float x,z,r;int seed;};
    const L lumps[]={
       {-12.13f,1.86f,.351f,103},{-7.897f,2.286f,.213f,66},{-7.3f,1.747f,.16f,48},
       {-10.29f,-3.45f,.31f,338},{-16.95f,-3.59f,.47f,51},{-14.85f,3.97f,.287f,65},
       {3.353f,3.61f,.381f,193},{3.98f,-5.12f,.44f,871},{14.871f,-.63f,.749f,97},
       {2.68f,-7.34f,.651f,443},{-15.06f,-8.01f,.967f,309},{-10.78f,-7.33f,.761f,79},
       {-9.316f,-7.972f,.314f,237},{17.35f,4.81f,1.051f,53},{-19.49f,1.31f,.658f,545}};
    for(auto&l:lumps)pumice(g,foundation(l.x,l.z),l.r,l.seed);
    for(int i=0;i<147;i++){
        RNG r(key(758,i));
        float x=r(-29,32),z=r(-23.4f,5.92f);
        bool clear=x> -16.f&&x<15.f&&z> -6.21f&&z<3.75f;
        if((x>4.63f&&x<11.31f&&z>-.86f&&z<1.72f)||
           (x> -11.37f&&x< -8.41f&&z>1.38f&&z<3.22f)||
           (x> -16.22f&&x< -9.03f&&z> -2.51f&&z<1.02f)||
           (x> -17.22f&&x< -14.35f&&z> .05f&&z<2.87f))continue;
        V p=foundation(x,z);float size=r(.174f,clear?.344f:.795f);
        if(!g.visible(p,size*1.63f))continue;
        if(i%9==0&&!clear)pumice(g,p,size,r.word());
        else if(i%3==0)sliver(g,p,size,r()*TAU,r.word());
        else stone(g,p,horizon(r()*TAU),size,size*r(.32f,.91f),size*r(.212f,.6f),r.word(),false,color(r()));
    }
    for(int i=0;i<97;i++){
        RNG r(key(256,i,91));
        float x=r(-36.7f,40.8f),z=r(-31.76f,-7.36f);
        if(z> -19.3f&&x>-9.0f&&x<19.27f)continue;
        float size=r(.381f,1.373f);
        V p=foundation(x,z);
        if(!g.visible(p,size*7.51f))continue;
        if(i%6==0)wrack(g,x,z,size*3.71f,r()*TAU,2+r.i(5),r.word(),1);
        else if(i%5==0)wrack(g,x,z,size*2.73f,r()*TAU,2+r.i(5),r.word(),0);
        else pumice(g,p,size,r.word());
    }
    // Strung, splintered debris along the old strand line, several inches inland.
    for(int i=0;i<135;i++){
        RNG r(key(774,i,91));
        float x=r(-42.f,43.f),z=-23.84f+2.38f*sinf(x*.294f)+r(-1.1f,1.19f);
        float size=r(.31f,1.1f);V p=foundation(x,z);
        if(!g.visible(p,size*10))continue;
        if(i%4==0)wrack(g,x,z,size*5.43f,r(-.81f,.16f),4+r.i(5),r.word(),i%3!=0);
        else stone(g,p,horizon(r(-.369f,.14f)),size*1.46f,size*r(.23f,.64f),size*r(.21f,.464f),r.word(),i%4==1,color(r()));
    }
}
}
}
