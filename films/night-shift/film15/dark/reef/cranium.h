#pragma once
#include "bone.h"

namespace reef {
inline V headPoint(const Pose&p,float x,float y,float z,float high,float spread=0){
    V a=p.section(x).at(y,z);
    float k=ss(.39f,.99f,p.loss),r=old(p);
    V b=a;
    b.x+=.058f*z*r;
    b.z+=spread*(.681f+.317f*r)+.046f*sinf(.972f*x)*r;
    float lip=dark::bed(b.x,b.z);
    b.y=lip+high*(1.f-.117f*r)+.021f*z;
    return mix(a,b,k);
}
inline V jawLine(const Pose&p,float t,int side){
    float x=mix(-6.883f,-3.041f,t);
    float r=ss(.006f,.192f,t),root=ss(.588f,.979f,t);
    float y=.126f-.394f*ss(.008f,.48f,t)-.107f*sinf(PI*t);
    float breadth=(.092f+.777f*powf(t,.557f))*(1.f+.146f*sinf(PI*t));
    float height=.072f+.117f*r+.129f*root+.027f*sinf(3.83f*t);
    float splay=.123f+.364f*sinf(2.8f*t)+.071f*root;
    V c=headPoint(p,x,y,breadth*side,height,splay*side);
    c.x+=(side<0?-.049f:.035f)*progress(p)*r;
    return c;
}
inline void mandible(Scene&s,int side){
    const auto&p=s.pose; int id=24731+side;
    vector<Ring>rings;
    int n=s.shot==dark::CITY?62:46;
    for(int j=0;j<=n;j++){
        float u=j/float(n);
        V v=jawLine(p,u,side);
        V t=un(jawLine(p,min(1.f,u+.002f),side)-jawLine(p,max(.0f,u-.002f),side));
        V b=axial(Z,t),a=cross(b,t);
        float angle=side*(.095f+.427f*sinf(2.14f*u))+.079f*cosf(4.5f*u);
        float base=.104f+.024f*sinf(5.31f*u)+.143f*ss(.659f,.945f,u);
        float w=(.066f+.052f*ss(.022f,.29f,u)+.021f*ss(.77f,.973f,u))*(1-.14f*cosf(9.71f*u));
        float tip=.6f+.4f*ss(.001f,.066f,u);
        float root=1-.134f*ss(.958f,1.f,u);
        rings.push_back({v,revolve(b,a,angle),revolve(a,-b,angle),w*tip,base*root*tip});
    }
    loft(s,rings,16,bone(id,jawplate,1.02f),id,.061f);
    V c=jawLine(p,.881f,side);
    V hinge=jawLine(p,.992f,side);
    V hook=c+V(.163f,.319f,.019f*side);
    loftCurve(s,X,{{c,.194f,.091f},{mix(c,hook,.53f),.13f,.074f},{hook,.047f,.032f}},4,9,bone(id+27,plate),id+27);
    heft(s,hinge+Y*.077f,Y*.166f,Z*.173f,X*.137f,bone(id+32,joint),id+32,13,7,.84f);
    for(int i=0;i<8;i++){
        float t=.048f+i*.062f+.021f*h(i,side,47);
        V v=jawLine(p,t,side);
        float w=(.074f+.051f*ss(.016f,.329f,t))*(1-.14f*cosf(9.71f*t));
        V dim=V(.007f+.006f*h(i,332),.007f,.004f);
        V along=un(jawLine(p,t+.024f,side)-jawLine(p,t-.024f,side));
        V out=un(cross(along,Y))*float(side);
        s.ball(v+out*(.904f*w)-Y*.035f,along*dim.x,Y*dim.y,out*dim.z,
               Mat(rgb(58,47,36),.082f,code(pit,id+913+i),.97f),6,3);
    }
}
inline void rostrum(Scene&s,int side){
    const auto&p=s.pose;int id=10501+side;
    auto section=[&](float t,float y){
        float x=-6.843f+3.36f*t;
        float width=.051f+.738f*powf(max(.0001f,t),.599f)-.048f*gaussian((t-.827f)*5.1f);
        float root=ss(.371f,1.f,t);
        float gap=.012f+.087f*ss(.34f,.76f,t)+.062f*gaussian((t-.855f)*12.f);
        float z=mix(gap,width,y);
        float roof=.216f+.122f*t+.249f*root-.136f*y+.073f*(1.f-y)*sinf(PI*t);
        float height=.183f+.246f*t+.367f*root+.107f*sinf(PI*t)-.244f*y*y*ss(.035f,.749f,t);
        return headPoint(p,x,roof,z*side,height,.051f*y*side);
    };
    vector<Ring>rows,arch;
    for(int j=0;j<=48;j++){
        float t=j/48.f;
        V a=section(t,.02f),b=section(t,1.f);
        V u=un(b-a);
        V v=un(cross(u,X))*float(side);
        float h=.036f+.082f*ss(.063f,.47f,t)+.031f*ss(.851f,1.f,t);
        float w=len(b-a)*.519f;
        rows.push_back({mix(a,b,.497f),u,v,w,h});
        arch.push_back({a+Y*(h*.613f),u,v,.033f+.066f*ss(0.f,.77f,t),h*.737f});
    }
    loft(s,rows,15,bone(id,plate,.927f),id,.047f);
    loft(s,arch,10,bone(id+18,palate,1.11f),id+18,.046f);
    vector<Knot>lips;
    for(int j=0;j<8;j++){
        float u=.035f+.131f*j;
        V a=section(u,.969f)-Y*.034f;
        lips.push_back({a,.021f+.041f*u,.045f+.035f*u});
    }
    loftCurve(s,Y,lips,3,7,bone(id+33,collar,.961f),id+33,.096f);
    // Upper jaw meets the expanded side of the cranium over the orbit.
    float k=side;
    V a=section(.704f,.791f)-Y*.073f,mid=section(.917f,.822f)-Y*.016f;
    V b=headPoint(p,-3.399f,.184f,.901f*k,.627f,.056f*k);
    V spur=headPoint(p,-3.191f,.123f,.927f*k,.562f,.077f*k);
    V rear=headPoint(p,-2.972f,.214f,.813f*k,.611f,.081f*k);
    V root=headPoint(p,-3.091f,.207f,.273f*k,.731f);
    loftCurve(s,Y,{{a,.059f,.061f},{mix(a,mid,.398f)+Y*.021f,.137f,.144f},
              {mid,.201f,.166f},{b,.118f,.101f},{spur,.052f,.065f}},4,13,
              bone(id+213,plate),id+213);
    loftCurve(s,Y,{{root,.242f,.206f},{mix(root,rear,.563f)+Y*.147f,.185f,.166f},{rear,.104f,.094f},{spur-Y*.061f,.043f,.035f}},
              4,11,bone(id+225,jawplate),id+225);
    V base=headPoint(p,-3.61f,-.12f,.37f*k,.429f,.064f*k);
    V edge=headPoint(p,-3.164f,-.204f,.79f*k,.351f,.116f*k);
    loftCurve(s,Y,{{base,.126f,.094f},{mix(base,edge,.51f)-Y*.068f,.081f,.058f},{edge,.069f,.038f},{rear-Y*.083f,.048f,.047f}},
              4,9,bone(id+316,plate,.915f),id+316);
}
inline void head(Scene&s){
    auto&p=s.pose;
    if(!near(s,V(-4.83f,.7f,0),3.51f))return;
    for(int side:{-1,1}){mandible(s,side);rostrum(s,side);}
    V jointCentre=vertebra(p,0);
    V centre=headPoint(p,-3.385f,.273f,0,.739f);
    V top=headPoint(p,-3.319f,.81f,0,1.275f);
    V ridge=headPoint(p,-4.351f,.649f,0,.865f);
    V base=headPoint(p,-3.378f,-.157f,0,.26f);
    V front=headPoint(p,-3.928f,.154f,0,.522f);
    V snout=headPoint(p,-6.823f,.192f,0,.127f);
    heft(s,centre+Y*.031f,Z*.552f,Y*.426f,X*.514f,bone(7881,plate,.929f),7881,19,12,.761f);
    heft(s,mix(centre,base,.57f),Z*.47f,Y*.26f,X*.431f,bone(7121,palate,.87f),7121,15,9,.673f);
    loftCurve(s,Z,{{ridge,.143f,.077f},{mix(ridge,top,.49f),.344f,.145f},
        {top-Y*.096f,.452f,.127f},{mix(top,jointCentre,.55f),.327f,.116f},
        {jointCentre-X*.106f,.18f,.091f}},4,15,bone(7131,plate,1.08f),7131,.069f);
    loftCurve(s,Z,{{snout,.061f,.046f},{mix(snout,front,.59f)+Y*.071f,.102f,.133f},
        {front,.16f,.197f},{base,.296f,.143f},{jointCentre-Y*.18f,.176f,.102f}},
        5,11,bone(7142,palate,.92f),7142,.057f);
    for(int sign:{-1,1}){
        V q=jointCentre-X*.113f+Z*(sign*.126f);
        heft(s,q,X*.104f,Z*.092f,Y*.16f,bone(7169+sign,joint),7169+sign,10,7);
        V groove=ridge+Z*(sign*.111f);
        V shoulder=centre+V(.061f,.141f,.437f*sign);
        loftCurve(s,Y,{{groove,.079f,.113f},{mix(groove,shoulder,.58f)+Y*.037f,.12f,.138f},
                    {shoulder,.164f,.129f},{q,.173f,.061f}},4,9,bone(7301+sign,plate),7301+sign,.062f);
    }
}
inline void remnants(Scene&s){
    auto&p=s.pose;
    const float k=progress(p);
    for(int side:{-1,1}){
        // Slender paired pelvic vestiges embedded independently, with no
        // connection to the vertebral column and of course no hind limbs.
        auto position=[&](float t){
            V v=p.section(mix(1.94f,2.331f,t)).at(-.429f+.083f*t,side*(.306f+.064f*t));
            v.y=mix(v.y,soil(v)+.024f,k);return v;
        };
        limb(s,position(0),position(1),Y,.039f,.034f,18034+side,9,.659f,jawplate);
    }
}
}
