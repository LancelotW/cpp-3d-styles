#pragma once
#include "foreground.hpp"
namespace album {
inline C dogColour(const dog::Plate& p){
    C c=p.rgb?C(p.rgb):0x010101;
    if(p.part==dog::Part::Collar&&red(c)>105&&green(c)>61&&red(c)>blue(c)*1.35)c|=0xa6000000;
    return c;
}
inline void pursuit(){
    Place design(filmPlane());
    auto drawing=dog::plates(cam.pet,dog::Style::Miniature);
    for(auto& p:drawing){
       C c=dogColour(p);
       if(p.alpha>=.992)flat(p.points,c);
       else if(p.alpha>.03){
          normalize(p.points);
          int k=std::clamp(int(256*p.alpha),1,256);
          page.scan(page.verts,[&](int y,double a,double b){
             int left=max(page.left[y],int(ceil(a-.5))),right=min(page.right[y],int(ceil(b-.5)));
             for(int i=left;i<right;i++){
                C &o=page.raster[y*page.w+i];o=over(o,c,k);
             }
          });
       }
    }
}
inline void redBall(){
    P p=cam.ball;double r=rball/(1.02+.5*.084);
    Place here(p,r);
    disk({0.,0.},1.02,0xbd1b13,0x781422,.084);
    disk({-.031,-.071},.925,dog::red);
    arc({-.01,.02},{.86,0},{0,.86},3.53,5.32,0xff5231,.094,25);
    arc({-.015,.03},{.89,0},{0,.89},.68,2.08,0xd52111,.074,14);
    blade({-.62,-.47},{-.38,-.79},{-.18,-.69},.162,0xffab78);
    disk({-.51,-.52},.079,0xffdb9c);
}
inline void contact(){
    auto shadow=[&](Support s,double radius,double depth,C pigment){
        double l=max(s.lo,s.x-radius),r=min(s.hi,s.x+radius);
        if(r>l)ellipse({.5*(l+r),s.y-.46},.5*(r-l),depth,pigment);
    };
    Support seat=underfoot(cam.ball,true);
    if(seat.valid){
       double height=std::max(0.,length(P{seat.x,seat.y}-cam.ball)-rball);
       double c=step(84.,.0,height);
       if(c>0){
           double r=mix(4.,11.11,c);
           shadow(seat,r,.47+1.96*c,tint(0xc39f6f,0x955438,c));
           if(c>.81)shadow(seat,r*.66,.73,umber);
       }
    }
    const auto& p=cam.pet;
    for(int j=0;j<4;j++){
       P a=cam.world(p.paw[j]);Support m=underfoot(a);
       double w=step(16.,0.,m.y-a.y);
       if(!m.valid||w<=.01||(cam.flight>.12&&!p.planted[j]))continue;
       shadow(m,6.4+4.71*w,1.38,tint(0xbc965c,0x6b4735,w*.87));
       if(p.planted[j])line({max(m.lo,a.x-5.),m.y},{min(m.hi,a.x+4.),m.y},ink,.78);
    }
}
inline void scene(){
    br=cam.camera();
    distantSky();
    distantMist();
    palaceBeyond();
    orchardBase();
    terraces();
    gardenWalk();
    fountain();
    cloudWalk();
    elevations();
    courtBirds();skyBirds();
    contact();kickedGold();
    pursuit();
    spray();redBall();closeGarden();nearFlight();
}
struct Paper {
    float tooth[256*256];
    vector<unsigned char> result;
    Paper(){
       for(unsigned j=0;j<256*256;j++)tooth[j]=float((hash(j*7193+811321)>>8)*0x1p-23-1.);
    }
    static int floori(float t){
       int x=(int)t;return x-(x>t);
    }
    float noise(float x,float y)const{
       int a=floori(x),b=floori(y);x-=a;y-=b;
       int f=a&255,g=(a+1)&255,u=(b&255)<<8,v=((b+1)&255)<<8;
       float p=tooth[u|f]+(tooth[u|g]-tooth[u|f])*x,q=tooth[v|f]+(tooth[v|g]-tooth[v|f])*x;
       return p+(q-p)*y;
    }
    static unsigned char q(float a){return uint8_t(std::clamp(int(a+.5f),0,255));}
    struct Pick {
        float r,g,b,m;
        Pick operator+(Pick w)const{return {r+w.r,g+w.g,b+w.b,m+w.m};}
        Pick operator*(float f)const{return {r*f,g*f,b*f,m*f};}
        static Pick at(C a){return {float(red(a)),float(green(a)),float(blue(a)),float(mask(a))};}
    };
    // Integrate the actual footprint, including the two partial edge strips.
    // Rounding its motion to an ink sample can make a fine gold line twinkle.
    template<int SS>static Pick lift(float x,float y){
        x=std::clamp(x,0.f,float(page.w-SS));
        y=std::clamp(y,0.f,float(page.h-SS));
        int i=int(x), j=int(y);x-=i;y-=j;
        auto ptr=page.raster.data()+j*page.w+i;
        int endCol=min(SS,page.w-1-i),endRow=min(SS,page.h-1-j);
        auto read=[=](int k){
           auto a=ptr+k*page.w;
           Pick row=Pick::at(a[0])*(1.f-x)+Pick::at(a[endCol])*x;
           for(int l=1;l<SS;l++)row=row+Pick::at(a[l]);
           return row;
        };
        Pick value=read(0)*(1.f-y)+read(endRow)*y;
        for(int k=1;k<SS;k++)value=value+read(k);
        return value*(1.f/(SS*SS));
    }
    template<int SS>void finish(){
        int W=page.W,H=page.H;result.resize(size_t(W)*H*3);
        float dx=1920.f/(float)W/cam.z;
        auto start=cam.world({0,0});
        float glancing=sin(.437*cam.t-.796)*.41f;
        float skim=cos(.84*cam.t+.22)*.15f;
        float center=sin(1.07*cam.t+.32)*.41f;
        float cd=.51f+.49f*float(step(1.36,.97,dx));
        float displacement=1.75f*std::min(1.72f,.153f*SS/dx);
        for(int j=0;j<H;j++){
            float y=(float)start.y+(j+.5f)*dx;
            float v=(2.f*j+1)/H-1.f;
            for(int i=0;i<W;i++){
               float x=(float)start.x+(i+.5f)*dx;
               float u=(2.f*i+1)/W-1.f;
               // Broad granulation and the shadow of the scraper obey the
               // position of the leaf. The lens only changes grazing light.
               float patches=noise(x*.0173f,y*.0173f);
               float paper=noise(x*.084f+y*.0093f,y*.095f);
               float lobes=noise(x*.23f,y*.36f);
               float hair=noise(x*.425f,y*1.146f);
               float micro=noise(x*.977f+y*.738f,y*1.152f-x*1.317f);
               float grain=tooth[hash(unsigned(i)+unsigned(j)*5903u)&65535u];
               float v1=(.49f*paper+.53f*lobes+.18f*hair)*cd;
               float v2=(.33f*noise(x*.12f,y*.17f)+.46f*noise(x*.39f-3.12f,y*.35f)+.25f*micro)*cd;
               Pick px=lift<SS>(i*SS+v1*displacement,j*SS+v2*displacement);
               float R=px.r,G=px.g,B=px.b,M=px.m*(1.f/255.f);
               float vellum=patches*4.1f+paper*6.f+lobes*5.7f+hair*5.2f+micro*9.f+grain*1.5f;
               float density=.46f+.004f*(.29f*R+.62f*G+.09f*B);
               float ink=1.022f-.026f*(u*u+v*v)-.004f*v;
               float delta=vellum*density+(ink-1)*128;
               float rust=std::max(.0f,.71f*patches+.51f*hair+.53f*micro-.75f);
               float wear=std::max(.0f,.67f*paper+.48f*micro+.34f*grain-.882f);
               R+=delta*(.78f+.0016f*R)+wear*(245-R)*.40f;
               G+=delta*(.76f+.0016f*G)-12.f*rust+wear*(226-G)*.38f;
               B+=delta*(.76f+.0014f*B)-20.f*rust+wear*(181-B)*.35f;
               if(px.m>0){
                  float crease=noise(x*.052f+y*.015f,y*.198f);
                  float spec=(u+.39f*v-center)+.026f*lobes+.052f*crease;
                  float cold=(v-.26f*u-skim)+.061f*paper;
                  float hot=1.f/(1.f+22.f*spec*spec);
                  float scuff=1.f/(1.f+79.f*cold*cold);
                  float glint=M*(11.f*glancing-9.2f+52.f*hot+18.f*scuff+9.7f*crease+7.25f*micro+8.1f*hair);
                  R+=glint*.71f;G+=glint*.95f;B+=glint*1.40f;
               }
               int index=(j*W+i)*3;result[index]=q(R);result[index+1]=q(G);result[index+2]=q(B);
            }
        }
    }
    bool emit(){
       if(page.ss==4)finish<4>();else if(page.ss==3)finish<3>();else if(page.ss==2)finish<2>();else finish<1>();
       return fwrite(result.data(),1,result.size(),stdout)==result.size();
    }
} paper;
}
