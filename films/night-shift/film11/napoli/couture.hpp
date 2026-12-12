#pragma once
#include "grasp.hpp"
namespace salone::visitors {
inline V radial(float a){return {cosf(a),0,sinf(a)};}
inline void shoe(const Brush& h,const Suit& s,int side,int action){
    // Coordinates are shared with the heel-to-toe roll in walk.hpp.
    Mat sole=action==GIRL||action==DEPART?paint(0xa6977c,K_BASE):s.shoe.dim(.49f);
    bool boot=action==TOTE||action==READER;
    float ankle=boot?127:83;
    int n=s.near?14:10;
    auto outline=[&](float u,float y){
        float z=cosf(u*TAU);
        return V(sinf(u*TAU)*(47.7f+17*z*z+8.6f*z)-side*7.f*sq(sat(z)),y,56+z*105.2f);
    };
    h.fabric(n,2,sole,[&](float u,float v){return outline(u,18.7f*v);});
    for(int j=0;j<n;j++){
        V A=outline(float(j)/n,0),B=outline(float(j+1)/n,0);
        h.s.tri(h(A),h(B),h(0,0,55),-h.b.u,-h.b.u,-h.b.u,sole);
    }
    h.fabric(n,6,s.shoe,[&](float u,float v){
        float theta=TAU*u,z=cosf(theta),x=sinf(theta);
        V a=outline(u,17),b=V(44.17f*x,ankle,46.1f*z+1);
        float q=powf(v,1.5f);
        V p=mix(a,b,q);
        p.y+=sinf(PI*v)*(14.f+6*z);
        p.x+=3.5f*sinf(PI*v)*x;p.z+=2.1f*sinf(PI*v)*z;
        return p;
    });
    h.ball({0,ankle-2,0},{44,12,46},s.shoe.dim(.6f),n);
    if(s.near){
        for(int j=0;j<4;j++){
            float f=j/3.f,z=90-35*f,y=40+f*(boot?37:19);
            h.bend({-26,y,z},{-7,y+11,z-7},{9,y+10,z-2},{24,y,z-3},2.31f,sole.dim(1.5f),5,4);
        }
    }
}
inline void trouser(const Brush& w,const Acting& a,const Suit& s,int side){
    V q=a.leg[side],k=a.knee[side],ankle=a.ankle[side];
    float turn=side?1:-1;
    float tight=a.role==GIRL?.824f:a.role==TOTE?.89f:1.f;
    V U=norm(k-ankle),L=norm(q-k),M=norm(U+L);
    V across=norm(mix(a.foot[side].r,a.hips.r,.46f));
    bool smoothleg=a.i==0||a.role==READER;
    auto cover=[&](float u,float t){
        float f=TAU*u;
        float lower=smooth(.66f,.39f,t);
        V p=t<.46f?mix(ankle,k,t/.46f):mix(k,q,(t-.46f)/.54f);
        V y=t<.46f?norm(mix(U,M,smooth(.32f,.46f,t))):norm(mix(M,L,smooth(.46f,.653f,t)));
        Basis b=upright(p,y,across);
        float hem=bell((t-.064f)/.08f),knee=bell((t-.46f)/.084f);
        float drape=3.28f*cosf(f*3+1.71f*t)+1.15f*sinf(9*f+11*t)-4*smooth(.31f,.01f,t);
        drape+=sin(66*t+.5f*sin(4*f)+turn*.43f)*(9.64f*hem+6.38f*knee);
        drape+=4.1f*bell((t-.063f-.044f*cosf(f))/ .019f);
        drape+=smoothleg?2.88f*cosf(4*f):3.76f*sinf(5*f+.8f*t);
        float width=(mix(88.8f,60.77f,lower)+drape-8.2f*knee)*tight;
        float z=(mix(108.88f,67.77f,lower)+drape-12*knee)*tight;
        return b.point(width*cosf(f),-8.7f*hem+30*smooth(.9f,1.f,t),z*sinf(f));
    };
    w.fabric(s.n,s.near?26:12,s.trousers,cover);
    if(s.near){
        float angle=side?0:.5f;
        w.tube([&](float t){return cover(angle,t);},[](float){return 1.51f;},s.trousers.dim(.727f),4,14,X);
        if(a.role==TOTE||a.role==GIRL)w.fabric(16,3,s.trousers.dim(1.32f),[&](float u,float t){
            V k=cover(u,.006f+.048f*t);return k+radial(TAU*u)*3.1f;
        });
    }
}
inline void fingers(const Brush& w,const Acting& a,const Suit& s,int side){
    if(a.role==READER){browse(w,a,s,side);return;}
    if((a.role==GIRL||a.role==TOTE)&&side){purchase(w,a,s);return;}
    auto h=w.over(a.hand[side]);
    auto m=s.skin;
    float sign=side*2-1;
    // Local Y follows the extended fingers, +Z lies against the palm.
    h.ball({0,41,0},{32.8f,52,20.45f},m,s.n);
    h.ball({-sign*16,33,11},{21.7f,39.7f,14.3f},m.dim(1.02f),s.n);
    h.pipe({0,-32,0},{0,31,1},24.2f,26.3f,m,s.n);
    for(int j=0;j<4;j++){
        float length=j==0?76.f:j==1?83.f:j==2?77.f:62.f;
        float x=sign*(j-1.5f)*15.21f;
        float y=76-2.48f*sq(j-1.61f);
        float spread=4.f+j*1.3f;
        float curl=.223f+.047f*j;
        float bend=1.831f*curl;
        V base(x,y,0),first(x+.36f*(j-1.5f),y+.565f*length*cosf(curl*.61f),spread+.52f*length*sinf(curl*.63f));
        V end(first.x-.07f*x,first.y+.414f*length*cosf(bend),first.z+.41f*length*sinf(bend));
        h.tube([&](float v){return bezier(base,mix(base,first,.754f),first+(end-first)*.252f,end,v);},
               [&](float v){return (j==3?8.f:9.39f)*(1-.287f*v);},m,s.close?7:5,s.close?6:3,X);
        h.ball(end,{6.7f,6.88f,6.2f},m,s.close?8:6);
    }
    V pad(-37*sign,38,8),tip(-39*sign,75,31);
    h.bend(pad,pad+V(-10*sign,17,8),tip-Y*14,tip,10.21f,m,6,s.close?7:5);
    h.ball(tip,{9.7f,10.2f,10.25f},m,7);
}
inline void sleeve(const Brush& w,const Acting& a,const Suit& s,int side){
    V q=a.shoulder[side],e=a.elbow[side],k=a.hand[side].p;
    bool shortSleeve=a.i==7||a.i==9||a.i==12;
    bool rolled=a.i==1||a.i==2||a.i==4||a.i==6;
    float end=shortSleeve?.559f:rolled?.222f:.035f;
    V arm=norm(q-e),fore=norm(e-k),mid=norm(arm+fore);
    V transverse=norm(cross(arm,fore));
    if(norm2(transverse)<.71f)transverse=a.body.r;
    if(dot(transverse,a.body.r)<0)transverse=-transverse;
    auto layer=[&](float u,float t,float increase=0){
        float phi=TAU*u;
        V p=t<.462f?mix(k,e,t/.462f):mix(e,q,(t-.462f)/.538f);
        V up=t<.462f?norm(mix(fore,mid,smooth(.302f,.462f,t))):norm(mix(mid,arm,smooth(.462f,.631f,t)));
        auto b=upright(p,up,transverse);
        float armpit=smooth(.57f,.86f,t);
        float cuff=bell((t-end-.082f)/.098f);
        float fold=bell((t-.46f)/.093f);
        float sleeve=(39.64f+22.22f*smooth(0,.42f,t)+10.84f*armpit);
        sleeve+=cosf(phi*5+t*5.3f+side)*3.9f;
        sleeve+=sinf(46*t+.8f*sinf(phi*2+.38f)+1.51f*side)*(6.1f*fold+3.78f*cuff);
        sleeve+=3.2f*cosf(3*phi+t*4)+increase;
        if(t>.963f){
            float u=sat((t-.963f)/.19f);
            sleeve*=sqrtf(std::max(0.f,1.f-u*u));
            b.p=mix(e,q,.93122f)+arm*(u*59.7f);
        }
        return b.point(cosf(phi)*sleeve,0,sinf(phi)*sleeve*1.092f);
    };
    w.fabric(s.n,s.near?23:12,s.coat,[&](float u,float t){return layer(u,mix(end,1.154f,t));});
    w.fabric(s.n,4,s.coat.dim(rolled?.774f:.915f),[&](float u,float v){
        return layer(u,mix(end-.015f,end+(rolled?.079f:.0462f),v),4+3*sinf(v*PI));
    });
    w.fabric(s.n,2,s.lining,[&](float u,float v){return layer(u,end-.013f,-22*v+3);});
    if(rolled||shortSleeve){
        w.pipe(k,mix(k,e,shortSleeve?1.f:.661f),24,shortSleeve?39.f:35.f,s.skin,s.n);
        if(shortSleeve)w.ball(e,V(39.5f),s.skin,s.n);
        if(shortSleeve)w.pipe(e,q,44,57,s.skin,s.n);
    }else{
        w.pipe(k,mix(k,e,.48f),25.2f,34.4f,s.shirt,s.n);
    }
    fingers(w,a,s,side);
}
inline void jacket(const Brush& w,const Acting& a,const Suit& s){
    bool girl=a.role==GIRL,coat=a.role==READER||a.i==0||a.i==4;
    auto b=w.over(a.body);
    const float h=coat?-192:girl?-99:-76;
    Course outline[]={{h,190,141,0,-13},{h+7,189,144,0,-10},{h+29,186,136,0,-7},
        {-41,181,135,0,-6},{22,167,125,0,-2},{70,160,118,0,-3},{133,156,113},
        {200,153,116,0,3},{267,166,123,0,3},{353,181,132,0,6},{411,192,126,0,2},
        {491,210,106,0,-3},{524,188,93,0,-9},{543,150,86,0,-9},{560,77,74,0,-4},{565,49,56,0,-5}};
    float phase=a.phase,amount=a.amount;
    int rings=sizeof(outline)/sizeof(outline[0]);
    auto face=[&](float u,float t,float off=0){
        float theta=u*TAU;auto o=station(outline,rings,t);
        float x=cosf(theta),z=sinf(theta),v=t;
        float radius=bell((v-.351f)/.161f);
        float cloth=2.83f*cosf(theta*10.0f+.7f*sinf(14*t)+a.i)+5.66f*cosf(theta*6.0f+2.0f*t+.7f);
        cloth*=1.21f-smooth(.6f,1,t)*.739f;
        cloth+=sin(56.4f*t+1.53f*sinf(theta*2-1.2f)+3.32f*x+amount*.28f*sinf(phase))*(4.8f*radius+1);
        cloth+=3.81f*cosf(theta*4.0f+17*t)*radius;
        cloth+=off;
        float flap=powf(1-t,3.f);
        // Let the hem follow the thigh that is lifting beneath it.
        if(girl||coat){
            V knee=a.body.local(a.knee[x>0?1:0]);
            float rise=smooth(-41.f,269.f,knee.z);
            float fullness=(girl?13.9f:6.1f)+.101f*std::max(0.f,knee.z)*smooth(.02f,.889f,z);
            cloth+=fullness*smooth(.413f,0.f,t);
            o.y+=7.37f*flap*rise;
        }
        float lilt=15.3f*flap*sinf(phase+.67f+theta)*amount;
        return V((o.x+cloth)*x*a.stature+o.x0,
            o.y+flap*(11.1f*x-2.91f*z+6.74f*cosf(3*theta+.29f))+lilt,
            (o.z+cloth)*z+o.z0+1.061f*lilt*flap);
    };
    b.fabric(s.near?s.n*2:14,s.near?35:18,s.coat,[&](float u,float t){return face(u,t);});
    b.fabric(s.near?31:14,3,s.coat.dim(.79f),[&](float u,float t){return face(u,.023f*t,1.82f);});
    b.fabric(s.n,3,s.lining,[&](float u,float t){return mix(face(u,0),V(0,-12,0),t);});
    for(int sign:{-1,1}){
        float x=.25f+.00411f*sign;
        if(!girl)b.fabric(2,s.near?21:10,s.coat.dim(sign>0?1.13f:.849f),[&](float u,float t){
            return face(x+sign*.006f*u,t*.77f,3.3f);
        },false);
        if(coat){
            b.fabric(5,14,s.coat.dim(.748f),[&](float u,float v){
                float x=sign*(v*.049f+.034f*u+.013f*sinf(v*PI));
                return face(.25f+x,.501f+.397f*v,6.2f+u*6.17f);
            },false);
        }
    }
    if(coat||a.i==5){
        b.fabric(10,9,s.shirt,[&](float u,float v){
            return face(.25f+(u-.5f)*(.009f+.088f*v),.52f+.453f*v,9.1f);
        },false);
    }
    if(s.near&&!girl)for(int j=0;j<5;j++)b.ball(face(.25f,.166f+.077f*j,6.93f),V(4.79f),s.lining,7);
    auto neck=b.at(0,539,-1);
    neck.fabric(s.n,4,s.shirt,[&](float u,float t){
        float theta=u*TAU;
        return V(cosf(theta)*(83-14*t),37*t+6*sinf(theta),sinf(theta)*(79-11*t));
    });
    if(girl||a.role==TOTE||a.i==6){
        auto wrap=b.at(0,girl?536:532,-1).over(roll(girl?.096f:-.134f));
        auto wool=girl?paint(0xc0a178,K_TEX):s.shirt;
        auto fold=[&](float u,float t,float raise=0.f){
            float theta=u*TAU;
            float fore=sinf(theta),x=cosf(theta);
            float bias=sin(theta*3+t*1.2f);
            float lag=smooth(-.6f,.8f,fore);
            float across=cosf(theta*6.0f+.37f)*3.271f;
            float height=mix(-22,35,t)-16.33f*lag+8.74f*x+7.83f*bias;
            float r=77.38f+10.67f*sinf(theta*3-2.f*t)+11.f*lag+8.22f*(1-t)+across;
            r+=6.07f*sinf(13*t+sin(theta*2-1.2f)+.81f*fore)+raise;
            return V(x*r,height,fore*(r+9));
        };
        wrap.fabric(43,15,wool,[&](float u,float t){return fold(u,t);});
        for(float t:{.082f,.114f,.808f,.842f})wrap.fabric(39,2,wool.dim(.534f),[&](float u,float v){
            return fold(u,t+.021f*v,1.13f);});
        wrap.fabric(41,4,wool.dim(.962f),[&](float u,float v){
            V p=fold(u,1.f);return mix(p,p*V(.37f,1,.37f)-Y*14.f,v);
        });
    }
}
}
