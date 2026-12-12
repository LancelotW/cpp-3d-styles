#pragma once
#include "bone.h"
namespace reef {
// A valve grows outwards from an offset umbo. The chords nearest the
// hinge are the oldest. Individual increments are too small to see, but the
// grouped ridges, interrupted rings and the pallial margin catch the lamp.
// In a living pair one continuous hinge line opens into a narrow slit.
// A washed valve can be hollow, chipped or turned nacre-side upwards.
struct Valve{
    V p,u,v,w;
    float radius,slender,inflation,gape;
    int id;
    bool single,chipped,thin;
};
inline V shellPigment(int id,float darkSkin,float old){
    float wet=h(id,95,417),patina=h(id,386);
    V horn=mix(rgb(57,47,35),rgb(156,114,71),wet);
    V chalk=mix(rgb(144,133,113),rgb(226,213,186),patina);
    chalk=mix(chalk,rgb(156,167,163),.75f*ss(.41f,.911f,h(id,773)));
    V worn=mix(chalk,rgb(151,119,89),.438f*old*wet);
    return mix(worn,horn,darkSkin);
}
template<class Sink> inline void valves(Sink&s,const Valve&f,int detail,V pigment){
    int n=detail>=4?25:detail==3?16:detail==2?11:detail==1?8:6;
    int rows=detail>=4?6:detail==3?4:detail==2?3:detail==1?2:1;
    int id=f.id;
    float tooth=h(id,711),base=h(id,253);
    float root=f.thin?-.665f:-.297f-.239f*h(id,7);
    float bow=f.thin?.259f:.528f+.147f*h(id,78);
    float ribPhase=.0843f*base;
    float rim=f.radius*.027f;
    Mat valve(pigment,.32f,code(mussel,id),.367f,.067f);
    Mat enamel(mix(pigment,rgb(228,212,184),.639f),.389f,code(lip,id),.341f,.088f);
    Mat hollow(mix(rgb(145,123,100),rgb(238,228,212),.284f+.678f*tooth),.621f,code(nacre,id),.34f,.121f);
    Mat coat(mix(rgb(48,32,29),rgb(108,63,49),h(id,339)),.32f,code(slime,id),.44f,.169f);
    struct Margin{float x,y,chip;};
    Margin border[25];
    for(int j=0;j<n;j++){
        float a=TAU*(j+ribPhase)/n,c=cosf(a),d=sinf(a);
        float wave=.941f+.071f*tooth+.029f*sinf(3*a+.67f*id)+.021f*cosf(5*a+base*TAU);
        float XX=c*wave+.107f*d*d-.055f*d-.079f*d*tooth;
        float YY=d*wave*(1.f+(f.thin?.391f:.093f+.247f*base)*c)-.108f*c*c-.107f*c;
        float wear=f.chipped?.377f*ss(.323f,.987f,cosf(a-5.345f*base))*(.49f+h(id,j,774)):.051f*h(id,j,479);
        border[j]={XX,YY,wear};
    }
    // The edge of an opened valve and its thinner inner surface are
    // geometrically separate. Slope and lip curvature follow the hinge.
    auto vertex=[&](int j,int k,int side,bool lining)->Vertex{
        float f0=k/float(rows);
        float t=rows>1?1.f-sq(1.f-f0):f0;
        if(k==1&&rows>=3)t*=.78f;
        auto e=border[j%n];
        t*=1.f-e.chip;
        float x=mix(root,e.x,t),y=mix(bow,e.y,t);
        float xx=root+.042f*(1.f-t),yy=bow+.063f*(1.f-t);
        float arch=std::max(0.f,1.f-((1.f-t)*(xx*xx+yy*yy)+t*t-(1.f-t)*t*.753f));
        float lipRadius=sqrtf(max(0.f,arch));
        float mound=.089f*sq(1.f-t)+f.inflation*lipRadius*(1.f-.251f*x+.083f*y);
        if(k==rows&&!f.chipped)mound=0;
        float part=(1.f-y)*f.gape*ss(.88f,.047f,y);
        float width=mound+part;
        V normal=un(f.u*(x*.537f)+f.v*((y+.316f*x*x)*.816f)+f.w*(side*(lipRadius+.069f)));
        V p=f.p+f.u*(f.radius*x)+f.v*(f.radius*f.slender*y);
        p+=f.w*(side*f.radius*(width+.0101f));
        if(lining){
            p-=f.w*(side*rim*(.66f+.44f*lipRadius));
            p-=normal*(rim*.27f);
            normal=-normal;
        }
        return {p,normal,V(x-root,y-bow,t)};
    };
    for(int side:{-1,1}){
        if(f.single&&side<0)continue;
        bool inside=(detail>=2&&(f.single||f.gape>.035f))||(f.single&&detail==1);
        Vertex outer[25],row[25],last[25],other[25];
        for(int pass=0;pass<=(inside?1:0);pass++){
            Vertex hub=vertex(0,0,side,pass!=0);
            for(int k=1;k<=rows;k++){
                for(int j=0;j<n;j++)row[j]=vertex(j,k,side,pass!=0);
                const auto&m=pass?hollow:valve;
                for(int j=0;j<n;j++){
                    int b=(j+1)%n;
                    if(k==1)s.triangle(hub,row[j],row[b],m);
                    else {s.triangle(last[j],row[j],row[b],m);s.triangle(last[j],row[b],last[b],m);}
                    if(k==rows)(pass?other:outer)[j]=row[j];
                }
                for(int j=0;j<n;j++)last[j]=row[j];
            }
        }
        if(inside){
            for(int j=0;j<n;j++){
                int b=(j+1)%n;
                V n0=un(f.u*border[j].x+f.v*border[j].y),n1=un(f.u*border[b].x+f.v*border[b].y);
                s.quad(outer[j].p,other[j].p,other[b].p,outer[b].p,n0,n0,n1,n1,enamel);
            }
        }
        if(!f.single&&side<0&&detail>=1){
            // The dark mantle is set back from the lip, leaving a cleft,
            // without any light leaking through the living animal.
            for(int j=0;j<n;j++){
                int b=(j+1)%n;
                V e0=f.u*border[j].x+f.v*border[j].y*f.slender;
                V e1=f.u*border[b].x+f.v*border[b].y*f.slender;
                auto edge=[&](int j,int k){
                    V q=vertex(j,rows,k,false).p;
                    return q-((f.gape>.012f?.063f:.008f)*f.radius)*(j==b?e1:e0);
                };
                V n0=un(e0),n1=un(e1);
                auto a0=edge(j,-1),a1=edge(b,-1),b0=edge(j,1),b1=edge(b,1);
                if(f.gape>.017f&&detail>=3&&e0.y<.36f){
                    // The organ behind the margin is split by a narrow
                    // inlet. Leave the lip in front of it to catch light.
                    Mat mantle(mix(coat.base,rgb(185,117,74),.27f),.249f,code(slime,id+72),.447f,.161f);
                    float wave=.343f+.123f*h(id,j,581),waveB=.343f+.123f*h(id,b,581);
                    V ve0=n0*(.016f*f.radius),ve1=n1*(.016f*f.radius);
                    auto p0=mix(a0,b0,wave)+ve0,p1=mix(a1,b1,waveB)+ve1;
                    auto q0=mix(b0,a0,wave)+ve0,q1=mix(b1,a1,waveB)+ve1;
                    s.quad(a0,a1,p1,p0,n0,n1,n1,n0,mantle);
                    s.quad(q0,q1,b1,b0,n0,n1,n1,n0,mantle);
                    Mat recess(coat.base*.236f,.19f,code(slime,id+36),.981f,.08f);
                    s.quad(p0,p1,q1,q0,n0,n1,n1,n0,recess);
                }else s.quad(a0,a1,b1,b0,n0,n1,n1,n0,coat);
            }
        }
    }
}
// Rays at a valve rim sample the fine corrugated periostracum or its
// worn nacre. Use the interpolated growth fraction for the transverse
// lines so they roll with each shell, independent of world coordinates.
inline void glaze(const Scene&s,const Hit&hit,Mat&m,V&n){
    int layer=kind(m.tag),id=seedOf(m.tag);
    V v=hit.uv;
    float q=v.z,j=h(id,431),w=noise(v.x*8.13f,v.y*9.11f,id);
    float ridges=TAU*q*(4.43f+4.278f*j);
    float k0=ridges+w*.591f;
    float fine=ss(.0031f,.00042f,hit.pixel);
    float grain=sinf(k0)+.393f*cosf(2.23f*k0)+.226f*sinf(4.81f*k0);
    float age=noise(v.x*4.97f+q*1.71f,v.y*3.31f+q*1.84f,id+53);
    float dust=ss(.344f,.026f,age+.293f*(w-.62f));
    V tangent=un(cross(n,V(-.52f,.37f,.81f)));
    if(layer==nacre){
        float pearly=ss(.15f,.953f,1.f-abs(dot(hit.view,n)));
        V oil=mix(rgb(209,165,147),rgb(169,198,204),.33f+.321f*sinf(q*14.24f+w));
        m.base=mix(m.base,oil,.437f*pearly);
        m.base*=.783f+.133f*q+.13f*w+.117f*grain*fine;
        n=un(n+tangent*(.013f*grain));
    }else{
        float lip=ss(.875f,.994f,q+.023f*(w-.5f));
        float lamina=ss(.317f,.866f,.461f*age+.411f*w+.267f*q);
        float stripe=ss(-.29f,.36f,sinf(7.167f*q+4.62f*j+w));
        float ribbon=ss(.227f,.921f,sinf(k0+.113f*w));
        float border=ss(.414f,.761f,age*.38f+q*.418f+w*.38f-.087f);
        float young=ss(.957f,.993f,q+.018f*(w-.41f));
        float radial=sin(atan2f(v.x,1.e-6f+v.y)*(16+22*j)+2.17f*w);
        V horn=mix(rgb(128,93,49),rgb(67,57,39),.39f+.328f*w);
        m.base=mix(m.base,horn,.49f*stripe*lamina+.223f*ribbon*border);
        m.base=mix(m.base,rgb(234,222,198),.587f*young+.21f*lip);
        m.base=mix(m.base,rgb(85,76,58),dust*.517f);
        m.base*=.776f+.173f*w+.162f*age+.151f*fine*grain+.063f*fine*radial;
        n=un(n+tangent*(.162f*grain+.034f*radial)*fine);
    }
}
}
