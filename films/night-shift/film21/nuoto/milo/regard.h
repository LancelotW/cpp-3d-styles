#pragma once
#include "head.h"

namespace milo {
// The globe sits behind the orbital rim. Two folded margins meet on the
// same surface when he blinks. A small forward cap travels with the iris.
struct Orbit {
    const Bust& b;
    float s,cx,cy,half,irisX,irisY,inner,outer,pupil,level,blink,weight,aperture;
    explicit Orbit(const Bust&b,int i):b(b),s(side(i)){
        const auto&a=b.a;
        cx=36.85f-.51f*s;
        cy=-13.51f+.54f*s+1.08f*b.older;
        half=17.02f-.32f*s+.32f*b.older;
        irisX=.00589f/b.xk;irisY=.00589f/b.yk;
        weight=a.ask+(i?.174f:-.189f)*a.uneven+.18f*s*a.browSide;
        blink=step(.013f,.988f,a.blink+s*a.blinkSide*.074f);
        aperture=(1-blink)*a.aperture*(1-.20f*a.lower-.32f*a.squint-.38f*a.laugh+.052f*weight);
        inner=b.front(s*(cx-half),cy-1.19f);
        outer=b.front(s*(cx+half),cy+1.43f);
        pupil=s*cx+8.71f*a.across-s*(.43f+.17f*abs(a.across));
        level=cy+1.16f+5.61f*a.rise+.11f*s;
        if(a.fix>0){
            V apex{s*cx*b.xk,cy*b.yk,plane(s*cx,cy)*b.zk};
            V centre=apex-Z*.01342f;
            V dir=safe(a.mark-centre,Z);
            // The head takes over a long saccade. The eye reaches a
            // rounded stop, especially on the diagonal, before that.
            float m=sqrtf(sq(dir.x/.474f)+sq(dir.y/.439f));
            float stop=m>.827f?(.827f+.173f*tanhf((m-.827f)/.173f))/m:1.f;
            float dx=dir.x*stop,dy=dir.y*stop;
            float x=s*cx+.01393f*dx/b.xk,y=cy+.01393f*dy/b.yk;
            pupil=blend(pupil,x,a.fix);level=blend(level,y,a.fix);
        }
    }
    float plane(float x,float y)const{
        float u=(x*s-cx)/half,v=(y-cy)/14.74f;
        float tangent=blend(inner,outer,.5f+.5f*u);
        float c=1-sq(u*.84f)-sq(v*.83f);
        return tangent+.21f+10.67f*(sqrtf(max(.022f,c))-.54258f);
    }
    V glass(float x,float y,float off=0.f)const{
        float cornea=.86f*gauss(x,pupil,irisX*1.099f)*gauss(y,level,irisY*1.19f);
        float z=max(b.front(x,y)+.36f,plane(x,y));
        return b.pos(x,y,z+cornea+off);
    }
    V centre()const{return glass(pupil,level,.39f);}
    V opening(float u)const{
        auto&a=b.a;
        u=sat(u);float z=2*u-1.f;
        float dome=powf(max(0.f,1-z*z),.741f-.081f*a.worry);
        // The high point of the upper lid lies towards the nose. Below
        // the eye the high and low arcs exchange sides.
        float gliding=std::clamp((level-cy)/6.47f,-1.f,1.f);
        float travel=level-cy;
        float carriage=travel*(.394f+.177f*step(2.52f,7.21f,abs(travel)));
        float line=cy+(.91f+.35f*b.older-.51f*a.worry)*z-.46f
                 +dome*(carriage*(1.f+.48f*z*z)*(1.f-.51f*blink)
                  -2.48f*blink+.88f*a.squint+.57f*a.laugh);
        float top=(6.67f+.82f*weight+.43f*gliding+1.13f*a.tension)*aperture*dome*(1-.127f*z);
        float bottom=(5.03f+.16f*s-.62f*a.smile-.49f*a.relief)*aperture*dome*(1+.137f*z);
        return {s*(cx+z*half),line+top,line-bottom};
    }
    V lid(float u,float v,int h)const{
        V e=opening(u);float y=h>0?e.y:e.z;
        float envelope=powf(max(0.f,sinf(pi*sat(u))),.659f);
        V start=glass(e.x,y,.436f);
        float spread=(h>0?10.72f:15.83f)*(u-.481f);
        float height=(h>0?11.61f+5.31f*blink:11.11f+.83f*blink)*envelope;
        float dx=spread*v;
        float dy=h*((h>0?2.02f:2.7f)+height)*v;
        float x=e.x+dx;
        float z=b.front(x,y+dy);
        float at=b.q.local(start).z/b.zk-b.front(e.x,y);
        // Carry the open lid over the globe, letting the lower margin
        // descend into the cheek. Both value and slope meet the face
        // where the fold ends, so it cannot cast a second circular rim.
        float tension=h>0?step(1.f,.053f,v):step(.941f,-.164f,v);
        if(h<0)tension/=step(.941f,-.164f,0.f);
        float rr=h>0?1.76f*gauss(v,.313f,.205f)-.95f*gauss(v,.647f,.121f):
                     .48f*gauss(v,.227f,.136f)-.19f*gauss(v,.572f,.175f);
        float curve=envelope*rr*step(0,.174f,v)*step(1,.73f,v);
        z+=at*tension+curve-.19f*step(.871f,1,v);
        return b.pos(x,y+dy,z);
    }
};
inline void Maker::eye(int i)const{
    Bust b(*this);Orbit orbit(b,i);const Bench&g=face;
    const auto&a=p.act;const auto&q=p.head;const float s=orbit.s;
    float cx=orbit.cx,cy=orbit.cy,half=orbit.half;
    float pupil=orbit.pupil,level=orbit.level,blink=orbit.blink;
    auto opening=[&](float u){return orbit.opening(u);};
    auto glass=[&](float x,float y,float v=0.f){return orbit.glass(x,y,v);};
    if(blink<.998f){
        auto white=[&](float u,float v){V l=opening(u);return glass(l.x,blend(l.z,l.y,v));};
        g.grid(g.n(51,15),g.n(19,6),white,[&](float u,float v,int k,int l){
            float underLid=1-.441f*step(.238f,.827f,blink);
            float shadow=underLid*(.68f+.32f*step(.958f,.692f,v));
            float sideShade=1-.177f*sq(2*u-1);
            V alabaster=mix(V{223,213,198},V{184,119,102},.61f*(step(.18f,0,u)+step(.877f,1,u)));
            return M{alabaster*(sideShade*shadow*tintCut(k,l,444,.013f)),IVORY};
        },.0f,false,s>0);
        float turn=std::clamp((pupil-s*cx)/16.43f,-.7f,.7f),tilt=std::clamp((level-cy)/14.84f,-.61f,.61f);
        float rx=orbit.irisX*sqrtf(1-.82f*turn*turn),ry=orbit.irisY*sqrtf(1-.82f*tilt*tilt);
        float iris=.421f+.056f*a.worry+.053f*a.tension+.027f*a.laugh;
        // Analytically clip each ring against both lids. The iris turns
        // with the visual axis while the reflection belongs to the light.
        for(int ring=0;ring<3;ring++){
            float radius=ring==0?1.034f:ring==1?.945f:iris;
            auto crop=[&](float u,float v){
                float t=(u-.5f)*pi,x=pupil+rx*radius*sinf(t);
                float span=ry*radius*max(0.f,cosf(t));
                x=s*std::clamp(x*s,cx-half,cx+half);
                V e=opening(.5f+.5f*(x*s-cx)/half);
                float y0=std::clamp(level-span,e.z,e.y),y1=std::clamp(level+span,e.z,e.y);
                return V{x,blend(y0,y1,v),(blend(y0,y1,v)-e.z)/max(.001f,e.y-e.z)};
            };
            g.grid(g.n(ring==1?64:40,11),g.n(ring==1?34:15,5),[&](float u,float v){
                auto e=crop(u,v);return glass(e.x,e.y,.131f+.116f*ring);
            },[&](float u,float v,int k,int l){
                if(ring==0)return M{42,36,32,PAINT};
                if(ring==2)return M{20,18,18,PAINT};
                V e=crop(u,v);
                float x=(e.x-pupil)/rx,y=(e.y-level)/ry;
                float r=sqrtf(x*x+y*y),angle=atan2f(y,x);
                float shadow=.65f+.35f*step(.985f,.649f,e.z);
                float fleck=.43f+.18f*sinf(53*angle+1.71f*r)+.136f*sinf(22*angle-2.17f*r)
                      +.082f*sinf(113*angle+3.66f*r)+.092f*randomCut(k,l,482)-.182f*y+.23f*gauss(r,.55f,.061f);
                V pigment=mix(C{68,40,25},C{175,112,56},sat(fleck))*shadow;
                pigment=mix(pigment,C{83,73,52},.54f*step(.68f,1.f,r));
                pigment=mix(pigment,C{126,150,157},.29f*step(.06f,.44f,y)*step(.87f,.56f,y)*step(.86f,.29f,abs(x)));
                return M{pigment,PAINT};
            },.008f,false,true);
        }
        auto glint=[&](float x,float y,float w,float h,M m){
            float u=(x*s-cx)/half*.5f+.5f;auto e=opening(u);
            float cut=min(e.y-y,y-e.z);if(cut<.17f)return;
            V o=glass(x,y,.501f);
            V r=unit(glass(x+.41f,y)-glass(x-.41f,y));
            V up=unit(glass(x,y+.41f)-glass(x,y-.41f));
            g.bead(o,r,up,{b.xk*w,b.yk*min(cut,h),.00016f},m,11,6);
        };
        V view=safe(q.local(c.eye)-V{pupil*b.xk,level*b.yk,.071f},Z);
        float gx=blend(pupil,cx*s,.31f)-1.96f+view.x*3.382f,gy=blend(level,cy,.23f)+2.46f+view.y*2.07f;
        glint(gx,gy,1.08f,1.01f,M(229,225,202,stage::LIGHT));
        glint(gx+1.53f,gy+.61f,.52f,.39f,M(238,242,218,IVORY));
        if(g.quality>=3){
            glint(gx-.9f,gy-1.28f,.39f,.27f,M(230,237,216,IVORY));
            glint(pupil+2.67f,level-2.64f,.92f,.31f,M(157,176,166,IVORY));
        }
        if(g.quality>=2){
            g.patch(g.n(12,5),g.n(6,3),[&](float u,float v){
                V e=opening(.063f*u+.002f);
                return glass(e.x,blend(e.z,e.y,v),.175f+.48f*arc(0,1,u)*arc(0,1,v));
            },M(189,108,87,WETSKIN));
        }
    }
    for(int h:{-1,1}){
        auto lid=[&](float u,float v){return orbit.lid(u,v,h);};
        g.grid(g.n(51,12),g.n(17,5),lid,[&](float u,float v,int x,int y){
            C rose=h>0?C{174,98,74}:C{201,119,95};
            float d=h>0?1.f:-1.f;
            C exterior=b.dye(s*(cx+(2*u-1)*half),cy+d*(4.5f+13.82f*v),1.f);
            C tone=mix(rose,exterior,step(-.23f,.79f,v));
            tone=mix(tone,C{154,96,69},(h>0?.379f:.091f)*gauss(v,.67f,.121f));
            tone=mix(tone,C{227,156,114},.13f*step(.12f,.59f,u)*step(.91f,.63f,v));
            return M{tone*tintCut(x,y,i,.016f),skin.kind};
        },.035f,false,h*s>0);
        if(h>0||blink<.71f)g.filament([&](float u){
            return lid(.016f+u*.976f,.006f)+q.f*.000085f;
        },h>0?.00032f:.00018f,h>0?.00062f:.00021f,
            h>0?M(85,48,37,HAIR):M(173,92,70,SKIN),40,g.quality>=3&&h>0);
        if(g.quality>=2){
            if(h>0){
                g.filament([&](float u){return lid(.081f+.84f*u,.649f)+q.f*.00013f;},
                        .00031f,.00014f,M(150,84,58,SKIN),29);
                Chisel ch(584+i*28);
                for(int k=0;k<g.count(who==2?34:47);k++){
                    float u=ch(.098f,.998f),l=ch(.00081f,.00336f)+.00061f*b.older;
                    V o=lid(u,.014f),tip=o+q.v(l*s*(u-.16f),.00034f+.00076f*u-blink*.0027f,l*.69f);
                    g.curl(o,o+q.f*.0012f,tip-q.u*.00086f,tip,ch(.000121f,.000283f),.00004f,cocoa,5);
                }
            }else{
                g.filament([&](float u){return lid(.108f+.73f*u,.033f)+q.f*.000103f;},
                      .00027f,.00010f,M(237,172,134,WETSKIN),23);
            }
        }
    }
    // The eyebrow is combed out of independent overlapping strands.
    // Lift the inner heads for doubt, flatten the tail on a broad smile.
    auto brow=[&](float u,float dy=0.f,float rise=0.f){
        float arch=sinf(pi*u),outer=step(.649f,1.f,u);
        float x=s*(16.08f+47.94f*u);
        float y=3.48f+2.11f*u+4.69f*arch-4.43f*outer+.63f*s+1.39f*b.older;
        y+=(4.62f+1.83f*arch)*orbit.weight+6.12f*(1-u)*a.worry-3.82f*(1-u)*a.lower;
        y+=1.19f*a.uneven*s*(1-u)+dy-1.42f*a.laugh*arch+1.18f*a.tension*(1-u);
        return b.S(x,y,.71f+.24f*arch+rise);
    };
    auto thickness=[&](float u){return score(u,{{0,.11f},{.057f,1.69f,19.f},{.19f,2.65f},
        {.45f,2.33f,-1.61f},{.74f,2.11f,-3.f},{.94f,.89f,-11.f},{1,.1f}});};
    g.grid(g.n(45,11),g.n(9,3),[&](float u,float v){float y=(2*v-1);return brow(u,y*thickness(u),.83f*(1-y*y));},
        [&](float u,float v,int k,int l){return M{mix(C{62,35,26},C{121,76,54},.62f*sq(2*v-1)+.23f*randomCut(k,l,485)),HAIR};},.07f);
    if(g.quality>=1){
        Chisel h(126+i);
        for(int n=0;n<g.count(134,9);n++){
            float u=h(.002f,.966f),v=h(-1.06f,1.07f)*thickness(u);
            float span=h(.048f,.151f),rise=h(.0004f,.00234f)*(1-u);
            V start=brow(u,v,h(.21f,.88f));
            V end=brow(min(.997f,u+span),v*.69f+.93f,.83f)+q.u*rise;
            V c0=mix(start,end,.41f)+q.u*h(.00013f,.00126f)+q.f*.00054f;
            M tint{mix(C{46,28,20},C{146,93,59},sq(h())),HAIR};
            g.curl(start,c0,mix(c0,end,.64f)+q.u*.00065f,end,h(.00013f,.000271f),.000043f,tint,5);
        }
    }
}
// One continuous thin shell rolls from the back of the ear into the
// helix and the fork of the antihelix. Keep the lobe soft in silhouette.
inline void Maker::ear(int i)const{
    const auto&q=p.head;Bust b(*this);auto&g=face;float s=side(i);
    V out=unit(q.r*(.906f*s)+q.f*.425f),wide=unit(q.r*(.425f*s)-q.f*.906f);
    V centre=b.pos(94.62f*s,-23.7f+1.41f*s,-3.9f);
    float scale=b.yk*(1-.026f*b.older);
    auto at=[&](float x,float y,float z){return centre+(wide*x+q.u*y+out*z)*scale;};
    struct Auricle{float x,y,z,helix,well,warm,root,fold,canal;};
    auto cast=[&](float u,float v){
        // Spend roughly two-thirds of the latitude rings on the visible
        // face. The helix rolls over a narrow channel. Above the concha,
        // the two crura separate around a small triangular hollow.
        float t=v-.138f*sinf(pi*v);
        float a=tau*u,r=sinf(pi*t),k=cosf(pi*t),side=sinf(a)*r;
        float front=step(-.07f,.202f,k);
        float wallAt=.852f+.048f*cosf(a)-.0227f*cosf(2*a-.91f);
        float curl=gauss(r,wallAt,.111f)*front*step(-.84f,-.416f,side);
        float ridgeR=r-.043f*curl;
        float y=31.63f*sinf(a)*ridgeR+1.18f*cosf(a)*r;
        float x=(17.62f+3.73f*side+1.42f*gauss(y,-23,5.66f))*cosf(a)*ridgeR+
                 5.35f*side+.9f*gauss(y,-19,8)*side;
        y+=.36f*s*gauss(x,-3.f,12)*gauss(y,7.f,21);
        float lobule=gauss(x,-1.6f,9.8f)*gauss(y,-23.64f,8.81f);
        float wall=gauss(r,wallAt,.102f)*step(-26.f,-12.f,y);
        float hollow=gauss(r,wallAt-.143f,.081f)*step(-22.f,-9.f,y);
        float superior=gauss(x,3.77f+.252f*y,2.73f)*gauss(y,13,11.4f);
        float medial=gauss(y,10.67f-.276f*x-.018f*x*x,2.12f)*gauss(x,-.13f,8.51f);
        float fork=gauss(x,1.53f,4.63f)*gauss(y,15.17f,4.16f);
        float ridge=gauss(x,6.56f-.0192f*sq(y+.81f),3.29f)*gauss(y,-3.16f,12.63f);
        float tragus=gauss(x,-9.11f+.129f*(y+7),3.46f)*gauss(y,-6.7f,4.97f);
        float well=gauss(x,-2.85f-.131f*y,6.82f)*gauss(y,-4.91f,8.27f);
        float notch=gauss(x,-7.13f,2.81f)*gauss(y,-12.05f,3.31f);
        float canal=gauss(x,-4.61f-.138f*(y+5.f),2.87f)*gauss(y,-5.193f,4.7f);
        float bridge=gauss(y,3.28f-.28f*x,2.25f)*gauss(x,-6.21f,7.4f);
        float lower=gauss(y,-13.84f+.33f*x,3.03f)*gauss(x,-.52f,4.84f);
        float bowl=gauss(r,.57f,.18f)*step(-21,-8,y);
        float fold=.77f*superior+.76f*medial+ridge+.69f*lower+tragus+.73f*bridge;
        float detail=4.91f*wall-1.37f*hollow+3.44f*superior+3.18f*medial-1.73f*fork+
            5.07f*ridge+3.11f*lower+6.81f*tragus-3.37f*well-1.29f*canal-2.98f*notch
            -1.47f*bowl+3.41f*lobule+4.21f*bridge;
        float z=(k>=0?6.65f:9.87f)*k+3.21f*side+.114f*x+front*detail;
        float root=gauss(x,-12,5)*gauss(y,1.5f,12.1f);
        return Auricle{x,y,z,wall*front,well*front,(.43f*bowl+.72f*hollow+.41f*fork)*front,
                    root,fold*front,canal*front};
    };
    g.grid(g.n(88,18),g.n(64,13),[&](float u,float v){
        auto e=cast(u,v);return at(e.x,e.y,e.z);
    },[&](float u,float v,int x,int y){
        auto e=cast(u,v);C red=mix(skin.rgb,C{203,100,69},.47f+.17f*p.act.wet);
        red=mix(red,C{159,65,48},sat(.64f*e.warm+.23f*e.root));
        red=mix(red,C{138,52,41},.61f*e.well);
        red=mix(red,C{94,41,32},.87f*step(.09f,.713f,e.canal));
        red=mix(red,C{229,152,110},sat(.78f*e.helix+.63f*e.fold));
        return M{red*tintCut(x,y,259,.024f),skin.kind};
    },.027f,true,s>0);
}
} // namespace milo
