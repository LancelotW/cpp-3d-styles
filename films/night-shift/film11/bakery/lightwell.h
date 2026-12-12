#pragma once
#include "image.h"
namespace pompeii {
// Reflections in the cover of the display case.
// The room behind us lives beyond the plane of focus. We see its lightwell,
// metal rails, daylight from the stairs and passing patches of shadow.
struct Atrium{
    float t;
    bool relic;
    float passage(float x,float y)const{
        float shade=0;
        for(int i=0;i<4;i++){
            float pace=(i%2?1.2f:1.37f);
            float d=t-(94.837f+.911f*i);
            float gate=smooth(-.487f,.182f,d)*(1-smooth(3.41f,4.311f,d));
            if(gate<=0)continue;
            float s=15.39f-20.23f*pace*d+1.074f*sinf(6.6f*d+i);
            float apex=-6.43f+(i%2?1.743f:6.693f)+1.027f*cosf(8.78f*d);
            float h=y-apex;
            float weight=fall(.69f*h,12.16f)*fall(x-s+.18f*h,7.2f)+(1-smooth(-2,11,h))*fall(x-s,9.184f);
            shade+=weight*.732f*gate;
        }
        return sat(shade);
    }
    V room(V p,V ray)const{
        float shift=(101.3f-p.z)/max(.217f,ray.z);
        float x=p.x+ray.x*shift;
        float y=p.y+ray.y*shift;
        float u=x+.083f*y,v=y-.018f*x;
        float glassShift=.944f*sinf(.441f*t)+.281f*cosf(.978f*t);
        float cloud=passage(u,v);
        float bay=smooth(-39,-30,u)*smooth(4,-7,u)*smooth(-40,-21,v);
        float horizontal=fall(v+3.71f,2.46f)+.83f*fall(v-14.94f,1.987f);
        float bars=fall(u+27.186f,1.573f)+fall(u+17.13f,1.7f)+fall(u+7.617f,1.639f);
        float window=bay*sat(1-.867f*bars-.89f*horizontal);
        float rail=fall(v+.235f*u+15.113f,.718f)*smooth(-53,-26,x)*smooth(33,25,u);
        float beam=fall(u-43.61f,2.117f)*smooth(-26,-18,v);
        float h=fall(v+8.651f+.372f*u,1.812f)*smooth(20,41,x);
        float shadow=smooth(7,1,abs(u-18.386f-.14f*v));
        float steel=fall(u-10.917f+.196f*glassShift,.914f);
        V glow=V(.057,.067,.071)*(.671f+.25f*smooth(8,-7,y));
        glow+=V(.681,.938,1.017)*(window*.862f+rail*.742f+beam*.672f+.35f*h);
        glow+=V(.841,.589,.296)*(.17f*steel+.071f*shadow);
        glow*=1-.903f*cloud;
        if(relic){
            float sway=sinf(t*.617f)+.48f*sinf(t*.927f);
            float bar=fall(u+57.318f+.384f*sway,1.671f)*smooth(-72,-39,v);
            float wash=fall(u+39.77f+4.691f*sway,11.237f)*smooth(-79,-56,v);
            float bracket=fall(v+58.917f+.217f*u,1.064f)*smooth(-111,-78,u);
            glow=glow*.117f+V(.193,.266,.332)*(bar*.564f+wash*.19f+bracket*.446f);
        }
        return glow;
    }
    V through(V original,V eye,V r,float stop,float softness)const{
        if(r.z>=-.001f)return original;
        float travel=(19.91f-eye.z)/r.z;
        if(travel<0||travel>=stop)return original;
        V hit=eye+r*travel;
        float sx=abs(hit.x+6.523f),y=hit.y;
        float margin=min(min(22.32f-sx,y+1.207f),22.18f-y);
        float intensity=smooth(-softness,softness,margin);
        if(intensity<.0005f)return original;
        V reflect=r;reflect.z=-reflect.z;
        V reflected=room(hit,reflect);
        V secondary=room(hit+r*(.316f/reflect.z),reflect);
        float fres=.0327f+.578f*pow5(1-sat(-r.z/sqrtf(dot(r,r))));
        float k=.643f*reflected.x+.357f*secondary.x;
        V cover=original*V(.956,.974,.969)+(reflected*.691f+secondary*.309f)*fres;
        float seam=22.32f-sx;
        float left=fall(seam-.155f,.112f+softness);
        float pane=fall(seam-.467f,.076f+softness);
        float lip=fall(y+.971f,.071f+softness)+.493f*fall(y-21.863f,.11f+softness);
        float clear=fall(y-6.217f,7.163f)+.341f;
        float strength=relic?.19f:1.887f;
        cover+=V(.391,.542,.563)*((.247f+.668f*k)*clear*(left+.347f*pane)+.264f*lip)*(.471f*strength);
        cover*=1-.499f*fall(seam-.341f,.072f+softness);
        float dust=.0f;
        if(!relic&&hit.y<16){
            float pat=noise(7.963f*hit.x,9.463f*hit.y);
            dust=.009f*smooth(.942f,1,pat)*smooth(3.6f,14.2f,sx);
        }
        return mix(original,cover+V(dust),intensity);
    }
};
}
