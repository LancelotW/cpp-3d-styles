#pragma once
#include "shark-skin.h"
namespace animals::cow {
inline V flank(float x,float y,int side,float outward=0){
    Band k=profile(x);float r=y>=0?k.rise:k.fall;
    float co=clip(y/(r*1.064f),-.99f,.99f);
    for(int i=0;i<3;i++){
        float theta=acosf(co);
        float q=shaft(x,side>0?theta:TAU-theta).y;
        co=clip(co+(y-q)/(r*1.085f),-.998f,.998f);
    }
    float theta=acosf(co);
    return shaft(x,side>0?theta:TAU-theta)+Z*(outward*side);
}
// The eye is a dark, oblique lens behind the skin. The upper margin
// partly covers the iris and throws its own shadow down over the glass.
inline void eyeCup(Scene&s,const Spine&b,int side,int lod){
    int n=lod>=3?66:lod==2?42:lod?28:17;
    float glance=ss(74.131f,74.738f,b.s)*ss(76.17f,75.375f,b.s);
    float gaze=-.062f-.022f*sinf(b.s*1.827f)-.087f*glance;
    float down=-.024f-.061f*ss(75.495f,77.71f,b.s)+.014f*sinf(b.s*.923f);
    auto lens=[&](float x,float y){
        float dx=x*.03744f,dy=y*.02949f-.00444f*x;
        float z=.1899f+.263f*dx-.438f*dy+.02323f*sqrtf(sat(1-x*x-y*y));
        return V(.216f+dx,.04f+dy,side*z);
    };
    Mat glass(rgb(68,103,95),.991f,IRIS,.093f);
    net(s,lod>1?19:10,n,glass,[&](float u,float v){
        float phi=TAU*v,r=sinf(PI*.5f*u),x=cosf(phi)*r,y=sinf(phi)*r;
        V q=lens(x,y);
        return Point{b.put(q),V(x-gaze,y-down,r)};
    });
    // A thin, irregular lip at the bottom and a fleshy asymmetrical hood
    // above. Both use the skin's material space all the way out to the brow.
    Mat lid(b.who?rgb(104,98,89):rgb(102,102,95),.366f,HIDE,.418f);
    net(s,lod>1?19:12,n,lid,[&](float u,float v){
        float phi=TAU*v,x=cosf(phi),y=sinf(phi),top=ss(-.51f,.714f,y);
        float rim=aperture(x,y)+.007f*sinf(9*phi+.6f)+.0047f*sinf(18*phi+.9f);
        float ext=1.577f+.211f*top+.46f*ss(.61f,.981f,x);
        float a=mix(rim,ext,u*(.544f+.456f*u));
        V q=lens(x*a,y*a);
        V p=flank(q.x,q.y,side);
        V anchor=lens(x*rim,y*rim);
        float z0=side*anchor.z-.0013f;
        float doming=(.00428f+.00339f*top)*ss(.021f,.163f,u)*ss(.56f,.24f,u);
        float crease=-.0017f*gaussian((u-.412f-.036f*x)*15.f)*(.41f+.727f*top);
        float z=mix(z0,side*p.z,ss(.116f,.797f,u))+doming+crease;
        z+=.00057f*sinf(15*phi+u*7.9f)*ss(.78f,.187f,u)-.0011f*ss(.73f,.934f,u);
        q.z=side*z;
        return b.bind(q);
    });
    if(lod<1)return;
    // Vestigial spiracle behind the eye. A tiny fleshy hood folds over it.
    Mat well(rgb(44,38,35),.361f,NOSE,.455f);
    auto pore=[&](float u,float v,float off){
        float x=.3394f+.0107f*u*cosf(v);
        float y=.0478f+.00352f*u*sinf(v)-.219f*(x-.3394f);
        return flank(x,y,side,off);
    };
    net(s,5,19,well,[&](float u,float v){
        return b.bind(pore(u,TAU*v,.00083f+.00067f*u));
    });
    thread(s,17,6,Mat(rgb(104,97,78),.39f,0,.5f),[&](float u){
        return b.put(pore(1.f,mix(.06f,PI+.3f,u),.00135f));
    },[&](float u){return (.00016f+.00168f*sinf(u*PI))*b.scale;});
}
inline void smell(Scene&s,const Spine&b,int side,int lod){
    float c=PI-side*.804f;
    auto pore=[&](float a,float d,float r){
        float x=.0834f+.0118f*a+.0016f*d;
        float theta=c-side*(.1327f*d+.079f*a+.0228f*d*d);
        return b.bind(shaft(x,theta,r));
    };
    Mat inner(rgb(41,36,36),.27f,NOSE,.546f);
    net(s,5,lod>1?28:16,inner,[&](float u,float v){
        float a=cosf(TAU*v),d=sinf(TAU*v);
        return pore(u*a,u*d,.00078f+.0021f*u*u);
    });
    auto wing=[&](float u,float v){
        float a=cosf(TAU*v),d=sinf(TAU*v),rad=.92f+.801f*u;
        float r=.0016f+.00237f*gaussian(7.f*(u-.248f))*(1-.56f*a);
        r=r*ss(.93f,.36f,u)-.001f*ss(.82f,1.f,u);
        return pore(rad*a,rad*d,r);
    };
    net(s,9,lod>1?28:16,Mat(rgb(116,114,103),.39f,HIDE,.382f),wing);
    net(s,12,8,Mat(rgb(110,111,101),.462f,HIDE,.417f),[&](float u,float v){
        float a=-1.247f+1.62f*u,d=(2*v-1)*.872f*(1-.693f*u)-.267f*u+.097f*(u-v);
        float rise=.00355f+.0013f*sinf(PI*u)-.0023f*sq(2*v-1);
        return pore(a,d,rise);
    },false);
}
inline void dentition(Scene&s,const Spine&b,int lod){
    if(lod<2)return;
    // Lower comb plates, one median and six to each side. The small cusps
    // are largely buried. Only the row standing at the lip can show.
    for(int arch=0;arch<2;arch++){
        const bool bottom=!arch;
        int count=bottom?13:19;
        for(int i=0;i<count;i++){
            float a=(2.f*i+1-count)/count,span=(bottom?.955f:1.014f)/count;
            float center=PI+(bottom?.955f:1.014f)*a;
            if(abs(a)>.78f&&b.gape<.017f)continue;
            int n=bottom?5:1;
            auto one=[&](float u,float h,float t){
                float theta=center+span*u*(a<0?-1:1);
                V p=rim(b,theta,bottom);
                float curve=(bottom?.0019f:.00256f)+.0053f*t;
                p+=V(curve+.0014f*h,(bottom?1.f:-1.f)*h-.0023f*(bottom?1.f:-1.f),-curve*sinf(theta));
                return b.put(p);
            };
            float height=(bottom?.00921f:.00973f)*(.691f+.322f*ss(.89f,.18f,abs(a)))*(.662f+.481f*h(i,n,7));
            Mat tooth(rgb(146,134,110)*(.71f+.32f*h(9,i,8)),.35f,BONE,.412f);
            for(int j=0;j<n;j++){
                float l=-.952f+1.92f*j/n,r=-.952f+1.92f*(j+1)/n;
                float f=bottom?mix(1.f,.374f,j/float(n)):1.f;
                V a0=one(l,0,0),a1=one(r,0,0),a2=one(l,.00036f,1),a3=one(r,.00036f,1);
                V tip=one(mix(l,r,bottom?.927f:.853f),height*f,.251f);
                s.tri(a0,a1,tip,tooth);s.tri(a2,a0,tip,tooth);s.tri(a1,a3,tip,tooth);
                s.tri(a2,tip,a3,tooth);
            }
        }
    }
}
inline void face(Scene&s,const Spine&b,int lod){
    for(int side:{-1,1}){
        eyeCup(s,b,side,lod);
        if(lod>=1)smell(s,b,side,lod);
    }
    for(int lower=0;lower<2;lower++){
        int count=lod==3?64:lod==2?49:lod==1?30:21;
        Mat lip(lower?rgb(126,122,107):rgb(111,103,84),.426f,SEAM,.414f);
        thread(s,count,lod>=2?9:6,lip,[&](float u){
            float angle=PI+(u-.5f)*2.33f;
            auto p=rim(b,angle,lower,.0006f+.00054f*sinf(17.f*angle));
            p.y+=lower?.00068f:-.00034f;
            return b.put(p);
        },[&](float u){
            float rim=ss(0,.078f,u)*ss(1,.922f,u);
            return b.scale*rim*(lower?.00336f:.00245f)*(.91f+.22f*sinf(5.13f*u+.308f)+.094f*sinf(52.f*u+lower));
        });
    }
    dentition(s,b,lod);
}

// Minute caligid passengers on the gill covers. A shield, a narrower
// abdomen and paired egg strings displaced aft by the local wake.
inline void passengers(Scene&s,const Spine&b,int lod){
    if(b.who)return;
    constexpr float station[2][6]={{-.39f,.645f,.157f,-.472f,.364f,-.217f},
                                    {.278f,-.73f,.424f,.097f,.193f,-.311f}};
    for(int side:{-1,1})for(int j=0;j<6;j++){
        if((side<0&&(j==3||j==5))||(side>0&&(j==1||j==4)))continue;
        float f=station[side>0][j];
        float angle=1.605f+.017f*j+(.921f-.06f*j)*f;
        float theta=side<0?TAU-angle:angle;
        Slit aperture(b,j,theta);
        float x=aperture.x1-.0074f;
        float r=aperture.r1*.891f+.00072f;
        V point=b.put(shaft(x,theta,r,chin(b,theta,x)));
        if(!s.visible(point,.021f)||detail(s,point)<252.f)continue;
        Axes local=b.get(x);
        V a=un(local.a+local.b*(.17f*sinf(j*4.81f+.072f)));
        V out=un(local.b*(cosf(theta)*1.34f)+local.c*sinf(theta));
        V perp=un(cross(a,out));
        float k=.906f+.283f*h(786,j,side);
        Mat shell(rgb(154,133,99),.477f,SPECK,.32f,.144f);
        Mat foot(rgb(106,77,62),.33f,SPECK,.434f,.062f);
        s.ball(point,a*(.00348f*k),perp*(.00279f*k),out*(.00156f*k),shell,9,6);
        V at=point+a*(.00422f*k)+out*.00058f;
        s.ball(at,a*(.00231f*k),perp*(.00181f*k),out*(.00154f*k),foot,8,5);
        if(lod<2)continue;
        for(int q:{-1,1}){
            V root=at+perp*(q*.00068f*k)+a*.00124f;
            V tail=root+a*(.0059f*k)+perp*(q*.00071f+.00071f*sinf(b.beat*2.14f+j))
                    +out*(.00079f+.00117f*sin01(4.73f*j+b.s*3.78f));
            tendon(s,root,root+a*.00279f+out*.00032f,tail-a*.00196f,tail,.000498f,.000206f,shell,4,4);
        }
    }
}
}
