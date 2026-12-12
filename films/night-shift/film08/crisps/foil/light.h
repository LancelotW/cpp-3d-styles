#pragma once
namespace foil {
// A tiny opera house seen in reflection. In addition to the broad key there are
// three ranks of footlights, the brass guard rail and the ivory backs of two gloves.
struct House {
    V light;
    float lamp,rail,brass,silk,shade;
};
inline House reflected(V r,V direction,float key,float fill){
    float view=sat(r.dot(direction)),right=sat(r.dot(V(.677f,-.579f,.456f)));
    float skirt=sat(r.dot(V(-.441f,.698f,.564f)));
    float crown=sat(r.dot(V(.156f,-.293f,-.944f)));
    float a=atan2f(r.x,r.z),dy=r.y+.21f+.12f*r.z-.062f*r.x*r.x;
    float gold=gauss(dy*31)+.6f*gauss((dy-.067f)*57)+.46f*gauss((dy-.595f)*64);
    float b=sin(13.f*a+.22f*sinf(a*3.f));
    float c=sin(21.f*a+1.21f);
    float little=gauss((dy+.086f)*24.f)*gauss(3.82f*b)+gauss((dy-.527f)*30)*gauss(4.6f*c);
    float series=gauss((dy+.097f)*6.8f)*(.42f+.58f*sq(b))+gauss((dy-.529f)*8.7f)*(.42f+.58f*sq(c));
    // Narrow strips in the brass of the upper boxes, broken by the posts.
    float strips=gauss((r.x-.47f+.16f*r.y)*42.f)*ss(.27f,.84f,r.z)*ss(.37f,-.15f,r.y)
                +.73f*gauss((r.x+.72f+.25f*r.y)*64.f)*ss(.14f,.74f,r.z)*ss(.49f,-.45f,r.y);
    float spark=gauss((r.y+.58f+.12f*r.x)*43.f)*gauss(2.95f*sinf(16.4f*a-.24f))*ss(.23f,.78f,r.z);
    float klieg=ss(.955f,.998f,view)*.76f+ss(.984f,.991f,view)*1.16f+ss(.991f,.994f,view)*2.55f;
    float trapeze=ss(.981f,.997f,right)*.82f+ss(.974f,.996f,crown)*1.25f;
    float silk=(.64f*gauss((view-.939f)*5.8f)+.93f*gauss((skirt-.96f)*5.8f))*(.06f+.94f*fill)+.48f*gauss((right-.879f)*5.31f);
    float arc=.17f*series+.38f*gold+.63f*little;
    float dark=ss(.03f,.57f,r.y)*ss(.99f,.67f,r.y)*(.55f+.45f*r.z);
    V light=V(1.08f,.924f,.731f)*((.036f+key*.964f)*klieg+(.032f+.968f*fill)*trapeze)+
            V(1.0f,.73f,.353f)*((.1f+.9f*fill)*(.52f*gold+2.55f*little))+
            V(1.07f,.94f,.74f)*(.16f+.84f*key)*(1.85f*strips+3.82f*spark);
    return {light,klieg+trapeze+little,gold,arc,silk,dark};
}
inline float hair(float d,float half,float edge){return ss(half+edge,half-edge,fabsf(d));}
inline float gilt(float u,float v){
    // Very fine stamping, repeated around the cylinder so it also reads as a
    // linked pattern when the wrapper springs open.
    float x=54.f*(u-.5f),ax=fabsf(x),z=44.45f*(v-.5f);
    float band=hair(ax-6.17f,.113f,.048f)+hair(ax-6.62f,.034f,.044f);
    band+=hair(ax-24.84f,.32f,.059f)+hair(ax-25.72f,.071f,.054f);
    band+=.77f*hair(min(v,1-v)*44.45f-.27f,.065f,.058f);
    float diam=fabsf(frac(z*.48f+.26f)-.5f)*2;
    band+=ss(.72f,.4f,fabsf(ax-23.59f)+diam*1.16f);
    if(ax<3.f){
        float y=(frac(z/14.82f+.171f)-.5f)*14.82f;
        float b=atan2f(y,x),r=len(x,y);
        float flower=.5f+.5f*cosf(8*b),tip=.5f+.5f*cosf(4*b);
        float petal=1.09f+(.35f+.74f*tip)*flower;
        float sun=hair(r-petal,.084f,.052f)+hair(r-(.96f+.23f*flower),.061f,.055f);
        sun+=hair(r-.52f,.084f,.045f)+ss(.34f,.20f,r);
        sun+=hair(r-2.51f,.14f,.055f)*ss(.92f,.99f,tip);
        band+=sun;
    }
    return sat(band);
}
#include "sugar.h"
inline V shade(const Fragment&f,V eye,V L,float key,float fill,float ao,float pixelsPerMM){
    V n=f.n.unit();if(n.dot(eye)<0)n=-n;
    const bool packet=f.mat==CRISPS,lozenge=f.mat==TOFFEE;
    float u=f.rest.x,v=f.rest.y;
    // Fold lines have a tiny, fixed microfacet that travels with the original sheet.
    if(!lozenge){
        float a=packet?76.f:46.f,b=packet?109.f:36.f;
        float x=a*u+v*4.12f,y=b*v-17.3f*u;
        float r=crushed(x,y),s=crushed(y*.87f+3.21f,x*1.92f+.41f);
        float wave=(packet?.05f:.102f);
        if(!packet){
            // Broken planes in the film, scored along its prevailing grain.
            float a=u*15.38f+2.74f*v,b=v*11.9f-u*2.137f;
            float p=crushed(a,b);
            r+=3.6f*(crushed(a+.115f,b+.018f)-p);
            s+=5.1f*(crushed(a-.023f,b+.115f)-p);
        }
        V tangent=(f.warp-n*n.dot(f.warp)).unit();
        V across=n.cross(tangent);
        n=(n+(tangent*r+across*s)*wave).unit();
    }
    float ne=sat(n.dot(eye));
    V r=2.f*ne*n-eye;
    House env=reflected(r,L,key,fill);
    if(lozenge)return glass(f,n,eye,L,env,key,fill,ao);
    float fvr=pow5(1-ne), nl=sat(n.dot(L)),grazing=sq(1-ne);
    // Light enters through the front and is dyed on a second journey through
    // the back. A sharp ivory reflection stays on the front interface.
    float colour=sat(.15f+nl*.76f*key+.17f*fill+.53f*grazing);
    float catchlight=.076f+.26f*fill+.44f*key;
    float ink=packet?0:gilt(u,v);
    float paper=packet?.64f:1.16f;
    float under=.095f+.504f*sq(colour)+.181f*env.brass+.26f*env.silk-.09f*env.shade;
    float reflectedLight=(.29f*env.silk+.121f*env.rail+.61f*env.brass)*paper;
    V body=f.col*under;
    body+=V(.007f,.535f,.218f)*(reflectedLight+.39f*fvr+.024f*(1-ne));
    body*=.54f+.46f*ao;
    V glints=V(.81f,1.0f,.757f)*env.light*((.325f+.59f*grazing)*paper*f.spec);
    glints+=V(.91f,1,.78f)*((.027f*env.silk+.069f*fvr+.094f*env.brass)*catchlight);
    V gold=(V(1.f,.605f,.165f)*(.21f+1.42f*nl*key+.91f*env.brass+.39f*env.silk)+
             V(.32f,.159f,.013f)*(.24f+.55f*fill))*(.19f+.81f*ao)+env.light*.58f;
    glints+=V(.96f,.87f,.70f)*(.047f*grazing+.036f*env.rail)*paper*catchlight;
    V c=body*(.31f+.69f*(.32f*fill+.68f*ao))+glints*(.24f+.76f*ao);
    if(packet&&f.rest.z>0){
        V colour=press::plate().pigment(u,v,pixelsPerMM,ne);
        float enamel=ss(.12f,.7f,colour.x)*ss(.21f,.73f,colour.z);
        float metal=ss(.25f,.80f,colour.x)*(1.f-enamel)*ss(.08f,.49f,colour.y);
        float density=ss(.11f,.59f,colour.x);
        float weight=.17f+.27f*fill+.59f*nl*key+.13f*env.silk;
        V pigment=colour*colour;
        V printed=pigment*(weight+.30f*enamel+.19f*metal+.71f*metal*env.brass);
        printed+=glints*(.91f-.62f*enamel+.25f*metal);
        printed*=.27f+.73f*ao;
        float green=sat((colour.y-.12f)/.38f);
        V ground=c*(.07f+.93f*green);
        return mix(ground,printed,sat(density+ss(.27f,.1f,colour.y)));
    }
    return mix(c,gold,ink);
}
}
