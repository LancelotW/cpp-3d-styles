#pragma once
#include "caridea.h"
namespace animals::driftwood {
// Six separately rotating abdominal somites. On the second segment the
// ventral side plates cover both neighbours. Narrower dorsal gaps roll
// open over the third hinge as the tail folds underneath the chest.
struct Pleon{
    const Caridea&cr;
    const Stroke&e;
    const ShrimpTone&dye;
    const Grade&g;
    Scene&s;
    Space ring[6];
    Space base;
    static constexpr float span[]={.065f,.0835f,.0833f,.0688f,.066f,.117f};
    static constexpr float height[]={.074f,.0748f,.0731f,.0682f,.055f,.041f,.0194f};
    static constexpr float depth[]={.059f,.0623f,.0578f,.0533f,.0448f,.0341f,.0168f};
    Pleon(const Caridea&cr):cr(cr),e(cr.e),dye(cr.dye),g(cr.g),s(cr.s){
        static constexpr float bend[]={.132f,.166f,.028f,-.157f,-.253f,-.361f};
        static constexpr float load[]={.176f,.36f,.648f,1.255f,1.896f,2.341f};
        Space b=cr.b;
        V a=b.at(.314f,.0176f,0);
        for(int i=0;i<6;i++){
            float u=(i+1)/6.f;
            float bendTo=bend[i]-e.effort*load[i]+e.reflex*(.088f+.156f*u)+
                .093f*sinf(1.0664f*e.tick+.235f-i*.65f)*u;
            float yaw=u*(.096f*sinf(.928f*e.tick-.68f*i)+.113f*e.effort*sinf(e.tick));
            ring[i]=b.pitch(bendTo).yaw(yaw);
            ring[i].f.p=a;a=ring[i].at(span[i]);
        }
        base=ring[5].pitch(-.337f*e.effort+.082f*sinf(.83f*e.tick)).moved({span[5],0,0});
        base.f.p=a;
    }
    V shell(int i,float x,float a)const{
        float y=cosf(a),z=sinf(a);
        float top=mix(height[i],height[i+1],x),width=mix(depth[i],depth[i+1],x);
        float side=arc(y,-1,-.767f,-.067f,.474f);
        float plate=sin01(PI*x-.5f*PI);
        float dome=.0036f*sinf(PI*x)+.0021f*gaussian((x-.875f)*13.97f);
        float q=ss(.006f,.224f,x)*ss(.966f,.783f,x);
        float cover=i==1?.022f:.0062f;
        float overlap=.0135f+.0091f*e.effort*ss(.0f,.785f,y);
        float remnant=.008f*(y-.79f*side);
        float u=mix(-overlap-.47f*cover*side,span[i]+.007f+cover*side,x);
        float cheek=(i==1?.0083f:i==5?.0016f:.0031f);
        float keel=(i==2?.00462f:.00232f)*q8(max(0.f,y))*(1.17f-.64f*x);
        float ribs=.0029f*side*(.71f+.42f*plate);
        float extra=cheek*side+.0037f*ss(.711f,.981f,x);
        return ring[i].at(u+remnant,y*(top+dome)+keel-.014f*q*side,z*(width+dome+ribs+extra));
    }
    void segment(int i)const{
        float L=e.L;
        Space k=ring[i];
        Mat plate(dye.grey*(1.054f-.043f*i),.56f,SOMITE,.307f,.249f);
        int n=g.q>=2?g.steps+1:g.steps;
        net(s,n,g.rings,plate,[&](float u,float v)->Point{
            float a=TAU*v;
            return {shell(i,u,a),{i+1.0001f+.9998f*u,cosf(a),sinf(a)}};
        });
        if(g.q>=2){
            thread(s,g.rings+3,max(3,g.sides-3),dye.ridge,
                [&](float u){return shell(i,.916f,TAU*u);},
                [&](float u){return L*(.00177f+.00072f*sinf(PI*u));},k.f.a);
            if(g.q>=3){
                for(int side:{-1,1}){
                    V hook=shell(i,.73f,(2.12f+.09f*i)*side);
                    cr.spike(hook,hook+k.dir(.019f,-.012f,.004f*side),L*.00221f,L*.00025f,dye.ridge,4);
                    cr.spike(hook,hook+k.dir(.0084f,-.014f,.003f*side),L*.00167f,L*.00026f,dye.lens,3);
                }
            }
        }
        // A darker membrane remains visible at the hinge through deep
        // flexion of the abdomen.
        if(g.q&&i>1){
            cr.lens(k,{.009f,.002f,0},{.032f,height[i]*.928f,depth[i]*.896f},
                dye.gill,max(6,g.rings/2+1),4);
        }
    }
    void swimmeret(int i,int side)const{
        Space k=ring[i];
        float stroke=e.skate-1.187f*i+.139f*side;
        float up=sin01(stroke);
        float fold=mix(.256f+.667f*up,1.f,.76f*e.effort);
        V attach=k.at(span[i]*.352f,-height[i]*.54f,side*depth[i]*.48f);
        V joint=attach+k.dir(.025f+.024f*up,-.056f+.021f*fold,side*(.019f+.014f*sin01(stroke-.42f)));
        V to=joint+k.dir(.028f+.06f*fold,-.067f+.052f*fold,side*(.019f+.0127f*fold));
        cr.spike(attach,joint,e.L*.0081f,e.L*.0048f,dye.gill,max(3,g.sides-3));
        V w=un(cross(to-joint,k.f.c));
        cr.petal(joint,to,w*(e.L*.0116f),k.dir(.008f,0,side*.005f),dye.fan,e.L,.549f);
        if(g.q>=2){
            V d=to+k.dir(-.017f,-.004f,-.029f*side);
            cr.petal(joint,d,w*(e.L*.0083f),k.dir(.011f,0,side*.007f),dye.gill,e.L,.43f);
            if(g.q>=3)for(int j=0;j<5;j++){
                V start=mix(joint,to,.23f+.149f*j)-w*(e.L*.0069f);
                cr.spike(start,start+k.dir(.015f,-.013f,.006f*side),e.L*.0009f,e.L*.00005f,dye.ivory,3);
            }
        }
    }
    void fan()const{
        float L=e.L;
        float arch=.619f+.196f*e.effort+.186f*sin01(.742f*e.tick);
        for(int i=-2;i<=2;i++){
            float fin=abs(i)*.5f;
            V root=base.at(-.028f+.026f*fin,.002f-.009f*fin,.0054f*i);
            V end=base.at(.157f-.029f*fin,-.014f-.007f*fin,.054f*i*arch);
            V w=base.dir(-.0059f*i,.002f*i,.016f+.009f*fin);
            V lift=base.dir(.007f,.0111f+.0053f*fin,.001f*i);
            cr.petal(root,end,w,lift,dye.fan,L,i==0?.223f:.831f);
            if(g.q>0){
                auto keel=[&](float u){return mix(root,end,u)+lift*(4.f*u*(1-u));};
                thread(s,g.steps,max(3,g.sides-3),i?dye.ridge:dye.brown,keel,[&](float u){return L*mix(.00371f,.00094f,u);});
            }
            if(g.q>=3){
                for(int j=-3;j<=3;j++){
                    float u=j/3.f;
                    V h=end+w*(.59f*u);
                    V source=mix(root,end,.661f)+lift*.76f+w*(.75f*u);
                    cr.spike(source,h,L*.00111f,L*.00031f,dye.ivory,3);
                }
            }
        }
    }
};
inline void Caridea::draw()const{
    bool sh=s.shadow;V old=s.velocity;
    s.shadow=sh&&(g.size>9.f);
    s.velocity=e.v;
    carapace();
    rostrum();
    for(int side:{-1,1}){
        eyes(side);
        feeding(side);
    }
    Pleon model(*this);
    for(int j=0;j<6;j++){
        model.segment(j);
        if(j<5&&(g.q>0||j%2==0))for(int side:{-1,1})model.swimmeret(j,side);
    }
    model.fan();
    s.shadow=sh;s.velocity=old;
}
}
