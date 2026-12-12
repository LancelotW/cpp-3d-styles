#pragma once
#include "limb.h"
#include "terraces.h"
namespace animals::driftwood {
enum Porcelain{CAP=320,STERN,ENAMEL,HEEL,KNUCKLE,FINGER,HINGE,SETA,TEETH,GLASS,FEELER,MANTLE,BRUSH,KERATIN,SPOON};
struct Stone{
    Mat shell,cuticle,ventral,ridge,palm,merus,carpus,limb,talon,joint,bristle,thorn,eye,antenna,brush,spoon;
    Stone(int id){
        float light=.705f+.337f*h(id,381),warm=h(id,82),mark=h(id,371);
        V deep=mix(rgb(101,61,44),rgb(174,117,80),warm);
        V flesh=mix(rgb(171,129,105),rgb(185,167,143),mark);
        V crust=mix(rgb(174,155,136),rgb(202,193,174),warm)*light;
        if(id==1){crust=rgb(191,171,151);deep=rgb(148,92,67);flesh=rgb(195,144,104);}
        if(id==2){crust=rgb(141,115,93);deep=rgb(117,74,52);flesh=rgb(167,102,68);}
        if(id==6){crust=rgb(169,123,88);deep=rgb(112,61,42);flesh=rgb(158,83,65);}
        if(id==8){crust=rgb(142,129,110);deep=rgb(121,73,52);flesh=rgb(177,124,88);}
        V milk=mix(crust,rgb(220,210,178),.448f);
        V old=mix(crust,deep,.256f*mark);
        shell=Mat(crust,.364f,CAP,.398f,.039f);
        cuticle=Mat(old*.91f,.396f,STERN,.419f,.081f);
        ventral=Mat(deep*.662f,.282f,MANTLE,.501f,.138f);
        ridge=Mat(milk,.413f,ENAMEL,.357f,.152f);
        palm=Mat(mix(crust,flesh,.312f),.424f,KNUCKLE,.349f,.103f);
        merus=Mat(mix(old,milk,.37f),.331f,ENAMEL,.391f,.141f);
        carpus=Mat(mix(old,flesh,.283f),.426f,KNUCKLE,.387f,.128f);
        limb=Mat(mix(crust,milk,.368f),.387f,HEEL,.369f,.132f);
        talon=Mat(mix(milk,deep,.249f),.426f,KERATIN,.369f,.223f);
        joint=Mat(mix(deep,flesh,.434f),.259f,HINGE,.425f,.09f);
        bristle=Mat(mix(old,flesh,.305f),.229f,SETA,.476f,.31f);
        thorn=Mat(milk,.399f,TEETH,.39f,.171f);
        eye=Mat(mix(rgb(101,91,81),rgb(138,130,114),mark),.731f,GLASS,.239f,.114f);
        antenna=Mat(mix(crust,deep,.488f),.453f,FEELER,.368f,.227f);
        brush=Mat(mix(milk,rgb(224,170,103),.469f),.151f,BRUSH,.416f,.252f);
        spoon=Mat(mix(milk,deep,.204f),.568f,SPOON,.317f,.159f);
    }
};
inline void glaze(const Hit&h,Mat&m,V&n){
    V q=h.uv;
    float x=q.x,y=q.y,z=q.z;
    if(m.tag==GLASS){
        float dark=ss(.367f,.917f,abs(x)+.18f*y);
        float layer=noise(x*6.35f+3.17f*z,7.14f*y+z*3.65f,124);
        m.base*=.463f+dark*.337f+layer*.335f;
        m.rough=.229f+.061f*layer;return;
    }
    if(m.tag==BRUSH||m.tag==SETA||m.tag==FEELER){
        float knots=sin01(x*315.27f+3.27f*y);
        m.base*=.682f+.281f*knots+.119f*noise(109.f*x,1.98f*y+2.7f*z,641);
        return;
    }
    bool cap=m.tag==CAP,tail=m.tag==STERN;
    float d=cap?1.f:tail?2.8f:2.f;
    float seed=luma(m.base)*18.22f;
    float cloud=fb(4.74f*x/d+2.18f*y+seed,3.84f*z+3.7f*y,345);
    float stain=noise(15.08f*x/d+3.291f*z+seed,8.36f*y+9.134f*z,716);
    float grain=fb(43.61f*x/d+3.813f*stain,19.3f*y-17.24f*z,612);
    float fleck=noise(115.73f*x/d+2.484f*grain+seed,58.64f*y+41.41f*z,281);
    float prickle=ss(.609f,.794f,grain)*ss(.317f,.721f,stain);
    float pock=ss(.738f,.859f,fleck)*ss(.482f,.717f,grain);
    float growth=0;
    V enamel=m.base;
    if(cap){
        float front=ss(.606f,.172f,x);
        float side=ss(.617f,.94f,abs(z));
        float mid=1-sq(sat(abs(z)));
        float neck=x-.478f+.086f*cosf(4.178f*z)-.076f*mid+.011f*grain;
        float fold=x-.579f+.151f*side-.016f*cloud;
        float cervical=x-.414f+.062f*cosf(4.87f*z)+.009f*(grain-.5f);
        float suture=gaussian(59.61f*neck)*.644f+.61f*gaussian(fold*41.f)+.739f*gaussian(37.6f*cervical);
        float wavelength=x*18.79f+.26f*sin01(z*11.74f)+.41f*cloud+.167f*stain;
        float stria=gaussian(11.26f*(fr(wavelength)-.55f))*ss(.515f,.777f,x);
        float frontKeel=gaussian(z*26.245f)*front;
        float ridge=stria*.302f-1.04f*suture+.412f*frontKeel;
        growth=ridge*ss(-.111f,.346f,y);
        float shadows=ss(.76f,1.f,abs(z))*.19f+.442f*ss(.062f,-.683f,y);
        enamel*=1.f-shadows;
        float seam=ss(.615f,.826f,stain)*.35f+.193f*ss(.58f,.639f,cloud);
        enamel=mix(enamel,rgb(151,107,63),(.197f*prickle+.492f*seam)*(.871f+.128f*front));
        enamel=mix(enamel,rgb(117,66,36),.489f*sat(suture));
    }else if(tail){
        float depth=ss(.192f,-.878f,y);
        float lip=ss(.582f,.916f,x);
        float furrow=gaussian((x-.871f+.031f*cloud)*24.61f);
        float stria=sin01(23.75f*x+1.641f*z+2.17f*stain);
        enamel*=1.f-.238f*depth-.129f*lip-.415f*furrow+.278f*stria;
        growth=.227f*stria-.247f*furrow;
    }else if(m.tag==KNUCKLE||m.tag==HEEL||m.tag==ENAMEL||m.tag==FINGER){
        float knee=max(ss(.763f,.974f,x),ss(.211f,.035f,x));
        float dashed=sin01(17.f*z+5.21f*y+2.341f*grain);
        enamel=mix(enamel,rgb(168,97,61),.307f*knee+.166f*prickle);
        enamel*=.838f+.184f*dashed+.112f*cloud-.189f*knee;
        growth=.14f*dashed;
    }else if(m.tag==SPOON||m.tag==KERATIN){
        enamel=mix(enamel,rgb(102,62,43),.397f*ss(.466f,1.f,x));
    }else if(m.tag==HINGE){enamel*=.677f+.19f*cloud;}
    m.base=.839f*enamel*max(.118f,.919f+.435f*(cloud-.5f)+.303f*(stain-.5f)+.329f*(grain-.5f)
                        +.168f*(fleck-.5f)+.49f*growth-.269f*prickle-.302f*pock);
    m.rough+=.117f*(grain-.551f);
    n=stipple(n,.181f*(fleck-.5f)+growth*.173f+.109f*(stain-.5f),.112f*(grain-.5f)+.089f*(cloud-.5f)+.119f*pock);
}
}
