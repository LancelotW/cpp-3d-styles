#pragma once
#include "trades.h"
namespace capua {
// Low relief cut into the stone backing of the pediment. The worn traces of
// leaf gilding are confined to the inner edge of the round shield.
inline void pediment(Stage&g,const Plane&f,float y,float peak,float w,int seed,M marble){
    V p=f.at(0,y+.425f*peak,-1.041f);
    M profile(rgb(185,152,99),MARBLE,seed+8783),gilt(rgb(201,146,64),BRONZE,seed+733);
    M rose(rgb(199,176,135),MARBLE,seed+21);
    float r=peak*.293f;
    g.cyl(p+f.d*.066f,p-f.d*.044f,r,profile,29,r*.881f);
    g.cyl(p-f.d*.044f,p-f.d*.099f,.742f*r,rose,28,r*.671f);
    g.rim(p-f.d*.062f,f.r,Y,r*.762f,.041f,gilt,27);
    g.oval(p-f.d*.139f,f.r*r*.217f,Y*r*.217f,f.d*.133f,profile,9,5);
    // Rosette, wreath of separate leaves, and the paired carved sprays.
    for(int i=0;i<12;i++){
        float theta=(i+.187f)*TAU/12;
        V u=f.r*cosf(theta)+Y*sinf(theta),v=Y*cosf(theta)-f.r*sinf(theta);
        g.oval(p-f.d*.103f+u*(.426f*r),u*(.228f*r),v*(.091f*r),f.d*.076f,marble,6,4);
        g.oval(p-f.d*.062f+u*(.924f*r),(v-u*.43f)*.121f,(u+v*.43f)*.062f,f.d*.091f,rose,6,4);
    }
    for(int i:{-1,1}){
        V X=f.r*i;
        auto vine=[&](float v){
            float h=peak*(.161f+.171f*(1-v)+.041f*sinf(v*9.31f+.831f));
            return f.at(i*(r+.036f+v*.337f*w),y+h,-1.061f);
        };
        V before=vine(0);
        for(int j=1;j<=16;j++){
            float a=j/16.f;
            V after=vine(a);
            g.cyl(before,after,.044f,rose,5,.044f,false);
            if(j<15){
                float len=.246f*(1-.63f*a);
                V u=un(X*(.707f+a*.29f)+Y*(j%2?.67f:-.47f));
                V v=un(cross(f.d,u));
                g.oval(after+u*(len*.63f),u*len,v*.071f,f.d*.062f,marble,6,4);
                if(j%3==1)g.oval(after-f.d*.078f,X*.069f,Y*.069f,f.d*.097f,profile,5,4);
            }
            before=after;
        }
        for(int j=0;j<17;j++){
            V t=f.at(i*(.104f+.198f*j),y-.138f,-.939f);
            g.block(t,f.r*.101f,Y*.105f,f.d*.172f,rose);
        }
    }
}
}
namespace capua {
inline void palmette(Stage&g,V base,V across,V back,int seed){
    M stone(rgb(197,168,119),MARBLE,seed);
    M lime(rgb(220,197,153),MARBLE,seed+3);
    M earth(rgb(134,77,48),TILE,seed+9);
    g.block(base+Y*.089f,across*.367f,Y*.203f,back*.345f,stone);
    g.block(base+Y*.219f,across*.413f,Y*.087f,back*.387f,lime);
    g.block(base+Y*.282f,across*.317f,Y*.059f,back*.227f,earth);
    V p=base+Y*.278f;
    for(int i=-3;i<=3;i++){
        float a=i*.322f;
        float r=.436f-.162f*sq(i/3.f);
        V u=Y*cosf(a)+across*sinf(a),v=Y*sinf(a)-across*cosf(a);
        V q=p+u*r;
        V right=mix(p,q,.71f)+v*.052f;
        V left=mix(p,q,.71f)-v*.052f;
        V high=mix(p,q,.422f)+back*.051f;
        V low=mix(p,q,.422f)-back*.051f;
        for(V k:{high,low}){
            g.tri(p,right,k,stone);g.tri(left,p,k,lime);
            g.tri(right,q,k,stone);g.tri(q,left,k,lime);
        }
    }
    g.cyl(p+back*.062f+Y*.047f,p-back*.062f+Y*.047f,.089f,lime,10);
}
}
