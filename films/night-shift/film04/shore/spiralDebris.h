#pragma once
#include "spiralBody.h"
#include "spiralDew.h"
namespace shellwork {
// Little fragments sit in the same space as the material. A chipped grain has two
// oblique fracture planes and a prismatic girdle, all slightly out of true.
inline void fragment(Stage&g,V p,V n,float r,float ratio,RNG&rng,int level,bool dark=false){
    V U=ortho(n),T=cross(n,U);float a=rng(0,TAU);
    V u=U*cosf(a)+T*sinf(a),v=cross(n,u);
    float shade=rng(),frost=rng();
    V alb=shade<.09f?rgb(91,66,39):shade<.23f?rgb(173,124,71):shade<.52f?rgb(219,183,128):shade<.88f?rgb(245,224,190):rgb(252,248,236);
    if(dark)alb=mix(alb,rgb(64,57,29),.65f);
    M m(alb*rng(.68f,1.04f),CORAL,int(shade*3187),frost<.15f?.22f:.49f,.27f);
    float L=r*ratio;
    if(level<2||r<.002f){
        g.tri(p-u*L-v*r*.57f,p+v*r,p+u*L+n*r*.85f,m);
        return;
    }
    int k=4+rng.i(3);
    V lo[8],hi[8];float ht=r*rng(.51f,1.29f);
    V peak=p+u*(L*rng(-.37f,.32f))+v*(r*rng(-.29f,.33f))+n*ht;
    for(int i=0;i<k;++i){
        float b=(float(i)+rng(-.18f,.19f))*TAU/k;
        V ray=(u*(L*cosf(b))+v*(r*sinf(b)))*rng(.81f,1.19f);
        lo[i]=p+ray-n*(r*.38f);
        hi[i]=peak+ray*rng(.50f,.81f)-n*(r*rng(.04f,.33f));
    }
    for(int i=0;i<k;++i){
        int j=(i+1)%k;
        g.tri(peak,hi[i],hi[j],m);g.quad(lo[i],lo[j],hi[j],hi[i],m);
    }
}
inline void bead(Stage&g,V p,V n,float r,float ratio,float wet,int level){
    V u=ortho(n),v=cross(n,u);
    M m=dropletInk(rgb(11,93,224),n,wet);
    g.oval(p-n*(.072f*r),u*(r*ratio),v*r,n*(r*.72f),m,level>2?10:7,level>2?6:4);
}
}
