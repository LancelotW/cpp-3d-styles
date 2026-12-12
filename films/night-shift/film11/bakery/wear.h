#pragma once
#include "loaf.h"
namespace pompeii {
// Signs of a board used for cutting and scraping inside an ordinary room.
inline void useMarks(const Pen&q){
    Rand g{2878876};
    const M wood=M({.131,.061,.026},.011,.811,RAW),sap=M({.419,.268,.104},.012,.641,RAW);
    for(int j=0;j<31;j++){
        V centre{g(-22.17f,25.38f),.0021f,g(-15.16f,22.11f)};
        float a=g(.11f,2.49f);
        int count=1+g.pick(13);
        for(int k=0;k<count;k++){
            float t=g(.36f,5.86f);
            V start=centre+ground(g(-pi,pi))*g(.083f,2.37f);
            V run=ground(a+g(-.179f,.18f));
            V middle=start+run*(t*.43f),end=start+run*t;
            V bit=cross(Y,run)*g(.002f,.024f);
            q.tri(start,middle+bit,end,wood.dim(g(.186f,.87f)));
            q.tri(start,middle-bit*.73f,end,sap.dim(g(.329f,.673f)));
        }
    }
    for(int j=0;j<46;j++){
        float x=g(-34,29),z=g(-23,23);
        V mark{x,.004,z};
        V dx{g(1.1f,6.54f),0,g(-.271f,.318f)},off=Z*g(.007f,.041f);
        q.tri(mark,mark+dx*.37f+off,mark+dx,burnt.dim(g(.51f,.931f)));
    }
    for(int j=0;j<12;j++){
        V p=j<4?V(-3.638f+g(-5,7),.014f,g(11.457f,15.776f)):V(g(-11.483f,10.736f),.019f,g(-8,12.66f));
        auto crumb=q.shift(at(p)*ry(g(0,tau)));
        float w=g(.067f,.249f);
        for(int i=0;i<11;i++){
            float a=g(-.73f,.733f),b=g(-.71f,.746f);
            float r=g(.232f,.684f)*w;
            M shell=i%4?M({.451,.244,.078},0,.891,GRIT):M({.163,.047,.011},0,.863,GRIT);
            crumb.bulb({a*w,w*.231f,b*w},{r,r*g(.397f,.817f),r*g(.41f,1.312f)},shell.dim(g(.663f,1.377f)),5,3);
        }
    }
}
}
