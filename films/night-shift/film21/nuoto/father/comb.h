#pragma once
#include "regard.h"
namespace father {
inline void Maker::moustache()const{
    const auto& H=f.head;Wax wax{f};
    float tick=.00086f*f.hair-.00067f*f.puff+.00104f*f.terror*sinf(63.41f*f.t);
    // A narrow clipped moustache. The whiskers grow out of the philtrum,
    // pass over the lip in a fan and lift just clear at the waxed ends.
    for(int side:{-1,1}){
        float s=side;
        auto border=[&](float u,float v,float out=0.f){
            float x=s*(.00041f+.03327f*u+.00134f*v*u-.00117f*sq(u))-.00078f;
            x+=.0027f*s*f.kiss*sinf(pi*u);
            float curve=-.0587f-.00694f*u-.0027f*sinf(2.73f*u)+.00038f*s;
            curve+=.00412f*step(.79f,1,u)+.0021f*f.kiss+.00053f*f.puff;
            curve+=u*u*(-.0031f*f.exhausted+tick*s+.00899f*f.smile+.00187f*f.kiss)+.0012f*f.calm*g(u,.72f,.31f);
            float w=(.00418f+.00066f*sinf(5.1f*u+.34f))*(.19f+.81f*step(.0f,.118f,u))*(1-.89f*powf(u,3.62f));
            float y=curve+w*v-.00157f*step(.117f,0,u);
            float z=.00053f+.00387f*powf(max(0.f,1-v*v),.53f)*(.51f+.49f*sinf(2.92f*u));
            z+=.00431f*step(.637f,.951f,u)+.00136f*f.kiss+out;
            return wax.P(x,y,z);
        };
        surface(res(35),res(10),[&](float u,float v){return border(u,2*v-1);},
            [&](float u,float v,int i,int j){return fade(M(36,24,20,HAIR),M(75,47,33,HAIR),.19f+.39f*noise(i,j,1908)+.17f*v);},
            .073f,false,side<0);
        Random rnd(1983+side);
        for(int k=0;k<trim(165);k++){
            float a=rnd(.001f,.79f),b=clamp(a+rnd(.17f,.541f));
            float high=rnd(-.61f,1.211f),low=rnd(-1.24f,.24f);
            if(k%8==0){a=rnd(.49f,.84f);b=.959f+rnd(.0f,.070f);low+=.57f;high-=.17f;}
            float radius=rnd(.000131f,.00042f),loose=k%12?rnd(.01f,.32f):rnd(.21f,.71f);
            M dye=fade(M(29,20,17,HAIR),M(108,70,49,HAIR),sq(rnd()));
            if(k%15==1)dye=fade(dye,M(167,142,117,HAIR),rnd(.43f,.83f));
            V last;int n=res(7,3);
            for(int i=0;i<=n;i++){
                float r=i/float(n),u=lerp(a,b,r),v=lerp(high,low,r)+.22f*sinf(4.83f*r);
                V p=border(u,v,.00021f+.00091f*loose*sinf(pi*r));
                p+=H.orient({s*.0007f*r*r,-.00038f*r*r,.00043f*loose*r});
                if(i)line(last,p,radius*(1-.77f*r*r),dye);
                last=p;
            }
        }
    }
}
struct Scalp {
    const Frame& f;Wax wax;
    Scalp(const Frame& q):f(q),wax{q}{}
    static float edge(float a){
        float ca=cosf(a),t=abs(a);
        float y=-.066f+.083f*step(-.80f,-.125f,ca)+.0478f*step(.302f,.81f,ca);
        y-=.0341f*g(t,1.23f,.087f);
        y+=.0079f*g(t,.691f,.167f)-.0049f*g(a,.106f,.281f);
        y+=.00151f*sinf(7*a-.18f)+.00093f*cosf(13*a+.37f)+.00069f*sinf(24*a-.75f);
        return y;
    }
    static float capEdge(float a){
        float c=cosf(a);
        return -.048f+.074f*step(-.82f,.073f,c)+.031f*step(.21f,.945f,c)
            +.0027f*sinf(2*a+.18f)+.00116f*cosf(3*a-.41f);
    }
    static float level(float e,float u){
        float base=asinf(clamp((e-.002f)/.1127f,-.998f,.998f));
        return .002f+.1127f*sinf(lerp(base,pi*.5f,u));
    }
    V model(float a,float v,float offset=0,bool rubber=false)const{
        float w=clamp(v),c=cosf(a),s=sinf(a);
        float y=level(rubber?capEdge(a):edge(a),w);
        V p=wax.polarPoint(a,y);
        V normal=unit(V(p.x*1.19f,(p.y-.011f)*.87f,(p.z+.011f)*.941f));
        float part=g(p.x,.0256f+.067f*(p.z-.074f),.0037f)*step(-.061f,.012f,p.z);
        float crest=step(.013f,.068f,y)*step(.021f,.071f,p.z)*g(p.x,-.012f,.051f);
        float side=step(.078f,.008f,y)*g(abs(a),1.37f,.32f);
        float set=step(-.033f,.191f,w);
        float furrow=.00043f*sinf(78*a+33*y+17*w)+.00022f*cosf(37*a-25*w+.7f);
        float depth=(.00421f+.0077f*crest+.0044f*step(.068f,.111f,y)-.0034f*part+.0017f*side+furrow*(1-w))*set;
        if(f.swim)depth=(.0026f+.00181f*side+.00029f*sinf(27*a))*(1-step(.09f,.36f,w));
        if(rubber){
            // The material stretches around the temples, then relaxes
            // in shallow waves between the six stitched panels.
            float pleat=.00074f*cosf(12*a+.091f*w)+.00042f*cosf(24*a-.37f*w);
            depth=.00573f+.00363f*step(.036f,.109f,y)+pleat*(1-w)+.00067f*g(w,.038f,.021f);
        }
        p+=normal*(offset+depth);
        if(v<0)p+=V(0,.035f*v,.00031f*v);
        if(!rubber&&!f.swim){
            p.x+=(-.0031f+.0021f*f.toss)*crest;
            p.y+=.0029f*f.hair*crest; p.z+=(-.0028f*f.wind+.0018f*f.hair)*crest;
        }
        if(w>.891f)p=mix(p,V(-.0009f,.1147f+depth+offset,-.0066f),step(.991f,1.f,w));
        return f.head(p);
    }
};
inline void Maker::hair()const{
    const auto& H=f.head; Scalp scalp(f);
    float cover=f.swim?.433f:1.f;
    auto hair=[&](float a,float v,float d){return scalp.model(a,v,d);};
    surface(res(121,31),res(f.swim?15:36,8),[&](float u,float v){return hair((u-.5f)*tau,v*cover,0);},
        [&](float u,float v,int i,int j){
            float a=(u-.5f)*tau;
            float grey=g(abs(a),1.5f,.49f)*step(.54f,0,v);
            float w=.28f+.17f*noise(i,j,231)+.08f*sinf(324.7f*u+26.1f*v);
            M dye=fade(M(34,23,18,HAIR),M(91,57,37,HAIR),w);
            return fade(dye,M(124,113,96,HAIR),.43f*grey);
        },.067f,true);
    if(lod){
        Random rand(1958);
        auto curl=[&](int i,float a0,float v0,float a1,float v1,float swell,float fly,float grey,int seg=11){
            float width=rand(.000081f,.000288f),phase=rand(-pi,pi);
            float ripple=rand(.0028f,.019f),ga=rand(-.18f,.22f);
            M ink=fade(M(34,21,18,HAIR),M(122,77,51,HAIR),rand(.03f,.71f));
            if(rand()<grey)ink=fade(ink,M(163,153,131,HAIR),rand(.29f,.78f));
            auto direction=[](float a,float v){
                a=a>pi?a-tau:a<-pi?a+tau:a;
                float p=asinf(clamp((Scalp::edge(a)-.002f)/.1127f,-.99f,.99f));
                float h=lerp(p,pi*.5f,v);
                return V(sinf(a)*cosf(h),sinf(h),cosf(a)*cosf(h));
            };
            V aa=direction(a0,v0),bb=direction(a1,v1);
            int n=res(seg,3); V prev;bool seen=false;
            for(int j=0;j<=n;j++){
                float u=j/float(n),m=sinf(pi*u);
                V r=unit(mix(aa,bb,u)+Y*(.63f*swell*m)+X*(ga*.21f*m));
                float a=atan2f(r.x,r.z)+.0031f*sinf(9*u+phase);
                float start=asinf(clamp((Scalp::edge(a)-.002f)/.1127f,-.99f,.99f));
                float v=(asinf(clamp(r.y,-1,1))-start)/(pi*.5f-start)+.33f*ripple*sinf(7.21f*u+phase);
                float d=.00023f+.72f*fly*(.52f+.35f*m+.13f*cosf(11.1f*u+phase))-.00057f*sq(1-u);
                if(v<-.029f){seen=false;continue;}
                V p=hair(a,v,d);
                if(seen)line(prev,p,width*(1-.52f*u*u),ink);
                prev=p;seen=true;
            }
        };
        for(int side:{-1,1}){
            float s=side;
            // Salt at both temples, with a wedge left over the ears.
            for(int i=0;i<trim(f.swim?203:349);i++){
                float a=rand(.72f,2.98f),v=rand(.006f,f.swim?.223f:.797f);
                float endv=v-rand(.041f,.291f),sweep=rand(.151f,.831f);
                float gray=.049f+.49f*g(a,1.29f,.34f)*step(.51f,.081f,v);
                curl(i,s*a,v,s*(a+sweep),max(.003f,endv),rand(.011f,.081f),
                     rand(.00022f,.00116f)*(i%21?1:2.86f),gray,9);
            }
            for(int i=0;i<trim(107);i++){
                float a=rand(1.13f,1.331f),v=rand(-.063f,.085f);
                curl(i,s*a,.15f+v,s*(a+rand(-.047f,.053f)),v,rand(.0f,.033f),rand(.0004f,.00117f),.42f,8);
            }
        }
        if(!f.swim){
            // A part over the right brow, a long rolled wave combed to the
            // left, and a shorter counterstroke over the right temple.
            for(int i=0;i<trim(587);i++){
                float z=rand(-.019f,.899f),x=rand(.31f,.44f)+.39f*z;
                float u=rand(.33f,1.91f),y=rand(.001f,.264f)+.49f*z;
                float height=rand(.034f,.219f)*(1-z);
                curl(i,x,z,-u,y,height,rand(.00026f,.00174f)*(i%26?1:2.31f),.049f,15);
            }
            for(int i=0;i<trim(273);i++){
                float z=rand(-.009f,.72f),x=rand(.388f,.494f)+.34f*z;
                curl(i,x,z,rand(.868f,2.39f),rand(.003f,.296f)+z*.49f,rand(.071f,.222f),rand(.00041f,.00177f),.077f,14);
            }
            for(int i=0;i<trim(189);i++){
                float a=rand(-1.18f,1.22f),v=rand(-.032f,.051f);
                float sweep=(a<.367f?-1.f:1.f)*rand(.099f,.483f);
                curl(i,a,v,a+sweep,v+rand(.131f,.38f),rand(.026f,.107f),rand(.00026f,.00122f),.061f,10);
            }
            // Fine wind-blown ends turn through silhouette.
            for(int i=0;i<trim(31);i++){
                float k=rand(-.83f,.28f),j=rand(.04f,.247f);
                V a=hair(k,j,.0002f),b=hair(k-.14f,j+.17f,.0031f+.0033f*f.loose);
                V c=hair(k-.31f,j+.24f,.001f)+H.orient({.0027f*f.toss,.0034f+.0065f*f.loose,-.001f*f.wind});
                V d=hair(k-.45f,j+.26f,.0005f)+H.x*(.0054f*f.toss);
                cord(a,b,c,d,rand(.00016f,.00031f),.000056f,fade(umber,chestnut,rand(.12f,.8f)),10);
            }
        }
    }
    if(f.swim)cap();
}
inline void Maker::cap()const{
    Scalp scalp(f);const auto& H=f.head;
    const M navy{23,52,85,WOOL},cream{245,225,185,WOOL};
    auto surfacePoint=[&](float a,float v,float out=0.f){return scalp.model(a,v,out,true);};
    surface(res(115,42),res(36,14),[&](float u,float v){return surfacePoint((u-.5f)*tau,v);},
      [&](float u,float v,int i,int j){
        float a=(u-.5f)*tau;
        auto base=fade(navy,M(51,83,125,WOOL),.141f+.09f*cosf(6*a));
        return base*((f.wet?.81f:1.f)*(.987f+.023f*noise(i,j,1928)));
      },.038f,true);
    auto binding=[&](float u,float v){
        float a=(u-.5f)*tau;
        return surfacePoint(a,.001f+.111f*v,.00141f+.00041f*sinf(pi*v));
    };
    patch(res(103),res(8),binding,navy,.041f,true);
    for(float k:{.049f,.679f}){
        auto ring=[&](float u,float v){return binding(u,k+.12f*v)+unit(binding(u,k+.12f*v)-H.p)*.00061f;};
        patch(res(109,33),res(3),ring,cream,.038f,true);
    }
    for(int k=0;k<6;k++){
        float a=pi*(k-3)/3.f+.111f;
        auto seamAt=[&](float u,float shift){
            float v=.111f+.868f*u;
            return surfacePoint(a+shift+.053f*sinf(pi*u),v,.00086f);
        };
        seam([&](float u){return seamAt(u,0);},31,.00098f,M(12,41,74,WOOL));
        seam([&](float u){return seamAt(u,.017f);},32,.00066f,M(67,91,116,WOOL));
    }
    V button=H(-.0009f,.124f,-.0066f);
    stud(button,H.x,H.z,{.00873f,.00861f,.00277f},cream,18,9);
    for(int k:{-1,1})stud(button+H.orient({k*.00161f,.00233f,0}),H.x,H.z,{.00079f,.00082f,.00038f},navy,8,5);
}
inline void Maker::sweat()const{
    Wax h{f};const auto& H=f.head;
    auto drop=[&](float x,float y,float r,float length,float weight){
        if(r<.00029f||weight<.019f)return;
        float s=r*sqrtf(clamp(weight));
        V p=h.P(x,y,.00034f),n=h.normal(x,y),a=normalTo(-Y,n),b=unit(cross(a,n));
        auto bead=[&](float u,float v){
            float q=tau*u,k=v*pi,w=s*sinf(k)*(.54f+.69f*v);
            return p+a*((.06f-.5f*cosf(k))*s*length)+b*(cosf(q)*w)+n*(sinf(q)*w*.81f+s*.217f);
        };
        surface(res(12,6),res(8,4),bead,[&](float u,float v,int i,int j){
            V warm=mix(V(169,100,70),V(238,186,143),step(.37f,.91f,v));
            return M(mix(warm,V(191,220,218),.522f*step(.69f,.016f,v)),GLASS);
        },.011f,true);
        if(lod>=1){
            V q=bead(.282f,.47f)+n*(s*.17f);
            stud(q,b,a,{s*.241f,s*.39f,s*.116f},M(253,246,228,IVORY),8,5);
            line(bead(.156f,.74f),bead(.32f,.82f),s*.117f,M(249,211,163,IVORY));
        }
    };
    Random gen(2026);
    int count=lod>=2?(f.wet?42:18):9;
    for(int i=0;i<count;i++){
        float s=i&1?1.f:-1.f;
        bool cheek=(i%4==0)||f.wet;
        float x=cheek?s*gen(.034f,.064f):gen(-.058f,.061f);
        float y=cheek?gen(-.067f,.014f):gen(.029f,.052f);
        float r=gen(.00057f,.00223f);
        float k=step(gen(.021f,.46f),.982f,f.sweat);
        float slide=f.wet?step(102.01f,104.4f,f.t):step(86.51f,91.91f,f.t);
        y-=slide*gen(.001f,cheek?.024f:.007f);
        if(abs(x)>.904f*Wax::cut(y).w)continue;
        drop(x,y,r,gen(1.67f,3.11f),k);
    }
    if(!f.wet){
        float q=step(85.89f,90.78f,f.t);
        drop(-.055f-.0061f*q,.041f-.064f*q,.00361f,2.84f+g(q,.661f,.13f),step(.312f,.942f,f.sweat));
    }
}
} // namespace father
