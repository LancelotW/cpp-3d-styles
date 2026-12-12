#pragma once
#include "lightwell.h"
namespace pompeii {
// A wall behind the camera. The broad patches already include the large
// circle of confusion on the virtual image. Both faces of the cover look
// into the same field at different offsets as the camera crosses the room.
struct Lightwell {
    static constexpr int nx=513,ny=321;
    std::vector<V> samples;
    explicit Lightwell(const Atrium&atrium):samples(nx*ny){
        for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
            float x=(i-256)*.416f,y=(j-160)*.416f;
            V p=atrium.room({x,y,0},Z);
            float u=x+.083f*y,v=y-.018f*x;
            // The white stone stair and a high light coming through the
            // door. The steel of the handrail catches it in two places.
            float floor=fall(v+13.6f+.104f*u,11.43f);
            float bay=smooth(-5,11,u)*smooth(48,32,u);
            float spot=fall((v+8.25f)-.247f*u,2.608f)*fall(u-13.912f,19.73f);
            float shade=atrium.passage(u,v);
            p+=V(.468,.591,.67)*((.447f*floor*bay+.278f*spot)*(1-.929f*shade));
            samples[j*nx+i]=p;
        }
    }
    V read(float x,float y)const{
        x=std::clamp(256+x*(1/.416f),0.f,511.999f);
        y=std::clamp(160+y*(1/.416f),0.f,319.999f);
        int i=int(x),j=int(y),k=j*nx+i;
        return mix(mix(samples[k],samples[k+1],x-i),mix(samples[k+nx],samples[k+nx+1],x-i),y-j);
    }
};
// Trace the front, far and end panes against the depth of the mounted
// piece. For a parallel-sided slab Snell's law gives a lateral offset
// and the outgoing ray is parallel to the incoming one. Sample along the
// short offset in the exposed image. Use different film-plane softness
// for each of the edges, depending on its distance from the lens.
inline void laminate(Image&b,const Lens&c,const Beat&a,const Atrium&atrium){
    const Lightwell wall(atrium);
    constexpr float halfX=22.32f,halfZ=19.91f,low=-1.207f,high=22.18f;
    constexpr float ior=1.509f,thick=.542f;
    const float invFocus=1/a.cam.focus;
    std::vector<V> exposed(b.l.size());
    for(int j=0,k=0;j<b.h;j++)for(int i=0;i<b.w;i++,k++){
        V ray=c.ray(i,j),eye=c.eye+X*6.523f;
        V source=b.l[k];
        if(ray.z>=-.01f){exposed[k]=source;continue;}
        float back=-1/ray.z;
        float d0=(eye.z-halfZ)*back,d1=(eye.z+halfZ)*back;
        float stop=b.z[k]>0?1/b.z[k]:845.f;
        auto spread=[&](float d){return .017f+a.cam.aperture*.932f*abs(1-d*invFocus);};
        float f0=spread(d0),f1=spread(d1);
        V p=eye+ray*d0,q=eye+ray*d1;
        auto aperture=[](V w){return min(halfX-abs(w.x),min(w.y-low,high-w.y));};
        float front=smooth(-f0,f0,aperture(p))*smooth(-f0,f0,stop-d0);
        float rear=smooth(-f1,f1,aperture(q))*smooth(-f1,f1,stop-d1);
        float angleX=ray.x*back,angleY=ray.y*back;
        float tangent=sq(angleX)+sq(angleY);
        float deflection=1.f/sqrtf(ior*ior+(ior*ior-1)*tangent);
        float cosine=1.f/sqrtf(1+tangent);
        if(front+rear>.0001f){
            V delta=V(angleX,angleY,0)*(thick*(deflection-1)*(front+rear));
            V l=c.project(c.view(c.eye+ray*stop+delta));
            source=b.sample(l.x,l.y);
        }
        V color=source;
        if(rear>.0001f){
            float seam=halfX-abs(q.x),line=fall(seam-.175f,.096f+f1);
            float lip=fall(high-q.y-.112f,.081f+f1)+fall(q.y-low-.114f,.099f+f1);
            V tint(.766,.918,.913);
            V reflected=wall.read(q.x+angleX*47.73f,q.y+angleY*47.73f);
            V coated=color*V(.949,.964,.962)+reflected*.0117f;
            coated*=1-.532f*fall(seam-.378f,.107f+f1)-.238f*lip;
            coated+=tint*(line*.0391f+lip*.034f);
            color=mix(color,coated,rear);
        }
        if(abs(ray.x)>.0001f){
            float t=(std::copysign(halfX,ray.x)-eye.x)/ray.x;
            if(t>0&&t<stop+.47f){
                V h=eye+ray*t;
                float blur=spread(t)+.061f;
                float edge=halfZ-abs(h.z),vertical=min(high-h.y,h.y-low);
                float side=smooth(-blur,blur,min(min(edge,vertical),stop-t));
                float ca=abs(ray.x)/sqrtf(dot(ray,ray));
                float reflection=.033f+.602f*pow5(1-sat(ca));
                float returnLight=fall(h.z+2.18f-.28f*h.y,1.718f)+.54f*fall(h.z-8.746f-.293f*h.y,1.521f);
                float line=fall(edge-.43f,.191f+blur);
                V polish=V(.113,.148,.167)*(.227f+.789f*returnLight);
                color=mix(color,color*V(.887,.918,.922)*(1-reflection)+polish*reflection+V(.041,.067,.072)*line,side);
            }
        }
        if(front>.0001f){
            float x=p.x+angleX*(101.3f-halfZ),y=p.y+angleY*(101.3f-halfZ);
            float step=2*thick*deflection;
            V ref=wall.read(x,y)*.574f+wall.read(x+angleX*step,y+angleY*step)*.426f;
            float fresnel=.0336f+.568f*pow5(1-cosine);
            V coat=color*V(.953,.969,.964)+ref*fresnel;
            float seam=halfX-abs(p.x);
            float edge=fall(seam-.129f,.079f+f0),returnLine=fall(seam-.473f,.062f+f0);
            float lip=fall(p.y-low-.262f,.084f+f0)+.63f*fall(high-p.y-.119f,.066f+f0);
            float blaze=fall(p.y-7.134f,6.313f)+.19f;
            coat+=V(.312,.453,.481)*((.291f+.543f*ref.x)*blaze*(edge+.407f*returnLine)+.195f*lip);
            coat*=1-.557f*fall(seam-.342f,.087f+f0);
            if(abs(p.x)>3.41f&&p.y<16){
                float speck=noise(7.963f*p.x,9.463f*p.y);
                coat+=V(.0071f)*smooth(.939f,1,speck)*smooth(3.41f,14.2f,abs(p.x));
            }
            color=mix(color,coat,front);
        }
        exposed[k]=color;
    }
    b.l.swap(exposed);
}
}
