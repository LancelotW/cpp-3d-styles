#pragma once
#include "trades.h"

namespace capua {
// A grapevine trained above the shuttered windows on the back of the long
// hall. In the reverse angle the sun picks out its edges against the red.
inline void grapeLeaf(Stage&g,V stem,V along,V across,V colour,int seed){
    V axis=un(cross(along,across)),p=stem+along*.197f;
    M vine(colour,LEAF,seed);
    constexpr int n=15;
    V points[n];
    float rate=1.79f+.89f*h(seed,37);
    float motion=.117f*sinf(rate*g.s-.827f*stem.x+stem.y*3.1f);
    for(int i=0;i<n;i++){
        float t=TAU*i/n;
        float tip=cosf(t);
        float r=.799f+.367f*h(i,seed,113);
        r*=i%3==0?1.061f:i%3==1?.773f:.819f;
        points[i]=stem+along*(.328f+.608f*tip*r)+across*(sinf(t)*r*(.971f-.186f*tip))
            +axis*(len(along)*(.077f*sinf(t*5.18f)+motion*(1+tip)));
        if(tip<-.013f)points[i]+=along*.096f;
    }
    for(int i=0;i<n;i++){
        V q=points[i],r=points[(i+1)%n];
        g.tri(p,q,r,vine);
        if(i%3==0)g.wire(p+axis*.001f,mix(p,q,.911f)+axis*.0019f,.0041f,M(colour*1.28f,LEAF,seed+i));
    }
}
inline void espalier(Stage&g,const Plane&L){
    RNG r(593335);
    M crook(rgb(91,61,37),TRUNK,92),cord(rgb(151,104,59),ROPE,187);
    for(int i=-2;i<=2;i++){
        float x=i*2.172f;
        V a=L.at(x,15.684f,-.037f),b=L.at(x,15.891f,-.686f);
        g.cyl(a,b,r(.035f,.059f),crook,8,.032f);
        g.cyl(a-Y*.574f,b+L.d*.115f,.031f,crook,6);
        for(int k=0;k<4;k++)g.rim(b+L.d*(.032f+k*.024f),L.r,Y,.051f,.014f,cord,7);
    }
    auto frame=[&](float t){
        float x=-4.54f+9.157f*t;
        return L.at(x,15.821f+.067f*sinf(t*TAU*4+.973f),-.571f-.051f*sinf(19.631f*t));
    };
    V last=frame(0);
    for(int j=1;j<47;j++){
        V q=frame(j/46.f);
        g.cyl(last,q,r(.031f,.067f),crook,6,.037f,false);
        last=q;
    }
    V start=L.at(-1.611f,10.901f,-.21f);
    for(int j=0;j<13;j++){
        V q=mix(L.at(-1.611f,10.901f,-.21f),frame(.323f),(j+1)/13.f);
        q+=L.r*(.091f*sinf(2.3f*j));
        g.cyl(start,q,.062f,crook,7,.058f);
        start=q;
    }
    V vine[]={rgb(97,113,52),rgb(106,122,57),rgb(71,93,48),rgb(78,99,36),rgb(102,109,47)};
    for(int j=0;j<33;j++){
        float s=(j+r(.09f,.931f))/34.f;
        if(j==11||j==21||j==25)continue;
        V a=frame(s);
        int n=r.i(5)+4;
        V dir=un(L.r*r(-.93f,.911f)+Y*r(-.58f,.53f)-L.d*r(.113f,.641f));
        float length=r(.413f,.978f);
        for(int k=0;k<n;k++){
            float t=k/float(n-1);
            V d=un(dir-Y*(t*t*r(.511f,1.17f))+L.r*r(-.331f,.46f));
            V b=a+d*(length/n);
            g.cyl(a,b,.0117f,crook,4,.009f,false);
            V side=un(cross(d,L.d+Y*.13f));
            V l=un(side*(k%2?1:-1)+dir*.562f-Y*r(-.772f,.967f)-L.d*r(.321f,.747f));
            V x=un(cross(l,d-L.d*.754f));
            float height=r(.104f,.268f);
            grapeLeaf(g,b,l*height,x*height*.742f,vine[r.i(5)]*r(.716f,1.247f),j*71+k);
            a=b;
        }
    }
}
}
