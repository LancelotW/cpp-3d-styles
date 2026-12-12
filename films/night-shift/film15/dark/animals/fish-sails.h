#pragma once
#include "fish-face.h"
namespace animals::trawl {
inline void flag(Scene&s,const Swimmer&f,const Resolution&d){
    if(!f.rat)return;
    float L=f.L;bool thin=d.q<1;
    float sail=.72f+.208f*sin01(.53f*f.phase+f.id)+.06f*sinf(f.phase*1.01f);
    auto show=[&](float t,float v){
        float u=.191f+.109f*t;
        float sweep=.049f+.032f*(1-sail)+.012f*t;
        float length=.103f*(1-.963f*powf(t,.696f))+.0051f;
        float extra=length*sail*v*(.984f+.016f*cosf(54.34f*t));
        auto side=f.axis(u);
        return f.bodyPoint(u,0,-.0042f)+L*side.dir(sweep*v*(1-.69f*t)-.009f*sinf(PI*v),
            extra,.013f*v*v*(.71f+.29f*t)*sinf(f.phase*.664f-t*4.1f-.93f*v));
    };
    Mat bark(f.wing,.365f,SAIL,.33f,.31f);
    s.velocity=f.velocity(.225f);
    net(s,max(4,d.fringe*2/3),2+d.q,bark,[&](float t,float v)->Point{return {show(t,v),{t*8.97f,v,1}};},false);
    if(thin)return;
    thread(s,d.q+3,4,Mat(f.body*1.163f,.416f,BONE,.38f),[&](float t){return show(0,t);},
           [&](float t){return L*(.00036f+.0032f*ss(1,.08f,t));});
    if(d.q>=3)for(int i=1;i<=7;i++){
        thread(s,5,3,Mat(f.body*.764f,.465f,BONE,.45f,.11f),
              [&](float v){return show(i/8.97f,v);},[&](float v){return L*(.00011f+.00099f*ss(1,.044f,v));});
    }
}
inline void drape(Scene&s,const Swimmer&f,const Resolution&d,int side){
    bool upper=side>0,rat=f.rat;
    float origin=rat?(upper?.329f:.282f):(upper?.191f:.423f);
    int rays=rat?(upper?109:119):(upper?97:79);
    int cells=max(7,d.sections*3/4);
    V vel[82];
    for(int j=0;j<cells;j++)vel[j]=f.velocity(mix(origin,1.f,(j+.5f)/cells));
    auto edge=[&](float u,float v){
        float x=mix(origin,1.f,u);
        float ht=rat?(upper?.022f:.023f):(upper?.0125f:.0116f);
        float mid=rat?(1-.505f*u):(1+.37f*u-.12f*sinf(6.24f*u));
        float amp=ht*mid*ss(0,.103f,u)*ss(1,.94f,u);
        float lift=.82f+.12f*sinf(f.phase*.52f-12.53f*u)+.063f*sinf(5.277f*u+.7f*f.phase);
        float length=amp*v*lift*(.944f+.029f*cosf(rays*TAU*u)+.093f*(noise(u*71.68f,f.id*3.59f,side)-.468f));
        float sweep=(rat?.014f:.016f)*v*ss(1.f,.71f,u);
        auto a=f.axis(x);
        float wave=.011f*sinf(1.22f*f.phase-13.63f*u+v*.65f)*(.48f+.52f*u);
        return f.bodyPoint(x,upper?0.f:PI,-.00214f*ss(1,.908f,u))+
             f.L*a.dir(sweep,side*length,ss(1,.946f,u)*wave*v);
    };
    net(s,cells,max(2,d.q),Mat(f.wing,.39f,SAIL,.403f,.337f),
        [&](float u,float v)->Point{return {edge(u,v),{u*rays,v,0.f}};},false,!upper,vel);
    if(d.q==4)thread(s,min(cells,64),3,Mat(mix(f.body,f.wing,.351f),.448f,BONE,.41f,.153f),
        [&](float u){return edge(u,1);},[&](float u){return f.L*.00078f*arc(u,0,.112f,.922f,1);});
}
inline void oar(Scene&s,const Swimmer&f,const Resolution&d,int side){
    bool rat=f.rat;
    float L=f.L,root=rat?.199f:.168f;
    auto a=f.axis(root);
    // A variable feather angle induces a roll through the length of each
    // pair. One side brakes while its opposite opens during the turn.
    float cycle=.78f*f.phase+side*.318f+.342f*sinf(.26f*f.phase);
    float spread=.511f+.246f*cosf(cycle)+.068f*sinf(1.68f*cycle-.41f);
    float flow=(rat?.154f:.127f);
    auto fan=[&](float u,float t){
        float v=t*t*.327f+t*.673f;
        float ang=(rat?1.298f:1.408f)+(rat?.534f:.765f)*u;
        V start=f.bodyPoint(root+(u-.5f)*.013f,side*ang,-.0029f);
        float round=rat?(.995f-.729f*u-.056f*sq(sinf(PI*u))):(.56f+.44f*sinf(PI*powf(u,.917f))-.18f*u);
        float reach=round*v*flow;
        float trim=noise(u*21.14f,side+f.id*.338f,327);
        float tip=.957f+.021f*cosf(u*(rat?19:15)*TAU)+.046f*(trim-.59f);
        tip-=.092f*gaussian((u-.38f-.316f*f.fade)*37.4f);
        float yaw=spread*(1.037f-.325f*u)+.158f*t;
        float pitch=(rat?.184f:.184f)-(rat?.683f:.946f)*u+.227f*sinf(cycle-1.35f*u-.386f*v);
        return start+L*a.dir(reach*(.871f-.066f*t-.101f*spread)*tip+.009f*sinf(PI*t),
            pitch*reach*tip,side*(reach*yaw*tip+.009f*sinf(PI*t)));
    };
    s.velocity=f.velocity(root);
    Mat fabric(mix(f.wing,f.body,.197f),.437f,FAN,.373f,.41f);
    net(s,max(4,d.fringe*3/4),max(2,d.q+1),fabric,[&](float u,float v)->Point{
        return {fan(u,v),{u*(rat?19:15),v,side*1.f}};
    },false,side>0);
    if(d.q<2)return;
    auto ray=[&](int i,float weight){
        float u=i/float(rat?19:15);
        thread(s,d.q+1,max(3,d.q),Mat(mix(f.body,f.lower,.33f),.29f,BONE,.418f,.18f),
            [&](float v){return fan(u,v*.929f);},[&](float v){return weight*L*(.00036f+.00264f*ss(.971f,.011f,v));},a.b);
    };
    ray(0,.854f);
    if(d.q>=3)for(int j=1;j<(rat?18:15);j+=d.q==4?1:3)ray(j,.288f);
    if(!rat)return;
    // Paired ventral fins with a long flexible first ray.
    float x=.172f;
    V origin=f.bodyPoint(x,side*2.699f,-.002f);
    auto pelvic=[&](float u,float v){
        float k=1-.55f*u;
        return origin+L*a.dir(.118f*k*v,-.017f*v*(1+u)-.018f*sinf(PI*v),
             side*(.039f*v*k+.011f*sinf(PI*v))+.012f*v*v*sinf(1.248f*cycle));
    };
    net(s,4,4,fabric,[&](float t,float v)->Point{return {pelvic(t,v),{t*7,v,side*1.f}};},false);
    thread(s,6,3,Mat(mix(f.body,f.lower,.522f),.438f,BONE,.304f,.09f),
        [&](float v){return pelvic(0,v*1.248f);},[&](float v){return L*(.00049f+.00122f*ss(1,0,v));});
}
}
