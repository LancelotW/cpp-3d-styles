#pragma once
#include "spray.h"
namespace littoral {
// The lip is open even when the shell is overturned. The water it carries
// temporarily has a separate free surface. Test the rays that entered
// through the actual scalloped rim against this little moving pool.
inline float caught(float s){
    float a=ss(15.69f,16.44f,s);
    return mix(4.43f,2.12f,a)-.86f*ss(16.381f,16.92f,s)-.62f*ss(16.92f,17.66f,s)
              -.41f*ss(17.57f,18.14f,s)-.7f*ss(18.11f,18.69f,s);
}
inline V poolNormal(float s){
    return un(V(.094f+.083f*sinf(s*11.27f),1.f,.073f*cosf(s*12.35f)));
}
inline float poolY(float s,V p,V middle){
    V normal=poolNormal(s);
    return caught(s)-(normal.x*(p.x-middle.x)+normal.z*(p.z-middle.z))/normal.y;
}
inline Mask pearl(Frame&f,const Camera&cam,float s,const ShellPose&plate,const SunMap&sunKey,Current&motion){
    if(s<15.93f||s>18.46f||dot(cam.p-plate.p,plate.f())<.36f)return {};
    Mask carried(cam.w,cam.h);
    constexpr int sides=147;
    shellwork::Ring ring(5,.002f);
    Raster disc(cam);
    auto o=disc.proj(plate.p,0,0);
    ScreenVertex prev=disc.proj(plate.at(ring.point(0,.018f)*plate.D),0,0);
    int l=cam.w-1,t=cam.h-1,r=0,b=0;
    for(int i=1;i<=sides;i++){
        float v=i*(TAU/sides);
        auto p=disc.proj(plate.at(ring.point(v,.018f)*plate.D),0,0);
        disc.triangle(o,prev,p,1);prev=p;
        l=min(l,int(p.x)-1);r=max(r,int(p.x)+1);t=min(t,int(p.y)-1);b=max(b,int(p.y)+1);
    }
    V vel=honey::ride().drop(s).v;
    V n=poolNormal(s),P(plate.p.x,caught(s),plate.p.z);
    float d=dot(P-cam.p,n);
    for(int j=max(0,t);j<=min(cam.h-1,b);j++)for(int i=max(0,l);i<=min(cam.w-1,r);i++){
        int k=i+j*cam.w;
        const RayHit&hit=disc.image[k];
        if(!hit.id)continue;
        V ray=cam.ray(i+.5f,j+.5f);
        float mouth=1.f/hit.iz;
        if(f.z[k]>.01f&&mouth>f.z[k]-.003f)continue;
        float a=dot(ray,n);if(a>=-.01f)continue;
        float dep=d/a;
        V p=cam.p+ray*max(dep,mouth);
        float x=p.x-.73f*plate.p.x,z=p.z-.73f*plate.p.z;
        V wobble=wash::ripple(x*2.37f-1.25f*s,z*2.98f+.64f*s,441);
        float m=dep+.104f*(wobble.y-.5f)/a;
        float across=m-mouth,behind=f.z[k]-m;
        if(across>3.97f||behind<-.014f)continue;
        float lip=ss(3.97f,3.29f,across)*ss(-.017f,.021f,behind);
        float dense=ss(.04f,-1.06f,across);
        V grain=wash::ripple(x*4.81f+.449f*z-2.36f*s,z*6.215f+1.42f*s,963);
        V normal=un(n+V(wobble.x,0,wobble.z)*.196f+V(grain.x,0,grain.z)*.084f);
        V view=un(-ray);
        V refl=normal*(2*dot(normal,view))-view;
        float sun=sat(dot(refl,sunlight));
        float window=ss(.02f,1.11f,dot(plate.f(),refl));
        float nv=sat(dot(view,normal));
        float fres=.045f+.955f*q4(1-nv);
        V orient=V(.17f,.387f,.442f)*(.33f+.67f*window)+V(.23f,.158f,.113f)*(1-window);
        V skin=mix(f.color[k]*V(.566f,.811f,.842f),V(.023f,.221f,.213f),.52f+.29f*dense);
        skin=mix(skin,orient,fres)+V(1,.924f,.871f)*(.63f+.37f*window)*sun/sq(1+31*(1-sun));
        float shore=ss(.74f,.0f,abs(across));
        float back=ss(1.53f,.026f,behind);
        float base=(.268f*back+.764f*shore+.089f)*(.073f+.637f*wobble.y+.269f*grain.y);
        skin*=.696f+.226f*sat(wobble.y)+.128f*sat(grain.y)+.139f*shore;
        V white=V(.163f,.29f,.33f)+V(.53f,.443f,.334f)*sun;
        skin=wash::lace(skin,white,base,x,z,.023f,wobble.y,nv,s);
        f.color[k]=mix(f.color[k],skin,lip);
        carried[k]=lip;
        if(lip>.45f){
            f.z[k]=max(mouth,m);
            motion.mark(k,p,vel*.84f);
        }
    }
    return carried;
}
}
