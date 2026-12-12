#pragma once
#include "light.hpp"

namespace arras {
// The linen is not a plane of perfect squares. Irregular strain follows
// warp and weft over a few feet at a time, carrying the embroidery with it.
// This field is attached to the cloth, sampled through the moving lens.
struct Camera{
    int margin;
    Frame working,negative;
    Camera(int w,int h):margin(4+int(ceilf(16.f*(w/960.f)))),
        working(w*2+2*margin,h*2+2*margin),negative(w,h){
        working.px=w/960.f;
    }
    static V bias(V p){
        float x=p.x,y=p.y;
        float a=n2(777,x/1052,y/722),b=n2(716,x/573,y/811);
        float c=n2(211,x/245,y/175),d=n2(1642,x/143,y/294);
        float e=n2(895,x/66,y/51);
        return {5.53f*a+1.62f*d+.84f*c+.24f*e,6.72f*b+1.91f*c+1.12f*d+.33f*e};
    }
    void resolve(const Movement& m){
        int w=negative.W,h=negative.H,W=working.W;
        float t=m.t;
        // Leave the two moving joins exact, including the ground velocity.
        float load=bell(t,.266f,.879f,15.027f,15.69f);
        constexpr int G=13;
        int nx=(w+G-1)/G+1,ny=(h+G-1)/G+1;
        std::vector<V> displace(nx*ny);
        if(load>.000001f){
            for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
                V centre=V{float(margin+1+2*G*i),float(margin+1+2*G*j)};
                V q=m.lens.inverse(centre);
                displace[nx*j+i]=m.lens.dir(bias(q))*load;
            }
        }
        // Four detector samples, resolved in one pass from a translated
        // 3 x 3 neighbourhood.  No frame history or animated noise.
        for(int y=0;y<h;y++){
            C* dest=negative.pix.data()+size_t(y)*w;
            float row=float(y%G)/G;
            V *top=displace.data()+nx*(y/G);
            for(int left=0;left<w;left+=G,++top){
                V d=lerp(top[0],top[nx],row),slope=(lerp(top[1],top[nx+1],row)-d)/float(G);
                int end=min(w,left+G);
                for(int x=left;x<end;x++,d+=slope){
                    int ix=int(floor(d.x)),iy=int(floor(d.y));
                    int sx=margin+x*2+ix,sy=margin+y*2+iy;
                    float v=d.x-ix,u=d.y-iy;
                    const C* p=working.pix.data()+size_t(sy)*W+sx;
                    C a=mix(p[0],p[2],v)+p[1];p+=W;
                    C b=mix(p[0],p[2],v)+p[1];p+=W;
                    C c=mix(p[0],p[2],v)+p[1];
                    dest[x]=(mix(a,c,u)+b)*.25f;
                }
            }
        }
    }
};
}
