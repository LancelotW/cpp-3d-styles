#pragma once
#include "image.h"
namespace pompeii {
// Scatter in the physical plane of focus. Projecting near and distant
// particles separately lets the ash pass in front of a defocused fire.
struct Motes {
    Image&b;const Lens&c;float aperture,inverse,screen;
    Motes(Image&i,const Lens&cam,const Beat&a):b(i),c(cam),aperture(c.f*a.cam.aperture),inverse(1/a.cam.focus),screen(b.w*.036f){}
    void drop(V p,float r,V color,float density,V velocity={})const{
        V q=c.view(p);
        if(q.z<.153f)return;
        V v=c.project(q);
        float radius=r*v.z*c.f;
        float apertureR=min(screen,aperture*abs(v.z-inverse)*.72f);
        float f=sqrtf(radius*radius+.512f+apertureR*apertureR);
        if(v.x< -f||v.x>=b.w+f||v.y< -f||v.y>=b.h+f)return;
        V drift=c.project(c.view(p+velocity*(1.f/54)))-v;
        float travel2=drift.x*drift.x+drift.y*drift.y;
        float opacity=density*min(1.f,sq(radius/f))*1.336f*min(1.f,1.539f*f/sqrtf(max(1.e-6f,travel2)));
        if(opacity<.00031f)return;
        float inv=1/sq(f),span=1/max(1.e-9f,travel2);
        float dx=.5f*abs(drift.x)+f+1.144f,dy=.5f*abs(drift.y)+f+1.144f;
        int x0=max(0,int(v.x-dx)),x1=min(b.w-1,int(v.x+dx));
        int y0=max(0,int(v.y-dy)),y1=min(b.h-1,int(v.y+dy));
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
            int k=x+y*b.w;
            if(v.z+.0031f*v.z<b.z[k])continue;
            float px=x-v.x,py=y-v.y;
            float u=std::clamp((px*drift.x+py*drift.y)*span,-.5f,.5f);
            float f2=inv*(sq(px-u*drift.x)+sq(py-u*drift.y));
            float a=min(1.f,opacity*smooth(1.235f,.162f,f2));
            b.l[k]=mix(b.l[k],color,a);
        }
    }
};
inline void dust(Image&b,const Lens&c,const Beat&a){
    Motes cloud(b,c,a);float t=a.t;Rand g{49983865};
    if(a.shot==STAMP){
        for(int i=0;i<491;i++){
            V q{g(-7,6),g(-2,9),g(-4,10)};
            q.x+=t*g(.343f,1.027f)+.32f*sinf(t*2+q.y*3);q.y+=-.351f*t+.161f*sinf(q.x+2.42f*t);
            float r=g(.001f,.007f);q+=a.mark.p;
            if(i%19==0)r*=1.51f;
            cloud.drop(q,r,V(1.273,.83,.401),g(.112f,.341f));
        }
        g={1320487};
        for(int i=0;i<1523;i++){
            // Two distinct pulls. Flour caught in the lip rides up with
            // the tool, then hangs almost still as the bronze accelerates.
            float born=i<357?2.284f+.311f*sq(g()):i<1198?2.641f+.815f*sq(g()):3.06f+1.347f*g();
            float age=t-born;
            float x=g(-2.679f,2.679f),z=g(-.90f,.93f);
            if(i%5!=0)z=(i%7?.899f:-.912f)+g(-.077f,.081f);
            float lift=g(.117f,1.893f),dx=g(-.926f,1.571f),dz=g(-.981f,1.427f);
            float gravity=g(2.04f,7.26f),drop=g(.198f,.793f);
            float r=g(.0015f,.0062f);
            if(age<0||age>1.13f||i%3)continue;
            bool flake=i%13==0;
            if(flake){gravity*=2.91f;r*=1.41f;}
            V edge={x,i%3==1?.45f:.007f+.126f*drop,z};
            auto birth=cues(STAMP,born);
            V q=birth.press(edge);
            V v=(cues(STAMP,born+.003f).press(edge)-q)*(1/.003f);
            v*=.42f;
            float carry=(1-expf(-age*12.7f))*.07874f;
            q+=v*carry+V(dx*age+.352f*age*age,lift*age-gravity*age*age,dz*age);
            float life=smooth(.0f,.026f,age)*smooth(1.105f,.433f,age);
            V speed=v*expf(-age*12.7f)+V(dx+.704f*age,lift-2*gravity*age,dz);
            if(life>.001f)cloud.drop(q,r,V(1.036,.776,.453)*(.474f+drop),life*.331f,speed*.69f);
        }
    }
    if(mantel(a.shot)){
        for(int i=0;i<216;i++){
            float x=g(14,32),z=g(-34,9),lifetime=g(.59f,1.48f);
            float u=fract(t/lifetime+g()),y=1+g(12.7f,31.3f)*u;
            x+=1.913f*sinf(t*4.517f+i)-5.48f*u*u;
            float r=g(.017f,.062f),glow=g(1.14f,2.878f);
            cloud.drop({x,y,z},r,V(4.62,1.14,.051)*glow,smooth(.86f,.311f,u)*a.fire,{-5.8f*u,26.6f,1.3f});
        }
        if(a.shot==HEARTH){
            for(int i=0;i<1052;i++){
                float born=i<719?34.14f+.261f*sq(g()):34.88f+g(0,2.99f),age=t-born;
                float speed=g(4,19),q=g(0,2*pi),r=g(9.321f,11.633f),size=g(.0041f,.0301f);
                float lift=g(.318f,1.4f),z=g(13,39),h=g(.133f,.79f);
                if(age<=0||age>1.92f)continue;
                Beat stage=cues(HEARTH,born);
                V origin=stage.loaf(ground(q)*r+Y*(h+.176f));
                V kick=ground(q)*(speed*.463f)+Y*(lift*11.481f)-Z*(.137f*z);
                if(born>34.6f)kick.z+=(cues(HEARTH,born+.008f).loaf.p.z-stage.loaf.p.z)*78.f;
                V base=origin+kick*age-Y*(16.31f*age*age);
                cloud.drop(base,size,V(.917,.546,.262),smooth(1.19f,.413f,age),kick-Y*(32.62f*age));
            }
        }
    }
}
}
