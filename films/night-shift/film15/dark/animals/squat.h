#pragma once
#include "nacre.h"
namespace animals::driftwood {
// A heavy-clawed Munidopsis. The dorsal aspect is wider through the
// branchial chambers. There are two little gastric protuberances, a spine
// just inside each colourless cornea and a median keel on the rostrum.
struct Miner:Studio{
    const Walker&w;
    Space b;
    Stone dye;
    float L,t,phase;
    int id;
    Miner(Scene&s,const Walker&w):Studio(s,(w.L*3.09f)*detail(s,w.m.f.p),w.k.id==1&&s.shot==dark::PARISH?3:0),
          w(w),b(w.m),dye(w.k.id),L(w.L),t(w.tick),phase(w.phase),id(w.k.id){}
    V carapace(float u,float theta)const{
        float y=cosf(theta),z=sinf(theta);
        float shoulders=ss(.091f,.362f,u)*ss(.776f,.411f,u);
        float width=.327f+.119f*ss(0,.171f,u)+.036f*shoulders-.097f*ss(.727f,1,u);
        float rolled=ss(-.824f,.423f,y);
        float edge=.023f*gaussian((y-.407f)*10.f);
        float taper=ss(.997f,.814f,u)*ss(.0f,.226f,u);
        float tread=sin01(91.64f*u+.416f*sinf(8.22f*z)+z*2.317f);
        float shell=width*(.839f+.161f*rolled)+edge+.0092f*tread*ss(.53f,.773f,u);
        float v=sgnY(y)*powf(abs(y),.708f);
        float side=z*(1.f+.136f*y*y);
        float breadth=.209f+.026f*taper-.068f*ss(.830f,1,u);
        float h=.013f+v*(y>0?breadth:.189f);
        float rim=ss(.047f,.472f,y);
        float groove=u-.414f+.062f*cosf(4.87f*z);
        float chambers=.022f*gaussian((abs(z)-.524f)*6.471f)*gaussian((u-.677f)*5.16f);
        float crest=.044f*gaussian(z*8.1f)*ss(.589f,.028f,u);
        h+=rim*(crest+chambers-.021f*gaussian(groove*28.66f)+.009f*tread);
        h+=.019f*gaussian((u-.281f)*8.621f);
        float x=-.502f+.962f*u+.056f*ss(.196f,0.f,u)*sq(z)-.079f*q4(z)*ss(.687f,.991f,u);
        return b.at(x,h,side*shell);
    }
    static float sgnY(float y){return y<0?-1.f:1.f;}
    void armour()const{
        int n=g.q>=3?g.steps*3+4:g.steps+2;
        net(s,n,g.rings+3,dye.shell,[&](float u,float v)->Point{
            float a=v*TAU;
            return {carapace(u,a),{u,cosf(a),sinf(a)}};
        });
        lens(b,{-.405f,.005f,0},{.132f,.206f,.348f},dye.merus,g.rings+3);
        lens(b,{.293f,-.028f,0},{.216f,.149f,.336f},dye.ventral,g.rings);
        lens(b,{-.096f,-.113f,0},{.387f,.115f,.293f},dye.ventral,g.rings);
        if(g.q==0)return;
        if(g.q>=2){
            for(int j=0;j<4;j++){
                float u=.665f+.086f*j;
                for(int side:{-1,1}){
                    float a=.056f+.087f*h(j,id,side);
                    thread(s,g.steps,max(3,g.sides-4),dye.merus,[&](float t){
                        return carapace(u+.022f*sinf(4.974f*t+j*.763f),side*(a+t*1.073f));
                    },[&](float t){return L*(.0031f+.0097f*arc(t,0,.29f,.71f,1));});
                }
            }
            for(int i=0;i<23+19*g.q;i++){
                float u=.052f+.54f*h(i,id,87);
                float theta=(h(i,id,54)-.5f)*2.313f;
                float radius=L*(.0068f+.0135f*sq(h(i,id,186)));
                V p=carapace(u,theta)-b.dir(0,.005f);
                s.ball(p,b.f.a*(radius*1.278f),b.f.b*(radius*.812f),b.f.c*radius,i%3?dye.merus:dye.carpus,5,3);
            }
        }
        for(int side:{-1,1}){
            // Lateral teeth form a shallow irregular saw along the orbit.
            for(int j=0;j<(g.q<2?6:13);j++){
                float u=(j+.55f)/(g.q<2?6:13);
                float x=.081f+.807f*u;
                float r=(.017f+.0128f*h(j,id,side))*(j==0?1.331f:1.f);
                V p=carapace(x,side*1.236f);
                V d=b.dir(-r*1.257f,r*(.673f+.416f*h(j,823)),side*(1.258f+.734f*h(j,id,631))*r);
                spike(p-d*.3f,p+d,r*L*.643f,.00119f*L,dye.thorn,max(3,g.sides-3));
            }
            if(g.q>=2){
                V ep=carapace(.264f,.349f*side);
                s.ball(ep,L*.0351f,dye.shell,7,4);
                for(int j=-1;j<=1;j++){
                    float v=.0198f*j*side;
                    spike(ep+b.dir(.013f,.0097f,v),ep+b.dir(-.037f,.058f-.009f*abs(j),v*1.261f),
                        .0137f*L,.00087f*L,dye.thorn,4);
                }
            }
        }
    }
    void nose()const{
        auto cap=[&](float u,float a){
            float root=ss(.044f,.925f,u);
            float width=.005f+.146f*(.109f*u+.877f*u*u);
            float depth=.004f+.098f*root;
            float z=width*sinf(a);
            return b.at(-.846f+.52f*u,.149f+.046f*u+depth*(cosf(a)-.633f)+.027f*sq(1-u),z);
        };
        net(s,g.steps+2,max(5,g.rings-3),dye.merus,[&](float u,float v)->Point{
            float a=TAU*v;return {cap(u,a),{u,cosf(a),sinf(a)}};
        });
        if(!g.q)return;
        thread(s,g.steps+1,max(3,g.sides-2),dye.ridge,[&](float u){return cap(u,0);},
            [&](float v){return L*(.001f+.015f*sinf(PI*v));});
        if(g.q>=2)for(int j=0;j<8;j++){
            float u=.233f+.084f*j;
            V p=cap(u,0);
            spike(p,p+b.dir(-.039f,.028f,0),L*.0124f,L*.00087f,dye.thorn,4);
        }
    }
    void sensilla(int side)const{
        float nod=.01f*sinf(.72f*t+side*1.437f);
        V eye=b.at(-.606f,.104f+nod,side*.19f);
        V root=b.at(-.418f,.057f,side*.161f);
        spike(root,eye,L*.095f,L*.069f,dye.merus,max(5,g.sides));
        float r=.0624f*L;
        s.ball(eye,b.f.a*(r*.891f),b.f.b*r,b.f.c*(r*1.018f),dye.eye,max(6,g.rings-2),max(4,g.steps-1));
        V spur=eye+b.dir(.084f,.014f,-side*.065f);
        spike(spur,eye+b.dir(-.109f,.061f,-side*.049f),L*.046f,L*.00197f,dye.ridge,g.sides);
        if(!g.q)return;
        for(int j=0;j<3;j++){
            float d=.132f+.084f*j;
            V a=b.at(-.471f,.056f,d*side);
            spike(a,a+b.dir(-.106f+.03f*j,.117f,.052f*side),L*.036f,L*.001f,dye.thorn,g.sides);
        }
        // The peduncles begin separately under the medial eyespine.
        V basal=b.at(-.437f,.03f,side*.327f);
        V neck=b.at(-.538f,.003f,side*.373f);
        V base=b.at(-.584f,.054f,side*.475f);
        spike(basal,neck,L*.076f,L*.052f,dye.merus,g.sides);
        spike(neck,base,L*.054f,L*.028f,dye.ridge,g.sides);
        float arc=.48f+.31f*sin01(t*.683f+side*1.34f)+.083f*cosf(t*.942f+side);
        float sweep=.24f*sinf(t*.621f+side*.365f)+.176f*cosf(t*.431f-side*.938f);
        float elevate=.273f+.145f*sinf(t*.79f+side*.593f);
        V a=base+b.dir(-.537f,.276f,side*arc*.603f);
        V u=base+b.dir(-1.237f,elevate+.379f,side*(arc*1.531f-.061f*sweep));
        V d=base+b.dir(-1.716f-.423f*h(id,side),elevate+sweep+.042f,
                   side*(.879f*arc+.326f*sinf(t*.457f+1.778f*side)));
        bool shadow=s.shadow;s.shadow=false;
        float radius=max(.003f,1.057f/g.size);
        palpus(base,a,u,d,L*(.014f+.17f*radius),L*radius,dye.antenna,g.steps+5);
        for(int j=0;j<2;j++){
            V start=b.at(-.518f,.017f,side*(.084f+.196f*j));
            float flick=.146f*sinf(1.858f*t+j+side*1.441f)+.04f*cosf(t*5.318f+j);
            palpus(start,start+b.dir(-.24f,.018f,side*.068f),
                   start+b.dir(-.53f,.096f+flick,side*.083f),
                   start+b.dir(-.724f-.167f*j,.127f+flick*1.64f,side*(.215f-.164f*j)),
                   L*.0181f,L*radius*.813f,dye.antenna,g.steps+3);
        }
        s.shadow=shadow;
    }
    void abdomen()const;
    void stride(int i,const Limb& before)const;
    void chela(int side,const Walker& before)const;
    void feed(int side)const;
    void draw()const;
};
}
