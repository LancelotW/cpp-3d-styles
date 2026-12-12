#pragma once
#include "atelier.h"
namespace father {

// Signor Bellini, age forty-nine. Sections through the mandible, maxilla,
// orbits and skull, measured in millimetres about the line of his eyes.
// A fourth dimension controls how square each section is at the front.
struct Wax {
    const Frame& f;
    struct Slice {float y,w,z,back,plane;};
    inline static constexpr Slice pattern[]={
        {-118.4f,1.1f,57,54,0},{-117,14,74,33,5},{-114,23,81,17,7},
        {-110,33.8f,84,2,10},{-104,43,85,-18,10},{-96,52.5f,84,-32,13},
        {-86,59,81,-43,17},{-76,62.3f,84,-55,19},{-64,64.8f,85,-70,21},
        {-48,67.8f,84,-83,23},{-34,70.2f,83,-93,24},{-21,73.2f,82.5f,-98,23},
        {-11,74.3f,81,-102,22},{-1,73.9f,80.3f,-104,21},{9,73.7f,81,-105,20},
        {17,74.8f,84,-105.3f,20},{26,76.5f,85,-105,19.5f},{38,77.7f,83,-101.5f,18},
        {51,77.9f,79,-96.1f,16},{64,75.6f,74,-89,14},{77,70.7f,65,-78,11},
        {87,64.5f,53.7f,-67,8},{96,56,41,-55,6},{104,44.4f,28,-41,4},
        {110,29,15,-28,1.5f},{113.5f,15.3f,5,-18,0},{114.7f,1.1f,-5,-8,0}};
    static Slice cut(float y){
        constexpr int n=sizeof(pattern)/sizeof(Slice);int i=0;
        float h=y*1000.f;
        while(i<n-2&&pattern[i+1].y<h)++i;
        auto a=pattern[max(0,i-1)],b=pattern[i],c=pattern[i+1],d=pattern[min(n-1,i+2)];
        const float gap=c.y-b.y,k=clamp((h-b.y)/gap),t=1-k;
        auto hermite=[&](float A,float B,float C,float D){
            return .001f*(t*t*((1+2*k)*B+k*gap*(C-A)/(c.y-a.y))+
                           k*k*((1+2*t)*C-t*gap*(D-B)/(d.y-b.y)));
        };
        return {y,hermite(a.w,b.w,c.w,d.w),hermite(a.z,b.z,c.z,d.z),
            hermite(a.back,b.back,c.back,d.back),hermite(a.plane,b.plane,c.plane,d.plane)};
    }
    static float drift(float y){return .00091f*sinf(28*y-.1f)-.00037f*cosf(55*y);}
    float crease(float x)const{
        float u=(x+.00062f)/.0274f;
        return -.0715f-.00176f*sq(u)+.00051f*u+.00034f*cosf(193*x)
            -.00063f*g(x,-.0003f,.0031f)+.0094f*f.smile*sq(u)*(.91f+.16f*u)
            -.0036f*f.parted+.00191f*f.kiss+.0014f*f.calm*sq(u);
    }
    float nasolabial(float y,float s)const{
        float d=clamp((-y-.043f)/.044f);
        return .0168f+.0174f*d+.0025f*sinf(3.83f*d)+.00164f*s+.0028f*f.smile;
    }
    float relief(float x,float y)const {
        float s=x>0?1.f:-1.f,a=abs(x),e=a-.032f+.00043f*s,z=0;
        float lift=.0046f*f.smile+.0016f*f.calm;
        float ye=y-.00055f*s;
        // Brow shelf, inner socket, thin lower lid, orbital rim.
        z-=.0086f*bell(e/.0218f)*g(ye,-.0017f,.0123f);
        z+=.00485f*bell((e+.003f)/.0247f)*g(ye,.0151f-.033f*e,.0077f);
        z+=.00214f*bell((e-.0007f)/.0215f)*g(ye,-.011f-.13f*e+lift*.32f,.0055f);
        z-=.00221f*bell((e-.001f)/.0217f)*g(ye,-.016f-.158f*e+lift*.32f,.0033f);
        z-=.0057f*g(a,.0648f,.011f)*g(y,.008f,.028f);
        z+=.0011f*g(a,.071f,.010f)*g(y,.024f,.019f);
        // The cheek has a high outside plane. The hollow under it gives way
        // to the masseter and the small plump fold either side of his mouth.
        z+=(.0096f+.0035f*f.smile+.0011f*f.calm)*g(a,.0391f,.0214f)*g(y,-.0272f+lift+.066f*e,.017f);
        z+=.0043f*g(a,.056f,.0114f)*g(y,-.016f+lift,.016f);
        z-=.0048f*g(a,.054f,.0155f)*g(y,-.052f,.0195f);
        z+=.0043f*g(a,.051f,.0148f)*g(y,-.072f,.0187f);
        z+=.0035f*g(a,.032f,.0097f)*g(y,-.062f+lift,.016f);
        z+=.0022f*g(a,.006f,.0046f)*g(y,.027f+.0031f*f.fret,.014f);
        z-=.00073f*g(x,-.001f,.0024f)*g(y,.021f,.011f)*(.41f+f.fret);
        // The nose has a slightly convex dorsal line and a soft bifid tip.
        // Its bridge, wings and small septum grow out of the same skin.
        float ctr=-.00043f+.00123f*sinf(44.3f*y-.14f);
        float width=.0092f+.0033f*g(y,-.039f,.012f)+.0047f*g(y,.014f,.013f);
        float profile=.0101f*g(y,-.008f,.023f)+.0153f*g(y,-.0234f,.0214f)
                     +.0177f*g(y,-.0391f,.0174f)+.0057f*g(y,-.0427f,.0101f);
        profile*=.81f*step(-.0557f,-.0438f,y);
        float rad=(x-ctr)/width;
        z+=profile*bell(rad)*(.993f+.031f*cosf(3.82f*rad));
        z+=.00287f*g(abs(x-ctr),.0033f,.0057f)*g(y,-.040f,.0094f);
        z+=.0122f*g(abs(x+.00107f),.0136f,.00725f)*g(y,-.043f+.00048f*s,.0067f);
        z-=.00255f*g(a,.0189f,.00285f)*g(y,-.045f,.0071f);
        z+=.0047f*g(x,ctr,.0047f)*g(y,-.0508f,.0055f);
        z+=.00184f*g(a,.0041f,.0034f)*g(y,-.057f,.0072f);
        // A lip roll, depression under the vermilion and divided chin.
        float dy=y-crease(x);
        z+=.0044f*g(a,.006f,.021f)*g(dy,.0005f,.0108f);
        z+=.0035f*g(x,0,.022f)*g(dy,.0037f,.0036f);
        z+=.0042f*g(x,0,.0182f)*g(dy,-.0039f-.0047f*f.parted,.0043f);
        z+=.0127f*f.kiss*g(x,-.0007f,.0159f)*g(dy,.0007f,.012f);
        z-=.0022f*g(x,-.00083f,.0217f)*g(dy,-.0119f-.0037f*f.parted,.0044f);
        z-=(.0024f+.0018f*f.smile)*g(a,nasolabial(y,s),.00293f)*g(y,-.061f,.0176f);
        z-=.0017f*g(x,.0012f,.0033f)*g(y,-.102f,.0073f);
        z+=.0021f*g(a,.011f,.011f)*g(y,-.102f,.0094f);
        z-=.0037f*f.parted*g(y,-.103f,.0271f);
        z+=.00027f*sinf(136.1f*x+35.3f*y+.14f)*cosf(31.8f*x-47.5f*y);
        z+=.00014f*sinf(272*x+45*y+.6f)*sinf(159*y-91*x);
        return z;
    }
    float depth(Slice r,float x,float y,float ca)const{
        float plane=r.plane*max(0.f,ca)*(1-ca*ca);
        return lerp(r.back,r.z,.5f+.5f*ca)+plane+relief(x,y)*step(.011f,.47f,ca);
    }
    // On the two short laughs we see the jaw in exact profile. The chin
    // rotates down and back under the ear, carrying the lower lip and
    // the pad beside it. The upper lip remains under his moustache.
    V mandible(V p)const{
        if(f.shot!=AIR||f.t<103.189f||p.y>=-.061f)return p;
        float pull=step(.097f,.932f,f.parted)*step(103.189f,103.502f,f.t);
        float front=step(-.036f,.014f,p.z);
        float chin=step(-.061f,-.093f,p.y);
        float rock=pull*front*chin*.0774f;
        V offset=p-V{0,-.019f,-.021f};
        p.y-=rock*offset.z;
        p.z+=rock*offset.y*.83f;
        return p;
    }
    V polarPoint(float a,float y)const{
        auto r=cut(y);float ca=cosf(a),x=r.w*sinf(a)+drift(y);
        return mandible({x,y,depth(r,x,y,ca)});
    }
    V local(float x,float y)const{
        auto r=cut(y);float sa=clamp((x-drift(y))/r.w,-.9998f,.9998f);
        return mandible({x,y,depth(r,x,y,sqrtf(max(.00001f,1-sa*sa)))});
    }
    V P(float x,float y,float protrude=0)const{return f.head(local(x,y)+Z*protrude);}
    V normal(float x,float y)const{
        return unit(cross(P(x+.00031f,y)-P(x-.00031f,y),P(x,y+.00031f)-P(x,y-.00031f)));
    }
    C pigment(float x,float y,float a)const{
        float d=abs(x),front=step(.05f,.49f,cosf(a));
        V c={202,133,96};
        c=mix(c,V(228,168,125),.71f*g(x,0,.086f)*g(y,.057f,.064f));
        c=mix(c,V(174,105,79),.31f*g(y,-.102f,.033f));
        c=mix(c,V(118,94,83),.302f*step(-.061f,-.103f,y)*front);
        c=mix(c,V(200,93,73),(.59f+.17f*f.exhausted)*g(d,.046f,.022f)*g(y,-.029f,.022f));
        c=mix(c,V(205,100,73),(.59f+.17f*f.exhausted)*g(x,-.002f,.0214f)*g(y,-.041f,.0137f)*front);
        c=mix(c,V(235,167,116),.29f*g(x,-.0006f,.007f)*g(y,-.016f,.024f)*front);
        c=mix(c,V(134,74,58),.59f*g(d,.0314f,.022f)*g(y,.001f,.0112f)*front);
        c=mix(c,V(144,83,69),.46f*g(d,.034f,.018f)*g(y,-.013f,.0075f)*front);
        c=mix(c,V(218,129,94),.48f*g(x,0,.032f)*g(y,-.098f,.013f));
        float grain=sinf(382*x+51*y+2.31f*sinf(55*x+7.9f*y)+1.46f*sinf(49*y));
        c+=V(2.35f,1.8f,1.44f)*grain+V(1.5f,1.6f,1.4f)*cosf(173*y-55*x+.91f*sinf(53*x));
        return c;
    }
};
inline void Maker::visage()const{
    Wax h{f};auto& H=f.head;
    auto theta=[](float u){float a=(2*u-1)*pi;return a-.58f*sinf(a);};
    auto height=[](float v){return lerp(-.1184f,.1147f,v)+.0082f*sinf(v*tau+.51f)*sinf(pi*v);};
    surface(res(167,39),res(133,39),[&](float u,float v){return H(h.polarPoint(theta(u),height(v)));},
        [&](float u,float v,int i,int j){
            float a=theta(u),y=height(v),x=Wax::cut(y).w*sinf(a)+Wax::drift(y);
            return M(h.pigment(x,y,a)*(.989f+.022f*noise(i,j,1083)),SKIN);
        },.042f,true);
    for(int side:{-1,1}){
        const float s=side;
        auto nostril=[&](float u,float v){
            float x=s*(.0057f+.0107f*u)-.00104f;
            float y=-.0488f+.00206f*sinf((.014f+.91f*u)*pi)+.00042f*s+.00088f*u;
            return h.P(x,y+v*.00177f*sqrtf(max(0.f,sinf(pi*u))),.00094f);
        };
        patch(res(16),res(5,2),[&](float u,float v){return nostril(u,2*v-1);},M(80,38,33,VELVET));
        seam([&](float u){return nostril(u,-1.03f);},12,.00042f,honey);
        seam([&](float u){return nostril(u,1.02f);},12,.00043f,sienna);
        auto groove=[&](float u,float dx){
            float y=-.043f-.039f*u+.00151f*f.calm*u;
            return h.P(s*(h.nasolabial(y,s)+dx),y,.00027f);
        };
        seam([&](float u){return groove(.14f+.66f*u,0);},17,.000219f,M(159,89,61,SKIN));
        seam([&](float u){return groove(.25f+.44f*u,.00136f);},13,.000197f,M(230,158,114,SKIN));
        if(lod)for(int k=0;k<4;k++)seam([&](float u){
            float x=s*(.0484f+.015f*u-.0014f*k),y=-.0019f-.0025f*k-.0062f*u+.00376f*u*k;
            y+=f.calm*(.0029f-.00074f*k)*(.57f+.43f*u)+f.smile*.00174f;
            return h.P(x,y,.00032f);
        },11,.00021f,M(164,92,63,SKIN));
        eyes(side);ears(side);
    }
    // Lips are sewn into the moving nasolabial folds. The teeth below
    // are only visible in the tiny initial intake and the open-air cry.
    float gasp=f.terror*f.parted;
    float gap=.00048f+.0068f*f.parted+.00038f*f.kiss+.00215f*gasp;
    auto mouth=[&](float u,float high,float depth){
        float x=(u-.5f)*(.0548f-.0183f*f.kiss+.0051f*f.smile-.0174f*gasp)-.00063f;
        float width=powf(max(0.f,sinf(pi*u)),.655f+.526f*gasp);
        return h.P(x,h.crease(x)+high*width,.00127f+.00077f*width+depth);
    };
    for(int j:{-1,1}){
        surface(res(40),res(7),[&](float u,float v){
            float k=j>0?.00381f+.00062f*cosf(28*u+.1f):.0054f;
            return mouth(u,j*(gap+k*v),.00068f*sinf(pi*v));
        },[&](float u,float v,int i,int k){
            V a=j>0?V(164,86,70):V(190,104,85);
            return M(mix(a,V(203,131,99),.48f*step(.34f,1,v))*(.983f+.033f*noise(i,k)),SKIN);
        },.049f);
    }
    patch(res(37),res(5),[&](float u,float v){return mouth(u,(2*v-1)*(gap+.00011f),0);},M(68,31,28,VELVET),.028f);
    if(f.parted>.18f)surface(res(48),res(4),[&](float u,float v){
        float flash=.0019f*step(.181f,.359f,f.parted)*step(.31f,.89f,f.smile);
        return mouth(.121f+.74f*u,gap-(.00217f*step(.18f,1,f.parted)+flash)*v*(.91f+.091f*cosf(u*12*pi)),.00049f);
    },[](float u,float v,int i,int j){return M(V(211,184,147)*(.92f+.083f*v-.052f*powf(cosf(6*pi*u),12.f)),IVORY);});
    seam([&](float u){return mouth(.239f+.48f*u,-gap-.00344f,.0008f);},21,.00018f,M(216,138,105,SKIN));
    if(lod){
        for(int k=0;k<3;k++){
            float span=.041f-.0052f*k;
            auto trace=[&](float u,float dy){
                float x=span*(2*u-1)+.005f*sinf(k*1.67f);
                float y=.0359f+.0064f*k+.00225f*cosf(45*x+.59f*k)+.00081f*sinf(107*x+.71f*k);
                y+=.0033f*f.brows[x>0]*step(.063f,.028f,y)+.00065f*f.fret;
                return h.P(x,y+dy,.00034f);
            };
            seam([&](float u){return trace(u,0);},26,.000183f,M(182,117,84,SKIN));
            seam([&](float u){return trace(.21f+.63f*u,-.00087f);},24,.000144f,M(232,164,120,SKIN));
        }
        Random rng(1979);
        for(int i=0;i<trim(326);i++){
            float x=rng(-.071f,.068f),y=rng(-.107f,.063f);
            if(abs(y)<.012f||abs(x)<.018f||abs(x)>=.901f*Wax::cut(y).w)continue;
            float n=rng(.00046f,.0027f);
            V a=h.P(x,y,.00031f),b=h.P(x+n*.18f,y+n,.00031f);
            line(a,b,rng(.00009f,.00018f),fade(M(148,83,56,SKIN),M(234,165,118,SKIN),rng(.2f,.95f)));
        }
        for(int i=0;i<trim(113);i++){
            float x=(i%2?-1.f:1.f)*rng(.027f,.061f),y=rng(-.046f,-.022f);
            V a=h.P(x,y,.00042f),b=H.x*rng(.00031f,.00085f),c=H.y*rng(.00028f,.00071f);
            tri(a-c,a+b+c,a-b*.41f,fade(sienna,rouge,rng(.14f,.79f)));
        }
        stud(h.P(-.0511f,-.0374f,.00052f),H.x,H.y,{.00126f,.00116f,.00065f},M(118,66,47,SKIN),9,5);
        // A trace of this morning's shave where the light turns under the jaw.
        if(lod>=2)for(int k=0;k<trim(310);k++){
            float x=rng(-.058f,.058f),y=rng(-.113f,-.061f);
            if(abs(x)<.034f&&y>-.084f)continue;
            if(abs(x)>.955f*Wax::cut(y).w)continue;
            V a=h.P(x,y,.00028f),d=H.orient({rng(-.00031f,.00021f),rng(-.00087f,-.00024f),rng(.00011f,.00044f)});
            line(a,a+d,rng(.00011f,.00018f),fade(M(108,77,66,SKIN),M(179,108,85,SKIN),rng(.21f,.82f)));
        }
    }
    moustache();if(f.sweat>.001f)sweat();
}
} // namespace father
