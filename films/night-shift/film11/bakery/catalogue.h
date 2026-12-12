#pragma once
#include "loaf.h"
#include "../../common/type.h"
namespace pompeii {
// An object label, in the case, on an angled hand-cut mount. It moves with
// the rail, accepts shadows and reflections and falls out of focus with it.
// The old reading of the name is reserved for the last, grazing close shot.
inline T cardBed(){
    return at({-17.702f,3.491f,5.71f})*ry(.146f)*rx(-.792f);
}
struct Typesheet {
    static constexpr int W=1776,H=1184;
    static constexpr float width=13.74f,height=9.16f;
    std::vector<unsigned char> ink;
    Typesheet():ink(W*H){
        auto type=[&](const char*words,const char*face,float left,float top,float cap,float amp,int tone=255){
            Letterpress t(words,face,98,amp);
            float w=cap*t.w/t.h,s=width/W;
            for(int y=max(0,int(top/s)-2);y<min(H,int((top+cap)/s)+3);y++)for(int x=max(0,int(left/s)-2);x<min(W,int((left+w)/s)+3);x++){
                float a=t.mask((x+.5f)*s-left-w*.5f,(y+.5f)*s-top-cap*.5f,w);
                ink[x+y*W]=max(ink[x+y*W],(unsigned char)(tone*a));
            }
        };
        auto rule=[&](float x,float y,float len,float d,int v){
            for(int j=int(y*H/height);j<int((y+d)*H/height);j++)
             for(int i=int(x*W/width);i<int((x+len)*W/width);i++)ink[j*W+i]=v;
        };
        type("HERCULANEUM    ·    AD 79","HelveticaNeue-Bold",.804f,.748f,.385f,.119f,222);
        rule(.81f,1.485f,12.12f,.028f,129);
        type("Carbonised loaf","Baskerville-SemiBold",.737f,1.91f,1.119f,-.017f);
        type("The stamp records the name","HelveticaNeue",.786f,3.719f,.665f,.004f);
        type("of a man enslaved by","HelveticaNeue",.786f,4.694f,.665f,.004f);
        type("Quintus Granius Verus.","HelveticaNeue",.786f,5.671f,.593f,.004f);
        rule(.81f,7.146f,12.12f,.019f,110);
        type("MANN","Baskerville-Bold",.79f,7.67f,.586f,-.057f);
        type("INV. 84596","HelveticaNeue-Medium",10.24f,7.878f,.301f,.062f,233);
    }
    V pigment(V p,float footprint)const{
        float u=(.5f+p.x/width)*W,v=(.5f-p.y/height)*H;
        auto inkAt=[&](float x,float y){
            x=std::clamp(x,.001f,float(W-1)-.005f);
            y=std::clamp(y,.001f,float(H-1)-.005f);int i=int(x),j=int(y);
            auto g=&ink[i+j*W];float l=x-i,r=y-j;
            return lerp(lerp(g[0],g[1],l),lerp(g[W],g[W+1],l),r)*(1.f/255.f);
        };
        float dx=min(4.65f,footprint*(W/width)*.263f);
        float weight=.25f*(inkAt(u-dx,v-dx)+inkAt(u-dx,v+dx)+inkAt(u+dx,v-dx)+inkAt(u+dx,v+dx));
        V paper(.617,.565,.433),print(.0054,.0048,.004);
        float stock=.953f+.083f*noise(58.93f*p.x,63.669f*p.y)+.017f*noise(17.37f*p.x,5.315f*p.y);
        if(v>174&&v<205)print={.34,.094,.011};
        return mix(paper*stock,print,weight);
    }
};
inline void stand(const Pen& pen){
    M bronze({.223,.136,.051},.763,.32,CASEBAR);
    M bound({.0081,.0089,.0084},.092,.641,PLINTH);
    auto p=pen.local(cardBed());
    for(float side:{-1.f,1.f}){
        p.box({side*4.777f,.13f,-.196f},{.283f,7.423f,.193f},bronze.dim(.36f));
        p.rod({side*4.777f,2.73f,-.202f},{side*4.777f,-.378f,-4.501f},.083f,bronze.dim(.21f),12);
    }
    p.bevel({0,0,-.113f},{13.897f,9.329f,.226f},.064f,.043f,bound,bronze);
    p.bevel({0,0,.034f},{13.74f,9.16f,.067f},.038f,.012f,M({.746,.691,.58},0,.831,DECOR),M({.47,.375,.249},0,.89,RAW));
    pen.box({-17.753f,.045f,4.722f},{10.913f,.09f,8.629f},bound);
}
}
