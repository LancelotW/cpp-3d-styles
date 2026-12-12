#pragma once
#include "carving.h"

namespace maestro {
inline void Maker::eyes(int side)const {
    const float s=side;
    Skull h{f};
    const Axis &q=f.head;
    float lift=side>0?f.brow:.14f*f.brow-.19f*f.doubt;
    float width=side>0?.0323f:.0314f,center=.0553f-.0017f*s;
    float cx=center*s,cy=-.0018f+.0013f*s;
    float rx=cx+.0132f*f.look-.0029f*s;
    float ry=cy+.0059f*f.up+.0014f;
    float scowl=.0037f*f.disdain;
    float open=(1-clamp(f.blink))*(1-.54f*f.droop+.20f*lift);
    auto edge=[&](float u){
        float v=2*u-1;
        float arch=powf(max(0.f,1-v*v),.69f);
        float cut=cy+v*(.0019f+scowl)+.0017f*sinf(pi*u);
        float upper=cut+(.0107f+.0028f*lift+.0021f*v)*open*arch;
        float lower=cut-.0101f*open*arch-.0023f*arch;
        return V(s*(center+width*v),upper,lower);
    };
    auto glass=[&](float x,float y){
        float a=(x-cx)/width,b=(y-cy)/.023f;
        float prominence=.0015f+max(0.f,1-a*a)*.0192f-.0038f*b*b;
        float lens=g(x,rx,.012f)*g(y,ry,.012f)*.0026f;
        V p=h.local(x,y);
        float z=lerp(.112f,.086f,(s*x-center+width)/(width*2))+.002f;
        z+=.0068f*(1-a*a)-.0057f*b*b;
        return q(x,y,max(p.z+.00098f,lerp(p.z+prominence,z,.67f))+lens);
    };
    auto plane=[&](float u,float v){V E=edge(u);return glass(E.x,lerp(E.z,E.y,v));};
    auto enamel=[&](float u,float v,int i,int j){
        V E=edge(u);float x=E.x,y=lerp(E.z,E.y,v);
        float a=(x-rx)/.0126f,b=(y-ry)/.0137f;
        float r=sqrtf(a*a+b*b);
        float shadow=step(.976f,.836f,v)*(.76f+.24f*step(0,.2f,v));
        if(r>1.08f)return M(V(211,184,145)*(.68f+.32f*shadow)*(1-.26f*sq(2*u-1)),IVORY);
        if(r>.95f)return M(43,28,24,LACQUER);
        // A recess of dry lampblack keeps the pupil legible even when the
        // glazed iris catches the whole upper row of lamps in the house.
        if(r<.632f)return M(13,9,9,PAINT);
        float ray=.48f+.26f*sinf(53*atan2f(a,b))+.17f*noise(i,j,45);
        return M(mix(V(44,26,19),V(118,70,36),ray*shadow),LACQUER);
    };
    surface(res(61,21),res(23,8),plane,enamel,.018f,false,side<0);
    // Fitted wooden lids hinge over a brown-black glass inlay. The
    // surrounding flesh has a short, broad, dark plane under the brow.
    for(int j:{-1,1}){
        float a=j;
        auto lid=[&](float u,float v){
            V E=edge(u);float e=j==1?E.y:E.z;
            float depth=powf(max(0.f,sinf(pi*u)),.51f);
            V start=glass(E.x,e)+q.z*.00084f;
            float x=E.x+s*.006f*(2*u-1);
            float y=e+a*((j>0?.020f:.016f)*depth+.002f);
            V end=h.P(x,y,-.0011f);
            V middle=mix(start,end,.49f)+q.z*((j>0?.0061f:.0049f)*depth+.0005f);
            V bend=mix(start,end,.72f)+q.z*(.0008f*depth);
            return bez(start,middle,bend,end,v);
        };
        surface(res(30),res(8),lid,[&](float u,float v,int i,int j0){
            V color=mix(V(140,67,45),V(193,124,82),step(.1f,.7f,v));
            if(j<0)color=mix(color,V(143,77,57),.21f);
            return M(color*(.963f+.072f*noise(i,j0,14)),SKIN);
        },.13f,false,side*j<0);
        seam([&](float u){return lid(u,.025f)+q.z*.00021f;},32,j>0?.00135f:.0008f,j>0?M(59,31,23,PAINT):M(114,51,32,PAINT));
        seam([&](float u){return lid(.10f+.79f*u,.21f);},22,.00051f,j>0?M(197,125,83,WOOD):M(232,158,99,WOOD));
        if(j<0){
            auto bag=[&](float u,float w){
                float x=s*(center-.028f+.061f*u);
                float y=cy-.013f-.012f*sinf((u*.87f+.05f)*pi)+.003f*u+w;
                return h.P(x,y,.00074f);
            };
            seam([&](float u){return bag(u,.0f);},22,.00076f,M(135,69,43,PAINT));
            seam([&](float u){return bag(.19f+.68f*u,.0020f);},17,.00049f,honey);
        }
    }
    if(lod&&f.blink<.6f){
        // A minute fleck of silver leaf under the varnish, off the glass
        // highlight. It disappears under the upper lid during the blink.
        float x=rx+.0033f,y=ry+.0025f;
        V E=edge(.5f+.5f*(s*x-center)/width);
        if(y<E.y-.0014f&&y>E.z+.0014f){
            V p=glass(x,y)+q.z*.00094f;
            stud(p,q.x,q.y,{.00143f,.00164f,.00063f},M(242,222,189,IVORY),8,5);
        }
    }
    // The eyebrow is a single curved marquetry piece, then frayed out in
    // little strands of darker wire. A disapproving inside corner can stay
    // low while the outer end goes all the way up.
    auto brow=[&](float u,float offset){
        float x=s*(.011f+.104f*u);
        float arch=sinf(pi*clamp(u*1.01f));
        float y=.0206f+.0112f*u+.0095f*arch+.0035f*s;
        y+=lift*(.011f+.0185f*arch+.0047f*u);
        y-=.0084f*f.disdain*(1-u);
        y-=.0102f*step(.681f,1.f,u);
        y+=offset;
        return h.P(x,y,.0055f+.0018f*sinf(u*pi));
    };
    auto root=brow(0,0);
    tube({{root,.0016f,.002f},{brow(.083f,0),.0081f,.0096f},
              {brow(.24f,0),.0103f,.0108f},{brow(.466f,0),.010f,.0087f},
              {brow(.676f,0),.0079f,.0081f},{brow(.85f,0),.0048f,.0065f},
              {brow(1,.0001f),.00023f,.00048f}},q.y,M(75,56,42,HAIR),15,3,.028f,.22f);
    Random rng(783+side);
    for(int i=0;i<trim(83);i++){
        float u=rng(.012f,.91f),w=rng(-.0075f,.0072f)*(1-.45f*u),dy=rng(.002f,.008f);
        float d=rng(.08f,.24f);
        V start=brow(u,w)+q.z*rng(.003f,.008f);
        V tip=brow(min(1.f,u+d),w+dy*.68f)+q.z*rng(.005f,.01f)+q.x*(s*.003f);
        V a=mix(start,tip,.33f)+q.y*dy+q.z*.0021f;
        V b=mix(start,tip,.7f)+q.y*dy*.55f+q.z*.0018f;
        M col=fade(M(45,32,24,HAIR),M(192,169,127,HAIR),sq(rng()));
        cord(start,a,b,tip,rng(.00039f,.00114f),.00014f,col,4);
    }
}
inline void Maker::ears(int side)const {
    const auto& h=f.head;float s=side;
    // A scooped auricle with a rolled outer edge, tragus and earlobe.
    V front=unit(h.z*.66f+h.x*(s*.87f)),span=unit(h.x*s*.79f-h.z*1.03f);
    V origin=h(.131f*s,-.027f,-.013f)+h.y*(.004f*f.tuft*(side>0));
    auto ring=[&](float u,float r){
        float t=tau*u;
        float ux=cosf(t),uy=sinf(t);
        float x=(.029f+.006f*uy)*ux*r;
        float y=.051f*uy*r;
        float bank=.11f*s;
        float z=.0047f+.012f*g(r,.78f,.178f)-.0082f*g(r,.275f,.29f)-.016f*step(.86f,1.f,r);
        z+=.004f*uy+.0012f*sin(4*t)*r;
        return origin+span*(x+y*.18f)+h.y*(y+bank*x)+front*z;
    };
    stud(origin-front*.0038f,span,h.y,{.029f,.0505f,.012f},M(169,80,51,SKIN),24,13);
    surface(res(36),res(15),[&](float u,float v){return ring(u,v);},
        [&](float u,float v,int i,int j){
           V col=mix(V(117,48,34),V(207,121,80),step(.24f,.88f,v));
           col*=.96f+.08f*noise(i,j,542);
           return M(col,SKIN);
        },.19f,true,side>0);
    auto C=[&](float x,float y,float z){return origin+span*x+h.y*y+front*z;};
    stud(C(-.008f,-.005f,.010f),span,h.y,{.009f,.016f,.0037f},M(91,35,26,PAINT),13,9);
    tube({{C(-.009f,-.027f,.007f),.0044f},{C(.005f,-.022f,.012f),.0066f},
       {C(.011f,-.006f,.011f),.0044f},{C(.004f,.009f,.011f),.004f},
       {C(-.005f,.029f,.012f),.0025f},{C(-.011f,.031f,.011f),.00069f}},front,M(194,99,62,SKIN),10,2,.017f,.18f);
    stud(C(-.016f,-.008f,.012f),span,h.y,{.0068f,.011f,.0061f},M(188,95,61,SKIN),12,8);
    stud(C(.0007f,-.038f,.004f),span,h.y,{.014f,.0166f,.0103f},M(193,104,67,SKIN),15,10);
    if(lod>=2)for(int i=0;i<9;i++){
        float w=i/9.f;
        V a=C(-.011f+w*.003f,-.019f+.012f*w,.012f);
        cord(a,a+front*.008f,a+front*.009f+h.y*.007f,a+front*.008f+h.y*(.011f+.003f*w),.00045f,.00012f,silver,4);
    }
}
} // namespace maestro
