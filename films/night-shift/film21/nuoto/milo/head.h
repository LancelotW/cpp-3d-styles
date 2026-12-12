#pragma once
#include "maker.h"

namespace milo {
// Coordinates on the face pattern are millimetres, from the centre of
// the bathing cap. The mould for the older two has a narrower jaw and a
// slightly higher bridge. The ears and hair use this same datum.
struct Bust {
    const Maker& w;
    const Pose&p;
    const Acting&a;
    const Basis&q;
    int who;
    float xk,yk,zk,older;
    explicit Bust(const Maker&w):w(w),p(w.p),a(p.act),q(p.head),who(p.who),
        xk(p.m().cap.x*.01f),yk(p.m().cap.y/121.f),zk(p.m().cap.z/109.f),older(who==2?0:who==1?.59f:1.f){}
    struct Station {float y,w,f,b;};
    inline static constexpr Station profile[]={
        {-119,2.03f,47,42},{-117.6f,15.4f,59.3f,24.6f},{-114.68f,28.9f,67.4f,7.1f},
        {-109.3f,42.5f,73.31f,-13.9f},{-103,52.7f,74.72f,-29.9f},{-94,64.6f,75.04f,-43.7f},
        {-83,73.9f,79.46f,-52.1f},{-74,79.2f,83.35f,-58.8f},{-63,84.1f,86.2f,-68.7f},
        {-51,87.1f,87.82f,-79.9f},{-34,91.6f,87.61f,-91.8f},{-22,92.84f,86.7f,-96.9f},
        {-8,92.9f,87.74f,-99.9f},{8,93.7f,90.1f,-101.4f},{24,93.61f,92.67f,-99.8f},
        {41,90.9f,92.3f,-92.9f},{57,84.8f,87.6f,-86.2f},{73,73.4f,75.6f,-75.0f},
        {87,60.1f,61.2f,-61.5f},{100,42,43,-44},{109,21,20,-24},{112,2,1,-4}};
    Station section(float y)const{
        constexpr int n=int(sizeof(profile)/sizeof(Station));
        int k=0;while(k<n-2&&profile[k+1].y<y)++k;
        auto&l=profile[max(0,k-1)],&b=profile[k],&c=profile[k+1],&d=profile[min(k+2,n-1)];
        float dx=c.y-b.y,t=sat((y-b.y)/dx);
        auto interp=[&](float Station::* ptr){
            return herm(b.*ptr,c.*ptr,(c.*ptr-l.*ptr)*dx/(c.y-l.y),(d.*ptr-b.*ptr)*dx/(d.y-b.y),t);
        };
        float narrow=1-.066f*older*gauss(y,-84,36);
        return {y,interp(&Station::w)*narrow,interp(&Station::f),interp(&Station::b)};
    }
    float asym(float y)const{return .88f*sinf(y*.038f-.14f)-.36f*gauss(y,-87,23);}
    float halfMouth()const{
        return 26.36f+1.57f*older+4.03f*a.smile-3.38f*a.purse+4.86f*a.laugh-3.17f*a.bite;
    }
    // Shape of the oral fissure. On a laugh the top lip shortens and the
    // bottom one follows the rotating jaw. Do not scale the whole face.
    float lips(float x)const{
        float u=std::clamp(x/halfMouth(),-1.16f,1.16f);
        float side=u<0?-1.f:1.f;
        float smile=6.71f*a.smile+4.86f*a.laugh+1.64f*a.grinSide*side;
        float frown=1.67f*a.worry+1.12f*a.tension;
        float arc=sq(u)*(smile-frown-.73f-.82f*a.purse+.69f*a.relief);
        float bow=-.79f*gauss(x,-1.08f,3.56f)+.48f*gauss(abs(x),6.87f,4.8f);
        return -71.96f+u*(.78f-.29f*a.worry)+arc+bow*(1-.58f*a.laugh)
              +1.16f*a.purse+.46f*a.bite-.79f*a.part-1.83f*a.laugh-2.12f*a.jaw
              +.91f*a.swallow*gauss(x,-4,17)+.86f*a.relief*gauss(x,22,9.2f)
              +.86f*a.quiver*gauss(x,.7f,17.2f);
    }
    float opening(float x)const{
        float r=x/halfMouth(),f=powf(sat(1-r*r),.684f);
        float part=.49f+3.71f*a.part+3.45f*a.jaw+7.8f*a.laugh;
        return f*part*(1-.71f*a.bite);
    }
    float carve(float x,float y,bool dental=true)const{
        const float d=abs(x),side=x>0?1.f:-1.f;
        float socket=d-36.95f+.55f*side,cy=-13.4f+.54f*side+.94f*older;
        float cheek=.74f*a.smile+.93f*a.laugh+.43f*a.squint;
        float z=-6.86f*bell(socket/19.39f)*gauss(y,cy,13.91f);
        z+=3.98f*bell((socket+2.1f)/27.f)*gauss(y,cy+16.33f+.057f*socket,10.1f);
        z+=1.91f*gauss(d,13,14)*gauss(y,11,21);
        z-=4.6f*gauss(d,76,14.2f)*gauss(y,2.7f,24.2f);
        // Zygoma and lower orbital rim. The small hollow under the cheek
        // travels out as the fleshy mass rises during a smile.
        z+=(6.12f+1.12f*cheek)*gauss(d,49.38f,27.6f)*gauss(y,-38.f+4.83f*cheek-.08f*socket,21.83f);
        z+=2.42f*gauss(d,64,18)*gauss(y,-36,13);
        z+=3.86f*gauss(d,54,24)*gauss(y,-59.2f,24.4f);
        z-=.626f*gauss(d,37.9f,18.9f)*gauss(y,-28.62f+2.12f*cheek-.087f*socket,5.39f);
        z-=(1.16f+2.87f*older)*gauss(d,63,16)*gauss(y,-76.2f,22);
        z-=(1.58f+1.7f*cheek)*gauss(d,34.f+3.51f*cheek,9.82f)*gauss(y,-73+4*cheek,9);
        z+=1.16f*gauss(d,12,16)*gauss(y,-102,9);
        z-=.71f*gauss(x,-.84f,4.87f)*gauss(y,-98,8.74f);
        z+=a.relief*(.86f*gauss(d,48,21)*gauss(y,-30.5f,12.8f)-.5f*gauss(x,0,31)*gauss(y,-96,16));
        // At the root, bridge and turned tip, use three different
        // sections of the nose. The wings flare as breath is held.
        float ridge=score(y,{{-55,0},{-51,2.08f,1.17f},{-48.1f,7.41f,2.54f},
           {-43.2f,16.8f,1.15f},{-39.2f,19.68f+2.26f*older},{-34.2f,18.f+2.41f*older,-.78f},
           {-24.f,10.77f+2.93f*older,-.41f},{-13.1f,8.18f+1.63f*older,-.13f},
           {-4.f,7.24f,-.22f},{11.f,3.21f,-.24f},{28.f,0}});
        float x0=-.86f+.73f*sinf(.056f*y+1.68f)+.21f*a.swallow;
        float width=9.85f+3.66f*gauss(y,-39,8.7f)+5.2f*gauss(y,8,24);
        z+=ridge*bell((x-x0)/width);
        float wing=13.33f+.64f*a.breath+.81f*a.nostril+.61f*a.inhale-2.71f*a.pinched;
        z+=8.18f*gauss(abs(x+.84f),wing,6.78f)*gauss(y,-44.17f,6.27f);
        z-=1.54f*gauss(d,20.84f,3.93f)*gauss(y,-46.4f,6.1f);
        z-=(1.9f+.68f*a.nostril)*gauss(abs(x+.78f),wing-1.9f,3.98f)*gauss(y,-48.22f+.28f*side,2.36f);
        z+=2.2f*gauss(abs(x+.15f),4.28f,3.84f)*gauss(y,-57.2f,7.2f);
        z-=.95f*gauss(d,.78f,1.9f)*gauss(y,-58.f,5.79f);
        z-=(1.7f+2.43f*cheek)*gauss(d,20.6f-(.51f+.28f*cheek)*(y+50),4.29f)*gauss(y,-58,14);
        float gap=opening(x),l=y-lips(x);
        float extent=gauss(x,-.85f,halfMouth()*.84f);
        z+=(3.34f+2.08f*a.purse)*gauss(l,gap+2.28f,5.07f)*extent;
        z+=(4.66f+2.11f*a.purse)*gauss(l,-gap-2.91f,5.12f)*gauss(x,.84f,halfMouth()*.76f);
        z-=2.51f*gauss(l,-gap-9.87f,4.9f)*gauss(x,-1.3f,21.02f);
        z-=1.82f*gauss(x,halfMouth()*side,4.62f)*gauss(l,0,4.85f);
        if(dental&&gap>.15f)z-=(4.7f+5.4f*step(1,8,gap))*step(gap+1.f,gap-1.62f,abs(l))*step(0,1.5f,gap);
        z+=.142f*sinf(.104f*x+.013f*y)*cosf(.071f*y-.016f*x+.41f);
        z+=.109f*sinf(.149f*x+.07f*y)*sinf(.202f*y+.073f*x);
        return z;
    }
    float plane(float c,float y,Station h)const{
        float breadth=.121f*gauss(y,-21,39)+.097f*gauss(y,-79,24);
        float r=.5f*(1+c)+max(0.f,c)*(1-c*c)*breadth*.54f;
        return blend(h.b,h.f,r);
    }
    float front(float x,float y,bool dental=true)const{
        auto h=section(y);float sa=std::clamp((x-asym(y))/h.w,-.99998f,.99998f);
        float c=sqrtf(max(0.f,1-sa*sa));
        return plane(c,y,h)+step(.03f,.57f,c)*carve(x,y,dental);
    }
    V pos(float x,float y,float z)const{
        float swing=step(-65,-105,y)*step(-56,29,z);
        float part=.9f*a.relief+1.42f*a.part+5.64f*a.jaw+5.17f*a.laugh-.83f*a.quiver;
        y-=part*swing;
        z-=(.39f*part+1.39f*a.bite)*swing;
        return q(x*xk,y*yk,z*zk);
    }
    V S(float x,float y,float z=0)const{return pos(x,y,front(x,y)+z);}
    V contour(float a,float y)const{
        auto h=section(y);float x=h.w*sinf(a)+asym(y),c=cosf(a);
        float z=plane(c,y,h);
        if(c>.03f)z+=step(.03f,.57f,c)*carve(x,y);
        // Seat the tragus in its own hollow. Without a recess here a
        // little disc of the temple rises through the conchal bowl.
        float seat=gauss(y,-23.3f,12.8f)*gauss(z,6.18f,10.52f);
        x-=copysignf(2.46f*seat*step(81,91,abs(x)),x);
        return pos(x,y,z);
    }
    C dye(float x,float y,float c)const{
        float d=abs(x),v=step(-.25f,.37f,c),cheek=a.smile*.6f+.9f*a.laugh;
        C b=w.skin.rgb;
        b=mix(b,C{244,193,158},.38f*gauss(y,29,72)*gauss(x,-7,74)*v);
        b=mix(b,C{172,99,72},.19f*step(-82,-117,y));
        b=mix(b,C{214,99,77},(.46f+.16f*cheek+.07f*a.sweat)*gauss(d,52,27)*gauss(y,-43.f+3.f*cheek,19.2f)*v);
        b=mix(b,C{226,185,146},.16f*a.tension*gauss(x,-1,48)*gauss(y,-65.f,22)*v);
        b=mix(b,C{220,123,94},.42f*gauss(x,-.03f,17.3f)*gauss(y,-42.4f,13)*v);
        b=mix(b,C{241,187,144},.36f*gauss(x,-.75f,7.86f)*gauss(y,-22,19)*v);
        b=mix(b,C{140,90,77},.306f*gauss(d,37.2f,24.9f)*gauss(y,-11.9f,15.89f)*v);
        b=mix(b,C{175,112,91},.26f*gauss(d,36.7f,20.7f)*gauss(y,-26.6f,5.7f)*v);
        b=mix(b,C{157,86,63},.25f*gauss(x,-1.2f,25)*gauss(y,-52,5)*v);
        b=mix(b,C{166,90,74},.28f*gauss(d,halfMouth(),10.4f)*gauss(y,-72+3.2f*cheek,9)*v);
        b=mix(b,C{159,93,71},.21f*gauss(x,0,16)*gauss(y,-85,6)*v);
        b=mix(b,C{233,170,128},.34f*gauss(x,-4,41)*gauss(y,-99,16)*v);
        b=mix(b,C{211,119,87},.19f*gauss(x,6,19)*gauss(y,-105.5f,8.6f)*v);
        float grain=cosf(.219f*x+.035f*y+2.8f*sinf(.084f*x+.007f*y)+2.31f*cosf(.018f*y));
        float cross=cosf(.177f*y+.037f*x+.562f*sinf(.097f*x));
        return b+C{1.61f,1.36f,1.31f}*grain+C{1.14f,1.22f,1.14f}*cross;
    }
};
inline void speech(const Bust&b);
inline void salt(const Bust&b);
inline void Maker::head()const{
    Bust s(*this);auto&b=face;const auto&a=p.act;
    auto angle=[](float u){float w=(2*u-1)*pi;return w-.637f*sinf(w);};
    auto level=[](float v){return -119+231*v-17.52f*sinf(pi*v);};
    b.grid(b.n(211,44),b.n(149,33),[&](float u,float v){return s.contour(angle(u),level(v));},
        [&](float u,float v,int i,int j){
            float r=angle(u),y=level(v),x=s.section(y).w*sinf(r)+s.asym(y);
            return M{s.dye(x,y,cosf(r))*tintCut(i,j,628,.012f),skin.kind};
        },.046f,true,true);
    for(int i=0;i<2;i++){eye(i);ear(i);}
    speech(s);salt(s);
    capAndHair();
}
} // namespace milo
#include "speech.h"
#include "salt.h"
