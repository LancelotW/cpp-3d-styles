#pragma once
#include "atelier.h"
#include "carving.h"
namespace maestro {
inline void Maker::mane()const{
    auto& H=f.head;
    float toss=f.hair;
    // A crimped wool cap covers the wooden crown. The edge is a widow's
    // peak of white glue, with a high temple and a low, ragged nape.
    auto cap=[&](float u,float v){
        float a=(u-.5f)*tau,ca=cosf(a),sa=sinf(a);
        float edge=-.107f+.201f*step(-.89f,.67f,ca)+.018f*step(.91f,.66f,ca)*step(.11f,.67f,ca);
        edge+=.006f*sinf(7*a-.81f)+.0042f*cosf(13*a)+.036f*step(.46f,.94f,ca);
        float y=lerp(edge,.181f,v);
        float scale=sqrtf(max(.001f,1-sq((y-.018f)/.164f)));
        V p=V(.154f*scale*sa-.009f*v,y,.154f*scale*ca-.020f);
        return H(p);
    };
    patch(res(49),res(17),cap,M(157,145,128,HAIR),.08f,true,true,.084f);
    int number=0;
    auto lock=[&](V a,V b,V c,V d,V e,float width,float depth,float twist,int hue,int density,V outward){
        int id=++number;
        Random rng(1931+id*997);
        d+=V(-.009f*toss,.004f*toss,.0037f*toss);
        e+=V(-.019f*toss,.009f*toss,.005f*toss);
        M root=fade(M(134,118,98,HAIR),M(245,239,213,HAIR),clamp(hue*.01f+rng(-.065f,.085f)));
        bool nape=id<=25;
        V elbow=mix(d,e,.54f);
        if(nape){
            // Roll the mass of each lock in at the nape, then carry just
            // its wire fringe on past it. No row of identically cut ends.
            float k=id<=14?.36f:.24f;
            bool loose=(id%5==2);
            e+=unit(outward)*(loose?-.006f:-k*.111f);
            e.x+=.012f*cosf(2.91f*id);
            e.y+=loose?.004f:.009f;
            elbow=mix(d,e,.56f)+unit(outward)*(loose?.008f:.016f)-Y*(loose?.005f:.015f);
        }
        auto lock=tube({{H(a),depth*.37f,width*.44f},
              {H(mix(a,b,.51f)),depth*.84f,width*.86f},
              {H(b),depth,width},{H(c),depth*.92f,width*1.04f},
              {H(mix(c,d,.6f)),depth*.79f,width*.86f},
              {H(d),depth*(nape?.762f:.53f),width*(nape?.903f:.68f)},
              {H(elbow),depth*(nape?.56f:.29f),width*(nape?.686f:.31f)},
              {H(e),.00041f,.00057f}},
              H.orient(outward),root,13,2,.041f,.120f,twist);
        // A tress is an irregular bundle. Its contour is picked out in
        // hand-laid silver wire and long, stray fibres of discoloured flax.
        int n=trim(density);int knots=res(14,4);
        for(int i=0;i<n;i++){
            float angle=rng(-1.95f,1.95f),phase=rng(-pi,pi),roll=rng(-.44f,.44f);
            float start=rng(.018f,.18f),end=rng(.80f,1.04f),radius=rng(.00037f,.00118f);
            float loose=rng(.0f,1.f),fuzz=.032f+.16f*sq(loose);
            if(i%13==0){fuzz=.43f;radius*=.82f;end+=.04f;}
            float intensity=rng();
            M yarn=fade(root,intensity<.30f?M(77,62,49,HAIR):M(252,240,218,HAIR),rng(.22f,.74f));
            V previous;
            for(int k=0;k<=knots;k++){
                float t=k/float(knots),u=lerp(start,end,t);
                float at=angle+roll*t+.10f*sinf(12*t+phase)+.061f*sinf(t*22.1f+.7f*id);
                auto ring=lock.at(u);
                float crimp=1.04f+fuzz*(.54f+.43f*sinf(13.11f*u+phase)+.13f*cosf(27*u+id));
                V p=ring.p+(ring.u*cosf(at)+ring.v*sinf(at))*crimp;
                float fly=step(.59f,1,t)*sq(loose)*(nape?1.41f:1.f);
                p+=H.orient(V(.002f*sinf(phase+9*t),.003f*sinf(t*12.7f+phase),.0018f*cosf(phase+11*t)))*fly;
                p+=(H(e)-H(d))*(max(0.f,u-.94f)*.91f*loose);
                if(k)line(previous,p,radius*(1-.55f*t*t),yarn);
                previous=p;
            }
        }
    };
    // Centre back. Several flattened courses of hair overlap like waves
    // on a silver engraving, breaking up as they fall clear of the collar.
    Random rng(1863);
    for(int i=0;i<14;i++){
        float u=(i+.4f)/14.f,angle=-1.47f+2.94f*u;
        float x=sinf(angle),z=-cosf(angle),tip=rng(-.035f,.014f);
        V A(x*.065f-.021f,.151f,z*.061f-.017f);
        V B(x*.124f-.015f,.123f+rng(-.006f,.009f),z*.130f-.017f);
        V C(x*.156f+.003f,.057f+rng(-.013f,.016f),z*.171f-.017f);
        V D(x*.168f-.007f,-.023f+rng(-.013f,.019f),z*.166f-.023f);
        V E(x*.195f+tip,-.052f+rng(-.039f,.013f),z*.186f-.040f);
        lock(A,B,C,D,E,rng(.023f,.041f),rng(.016f,.024f),rng(-33,41),i%4?59:45,27,{x,.5f,z});
    }
    for(int i=0;i<11;i++){
        float u=(i+.5f)/11.f,a=-1.329f+2.658f*u;
        float x=sinf(a),z=-cosf(a),wind=rng(-.032f,.020f);
        V A(x*.113f,.049f,z*.124f-.028f);
        V B(x*.148f-.011f,.013f,z*.157f-.025f);
        V C(x*.158f+wind,-.053f+rng(-.009f,.013f),z*.158f-.024f);
        V D(x*.161f+.018f,-.098f+rng(-.014f,.015f),z*.132f-.027f);
        V E(x*.184f+.028f+wind,-.129f+rng(-.013f,.021f),z*.143f-.052f);
        lock(A,B,C,D,E,rng(.023f,.044f),rng(.015f,.025f),rng(-34,26),i%3?46:63,24,{x,.14f,z});
    }
    // Swept high from a parting just to one side of the brow. The front
    // wave bends back over itself. Its turns are deliberately unequal.
    for(int i=0;i<8;i++){
        float u=i/7.f,wave=sinf(u*pi),a=-.111f+.154f*u;
        V A(a,.102f-.022f*sq(a/.11f),.077f-.041f*sq(a/.11f));
        V B(a-.018f,.137f+.016f*u+.011f*wave,.101f-.041f*sq(a/.11f));
        V C(a-.025f-.023f*u,.163f+.028f*u+.006f*wave,.038f+.009f*cosf(16*u));
        V D(a+.039f-.016f*u,.163f+.018f*u,-.047f-.018f*wave);
        V E(a+.042f+rng(-.029f,.025f),.098f+rng(-.018f,.018f),-.129f+rng(-.01f,.018f));
        lock(A,B,C,D,E,.0304f+.009f*wave,.0202f+rng(-.004f,.004f),-38+36*u,74+(i%3)*9,34,{a*4,.74f,.75f});
    }
    for(int side:{-1,1}){
        float s=side;
        for(int i=0;i<6;i++){
            float u=(i+.2f)/6.f;
            V A(s*(.058f+.056f*u),.114f-.053f*u,.078f-.017f*u);
            V B(s*(.098f+.042f*u),.148f-.063f*u,.072f-.018f*u);
            V C(s*(.14f+.034f*u),.132f-.077f*u,.004f-.010f*u);
            V D(s*(.169f+.019f*u),.091f-.070f*u,-.060f-.019f*u);
            V E(s*(.191f+rng(-.019f,.032f)),.099f-.096f*u+rng(-.014f,.025f),-.107f-rng(.001f,.039f));
            lock(A,B,C,D,E,rng(.023f,.033f),rng(.015f,.025f),rng(-39,37),i%2?67:79,26,{s,.46f,.32f});
        }
        // A modest, curved sideburn runs ahead of the ear. Leave one
        // eyebrow and the inner shell of the ear quite clear.
        lock({s*.096f,.098f,.062f},{s*.127f,.078f,.053f},{s*.141f,.041f,.037f},
              {s*.139f,-.002f,.036f},{s*.133f,-.042f,.044f},.017f,.012f,22*s,58,21,{s,0,.42f});
        lock({s*.102f,.083f,.049f},{s*.137f,.061f,.055f},{s*.136f,.025f,.042f},
              {s*.133f,.005f,.046f},{s*.143f,-.018f,.044f},.013f,.009f,-19*s,78,17,{s,0,.75f});
        for(int i=0;i<3;i++){
            float u=i/3.f;
            lock({s*.136f,.041f,-.027f},{s*.150f,.026f,-.069f},
                 {s*(.173f+.019f*u),-.023f,-.084f-u*.028f},
                 {s*(.168f+.013f*u),-.070f,-.084f-u*.022f},
                 {s*(.197f+.021f*u),-.089f+u*.034f,-.091f-u*.037f},.021f,.014f,-24+41*u,63+i*7,17,{s,.11f,-.64f});
        }
    }
    // The centre parting cannot expose the casting underneath when he
    // turns away. Interleave these courses with the two temple sweeps.
    for(int j:{-1,1})for(int k=0;k<4;k++){
        float s=j,v=k/3.f;
        V a(.040f*s,.131f-.012f*v,.082f-.039f*v);
        V b(s*(.049f+.039f*v),.173f-.014f*v,.061f-.045f*v);
        V c(s*(.079f+.039f*v),.172f-.019f*v,-.006f-.057f*v);
        V d(s*(.111f+.022f*v),.139f-.043f*v,-.083f-.011f*v);
        V e(s*(.098f+.047f*v),.094f-.043f*v,-.119f-.019f*v);
        lock(a,b,c,d,e,.030f-.002f*v,.016f+.006f*v,18*s,68+k*6,24,{.64f*s,.82f,-.06f});
    }
    // Fine root hairs break the lower edge of the swept-back crest.
    if(lod>0){
        Skull head{f};
        for(int i=0;i<trim(109);i++){
            float x=rng(-.092f,.078f),d=x/.09f;
            float y=.105f-.019f*d*d+.008f*sinf(36*x+.41f)+rng(-.005f,.004f);
            V a=head.P(x,y,.00097f);
            V b=a+H.orient({rng(-.015f,.008f),.014f,.006f});
            V c=H(x-.020f,y+.050f,.091f-.030f*d*d);
            V e=H(x-.017f,y+.058f,.052f-.023f*d*d);
            cord(a,b,c,e,rng(.00031f,.00088f),.00033f,fade(hairShadow,silver,rng(.14f,1.f)),6);
        }
    }
    // One obstinate cowlick just below his right ear stiffens at the
    // first offence. It is not attached to the moving jaw or shoulder.
    {
        float a=f.tuft;
        V p(.139f,-.054f,-.039f),b(.165f,-.064f,-.048f);
        V c=mix({.174f,-.095f,-.055f},{.202f,-.059f,-.024f},a);
        V d=mix({.176f,-.110f,-.069f},{.229f,-.023f,-.030f},a);
        V e=mix({.195f,-.116f,-.083f},{.223f,.006f,-.035f},a);
        lock(p,b,c,d,e,.0135f,.010f,16,87,47,{.91f,0,-.54f});
        for(int i=0;i<trim(14);i++){
            V z=V(.013f,.016f,.012f)*rng(-1,1);
            cord(H(c),H(d+z),H(e+z*.66f),H(e+z+V(.005f,.011f,.012f)),.00096f,.00022f,silver,8);
        }
    }
    // An escaping full turn of wire above the crest, pulled loose in
    // the fast movement. Its delayed overshoot is driven by the shoulders.
    {
        float lift=f.twirl;
        V a(.041f,.144f,-.014f),b(.025f,.171f,.026f);
        V c(-.008f-.017f*lift,.193f+.028f*lift,.061f+.006f*lift);
        V d(-.054f-.012f*lift,.175f+.054f*lift,.079f+.003f*lift);
        V e(-.068f+.017f*lift,.144f+.046f*lift,.094f+.014f*lift);
        lock(a,b,c,d,e,.020f,.013f,-32,88,39,{.1f,.8f,.59f});
        V tip=e+V(.019f,.001f,.007f);
        cord(H(d),H(e+V(-.013f,0,0)),H(e-Y*.011f),H(tip+Y*.006f),.0022f,.00054f,M(222,207,174,HAIR),13,true);
    }
    if(f.twirl>.01f){
        // A spring of fine silver wire straightens when the tempo runs
        // away. At rest its foot is buried well inside the wool cap.
        int strands=trim(22);
        for(int i=0;i<strands;i++){
            float a=rng(-pi,pi),d=rng(.001f,.0058f),rise=rng(.072f,.084f);
            M wire=fade(hairShadow,M(251,239,211,HAIR),rng(.29f,1.f));
            V prev;
            int steps=res(28);
            for(int j=0;j<=steps;j++){
                float t=j/float(steps),phase=t*7.74f-1.28f;
                float x=.018f*cosf(phase)+cosf(a)*d;
                float z=.012f*sinf(phase)+sinf(a)*d;
                V p=H(-.035f+.021f*t+x-.032f*t*t*toss,.151f+f.twirl*rise*t+.006f*cosf(phase),
                        .016f+z+.044f*t);
                if(j)line(prev,p,(.0011f-.00062f*t),wire);
                prev=p;
            }
        }
    }

}
} // namespace maestro
