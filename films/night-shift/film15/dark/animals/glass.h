#pragma once
#include "limb.h"
namespace animals::driftwood {
enum Glass{SHIELD=300,SOMITE,GLINT,PEACH,PLATELET,WAND,CHITIN,STALK,SCALE,INCISOR};
struct ShrimpTone{
    V grey,warm,shell;
    Mat leg,ivory,eye,quill,ridge,gill,fan,lens,brown;
    ShrimpTone(int id,float darkness=1.f){
        float tint=.18f+.68f*h(id,348);
        float scale=darkness*(.794f+.312f*h(id,321));
        grey=mix(rgb(91,123,128),rgb(153,149,124),tint)*scale;
        warm=mix(rgb(179,88,47),rgb(155,73,42),h(id,11))*scale;
        shell=mix(grey,rgb(191,177,137),.247f);
        leg=Mat(mix(shell,warm,.078f),.357f,CHITIN,.314f,.286f);
        ivory=Mat(mix(grey,rgb(211,211,184),.6f),.474f,WAND,.29f,.419f);
        eye=Mat(rgb(21,14,10),.961f,GLINT,.116f,.02f);
        quill=Mat(mix(shell,rgb(190,181,142),.36f),.492f,WAND,.31f,.25f);
        ridge=Mat(mix(grey,rgb(202,181,151),.46f),.469f,STALK,.314f,.328f);
        gill=Mat(mix(grey,warm,.22f)*.703f,.285f,SCALE,.468f,.218f);
        fan=Mat(mix(grey,rgb(182,176,132),.436f),.427f,PLATELET,.311f,.386f);
        lens=Mat(mix(grey,rgb(152,128,107),.53f)*.829f,.452f,STALK,.365f,.251f);
        brown=Mat(warm*.71f,.489f,INCISOR,.325f,.19f);
    }
};
inline void glassShade(const Hit&h,Mat&m,V&n){
    V q=h.uv;
    if(m.tag==GLINT){
        float irid=ss(.541f,.931f,sqrtf(q.x*q.x+q.y*q.y));
        float seed=sin01(atan2f(q.y,q.x)*17.52f+1.314f*q.z);
        m.base=rgb(8,6,6)+rgb(63,31,16)*(irid*(.436f+.405f*seed));
        m.rough=.081f+.067f*irid;
        return;
    }
    if(m.tag==SHIELD||m.tag==SOMITE){
        float u=fr(q.x),y=q.y,z=q.z;int index=int(q.x);
        float phase=m.base.x*17.336f+m.base.z*7.46f;
        float salt=fb(23.7f*u+phase,8.318f*y+z*3.71f,index+41);
        float pearl=noise(53.f*u+phase,23.3f*y+z*8.25f,index+522);
        float dust=fb(42.14f*u+phase,29.78f*y+z*4.11f,index+329);
        float edge=1.f-sat(dot(n,h.view));
        float skin=ss(.722f,.954f,y);
        V shell=m.base*(.711f+.346f*salt+.231f*pearl);
        V inner=mix(rgb(44,68,70),rgb(105,126,114),dust);
        float rim=ss(.923f,.986f,u)+ss(.066f,.007f,u);
        float lip=gaussian((u-.91f)*26.053f);
        float belly=ss(-.123f,-.924f,y);
        if(m.tag==SHIELD){
            // The light is attenuated through a long shell cross-section.
            // A small orange digestive organ is just visible at its centre.
            float layer=ellipse((u-.366f)*4.165f,(y-.01f+.222f*(u-.3f)+.057f*salt)*2.429f);
            float gullet=gaussian((y-.119f+.172f*u-.152f*sinf(3.75f*u))*9.851f);
            float haze=sat(.95f*ss(.136f,.537f,layer)+.324f*gullet);
            V sac=mix(rgb(79,36,21),rgb(167,76,35),.411f*salt+.418f*pearl);
            float filament=ss(.517f,.911f,sin01(u*78.f-3.83f*y+1.793f*dust));
            float lamella=filament*arc(u,.456f,.587f,.831f,.918f)*arc(y,-.88f,-.581f,.218f,.513f);
            inner=mix(inner,sac,haze);
            inner*=1.f-.375f*lamella;
            float curl=gaussian((.093f+.168f*y+u-.872f+.031f*salt)*51.f);
            float seam=gaussian((y-.634f+.127f*sinf(4.79f*u)+.027f*salt)*18.64f);
            float vein=gaussian((u+.193f-.467f*y+.056f*pearl)*19.29f);
            inner*=1-.613f*curl-.17f*vein;
            inner=mix(inner,rgb(161,178,162),.354f*seam);
            inner=mix(inner,rgb(117,56,22),.184f*ss(.685f,.954f,filament)*lamella);
            rim*=ss(.0f,.151f,u);lip*=ss(-.905f,-.177f,y);
        }else{
            float cord=gaussian((y-(index==6?.007f:.143f)-.055f*(dust-.5f))*7.344f);
            inner=mix(inner,rgb(119,36,22),cord*(index==6?.94f:.673f));
            float chevron=gaussian((y-.367f-.293f*u+.1f*salt)*8.62f);
            inner*=1-.219f*chevron;
            float crease=gaussian((u-.773f+.166f*y+.023f*salt)*22.133f);
            inner*=1.f-.213f*crease;
            inner=mix(inner,rgb(153,175,158),.282f*gaussian((y-.639f+.147f*u)*14.71f));
            float cover=ss(-.36f,-.73f,y)*ss(.045f,.643f,u);
            inner=mix(inner,m.base*.613f,cover);
        }
        V flesh=mix(inner,shell,.189f+.249f*edge);
        float light=ss(.0f,.63f,edge);
        flesh=mix(flesh,rgb(198,197,176),.226f*light+.046f*skin+.259f*rim+.074f*lip);
        flesh*=1.f-.34f*belly-.445f*gaussian((u-.952f)*61.82f);
        float stip=ss(.663f,.737f,dust)*ss(.321f,.621f,pearl);
        float flash=ss(.632f,.741f,pearl)*ss(.447f,.716f,dust);
        m.base=mix(flesh,rgb(149,49,24),.846f*stip);
        m.base=mix(m.base,rgb(183,147,93),.49f*flash);
        m.base*=.755f;
        m.rough=.262f+.087f*salt-.034f*edge;
        m.sheen=.492f+.159f*light+.11f*pearl;
        m.trans=.169f+.266f*edge+.143f*rim;
        n=stipple(n,.027f*(pearl-.5f)+.056f*(salt-.5f)+.047f*lip,.057f*(dust-.5f));
        return;
    }
    if(m.tag==PLATELET){
        float ray=sin01(43.46f*q.y+1.155f*q.x);
        float thorn=ss(.927f,.999f,abs(q.y));
        float spine=gaussian(q.y*13.42f);
        m.base*=.633f+.141f*ray+.231f*spine+.184f*thorn;
        m.trans=.441f-.105f*spine;
        if(q.x>.62f)m.base=mix(m.base,rgb(201,190,153),.162f*ss(.615f,1.f,q.x));
        return;
    }
    if(m.tag==WAND||m.tag==CHITIN||m.tag==SCALE||m.tag==STALK){
        float longitudinal=q.x,strip=sin01(26.38f*longitudinal+q.y*.763f);
        m.base*=.788f+.177f*strip+.083f*noise(longitudinal*22.11f+q.z,2.98f*q.y,613);
    }
}
}
