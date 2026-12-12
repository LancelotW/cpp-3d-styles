#pragma once
#include "cloth.h"

namespace quay {
// The wickerwork, like the catch, has a fixed instant of contact. A
// second small edge catches, rolls off, then the basket lies on its side.
struct Hamper{
    Axes frame;
    float rock;
};
inline Hamper hamper(float t,const Pair& cast){
    float flight=earth-freed,dt=max(.0f,t-freed),bounce=max(.0f,t-earth);
    float q=sat(dt/flight);
    V grip=t<=freed?cast.adult.hand[1]:family(freed).adult.hand[1];
    float yaw=.151f*sinf(t*7.817f)+.14f;
    float loose=ss(freed,earth+1.088f,t);
    yaw=mix(yaw,.416f,loose);
    float tilt=.075f*sinf(t*8.12f)*ss(freed,.293f,t)+.401f*q+
        1.19f*ss(.0f,.334f,bounce)+.217f*sinf(bounce*24.f)*expf(-3.9f*bounce);
    auto basis=stand(0,walk(yaw),tilt);
    float rise=max(.139f*cosf(tilt)+.137f*abs(sinf(tilt)),.20f*abs(sinf(tilt))-.099f*cosf(tilt))+.008f;
    V impact=at(.658f,.139f*cosf(.401f)+.137f*sinf(.401f)+.008f,1.774f);
    V p=mix(grip-basis.u*.346f,impact,q)+Y*(4.905f*sq(flight)*q*(1.f-q));
    if(t>earth){
        float rebound=.196f;
        float impulse=bounce<=rebound?4.905f*bounce*(rebound-bounce):
          bounce<=rebound+.102f?4.905f*(bounce-rebound)*(rebound+.102f-bounce):0;
        p=at(.658f+.073f*(1-expf(-5.81f*bounce)),rise+impulse,1.774f+.341f*(1-expf(-5.987f*bounce)));
    }
    basis.p=p;
    return {basis,tilt};
}
inline void food(Stage& g,float t,const Pair& cast){
    auto basket=hamper(t,cast);
    auto p=basket.frame;

    M straw(rgb(185,124,59),ROPE,321,.14f,0,wash),dusk(rgb(108,59,31),REED,318,.136f,0,wash);
    M reed(rgb(204,152,89),ROPE,652,.116f,0,wash);
    loom(g,39,15,[&](int i,int j,float u,float v){
       float radius=.137f+v*(.118f-.056f*v)+.0022f*((i+j)%2?1:-1);
       return p.P(radius*cosf(TAU*u),-.14f+.232f*v,radius*sinf(TAU*u));
    },[&](int i,int j){return j==4||j==13?dusk:(i+j)%3?straw:reed;});
    g.cyl(p.P(0,-.14f,0),p.P(0,-.134f,0),.14f,dusk,22);
    g.rim(p.P(0,.094f,0),p.r,p.f,.2f,.022f,reed,32);
    g.rim(p.P(0,-.133f,0),p.r,p.f,.14f,.023f,dusk,32);
    V a=p.P(-.192f,.076f,0);
    for(int n=1;n<=17;n++){
        float phase=PI*n/17;
        V b=p.P(-.194f*cosf(phase),.076f+.27f*sinf(phase),0);
        g.cyl(a,b,.0101f,straw,6);a=b;
    }
    M bundle(rgb(170,152,120),LINEN,183,.109f,0,wash);
    g.oval(p.P(-.019f,.027f,.003f),p.r*.163f,p.u*.093f,p.f*.136f,bundle,13,8);
    for(int i=0;i<3;i++)g.oval(p.P(.096f,.093f,-.096f+i*.081f),p.r*.053f,p.u*.042f,p.f*.047f,
        M(i==1?rgb(136,63,28):rgb(157,96,47),MATTE,713,.082f,0,wash),8,4);
    for(int i=0;i<16;i++){
        float angle=i*TAU/16.f;
        V v=p.r*cosf(angle)+p.f*sinf(angle);
        g.cyl(p.p-p.u*.129f+v*.14f,p.p-p.u*.036f+v*.177f,.005f,dusk,5);
        g.cyl(p.p-p.u*.036f+v*.177f,p.p+p.u*.095f+v*.2f,.005f,reed,5);
    }
    loom(g,13,7,[&](int,int,float u,float v){
        float a=u*2.371f-.09f;
        float r=.118f+.105f*sinf(v*1.883f)+.011f*sinf(16.f*u+v*4.431f);
        return p.P(r*cosf(a),.128f-.172f*sq(v)+.019f*cosf(14.f*u),r*sinf(a));
    },[&](int,int j){return j==5?dusk:bundle;},false);
    for(int i=0;i<4;i++){
        float start=1.142f+i*.053f;
        if(t<start)continue;
        float d=t-start,q=min(1.f,d*3.384f);
        float a=.361f+i*1.22f, r=.034f+.009f*h(i,97);
        V origin=at(.619f,.33f,2.171f);
        float stopx=h(i,339)*.443f+.396f;
        V stop=at(stopx,r,2.548f+.239f*i+.41f*h(37,i));
        V pt=mix(origin,stop,1-expf(-4.714f*d));
        float jump=.195f;
        pt.y=mix(origin.y,deck+r,q)+4.905f*.0873f*q*(1-q);
        if(q>=1){float s=d-1.f/3.384f;if(s<jump)pt.y+=4.905f*s*(jump-s);}
        g.oval(pt,r*R,r*Y*1.08f,r*D,M(rgb(187,112,47)*(.82f+.21f*cosf(a)),MATTE,i,.089f,0,wash),8,5);
    }
}
struct Imprint{V c,f;float a,b,h,strength;};
inline array<Imprint,14> marks;
inline void bearing(const Pair& pair,const Hamper& basket){
    int i=0;
    for(auto*a:{&pair.adult,&pair.little}){
        for(auto&f:a->shoe){
            float size=a->height;
            V forward=un(plane(f.dir));
            float y=min(f.heel.y,f.toe.y)-deck;
            marks[i++]={f.flat+f.dir*(.058f*size),forward,.17f*size,.068f*size,y,.86f};
            marks[i++]={f.toe,forward,.063f*size,.053f*size,f.toe.y-deck,.71f};
        }
        marks[i++]={a->hip.p,un(plane(a->hip.f)),.55f*a->height,.33f*a->height,a->child?1.25f*ss(.5f,1.04f,a->hip.p.y-deck):0,.55f};
        marks[i++]={a->hand[1],D,.11f,.082f,a->hand[1].y-deck-.05f,.76f};
    }
    marks[i++]={basket.frame.p,un(plane(basket.frame.r)),.21f,.17f,basket.frame.p.y-deck-.168f,.92f};
    marks[i++]={at(.729f,0,5.317f),D,.21f,.19f,0,.781f};
}
inline void plank(Texel&t){
    V v=local(t.p);
    float stain=noise(v.x*2.79f,v.z*4.37f,65);
    float salt=fb(v.x*.493f,v.z*3.744f,814);
    float wet=ss(3.277f,6.526f,v.z+salt*1.339f)+.39f*ss(.257f,1.146f,abs(v.x)*stain);
    t.c*=mix(V(1),V(.416f,.49f,.62f),sat(wet));
    t.c*=.827f+.284f*stain+.183f*(salt-.5f);
    t.rough=.72f-.386f*sat(wet);
    if(v.y>-.084f){
        float a=1.f;
        for(auto&m:marks){
            if(m.h>.183f)continue;
            V delta=plane(t.p-m.c);
            if(abs(delta.x)>m.a*1.91f||abs(delta.z)>m.a*1.91f)continue;
            float x=dot(delta,m.f),y=dot(delta,cross(m.f,Y));
            float v=sq(x/m.a)+sq(y/m.b);
            a*=1.f-m.strength*ss(.179f,.002f,m.h)*max(0.f,1.f/(1+1.483f*v)-.082f);
        }
        t.c*=a;
    }else t.c*=.632f;
}
inline void piles(Texel&t){
    float tide=ss(.63f,-.091f,t.p.y+noise(t.p.x*9+t.p.z*7,t.p.y*8,184)*.176f);
    float lime=fb(t.p.z*31.71f+t.p.x*28.232f,t.p.y*19.741f,71);
    t.c=mix(t.c,t.c*V(.289f,.413f,.356f),tide);
    t.c=mix(t.c,rgb(167,162,131),ss(.596f,.838f,lime)*tide*.98f);
    t.rough=.63f-tide*.318f;
}
constexpr float first=-7.981f,edge=5.67f,breadth=1.006f;
inline void pier(Stage&g,const Pair& p,float t){
    if(!g.visible(at(0,-.68f,-1.01f),7.568f))return;
    bearing(p,hamper(t,p));
    M timber(rgb(105,74,49),TRUNK,932,0,0,piles),end(rgb(135,103,72),WOOD,18);
    M cord(rgb(117,89,59),ROPE,190),old(rgb(78,55,37),ROPE,103);
    M nail(rgb(79,57,43),IRON,511),chip(rgb(121,97,75),MATTE,541);
    RNG r(852712);
    constexpr int count=63;
    auto where=[&](int n){return mix(first,edge,float(n)/count)+(n&&n!=count?.032f*(h(n,517)*2-1):0);};
    for(int i=0;i<count;i++){
        float start=where(i),stop=where(i+1),length=stop-start;
        float mid=(start+stop)*.5f;
        V wood=mix(rgb(110,83,58),rgb(149,123,95),r());
        M m(wood,PLANK,1342+i,0,0,plank);
        float width=2*breadth+r(-.045f,.058f);
        float y=-.041f+r(-.002f,.0008f);
        V c=at(r(-.019f,.018f),y,mid);
        g.block(c,R*width,Y*.082f,D*(length-r(.004f,.009f)),m);
        for(int s:{1,-1}){
            V p=c+R*(s*width*.5f);
            float gap=r(.005f,.066f);
            g.face(p+R*(s*.001f),D*(length-.013f),Y*.076f,M(wood*.72f,TRUNK,7313+i));
            g.cyl(p-V(0,-.039f,0)-R*(s*(gap+.099f)),p+Y*.046f-R*(s*(gap+.099f)),.013f,nail,6);
            if(r.test(.43f)){
                float d=r(.01f,.079f);
                V point=p+Y*.0419f+D*d;
                g.tri(point,point-R*(s*r(.039f,.231f)),point-D*r(.001f,.014f),old);
            }
            if(r.test(.717f)){
                V drift=p-R*(s*r(.03f,.135f))+Y*.046f-D*r(.0f,.056f);
                g.ell(drift,V(.013f,.006f,.011f)*r(.29f,.912f),chip,5);
            }
        }
    }
    for(int sign:{1,-1}){
        float x=sign*.73f;
        g.block(at(x,-.171f,(first+edge)*.5f),R*.181f,Y*.194f,D*(edge-first-.074f),M(rgb(82,58,43),WOOD,17));
        constexpr float stations[]={-5.99f,-3.897f,-1.64f,.607f,2.91f,5.308f};
        for(int i=0;i<6;i++){
            float z=stations[i],x0=x+r(-.038f,.047f);
            float y=i==5?.371f:sign==-1&&i==1?.321f:-.102f;
            V top=at(x0,y,z),base=at(x0+.063f*sign,-2.619f,z+r(-.103f,.097f));
            M post=timber;post.seed+=i;
            g.cyl(base,top,.122f,post,12,.109f);
            if(sign>0)g.block(at(0,-.289f,z),R*1.933f,Y*.128f,D*.149f,timber);
            if(y>0){
                g.cyl(top,top+Y*.005f,.102f,end,13);
                g.cyl(top+R*.028f,top+Y*.009f+R*.028f,.043f,old,12);
                for(int q=0;q<(i==5?4:2);q++)g.rim(top-Y*(.149f+.026f*q),R,D,.119f,.029f,q%2?cord:old,18);
                if(i==5&&sign<0){
                    V a=top-Y*.196f;
                    for(int k=1;k<=27;k++){
                        float u=float(k)/27;
                        V b=top+R*(-.394f*sinf(u*PI*.95f))-Y*(.193f+1.076f*u)-D*(1.817f*u);
                        g.cyl(a,b,.014f,cord,7);a=b;
                    }
                }
            }
            if(i>0&&i!=1){
                V b=at(x0+sign*.063f,-.169f,z-.046f),a=at(x0+sign*.048f,-1.188f,z-1.17f);
                g.block((a+b)*.5f,R*.126f,un(cross(R,b-a))*.101f,b-a,timber);
                auto lo=at(x0+sign*.041f,-.172f,z-.967f);
                g.block((a+lo)*.5f,R*.099f,un(cross(R,lo-a))*.091f,lo-a,timber);
            }
        }
    }
    // A rough painter, with the loop still in place as the boat leaves.
    V q=at(.775f,.016f,4.411f);
    for(int i=1;i<=119;i++){
        float u=i/119.f,angle=TAU*4.447f*u,rad=.207f-.108f*u;
        V n=at(.749f+rad*cosf(angle),.016f+.057f*u+.007f*sin(3.f*angle),4.511f+rad*1.291f*sinf(angle));
        g.cyl(q,n,.014f,cord,6,.014f,false);q=n;
    }
    g.cable(q,at(.739f,.152f,5.32f),.061f,.022f,cord,10);
}
}
