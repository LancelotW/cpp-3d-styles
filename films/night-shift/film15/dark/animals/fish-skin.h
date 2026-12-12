#pragma once
#include "fish-sails.h"
namespace animals::trawl {
inline void eyeLight(const Hit&hit,Mat&m,V&n){
    V uv=hit.uv;
    float x=uv.x-.103f*uv.z,y=uv.y+.024f*uv.z;
    float r=hypotf(x,y),th=atan2f(y,x);
    float iris=noise(uv.x*8,uv.y*8,215);
    float spokes=noise(th*20.f,1.6f*r,365)-.5f;
    float pupil=ss(.632f,.709f,r+.03f*spokes);
    float blind=ss(.744f,.924f,r+.015f*spokes);
    V dark=mix(rgb(10,11,9),rgb(22,34,32),.41f+.347f*uv.z+.12f*iris);
    V tape=m.base*(.483f+.472f*spokes+.274f*iris);
    float silver=gaussian((r-.668f)*22.f);
    V top=mix(tape,rgb(100,106,91)*(.696f+.492f*iris),.299f*silver);
    float down=ss(.701f,-.321f,y);
    top*=.566f+.459f*down;
    m.base=mix(mix(dark,top,pupil),m.base*.209f,blind);
    m.sheen=.997f-.369f*blind-.24f*pupil;
    m.rough=.107f+.134f*pupil+.15f*blind;
    n=un(mix(n,hit.view,.054f*(1.f-pupil)));
}
inline void shade(const Hit&hit,Mat&m,V&n){
    if(m.tag==IRIS){eyeLight(hit,m,n);return;}
    if(m.tag==BROW||m.tag==BONE||m.tag==THROAT){
        float salt=noise(35.61f*hit.uv.x,hit.uv.y*2+hit.uv.z*2.11f,449);
        m.base*=.714f+.372f*salt;
        n=stipple(n,.112f*(salt-.5f),.083f*(salt-.5f));
        return;
    }
    if(m.tag==SAIL||m.tag==FAN){
        float y=hit.uv.y,x=hit.uv.x;
        float beam=cosf(TAU*(x+.071f*sinf(8.691f*y+x*1.62f)));
        float edge=ss(.764f,1.f,y),trim=ss(.926f,.997f,y);
        float cells=noise(x*1.746f,y*9.53f,359);
        float fibre=attenuation(m.tag==SAIL?414.f:348.f,hit.pixel);
        m.base*=.579f+.449f*cells+.174f*beam*fibre+.171f*edge-.44f*trim;
        m.base=mix(m.base,rgb(69,32,18),.192f*ss(.61f,.852f,cells)*ss(.71f,.112f,y));
        m.trans=.316f+.234f*y-.078f*beam*fibre;
        m.rough=.286f+.133f*cells;
        n=stipple(n,.147f*fibre*sinf(TAU*x),.085f*(cells-.5f));
        return;
    }
    bool rat=m.tag==ARMOUR;V q=hit.uv;
    float x=q.x,y=clip(q.y,-1,1),side=q.z;
    float seed=m.base.x*20.073f+43.43f*m.base.y;
    float az=atan2f(y,abs(side)+1e-5f);
    float warp=fb(x*8.65f+seed,az*1.489f+side*.311f,19);
    float freckle=fb(83.24f*x+seed,az*6.891f+side*1.397f,279);
    float grain=noise(217.15f*x+seed+.58f*side,az*11.94f,442);
    float bloom=fb(24.71f*x-az*.237f+warp*.621f,3.798f*az+.527f*side,943);
    V pale=rat?rgb(163,152,136):rgb(192,160,119);
    float dew=ss(-.121f,-.911f,y+.157f*(warp-.5f))*(1-.212f*ss(.354f,.754f,x));
    V flank=mix(m.base,pale,dew*.584f);
    float mantle=.488f+.558f*ss(.977f,-.492f,y);
    float shot=fb(x*159.17f+1.661f*seed,az*14.7f+side*2.13f,914);
    float pebble=noise(387.6f*x+seed,az*19.29f,479);
    float rough=attenuation(495.f,hit.pixel);
    float cloud=fb(18.7f*x+seed*1.316f,3.7f*az+side*1.19f,415);
    mantle*=1.f-.322f*ss(.604f,.799f,shot)+.293f*ss(.282f,.123f,shot);
    mantle*=.912f+.34f*(cloud-.5f)+.29f*(pebble-.5f)*rough;
    float glint=.396f;
    float bumpX=0,bumpY=0;
    if(rat){
        // Short, overlapping rows of keeled scales end at the cranium.
        float body=ss(.086f,.185f,x);
        float scaled=body*attenuation(222.f,hit.pixel);
        float cellY=az*(7.52f-3.37f*ss(.391f,.812f,x))+.577f*warp+.12f*side;
        int j=int(floorf(cellY));
        float lat=fr(cellY)-.5f;
        float cellX=x*133.47f+sq(lat)*.82f+float(j%2)*.5f+.293f*warp+.165f*shot;
        float ridge=atan2f(sinf(TAU*cellX),cosf(TAU*cellX));
        float face=gaussian((ridge-.756f)*1.4f);
        float groove=gaussian(ridge*1.7f);
        mantle*=.967f+.369f*(bloom-.5f)+.292f*(grain-.5f)+.411f*(freckle-.5f)+.274f*(warp-.5f);
        mantle*=1.f-.274f*ss(.57f,.779f,bloom*.66f+warp*.551f)*ss(-.725f,-.044f,y);
        flank=mix(flank,rgb(58,42,29),.156f*ss(.541f,.679f,cloud));
        mantle*=1.f+scaled*(.197f*face-.171f*groove+.3f*(h(int(cellX),j,631)-.5f));
        bumpX+=scaled*(groove*.183f-face*.111f);
        bumpY+=lat*scaled*.158f;
        glint+=.086f*scaled*face+.095f*warp;
        float stroke=az-.168f-.077f*gaussian((x-.29f)*5.899f)+.036f*sinf(21.65f*x);
        flank=mix(flank,pale,.32f*gaussian(stroke*29.18f)*ss(.167f,.228f,x));
        mantle*=1.f-.149f*gaussian((stroke-.048f)*30.f)*body;
        mantle*=1-.147f*gaussian((az-.62f)*4.6f)*body;
    }else{
        // Ragged saddles fuse into long translucent amber bars where they
        // reach the belly. Short strokes survive on the lower face.
        float band=sin01(62.91f*x+seed+1.58f*warp+1.875f*az+.842f*freckle);
        float stain=ss(.534f,.861f,.593f*band+.507f*bloom+.324f*(warp-.5f)+.268f*(freckle-.5f));
        float bloomEdge=gaussian((stain-.49f)*4.759f);
        float dark=ss(-.781f,.062f,y+.451f*(bloom-.46f));
        mantle*=1.017f+.384f*(warp-.5f)+.431f*(bloom-.5f)+.411f*(freckle-.5f)+.245f*(grain-.5f);
        mantle*=1.f-.503f*stain*dark+.124f*bloomEdge*dark;
        float seam=(az-.176f+.216f*ss(.196f,.51f,x)-.037f*sinf(32.763f*x));
        mantle*=1.f+.177f*gaussian(seam*19.7f)*ss(.123f,.235f,x);
        flank=mix(flank,pale,.191f*ss(.655f,.764f,freckle)*ss(-.841f,-.076f,y));
        glint+=.083f*grain+.111f*warp;
    }
    // Markings carried over the maxilla and the folded operculum.
    float cheek=x-(rat?.171f:.144f)-.013f+.058f*sq(y+.115f)-.0065f*(y+.115f);
    float flap=arc(y,-.918f,-.784f,.625f,.799f);
    mantle*=1.f+flap*(.077f*gaussian((cheek+.0091f)*175.f)-.384f*gaussian(cheek*299.f));
    if(x<.19f){
        float ahead=ss(rat?.19f:.155f,.011f,x);
        float ex=rat?.079f:.0537f,er=rat?.0245f:.0138f;
        float b=rat?.375f:.623f;
        float orbit=hypotf((x-ex)/er,(az-b)*(rat?1.836f:2.637f));
        float eyelid=ss(1.69f,.955f,orbit+.227f*(cloud-.5f));
        float groove=(az-(rat?.328f:.532f)+1.818f*(x-ex)+.077f*warp+.026f*freckle);
        float isthmus=gaussian(groove*9.67f)*ss(ex+.068f,ex-.033f,x);
        float fold=gaussian((cheek+.0194f+.0069f*bloom)*218.f)*flap;
        mantle*=1-.49f*eyelid-.267f*isthmus-.198f*fold;
        mantle*=1+.503f*(shot-.5f)*ss(-1.23f,-.346f,az);
        mantle*=1-.408f*ss(.641f,.825f,grain)*(1-dew)*ss(.13f,.053f,x);
        flank=mix(flank,rgb(86,54,40),.268f*flap*ss(.568f,.67f,bloom));
        float scallop=sin01(879.42f*x+3.315f*freckle+az*6.361f);
        float streak=ss(.662f,1.f,scallop)*ss(.134f,.091f,x)*gaussian((az+.658f)*8.573f);
        mantle*=1-.516f*streak;
        bumpY+=.151f*fold-.072f*isthmus;
        float jaw=sin01(62.24f*x+.882f*az+.31f*seed);
        mantle*=1.f+ahead*(.211f*(grain-.5f)+.232f*(jaw-.5f))*(1-dew);
    }
    m.base=flank*max(.054f,mantle);
    m.rough=.31f+.119f*grain+.14f*(bloom-.5f);
    m.sheen=glint+.101f*(freckle-.5f);
    m.trans=.017f+.072f*ss(.612f,.943f,x);
    n=stipple(n,bumpX+.108f*rough*(pebble-.5f)+.122f*(grain-.5f)+.066f*(bloom-.5f),bumpY+.152f*(freckle-.5f)+.058f*(grain-.5f));
}
inline void paint(Scene&s,const Swimmer&f){
    float L=f.L;
    V p=f.axis(.436f).p;
    if(!s.visible(p,.752f*L)&&len(p-s.cam.p)>s.cam.focus*1.844f+1.63f*L)return;
    float px=detail(s,p)*L;
    if(px<3.f)return;
    Resolution d(s.visible(p,.682f*L)?px:min(px,42.f));
    s.velocity=f.velocity(.14f);
    carcass(s,f,d);
    if(px>12)mask(s,f,d);
    flag(s,f,d);
    for(int j:{-1,1}){
        drape(s,f,d,j);
        if(px>22)oar(s,f,d,j);
    }
    s.velocity=0;
}
template<class Path>inline void drift(Scene&s,Kind kind,int id,float L,float tempo,Path path){
    V p=path(s.s);
    if(!s.visible(p,1.37f*L)&&len(p-s.cam.p)>s.cam.focus*1.871f+2.82f*L)return;
    Swimmer f(kind,id,L,s.s,tempo,path);
    paint(s,f);
}
template<size_t N>inline V track(const dark::Mark(&keys)[N],float s){
    if(s<keys[0].s)return keys[0].p+(keys[1].p-keys[0].p)*((s-keys[0].s)/(keys[1].s-keys[0].s));
    if(s>keys[N-1].s)return keys[N-1].p+(keys[N-1].p-keys[N-2].p)*((s-keys[N-1].s)/(keys[N-1].s-keys[N-2].s));
    return dark::track(keys,s);
}
template<size_t N>inline void swim(Scene&s,Kind kind,int id,float L,float tempo,const dark::Mark(&keys)[N]){
    drift(s,kind,id,L,tempo,[&](float t){return trawl::track(keys,t);});
}
}
