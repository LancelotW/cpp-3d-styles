#pragma once
#include "api.h"
// Aperture is the origin. All dimensions here are fractions of the shell's nominal diameter.
// +Z points OUT of the opening, +Y runs along the columella in an unrolled pose.
namespace shellwork {
struct Whorl {
    float r, width, high, rise, decay, shoulder, rake, skew, lip, teeth, ribs;
};
inline const Whorl forms[6]={
    {},
    {.250,.251,.277,.540,.145,.140,.170,.027,.029, 0,17}, // banded small turban
    {.258,.248,.277,.744,.113,.380,.201,.019,.021, 0,21}, // lavender dog whelk
    {.252,.249,.264,.422,.163,.103,.131,.040,.031, 0,13}, // slate bonnet
    {.269,.253,.279,.678,.123,.469,.208,.015,.028, 8,14}, // battered murex
    {.259,.268,.286,.551,.143,.187,.163,.023,.038, 0,18}, // gold, ebony & milk
};
static constexpr float nominal[6]={2.45,2.75,3.43,4.32,5.34,6.70};
inline float notch(float x,float center,float width){
    return gaussian((x-center)/width);
}
struct Ring {
    int id; float t,ct,st,s,life,neck,flare,away,ma;
    const Whorl &f;
    explicit Ring(int id,float t):id(id),t(t),f(forms[id]){
        ct=cosf(t); st=sinf(t); s=expf(-f.decay*t);
        life=1-s; neck=1-expf(-1.75f*t); flare=expf(-5.8f*t);
        away=.119f*neck+f.rake*life; ma=ss(.2f,1.6f,t);
    }
    // v circles the generating curve, starting at the outer edge and climbing to the shoulder.
    // inset is the thickness removed at the inner wall. advance rounds the lip forward.
    V point(float v,float inset=0,float advance=0,bool sculpture=true)const{
        float co=cosf(v),si=sinf(v);
        float inner=ss(.002f,.016f,inset),out=1-inner;
        float chin=notch(si,-1,.133f)*(.66f+.34f*co);
        float ledge=notch(si,.58f,.25f)*ss(-.03f,.58f,co);
        float shape=f.shoulder*ledge, knob=0,wrinkle=0;
        float curl=notch(co,.02f,.19f)*ss(-.72f,-.91f,si);
        float lip=f.lip*flare*(.74f+.33f*co+.19f*si+.17f*si*co);
        float canal=(id==2?.047f:id==4?.056f:id==5?.024f:.013f);
        float scallop=0,cleft=0;
        if(sculpture){
            float r=t*f.ribs+.60f*si-.54f*si*si+.43f*sinf(2*t+.17f*id);
            float b=.5f+.5f*cosf(r);
            float raised=(id==4?.024f:id==2?.014f:id==3?.011f:id==1?.0043f:.0031f);
            wrinkle=(raised*q4(b)+.0024f*sinf(17*v+.53f*sinf(3*t))+.0013f*sinf(33*v+.3f*co+1.2f))*out*(1-.74f*flare);
            if(id==4){
                float w=.5f+.5f*cosf(t*f.teeth+.72f*si+.25f*sinf(3*t));
                knob=.054f*q4(w)*ledge*out+.015f*q8(w)*ss(-.13f,.94f,co)*out;
            }else if(id==2)knob=.019f*q4(b)*ledge*out;
            else if(id==3)knob=.009f*q4(b)*ledge*out;
            scallop=flare*(.0017f*sinf(16*v+id)+.0011f*cosf(21*v-.25f*id)+.00065f*sinf(39*v));
            cleft=(id==4?.021f:id==2?.011f:id==3?.014f:.004f)*flare*(
                   notch(si,.235f*id-.69f,.089f)*ss(.5f,.86f,co)
                 +.65f*notch(si,.3f-.17f*id,.071f)*ss(.5f,.94f,co));
        }
        float g=lip+wrinkle+scallop+knob-inset-cleft;
        if(inner>0&&t<.37f){
            // Short folds on the inside of the aperture fade into the polished throat.
            float folds=.5f+.5f*cosf((id==4?19.f:17.f)*v+.58f*si+.33f*co-2.37f*t);
            float denticle=(id==2||id==4?.0097f:id==1?.0031f:.0052f);
            g-=denticle*inner*sq(folds)*ss(.37f,.04f,t)*(.71f+.25f*co);
        }
        float saddle=ss(-.04f,.86f,-co);
        float w=(f.width+g)*co+shape*.137f+(.014f+.017f*ma)*si*co;
        w+=.077f*neck*ss(-.55f,.70f,co)+.024f*neck*co;
        // Distinct columellar fold and the outward run of the basal canal.
        w+=saddle*(.034f+.019f*si+.014f*notch(si,.28f,.39f))*(1-.48f*neck);
        w-=.024f*chin*(1-.63f*neck);
        float y=(f.high+g+.067f*neck)*si+shape*.032f-canal*(.23f+.77f*flare)*curl;
        float radius=f.r+w;
        float x=f.r-s*radius*ct-f.skew*neck;
        float z=-s*radius*st*1.093f-away;
        // The reflected columella merges into the previous turn, while the outer lip projects.
        x+=.029f*si*flare-.008f*life;
        z+=s*(.027f*co+.015f*si+.006f*si*co+.007f*cosf(3*v+.3f*id)+advance+scallop-cleft)*flare;
        z-=s*y*(.35f*ma+.09f*neck);
        y=f.rise*life+s*y;
        // Old turns are resorbed along the inner lip. Preserve a clear, rounded bore through
        // the columella and keep the lower edge of the previous whorl away from the occupant.
        float bore=(id==5?.238f:.211f),rad=sqrtf(x*x+y*y);
        if(rad<bore+.056f&&z>-.315f){
            float q=bore+.056f-rad;
            float m=1+.638f*q*q/(rad*(q+.018f)+1.e-6f)*ss(-.315f,-.135f,z);
            x*=m;y*=m;
        }
        return {x,y,z};
    }
};
inline V center(int id){
    static const V c[]={{0,0,-.195f},{.156f,.123f,-.271f},{.188f,.187f,-.297f},{.144f,.072f,-.258f},{.194f,.160f,-.308f},{.162f,.121f,-.285f}};
    return c[id];
}
inline const vector<V>& footprint(int id){
    // Fixed low-resolution support surface. Never let camera LOD change a contact height.
    static std::array<vector<V>,6> cache;
    auto &cloud=cache[id];
    if(cloud.empty()){
        for(int j=0;j<=102;++j){
            float t=j<=8?.025f*j:.2f+(j-8)*.119f;
            Ring g(id,t);
            for(int k=0;k<48;++k)cloud.push_back(g.point(TAU*k/48.f,0,j==0?.009f:0));
        }
        cloud.push_back(Ring(id,48.f).point(0.f));
    }
    return cloud;
}
}
inline V spiralCenter(int id){return shellwork::center(id);}
inline float spiralRest(int id,float pitch,float roll=0){
    float c=cosf(pitch),s=sinf(pitch);
    if(id==0)return max(.503f*abs(c)-.004f*s,.479f*abs(c)+.396f*s);
    V down(-sinf(roll)*c,-cosf(roll)*c,-s);float bottom=-2;
    for(V q:shellwork::footprint(id))bottom=max(bottom,dot(down,q));
    return bottom;
}
inline V shellCenter(const ShellPose& s){return s.at(spiralCenter(s.id)*s.D);}
inline float shellSupport(int id,float pitch,float roll=0){return shellwork::nominal[id]*spiralRest(id,pitch,roll);}
