#pragma once
#include "fish-vertebra.h"
namespace animals::trawl {
struct Resolution{
    int q,sections,girth,side,fringe;
    Resolution(float px){
        q=px<44?0:px<125?1:px<265?2:px<510?3:4;
        constexpr int a[]={12,19,30,47,78},b[]={5,7,11,18,29},c[]={3,5,8,12,22},d[]={5,7,12,24,39};
        sections=a[q];girth=b[q];side=c[q];fringe=d[q];
    }
};
inline void mask(Scene&s,const Swimmer&f,const Resolution& d){
    bool rat=f.rat;
    float L=f.L,ex=f.eyeX(),er=f.eyeR(),ea=f.eyeA();
    V bronze=mix(f.body,rat?rgb(117,94,71):rgb(126,79,52),.47f);
    s.velocity=f.velocity(ex);
    for(int side:{-1,1}){
        Axes a=f.axis(ex);
        V normal=un(a.dir(rat?-.157f:-.138f,rat?.295f:.464f,side));
        V front=un(cross(a.b,normal))*float(side);
        V upper=un(cross(normal,front))*float(side);
        V sclera=f.bodyPoint(ex,side*ea);
        V c=sclera-normal*(er*L*.455f);
        s.ball(c,front*(er*L),upper*(er*.879f*L),normal*(er*.835f*L),
              Mat(bronze,.795f,IRIS,.143f),max(5,d.side),max(3,d.side/2+1));
        if(d.q<2)continue;
        // Brow growth projects over the cornea. The fold is deepest behind
        // the revolving eye and open towards the nose.
        auto lid=[&](float t){
            float ang=-.381f+3.155f*t;
            float x=(1.f-.094f*t)*cosf(ang),y=.908f*sinf(ang);
            return c+er*L*(front*x+upper*y+normal*(.417f+.136f*cosf(ang-.87f)));
        };
        thread(s,d.side,d.q+2,Mat(f.body*.648f,.285f,BROW,.464f),lid,
               [&](float u){return er*L*(.015f+.139f*ss(0,.25f,u)*ss(1,.644f,u));},normal);
        if(d.q>=3){
            auto corner=[&](float t){
                float ang=3.04f+t*2.748f;
                return c+er*L*(front*(.96f*cosf(ang))+upper*(.834f*sinf(ang))+normal*.405f);
            };
            thread(s,d.side-1,4,Mat(f.body*.459f,.37f,BROW,.44f),corner,
                [&](float t){return er*L*(.011f+.054f*arc(t,0,.21f,.754f,1));},normal);
            float px=rat?.032f:.026f;
            auto nares=f.bodyPoint(px,side*(rat?1.246f:1.301f),-.00066f);
            V back=f.axis(px).a;
            s.ball(nares,back*(L*.00381f),upper*(L*.00159f),normal*(L*.00139f),Mat(f.body*.149f,.32f,THROAT,.38f),7,4);
            V rear=nares+back*(.00624f*L);
            tendon(s,rear-1.7e-3f*L*upper,rear+.002f*L*normal,rear+L*(normal*.0033f+upper*.0038f),rear+L*upper*.0024f,
                   L*.00139f,L*.0004f,Mat(f.body*1.09f,.29f,BROW,.4f),4,4);
        }
        // Fleshy margin of the cleft, which opens once per opercular stroke.
        auto slit=[&](float t,float add=0.f){
            float theta=.777f+1.934f*t;theta+=.0075f*sinf(t*26.4f);
            return f.bodyPoint(f.valve(cosf(theta))+add,theta*side,.00029f);
        };
        thread(s,d.side,4,Mat(f.body*.271f,.13f,THROAT,.69f),
               [&](float v){return slit(v,.0011f);},
               [&](float u){return L*(.00005f+.00212f*f.operculum*arc(u,0,.25f,.852f,1));});
        if(d.q>=3)thread(s,d.side,5,Mat(f.body*1.026f,.43f,BROW,.389f,.058f),
               [&](float v){return slit(v,-.0023f);},
               [&](float u){return L*(.00011f+.00266f*arc(u,0,.38f,.709f,1));});
        auto lip=[&](float t,float lift){
            float x=rat?.023f+.0952f*(.26f*t+.74f*t*t):.00034f+.0912f*(.116f*t+.884f*t*t);
            float y=mix(PI,rat?2.152f:1.702f,ss(-.076f,rat?.618f:.216f,t))
                    +(rat?.071f:.209f)*ss(.364f,.978f,t)+.031f*sinf(7.89f*t);
            return f.bodyPoint(x,side*y,-.00022f)+f.axis(x).b*(L*lift);
        };
        thread(s,max(6,d.side-1),4,Mat(mix(rgb(36,21,14),f.body,.103f),.31f,THROAT,.39f),
            [&](float u){return lip(u,0);},
            [&](float u){return L*(.00019f+(.00161f+.00198f*f.opening)*ss(1,.612f,u));});
        if(d.q>=3){
            thread(s,d.side,5,Mat(mix(f.body,f.lower,.212f)*.916f,.319f,BROW,.383f),
              [&](float u){return lip(u,.00236f+.00132f*f.opening);},
              [&](float u){return L*(.00008f+.00246f*arc(u,.001f,.34f,.71f,1));});
            thread(s,d.side,4,Mat(mix(f.lower,f.body,.667f)*.96f,.355f,BROW,.459f),
              [&](float u){return lip(u,-.00228f-.0012f*f.opening);},
              [&](float u){return L*(.00007f+.00245f*arc(u,.002f,.196f,.704f,.971f));});
        }
    }
    if(!rat||!d.q)return;
    // A single soft chin filament. It trails as the fish takes another
    // stroke, then slowly hangs down while the head is held still.
    V chin=f.bodyPoint(.061f,PI,-.0021f);
    auto a=f.axis(.061f);
    float fan=.126f*f.swim;
    tendon(s,chin,chin+a.dir(.001f,-.009f,0)*L,chin+a.dir(.001f+fan*.042f,-.0184f,.003f*sinf(.667f*f.phase))*L,
        chin+a.dir(.004f+fan*.124f,-.025f,.0042f*sinf(.667f*f.phase-.572f))*L,.0019f*L,.00035f*L,Mat(f.lower,.364f,BROW,.378f,.18f),d.q+3,max(3,d.q+1));
}
inline void carcass(Scene&s,const Swimmer&f,const Resolution&d){
    auto progress=[](float t){return t*(.31f+t*.69f);};
    V velocities[81];
    for(int i=0;i<d.sections;i++)velocities[i]=f.velocity(progress((i+.5f)/d.sections));
    net(s,d.sections,d.girth,Mat(f.body,.441f,f.rat?ARMOUR:PELT,.367f),
        [&](float a,float b)->Point{
            float x=progress(a),theta=TAU*b;
            return {f.bodyPoint(x,theta),{x,cosf(theta),sinf(theta)}};
        },true,false,velocities);
}
}
