#pragma once
#include "transport.h"

namespace vesuvio {
// A short, mostly internal discharge. The branches are curves in the
// column. Some parts emerge in front of the near fold, others disappear
// into the optical path measured by the ash integrator.
struct Leader {
    const Camera& c;
    const Fog& fog;
    Frame& frame;
    float scale,pulse;
    explicit Leader(const Day& day,const Fog& f,Frame& beauty):c(day.cam),fog(f),frame(beauty),scale(c.w/1998.f),pulse(day.flash){}
    float visibility(V point,float distance)const{
        int x=std::clamp(int(point.x*fog.sx),0,fog.w-1);
        int y=std::clamp(int(point.y*fog.sy),0,fog.h-1);
        const Deep& deep=fog.plate[x+y*fog.w];
        float trans=1.f-deep.at(distance).amount;
        if(distance>deep.end&&deep.amount>.6f)trans*=expf(-.0075f*(distance-deep.end));
        return sat(trans);
    }
    void dotAt(V point,float power,float sigma)const{
        float inv=.5f/(sigma*sigma);
        int left=max(0,int(point.x-3.36f*sigma)),right=min(c.w,int(point.x+3.36f*sigma+1));
        int top=max(0,int(point.y-3.36f*sigma)),bottom=min(c.h,int(point.y+3.36f*sigma+1));
        V energy=V(.824f,.91f,1.16f)*(power*inv/PI);
        for(int y=top;y<bottom;y++){
            V q=energy*expf(-sq(y+.5f-point.y)*inv);
            for(int x=left;x<right;x++){
                if(frame.z(x,y)<point.z)continue;
                frame.color(x,y)+=q*expf(-sq(x+.5f-point.x)*inv);
            }
        }
    }
    void lengthOf(V p,V q,float power)const{
        V a=c.project(p),b=c.project(q);
        float path=sqrtf(sq(a.x-b.x)+sq(a.y-b.y));
        int n=std::max(1,int(ceilf(path*1.31f)));
        for(int i=0;i<n;i++){
            float u=(i+.5f)/n;
            V point=mix(a,b,u);
            float range=len(mix(p,q,u)-c.p);
            float v=visibility(point,range);
            float luminous=power*path*pulse*scale/n;
            if(v>.005f)dotAt(point,luminous*v,sqrtf(.159f+.041f*scale*scale));
            if(v>.001f)dotAt(point,luminous*sqrtf(v)*.34f,max(.61f,1.768f*scale));
            if(v>.0004f)dotAt(point,luminous*sqrtf(v)*.228f,max(1.11f,5.48f*scale));
        }
    }
    void fissure(V a,V b,uint32_t seed,float power,int level)const{
        if(level<=0){lengthOf(a,b,power);return;}
        RNG g(seed);
        V drift=V(g(-1,1),g(-1,1),g(-1,1))*(len(a-b)*g(.089f,.221f));
        V p=mix(a,b,g(.37f,.581f))+drift;
        fissure(a,p,g.word(),power*g(.876f,1.084f),level-1);
        fissure(p,b,g.word(),power*g(.811f,1.053f),level-1);
        if(level>=3&&power>.21f&&g.test(.256f)){
            V end=p+(b-a)*.52f+V(g(-.51f,.51f),g(-.53f,.539f),g(-.56f,.44f))*len(a-b);
            fissure(p,end,g.word(),power*.256f,level-2);
        }
    }
    void draw()const{
        V a(109,4682,5858),b(378,4609,5647),p(572,4375,5622);
        V d(657,4119,5646),e(813,3872,5651),f(906,3779,6039);
        fissure(a,b,16473,.91f,5);
        fissure(b,p,28944,1.42f,5);
        fissure(p,d,61613,1.34f,5);
        fissure(d,e,34971,1.09f,5);
        fissure(e,f,10691,.72f,4);
        fissure(p,V(488,4211,6090),38604,.376f,5);
        fissure(b,V(722,4678,5847),451719,.383f,5);
        fissure(d,V(417,4037,6319),135882,.291f,5);
    }
};
}
