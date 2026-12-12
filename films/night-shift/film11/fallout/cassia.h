#pragma once
#include "loaf.h"
namespace pompeii {
// The sun is nearly parallel over a room. A projection onto the plane of
// the worktop therefore carries cleanly up the side of a bowl and over
// the loaf. Each frond is attached to the branch that casts it.
struct ShadowLeaves {
    static constexpr int W=750,H=547;
    static constexpr float k=8.23f;
    vector<float>shade;
    explicit ShadowLeaves(float t):shade(W*H,1){
        auto press=[&](V a,V b,float w,float blur,float density,bool twig){
            float dx=b.x-a.x,dy=b.z-a.z,d=sqrtf(dx*dx+dy*dy);
            if(d<.001f)return;
            V dir{dx/d,0,dy/d},tan{dir.z,0,-dir.x};
            float r=k*(w+blur+.024f);
            V centre=(a+b)*(.5f*k)+V(W*.5f,0,H*.5f);
            int x0=max(0,int(centre.x-abs(dx*k*.5f)-r-1)),x1=min(W-1,int(centre.x+abs(dx*k*.5f)+r+1));
            int y0=max(0,int(centre.z-abs(dy*k*.5f)-r-1)),y1=min(H-1,int(centre.z+abs(dy*k*.5f)+r+1));
            for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
                V p=(V(x,0,y)-centre)/k;
                float h=dot(p,dir),v=dot(p,tan);
                float u=2*h/d;
                float radius=twig?w:w*sqrtf(max(0.f,1-sq(u)))*(.871f-.17f*u);
                float z=abs(v-.171f*u*u);
                float s=sqrtf(sq(z)+sq(max(0.f,abs(h)-.5f*d)));
                float cover=smooth(radius+blur,max(-.31f,radius-blur),s);
                shade[y*W+x]*=1-density*cover;
            }
        };
        Rand g{773523};
        for(int twig=0;twig<6;twig++){
            float phase=twig*1.47f;
            V base=twig<3?V(-31+twig*3.79f,0,27.34f):V(39.17f,0,-11.347f+6.394f*(twig-3));
            V tip=twig<3?V(-12.38f+twig*4.51f,0,4.53f+twig*7.283f):V(15.182f,0,-5.31f+twig*3.421f);
            tip+=V(1.074f*sinf(.78f*t+phase),0,1.25f*cosf(.54f*t+.876f*phase));
            for(int j=0;j<7;j++){
                float q=(j+.139f)/7;
                V start=mix(base,tip,q),finish=mix(base,tip,q+.1413f);
                press(start,finish,.163f*(1-.671f*q),.597f,.426f,true);
                for(int side:{-1,1}){
                    float a=atan2f(tip.z-base.z,tip.x-base.x)+side*g(.31f,1.319f)+.133f*sinf(t*g(.763f,1.682f)+g(0,6.28f));
                    V end=start+ground(a)*g(3.226f,7.018f);
                    press(start,end,g(.374f,.923f),g(.373f,.881f),g(.291f,.722f),false);
                }
            }
        }
    }
    float operator()(V p,V sun)const{
        float x=(p.x-p.y*(sun.x/sun.y))*k+W*.5f;
        float y=(p.z-p.y*(sun.z/sun.y))*k+H*.5f;
        if(x<=0||x>=W-1||y<=0||y>=H-1)return 1;
        int i=int(x),j=int(y);const float*v=shade.data()+j*W+i;
        return .083f+.917f*lerp(lerp(v[0],v[1],x-i),lerp(v[W],v[W+1],x-i),y-j);
    }
};
}
