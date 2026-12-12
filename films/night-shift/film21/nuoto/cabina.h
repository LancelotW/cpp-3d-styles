#pragma once
#include "summer/lettering.h"
// A very short scene played entirely by the things he has taken off.
// A folded lapel and the red carnation identify whose clothes they are.
namespace cabina {
using namespace stage;
constexpr M jacket{224,212,186,LINEN},binding{248,241,224,LINEN},thread{159,132,99,WOOL};
constexpr M black{37,25,24,LACQUER},gold{187,127,46,BRASS},ink{24,56,82,VARNISH};
constexpr V door{-14.062f,.16f,13.936f};
inline V P(float x,float y,float out){return door+V{x,y,-out};}
inline float knock(float t,float at,float rate,float decay){
    float u=max(0.f,t-at);return sinf(u*rate)*expf(-u*decay);
}
template<class Fn> inline void cord(Fn pt,int n,float r,M m){
    V last=pt(0);for(int i=1;i<=n;++i){V q=pt(i/float(n));rod(last,q,r,m,6,false);last=q;}
}
template<class Fn,class Ink> inline void weave(Fn pt,Ink albedo,int n,int h){
    for(int i=0;i<n;i++)for(int j=0;j<h;j++){
        float a=float(i)/n,b=float(i+1)/n,u=float(j)/h,v=float(j+1)/h;
        quad(pt(a,u),pt(b,u),pt(b,v),pt(a,v),albedo((a+b)*.5f,(u+v)*.5f,i,j));
    }
}
inline void coat(float t){
    V hook=P(-.60f,1.946f,.258f);
    rod(hook+Z*.196f,hook,.014f,gold,10);
    rod(hook,hook+Y*.045f,.014f,gold,10);egg(hook+Y*.049f,{.023,.023,.023},gold);
    float kick=.037f*knock(t,71.436f,16,5.9f)+.014f*knock(t,72.408f,21,4.8f);
    auto cloth=[&](float u,float v){
       float a=u*2-1,w=.061f+.159f*step(0,.13f,v)-.057f*step(.1f,.4f,v)+.034f*v;
       float x=a*w+.049f*v+.013f*sin(8.2f*v+1.01f)*a*a;
       float y=-.858f*v+.023f*sinf(10*a+v)*v-.055f*a*a+.043f*a*v;
       float z=-.084f*(1-a*a)+.021f*sinf(18*a+5*v)*v+.018f*sinf(a*9-v*2.6f);
       return hook+V{x+kick*v,y,z-.071f*step(0,.24f,v)+.021f*v};
    };
    auto wool=[](float x,float y,int i,int j){return jacket*(.94f+.042f*random(i,j)+.036f*sinf(36*x+2*y));};
    weave(cloth,wool,36,28);
    cord([&](float u){return cloth(u,.989f);},30,.004f,thread);
    for(float s:{-1.f,1.f}){
        // Hangerless shoulders, sleeves and turned-back cuff.
        auto sleeve=[&](float u,float v){
           float angle=u*tau,r=.064f-.016f*v;
           V a=cloth(s<0?.066f:.93f,.126f);
           return a+V{s*(.037f+.032f*sinf(v*4.04f)+.019f*v)+kick*v+r*cosf(angle),
                -.727f*v+.023f*cosf(angle)*v,-.011f+r*sinf(angle)-.041f*v-.028f*sinf(pi*v)};
        };
        weave(sleeve,wool,18,24);
        for(float v:{.93f,.989f})cord([&](float u){return sleeve(u,v);},18,.0034f,binding);
        for(int k=0;k<3;k++)egg(sleeve(.699f,.828f+k*.0315f)-Z*.003f,{.007,.007,.004f},gold);
        auto lapel=[&](float u,float v){
            float a=step(0,.185f,v),w=.055f*(1-v)+.036f;
            V b=cloth(.5f+s*(.287f-.218f*v),.032f+.546f*v);
            float notch=step(.188f,.21f,v)*(1-step(.21f,.257f,v));
            b.x+=s*((u-.5f)*w-.036f*notch*u);
            b.z-=.052f+.023f*sinf(pi*u)+a*.014f;
            b.y-=.074f*(1-u)*(1-a);return b;
        };
        weave(lapel,[](float,float v,int,int){return v<.198f?binding:jacket*1.06f;},11,35);
        cord([&](float u){return lapel(.96f,u);},26,.003f,binding);
        cord([&](float u){return cloth((s<0?.086f:.716f)+u*.206f,.649f+.016f*u)-Z*.018f;},18,.0082f,thread);
    }
    for(int i=0;i<3;i++)egg(cloth(.51f,.469f+i*.139f)-Z*.018f,{.012,.012,.006},gold,X,Y,10);
    V p=cloth(.72f,.271f)-Z*.121f;
    for(int i=0;i<16;i++){
        float a=i*2.39996f,r=.032f*sqrtf(i/16.f);
        V q=p+polar(a)*r+Z*(.52f*r);
        egg(q,{.017,.012,.012},M(172+61*random(i),40+22*random(16,i),24,VELVET),polar(a),polar(a+pi/2),8);
    }
    rod(p+Z*.013f,p+V(-.03,-.078,.033),.005f,M(57,95,55,WOOL),7);
}
inline void oxford(int n){
    // The soles are both on the same grout line. It took a moment to do that.
    float sl=.068f*n;V ex{cosf(sl),0,sinf(sl)},ez{ex.z,0,-ex.x};
    V o=P(-.113f+n*.092f,.003f,.452f);
    auto fit=[&](float x,float y,float z){return o+x*ex+Y*y+z*ez;};
    auto outline=[&](float u,float v){
        float a=tau*u,z=.168f*cosf(a);
        float w=.057f+.016f*step(-.038f,.06f,z);
        return fit(w*sinf(a),.004f+.014f*v,z);
    };
    weave(outline,[](float,float,int,int){return M(31,19,16,LEATHER);},40,1);
    cord([&](float u){return outline(u,.84f);},40,.003f,M(115,70,37,LEATHER));
    egg(fit(0,.034f,0),{.062f,.034f,.169f},black,ex,Y,22);
    egg(fit(0,.053f,-.055f),{.061f,.059f,.106f},black,ex,Y,22);
    egg(fit(0,.096f,-.083f),{.043f,.018f,.064f},M(23,15,14,LEATHER),ex,Y,18);
    for(int j=0;j<4;++j)for(int s:{-1,1}){
        float z=.054f-j*.014f;
        rod(fit(s*.028f,.076f+j*.006f,z),fit(-s*.028f,.081f+j*.006f,z-.013f),.0025f,M(89,67,54,WOOL),5);
    }
}
// The two enamel plates are separated along their normal only. Rotate the
// writing about the single screw with the plate. It comes to rest a shade off.
inline void token(float t){
    float a=.135f*knock(t,71.431f,23,4.6f)-.255f*knock(t,72.383f,16.6f,3.4f)
         +.115f*knock(t,72.691f,31.f,7.1f)+.051f*step(72.68,72.813,t);
    V r=polar(a),up=polar(pi/2+a),p=P(0,1.281f,.166f)-up*.124f;
    summer::disc(p,r*.22f,up*.139f,gold,40);
    summer::disc(p-Z*.0028f,r*.207f,up*.123f,M(251,242,209,IVORY),40);
    summer::capitals(p-Z*.006f,r,up,"04",.132f,ink,.175f,.155f,16);
    egg(P(0,1.281f,.176f),{.011,.011,.009},gold);
}
inline void towel(float t){
   if(t<71.875f)return;
   // The end comes first through the transom. Integrate a travelling bend
   // along the free length so its hem comes over last and carries on moving.
   float time=t-71.884f;float pull=step(-.046f,.274f,time);
   float fall=step(.099f,.509f,time),tick=knock(time,.501f,18.8f,4.1f);
   auto hem=[&](float u,float v){
      float a=u*2-1,dy=.019f*cosf(a*7.28f)+.019f*a;
      float lag=time-.095f*v-.025f*a, r=step(.043f,.426f,lag);
      float angle=-.19f+1.761f*r+.299f*tick;
      float pleat=(.019f*sinf(14.2f*a+v+.87f)+.016f*cosf(a*8.5f-v*4));
      float x=.147f+.241f*a+.036f*v*sinf(4.4f*v)+a*.045f*sin(pi*r)*v
         +.108f*v*(1-fall)+.051f*v*tick+.015f*pleat;
      float d=(.552f+.073f*a+dy)*v*pull;
      float y=2.049f-.059f*step(0,.122f,v)*r-d*sinf(angle)+dy*v;
      float z=.033f+.154f*pull+.076f*step(0,.22f,v)+d*cosf(angle)+pleat*(.32f+.68f*v);
      z=max(.207f+.027f*a+pleat,z);
      if(pull<.98f)z-=.264f*(1-pull);
      return P(x,y,z);
   };
   weave(hem,[](float u,float v,int i,int j){
      bool border=i<2||i>=58;
      M base=(int(u*15)&1)?M(255,243,213,WOOL):M(33,86,148,WOOL);
      if(border&&(i==1||i==58))base=M(220,216,199,WOOL);
      return base*(.935f+.074f*random(i,j)+.021f*sinf(v*29.f));
   },60,34);
   cord([&](float u){return hem(u,.996f);},49,.0041f,M(232,221,194,LINEN));
   for(int i=0;i<=38;i++){
      float u=(i+.5f)/39.f;
      V a=hem(u,1),b=hem(u,.968f);
      rod(a,a+unit(a-b)*(.009f+.008f*random(i)),.00124f,M(235,219,190,WOOL),4);
   }
   // Rear portion bends over the rail. Continue it into the slit and close
   // the root against the upper edge even after the fabric has come to rest.
   for(int i=0;i<60;i++){
      float u=i/60.f,w=(i+1)/60.f; V a=hem(u,0),b=hem(w,0);
      V c=b,d=a;d.z=c.z=door.z-.008f;d.y=c.y=door.y+2.034f;
      quad(a,b,c,d,((i/4)%2)?M(244,233,207,WOOL):M(30,76,132,WOOL));
   }
}
inline void draw(const Cue& c){coat(c.t);oxford(-1);oxford(1);towel(c.t);token(c.t);}
} // cabina
