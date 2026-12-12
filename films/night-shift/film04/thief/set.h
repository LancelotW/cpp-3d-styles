#pragma once
#include "hood.h"
namespace thief {
inline float waterTime(float s){
    return s<64?s:s<79?s-14.473f:s-23.716f;
}
inline void environment(Stage&g,const Blocking& b){
    float s=g.s;
    auto& water=wash::tide;
    water.build(waterTime(s));
    wash::foliage.build(s);
    wash::shoreline(g,b);
    flight.prepare(s);
    if(s>=82.27f){
        // The cap is long gone. The late quiet swash comes through its
        // footprint unimpeded, without the earlier circular bow wave.
        water.lo=1000;
        for(int i=0;i<wash::Tide::N;i++){
            float x=(i-2048)/16.f;
            auto& q=water.profile[i];
            float a=ss(82.60f,87.486f,s+.0042f*x);
            float dx=x+13.72f;
            float z=-1.317f+.061f*dx+.346f*sinf(.582f*dx)+.131f*cosf(1.791f*dx);
            float variation=.59f*(.64f*sinf(.527f*x+1.06f*s)+1.13f*(fb(x*.47f,s*.76f,810)-.5f))
                    +.41f*(noise(x*2.02f,s*1.03f,815)-.5f)+.13f*(noise(x*6.62f,s,91)-.5f);
            q.edge=mix(q.edge,z+variation+.80f*ss(87.62f,89.6f,s),a);
            q.history=min(q.history,q.edge);
            water.lo=min(water.lo,q.edge);
        }
    }
}
inline void surface(Frame&frame,const Camera&cam,float s,const Blocking&b,const Footing&shade){
    bool preserve=s<7.84f||s>84.12f;
    Frame bed(0,0);
    if(preserve)bed=frame;
    if(s>=72&&s<79)wash::distantGrove(frame,cam,s);
    surfLayer(frame,cam,waterTime(s),b);
    if(s>84.12f)wash::skim(frame,cam,s);
    if(preserve)coast::passLight(frame,bed,cam,shade);
}
inline void scatter(Stage&g,V at,V dir,float instant,float rate,int count,int seed){
    if(g.s<instant-.491f||g.s>instant+2.671f)return;
    V line=cross(dir,Y);
    for(int i=0;i<count;i++){
        RNG r(key(i,seed,116));
        float grain=r();
        float size=(.0073f+.033f*grain*grain)*(.758f+.244f*rate);
        V p=at+line*r(-.111f,.121f)+dir*r(-.132f,.031f);
        float lag=r(-.014f,.048f);
        float t=max(0.f,(g.s-instant-lag)*.734f);
        float d=r(-1.992f,1.994f);
        float speed=rate*r(4.417f,19.321f)*(1.171f-.471f*grain);
        float up=rate*r(16.11f,63.912f)*(1.174f-.532f*grain);
        V drift=un(dir*cosf(d)+line*sinf(d))*speed;
        float flight=2*up/981.f;
        float air=min(t,flight);
        float loss=r(.139f,.394f);
        float first=clip(t-flight,0,loss*flight);
        float second=clip(t-flight*(1+loss),0,loss*loss*flight);
        float h=(up-490.5f*air)*air+(up*loss-490.5f*first)*first+(up*loss*loss-490.5f*second)*second;
        float travelled=air+first*.616f+second*.271f;
        p+=drift*travelled;
        float buried=ss(instant-.481f,instant-.217f,g.s)*ss(instant+2.628f,instant+1.932f,g.s);
        p.y=ground(p.x,p.z)+max(0.f,h)+size*(ss(.013f,.076f,h)-.418f-1.6f*(1-buried));
        auto c=coast::limestone(r(.073f,1.f),r(.21f,.964f));
        M sand(c*(.71f+.09f*r()),SAND,seed+i,r(.324f,.637f),.43f);
        // A few tiny wet shell chips turn through the backlight.
        if(sin(i*31.49f)>.73f&&h>.025f){
            float glint=ss(.03f,.164f,h)*(.22f+.78f*q4(cosf(73.f*t+i)));
            sand.c=mix(sand.c,rgb(232,207,166),.54f);
            sand.e=V(.29f,.234f,.167f)*glint;
            sand.rough=.21f;
        }
        float spin=r(-3.1f,3.1f)+r(-63.f,65.f)*travelled;
        float width=size*r(.46f,.943f),height=size*r(.71f,1.21f);
        int start=g.faces.size();
        coast::grain(g,p,horizon(spin),size,width,height,sand,r,5,true);
        if(h>.034f){
            V flow=(drift+Y*(up-981.f*air))*(.00079f*ss(.015f,.17f,h));
            V v=un(flow);
            auto stretch=[&](PN& a){
                float proj=dot(v,a.p-p);
                a.p+=flow*clip(proj/(size*.881f),-.884f,.884f);
            };
            for(int j=start;j<int(g.faces.size());j++){
                auto& tri=g.faces[j];
                stretch(tri.a);stretch(tri.b);stretch(tri.c);
            }
        }
    }
}
inline void falling(Stage&g){
    if(g.s<69.411f||g.s>70.161f)return;
    for(int j=0;j<35;j++){
        RNG r(key(j,33051,196));
        float drop=r(69.418f,69.899f),t=(g.s-drop)*.637f;
        if(t<0)continue;
        float a=biteAngle()+r(-2.821f,2.93f);
        V p0=shellwork::capPoint(a,{r(.38f,.472f),.337f,0})*2.45f;
        V p=stole(drop).at(p0);
        V v=(p-stole(drop-.007f).at(p0))/.007f;
        p+=(v*.494f+back*r(-4.f,4.f)+across*r(-2.f,2.f))*t-Y*(490.5f*t*t);
        if(p.y<.011f)continue;
        float size=r(.005f,.018f);
        V c=coast::limestone(r(.123f,1),r(.3f,.84f));
        g.oval(p,X*size*.75f,Y*size*(1.27f+.069f*t*981.f),Z*size,M(c*.81f,SAND,j,.415f,.47f),7,4);
    }
}
inline void disturbances(Stage&g,coast::StageFloor&floor){
    float s=g.s;
    if(s>=peck-.017f&&s<8){
        float caught=ss(peck-.014f,peck+.03f,s);
        floor.pressure.dimple(miss(),flank,.136f,.92f*caught,1.92f);
        floor.pressure.dimple(miss()-outsea*.061f,flank,.103f,.677f*caught,2.37f);
    }
    if(s>68.33f){
        auto& q=originalCap();auto a=flat(shellCenter(q));
        float hit=ss(68.31f,69.42f,s)*ss(87.823f,85.47f,s);
        for(int i=0;i<209;i++){
            float u=TAU*i/209;
            float c=noise(cosf(u)*4.7f,sinf(u)*4.7f,913);
            V radial=horizon(u);
            float wet=.55f+.35f*c+.1f*cosf(u*4.f);
            V p=a+radial*(1.121f+.027f*c+.017f*sinf(8*u));
            floor.pressure.dimple(p,cross(radial,Y),.093f+.034f*c,wet*hit,1.12f);
            if(c>.38f)floor.pressure.dimple(p+radial*.082f,radial,.059f,.54f*hit*c,1.52f);
        }
        for(int i=0;i<11;i++){
            V p=a+back*(-1.143f+i*.047f)-across*(.21f+.017f*i);
            floor.pressure.dimple(p,across,.046f,.41f*ss(tap,pinch,s)*hit,2.21f);
        }
    }
    if(s<8){
        scatter(g,miss(),flank,peck,1.055f,126,32661);
        scatter(g,miss(),-flank,peck+.016f,.787f,71,56831);
    }
    if(s>68&&s<72){
        scatter(g,bed(bitePoint(originalCap())),back,tap,.414f,24,4481);
        scatter(g,bed(bitePoint(originalCap()))-back*.047f,-back,pinch+.147f,.531f,31,4987);
        falling(g);
    }
}
inline void drawHermit(Stage&g,const CrabPose&c){
    if(c.id!=0||g.s<68.41f||g.s>81.77f){hermit(g,c);return;}
    if(!g.visible(c.p+(Y*.24f+c.f()*.117f)*c.D,.866f*c.D))return;
    coenobita::Animal a(g,c);
    a.brine*=.451f;
    a.trunk();
    for(int j:{-1,1}){
        a.walkLeg(j,1);a.walkLeg(j,0);a.chela(j);a.ocular(j);
        if(j==1)a.S+=.19f*pulse(g.s,74.419f,74.699f,75.074f,75.757f);
        size_t first=g.faces.size();
        a.antenna(j);a.S=g.s;
        // A warm transmitting edge keeps the last tapered annuli legible
        // against the dark opening, even as they leave the focal plane.
        float light=pulse(g.s,73.72f,74.059f,75.841f,76.485f);
        for(size_t i=first;i<g.faces.size()&&light>.001f;i++){
            auto& t=g.faces[i];
            if(t.m.paint||!(t.m.k==CHITIN||t.m.k==HAIR))continue;
            t.m.e+=V(.024f,.0091f,.00181f)*light;
            if(t.m.k==CHITIN)for(PN* q:{&t.a,&t.b,&t.c})q->p+=q->n*(.000897f*light);
        }
    }
    a.eat();
}
}
