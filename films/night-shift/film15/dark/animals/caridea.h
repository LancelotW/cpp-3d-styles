#pragma once
#include "glass.h"
namespace animals::driftwood {
// Drawn from a point halfway between the eye stalks. Premature flexion in
// front of the abdominal hinge folds the legs before the tail stroke, and
// the fine flagella keep drifting after the animal has stopped.
struct Stroke {
    int id;
    float t,tick,effort,reflex,comb,skate,filter,lean,roll;
    V p,v,a,up;
    float L;
    Stroke(int k,float t,float size,V at,V aft,V velocity,float curl=0.f,float release=0.f):id(k),t(t),effort(curl),reflex(release),p(at),v(velocity),a(un(aft)),up(Y),L(size){
        float seed=h(k,77)*TAU;
        tick=(t-140.f)*(4.313f+2.494f*h(k,57))+seed;
        skate=6.13f*tick+.614f*sinf(1.551f*tick+.647f)+seed;
        filter=3.012f*tick+1.062f*sinf(1.184f*tick+seed);
        comb=.31f+.56f*sin01(tick*.706f+seed)+.077f*cosf(tick*2.035f);
        lean=.071f*sinf(tick*.786f)+.048f*sinf(tick*1.47f);
        roll=.043f*sinf(tick)+.086f*cosf(tick*.434f)+.068f*sin01(1.762f*tick)*curl;
    }
    Space base()const{
        Space b=local(p,a,up,L);
        b.f.c=b.f.c*cosf(roll)-b.f.b*sinf(roll);b.f.b=un(cross(b.f.c,b.f.a));
        return b;
    }
};
struct Caridea:Studio{
    const Stroke&e;
    Space b;
    ShrimpTone dye;
    Caridea(Scene&s,const Stroke&e):Studio(s,e.L*detail(s,e.p),e.id==1?3:0),e(e),b(e.base()),dye(e.id,e.id==1?.914f:1.f){}
    V mantle(float u,float theta)const{
        float y=cosf(theta),z=sinf(theta);
        float radius=sqrtf(sat(1.f-sq(.894f*(2.f*u-1.f))));
        float f=ss(.0f,.271f,u);
        float v=ss(.711f,.96f,u);
        float rise=.015f+.0069f*sinf(2.527f*u);
        float depth=(.054f+.027f*radius)*(.673f+.32f*f+.088f*v);
        float width=(.043f+.033f*radius)*(.839f+.142f*f+.031f*v);
        float cheek=gaussian((y+.424f)*4.211f)*arc(u,.022f,.138f,.69f,.93f);
        float scoop=ss(.198f,.01f,u)*gaussian((y-.19f)*2.79f);
        float plate=ss(.749f,.992f,u)*(.0128f+.0132f*y*y-.0073f*y);
        float lip=gaussian((u-.963f)*51.f)*.00262f;
        float x=-.0111f+.376f*u-.0232f*ss(.227f,0,u)*ss(.241f,.821f,y)+.023f*scoop-plate;
        return b.at(x,rise+(depth+lip)*y-.0152f*cheek, (width+.0046f*cheek+.0038f*lip)*z);
    }
    void carapace()const{
        int slices=g.steps*2+2;
        Mat back(dye.grey,.532f,SHIELD,.277f,.326f);
        net(s,slices,g.rings,back,[&](float u,float v)->Point{
            float a=v*TAU;
            return {mantle(u,a),{.00001f+.9999f*u,cosf(a),sinf(a)}};
        });
        lens(b,{.016f,.009f,0},{.038f,.047f,.049f},dye.gill,max(6,g.rings-2));
        if(g.q>1){
            thread(s,g.rings+5,4,dye.ridge,[&](float t){return mantle(.982f,t*TAU);},[&](float t){return b.L*(.0025f+.0006f*cosf(3.28f*t));},b.f.a);
            for(int side:{-1,1}){
                thread(s,g.steps*2,4,dye.ridge,[&](float u){return mantle(.062f+.904f*u,side*(2.333f+.334f*sinf(PI*u)));},
                    [&](float u){return b.L*(.0014f+.0023f*sinf(PI*u));});
                if(g.q>2){
                    thread(s,g.steps,3,dye.lens,[&](float u){return mantle(.928f-.188f*u+.047f*sinf(PI*u),side*(.534f+1.685f*u));},
                         [&](float u){return b.L*(.0012f+.0015f*sinf(PI*u));});
                    for(int j=0;j<4;j++){
                        float q=.313f+.123f*j;
                        V start=mantle(q,side*2.381f);
                        spike(start,start+b.dir(.0164f,-.022f,.008f*side),b.L*.00273f,b.L*.00025f,dye.ridge,4);
                    }
                }
            }
        }
    }
    void rostrum()const{
        auto beak=[&](float t){
            float y=.048f+.043f*t-.031f*sinf(3.157f*t);
            return b.at(-.244f+.361f*t,y,0);
        };
        if(!g.q){spike(beak(.026f),beak(.951f),b.L*.003f,b.L*.018f,dye.ivory,3);return;}
        net(s,g.steps+4,max(4,g.rings-4),dye.ridge,[&](float u,float v)->Point{
            float a=TAU*v;
            float d=.0021f+.0176f*ss(.04f,.772f,u);
            V p=beak(u)+b.dir(0,d*cosf(a),(.00116f+.0041f*u)*sinf(a));
            return {p,{u,cosf(a),sinf(a)}};
        });
        if(g.q<2)return;
        for(int j=0;j<10;j++){
            float t=.191f+.075f*j+.011f*h(j,e.id);
            float rise=.001f+.0172f*ss(.06f,.763f,t);
            V start=beak(t)+b.dir(0,rise*.783f,0);
            float tip=.0114f+.0095f*h(j,881);
            spike(start,start+b.dir(-tip,tip*.681f,0),b.L*.00222f,b.L*.0001f,dye.ivory,4);
        }
        for(int j=0;j<2;j++){
            V start=beak(.103f+.069f*j)-b.dir(0,.0021f,0);
            spike(start,start+b.dir(-.012f,-.005f,0),b.L*.00163f,b.L*.0002f,dye.ivory,3);
        }
    }
    V eye(int side)const{return b.at(-.011f,.023f+.0036f*sinf(e.tick+side*1.184f),side*.0645f);}
    void eyes(int side)const{
        V pod=eye(side);
        V base=b.at(.032f,.0081f,side*.021f);
        spike(base,pod,.0198f*b.L,.0128f*b.L,dye.lens,max(5,g.sides));
        V outward=un(pod-base),t=un(cross(b.f.b,outward)),up=un(cross(outward,t));
        float r=b.L*(.0279f+.0022f*h(e.id,79));
        if(g.q>1)s.ball(pod-outward*(r*.264f),t*(r*1.048f),up*r,outward*r*.751f,dye.ridge,g.rings,max(4,g.rings/2));
        s.ball(pod,t*(r*.983f),up*(r*1.027f),outward*(r*.922f),dye.eye,max(5,g.rings),max(4,g.rings/2));
        // Scaphocerite and two branches of the antennule are fixed to
        // separate peduncles, well below the dark revolving eyes.
        if(g.q<1)return;
        V a=b.at(.022f,-.031f,side*.039f),c=b.at(-.128f,-.027f,side*.048f);
        petal(a,c,b.dir(0,.003f,.0182f*side),b.dir(0,.0054f,0),dye.fan,b.L,.63f);
        spike(a,c,.011f*b.L,.0036f*b.L,dye.quill,max(4,g.sides-1));
        spike(c,c+b.dir(-.024f,.006f,0),.0036f*b.L,.00013f*b.L,dye.ivory,4);
        V stalk=b.at(-.073f,.002f,.021f*side);
        spike(b.at(.002f,.012f,.018f*side),stalk,.0098f*b.L,.0058f*b.L,dye.ridge);
        if(g.q>2)for(int j=0;j<5;j++){
            V q=mix(a,c,(j+.521f)*.144f);
            spike(q,q+b.dir(-.036f,.0037f-.0026f*j,side*.017f),b.L*.00124f,b.L*.00017f,dye.ivory,3);
        }
        float wave=e.tick*.824f+.743f*side;
        float u=.069f*sinf(wave)+.013f*cosf(2.288f*wave);
        float lag=.052f*sinf(wave-1.147f)+.037f*cosf(2.17f*wave+.278f);
        float fly=.164f*e.reflex-.111f*e.effort;
        float lower=.137f*sinf(.653f*wave-.712f)+.13f*sinf(.462f*wave+.54f)*side;
        float reach=.853f+.348f*h(e.id,side,233);
        float penumbra=1.f/g.size;
        float root=e.id==1?max(.00338f,.639f*penumbra):.00267f+.13f*penumbra;
        float distal=e.id==1?max(.00218f,.464f*penumbra):.00057f+.20f*penumbra;
        bool old=s.shadow;s.shadow=false;
        palpus(a,b.at(-.348f,-.137f+u,.129f*side),b.at(-.572f,-.291f+lag+.38f*fly,.272f*side),
            b.at(-reach,-.163f+lower+fly,(.374f+.063f*lag)*side),
            b.L*root,b.L*distal,dye.quill,g.steps+4);
        for(int k=0;k<(g.q>=2?2:1);k++){
            V tip=b.at(k?-.392f:-.658f,.073f+u+.091f*k+lag+fly,
                 side*(.076f+.147f*k+.126f*e.comb));
            V v=tip-stalk;
            palpus(stalk,stalk+.37f*v+b.dir(0,.057f,0),stalk+.747f*v+b.dir(.061f,u+.031f,side*.012f),tip,
                b.L*root*.944f,b.L*distal*.926f,dye.ivory,g.steps+3);
        }
        s.shadow=old;
    }
    void feeding(int side)const{
        float t=e.filter+.886f*side;
        if(g.q>=2){
            for(int j=0;j<3;j++){
                float u=t*1.389f+j*1.251f;
                V a={.069f+.021f*j,-.038f,side*.038f};
                V d={-.024f+.009f*j+.024f*sinf(u),-.071f-.012f*j+.029f*sinf(u-.651f),side*(.028f+.021f*sin01(u+.861f))};
                V c={.021f+.016f*j,-.098f-.007f*j+.012f*cosf(u),side*.061f};
                palpus(b.on(a),b.on(c),b.on(c+V(-.012f,-.009f,0)),b.on(d),b.L*.0061f,b.L*.00256f,dye.leg,g.steps);
            }
        }
        float fold=ss(.024f,.961f,e.effort+.51f*e.reflex);
        for(int j=0;j<5;j++){
            float u=t*.653f+1.157f*j,over=sin01(u),x=.104f+.046f*j;
            float forward=-.167f+.075f*j;
            float reach=j<=1?.088f+.028f*sin01(1.38f*t+j):.138f+.019f*sin01(u);
            V base(x,-.043f,side*.046f);
            V carpus(x+forward*.494f-.028f*over,-.103f+.021f*over,side*(.088f+.018f*sin01(u)));
            V knee(x+forward*.942f+.013f*cosf(u),-.161f+.027f*cosf(u+.911f),side*(.082f+.053f*over));
            V paw(x+forward+.021f*(j-1)+.018f*over,-.091f-reach+.024f*sinf(u),side*(.057f+.046f*over+.004f*j));
            if(j<2){
                float sweep=sin01(t*1.086f+j*.65f);
                paw.x-=.03f*sweep;
                paw.y+=.094f*q4(sweep);
                paw.z*=.522f;
                knee.y+=.032f*sweep;
            }
            float bend=fold*(j<2?.58f:1.f);
            carpus=mix(carpus,base+V(.041f,-.048f,.017f*side),bend);
            knee=mix(knee,base+V(.096f,-.088f,.024f*side),bend);
            paw=mix(paw,base+V(.184f,-.102f,.027f*side),bend);
            float rad=j<2?.0066f:.0051f;
            Mat inner=j<2?dye.ridge:dye.leg;
            spike(b.on(base),b.on(carpus),b.L*rad*1.257f,b.L*rad,inner,max(3,g.sides-2));
            if(!g.q){spike(b.on(carpus),b.on(paw),b.L*rad,b.L*.0011f,dye.ivory,3);continue;}
            stem(b,carpus,.5f*(carpus+knee)+V(.007f,-.004f,0),knee,rad,rad*.681f,dye.leg);
            stem(b,knee,.5f*(knee+paw)+V(-.006f,-.009f,0),paw,rad*.772f,rad*.413f,dye.ivory);
            if(g.q>=2){
                endcap(b.on(carpus),b.L*rad*1.206f,dye.ridge);
                V digit=paw+V(-.023f,.0067f,-.006f*side);
                spike(b.on(paw),b.on(digit),b.L*rad*.613f,b.L*.00034f,dye.leg,4);
                if(j<2){
                    digit.y+=.0039f+.012f*sin01(t+j);
                    spike(b.on(paw),b.on(digit),b.L*rad*.595f,b.L*.00061f,dye.ridge,4);
                }
            }
        }
    }
    void draw()const;
};
}
