#pragma once
#include "atelier.h"

namespace maestro {
struct Pattern{
    const Frame& f;
    struct Chest{float y,r,depth,back;};
    inline static constexpr Chest outline[]={
        {-.064f,.149f,.114f,.106f},{-.024f,.165f,.123f,.116f},{.014f,.165f,.121f,.113f},
        {.055f,.150f,.122f,.105f},{.102f,.144f,.118f,.102f},{.161f,.148f,.121f,.105f},
        {.211f,.160f,.133f,.108f},{.268f,.174f,.145f,.114f},{.328f,.186f,.153f,.119f},
        {.374f,.192f,.149f,.122f},{.410f,.205f,.134f,.120f},{.448f,.220f,.125f,.113f},
        {.477f,.222f,.110f,.105f},{.501f,.203f,.099f,.105f},{.519f,.153f,.093f,.094f},
        {.533f,.102f,.083f,.079f},{.540f,.071f,.060f,.058f},{.546f,.038f,.036f,.040f}};
    Chest panel(float y)const{
        constexpr int n=sizeof(outline)/sizeof(Chest);
        int i=0;while(i<n-2&&outline[i+1].y<y)i++;
        auto a=outline[max(0,i-1)],b=outline[i],c=outline[i+1],d=outline[min(n-1,i+2)];
        float t=clamp((y-b.y)/(c.y-b.y));
        return {y,spline(a.r,b.r,c.r,d.r,t),spline(a.depth,b.depth,c.depth,d.depth,t),spline(a.back,b.back,c.back,d.back,t)};
    }
    V surface(float angle,float y,float offset=0)const {
        float sn=sinf(angle),cs=cosf(angle),d=abs(sn);
        auto section=panel(y);
        float x=section.r*sn,z=cs*(cs>0?section.depth:section.back);
        float raise=x<0?f.shrugL:f.shrugR;
        float armLift=(x<0?f.elbowL.y-f.jointL.y:f.elbowR.y-f.jointR.y);
        float t=step(.298f,.516f,y),l=step(.04f,.18f,abs(x));
        float shoulder=raise*t*l;
        float blade=step(.13f,-.75f,cs);
        float strain=clamp((armLift+.251f)*3.8f);
        float wrinkle=.0026f*sinf(86.71f*y+4.f*sn+.8f)*g(y,.154f,.12f);
        wrinkle+=.0029f*sinf(153.1f*y+8.5f*sn+1.3f)*g(y,.111f,.059f);
        wrinkle+=.0021f*sinf(31.f*angle+10*y)*(.22f+.74f*step(.25f,.48f,y));
        wrinkle+=.0014f*cosf(angle*16+12.81f*y+.46f);
        // Gather at each armhole. Its shadow moves separately from the
        // shoulder that it covers. The centre back is cut on the fold.
        float scapula=blade*(.013f+.018f*strain+.105f*raise)*g(abs(x),.121f,.058f)*g(y,.378f,.103f);
        float centre=-blade*.0091f*g(x,.002f,.026f)*g(y,.347f,.166f);
        float pull=blade*(.002f+.004f*strain)*sinf(107*y-41.f*abs(x)-2.36f*sn)*g(y,.372f,.133f)*g(abs(x),.139f,.074f);
        float bellows=.011f*step(.44f,.84f,d)*g(y,.412f,.057f)*cosf(24*y-11*sn+.8f);
        float radius=offset+wrinkle+scapula+centre+pull+bellows;
        z+=cs*radius; x+=sn*radius;
        float arch=f.breath*step(.17f,.49f,y);
        float height=y+shoulder+arch-.004f*cosf(3*angle+.13f)*g(y,-.027f,.032f);
        float roll=step(.012f,.324f,y);
        V point={x,height,z+.009f*t};
        return mix(f.pelvis(point),f.coat(point),.66f+.34f*roll);
    }
    V chest(float x,float y,float offset=0)const {
        float a=asinf(clamp(x/panel(y).r,-.998f,.998f));
        return surface(a,y,0)+f.coat.z*offset;
    }
    V back(float x,float y,float offset=0)const {
        float a=asinf(clamp(x/panel(y).r,-.998f,.998f));
        return surface(pi-a,y,0)-f.coat.z*offset;
    }
};
inline void Maker::coat()const {
    Pattern cut{f};
    auto& D=f.coat;
    auto casing=[&](float u,float v){
        float a=u*tau;
        float low=-.034f+.083f*step(.61f,.949f,cosf(a));
        return cut.surface(a,lerp(low,.545f,v));
    };
    surface(res(75),res(55),casing,[&](float u,float v,int i,int j){
        float window=.955f+.06f*noise(i,j,74);
        float light=.052f*cosf(6.28f*u*12+3*v);
        return M(V(36.5f,29.0f,39.5f)*(window+light),WOOL);
    },.138f,true);
    // Back seam, pick stitching and the broad curved hem of the yoke.
    seam([&](float u){return cut.back(0,.053f+u*.457f,.0025f);},41,.0024f,shade);
    seam([&](float u){return cut.back(.0028f,.056f+u*.455f,.0033f);},75,.0009f,piping,true);
    for(int j:{-1,1}){
        float s=j;
        auto dart=[&](float u,float move){
            float x=.075f+.052f*powf(u,2)+.019f*sinf(4.139f*u+.21f);
            return cut.back(s*(x+move),.083f+.349f*u,.0024f);
        };
        seam([&](float u){return dart(u,0);},38,.00165f,shade);
        seam([&](float u){return dart(u,.0023f);},58,.001f,piping,true);
        auto shoulder=[&](float u){
            return cut.surface(s*lerp(2.51f,1.04f,u),.497f+.013f*sinf(u*pi),.0035f);
        };
        seam(shoulder,25,.0019f,shade);
        seam([&](float u){return shoulder(u)+D.y*.002f;},41,.00085f,piping,true);
        // Worn wool edge at the seam of the upper sleeve.
        if(lod>=2){
            Random nap(11403+j);
            for(int k=0;k<trim(99);k++){
                float u=nap(.01f,.98f),height=nap(.0011f,.0042f);
                V p=shoulder(u)+D.y*nap(-.001f,.002f);
                V tip=p+(D.y+D.x*nap(-.72f,.72f)+D.z*nap(-.28f,.51f))*height;
                line(p,tip,.00023f,M(102,81,70,WOOL));
            }
        }
        for(int k=0;k<2;k++){
            float u=.288f+.067f*k;
            seam([&](float t){
                return cut.surface(s*(2.04f+.49f*t),u+.061f*t+.006f*sinf(pi*t),.0024f);
            },19,.00081f,M(42,34,45,WOOL));
        }
    }
    // Eased collar with a rolled ivory inner edge. A short wooden dowel
    // is the neck. The upper end swivels inside the hair and wooden chin.
    V neck=f.shoulder+D.y*.058f+D.z*.013f;
    V jaw=f.head(0,-.083f,-.009f);
    tube({{neck-Y*.017f,.078f,.076f},{neck,.076f,.078f},{mix(neck,jaw,.39f),.069f,.067f},
          {mix(neck,jaw,.70f),.068f,.074f},{jaw,.078f,.082f}},D.x,fade(flesh,sienna,.23f),26,2,.025f,.22f);
    auto collar=[&](float u,float v,float inside){
        float a=lerp(.60f,tau-.60f,u),sn=sinf(a),cs=cosf(a);
        float drop=step(.32f,.84f,cs);
        float low=.483f-.027f*drop;
        float y=lerp(low,.558f-.013f*drop,v)+f.breath;
        float flare=.006f*sinf(v*pi);
        float x=.104f-.017f*v+flare;
        float z=.102f-.009f*v+flare;
        return D((x+inside)*sn,y,(z+inside)*cs+.011f);
    };
    patch(res(47),res(7),[&](float u,float v){return collar(u,v,.003f);},M(29,21,30,VELVET),.13f);
    seam([&](float u){return collar(u,.977f,.004f);},52,.0027f,M(65,48,54,SILK));
    seam([&](float u){return collar(u,.889f,.005f);},82,.00088f,piping,true);
    patch(res(47),res(6),[&](float u,float v){return collar(u,.78f+.47f*v,-.006f);},pearl,.11f);
    seam([&](float u){return collar(u,1.23f,-.005f);},60,.0016f,linen);
    // The collar points turn away from the knot of the cravat.
    for(int side:{-1,1}){
        float s=side;
        V a=D(s*.069f,.541f+f.breath,.062f),b=D(s*.027f,.552f+f.breath,.113f);
        V c=D(s*.078f,.443f+f.breath,.145f),d=D(s*.105f,.492f+f.breath,.066f);
        auto wing=[&](float u,float v){
            V p=mix(mix(a,b,u),mix(d,c,u),v);
            return p+D.z*(.009f*sinf(pi*u)+.018f*sinf(pi*v));
        };
        patch(res(9),res(10),wing,pearl,.18f);
        seam([&](float u){return wing(1,u);},12,.00135f,ivory);
    }
    front();tails();
}
inline void Maker::front()const {
    Pattern cut{f};auto& B=f.coat;
    auto shirt=[&](float u,float v){
        float x=2*u-1;
        float y=.142f+.377f*v+.008f*sq(x)*sq(1-v);
        float width=.047f+.038f*v;
        float plait=.0018f*cosf(x*6.36f*pi+.17f)+.00061f*cosf(x*19*pi+v);
        return cut.chest(width*x,y,.006f+plait+.0017f*(1-x*x));
    };
    patch(res(32),res(22),shirt,ivory,.16f,false,false,.035f);
    for(int side:{-1,1}){
        float s=side;
        auto vest=[&](float u,float v){
            float y=.022f+.256f*v+.021f*sq(u)*(1-v);
            float border=.029f+.046f*v;
            float x=lerp(-.0015f+.054f*step(.47f,.997f,v),border,u);
            return cut.chest(s*x,y,.013f+.0024f*sinf(pi*u)+.0011f*sinf(8*v));
        };
        patch(res(14),res(19),vest,M(189,161,121,SILK),.16f);
        seam([&](float u){return vest(0,u);},21,.0028f,linen);
        // Peaked lapel. The cloth turns over sharply across the gorge and
        // rolls into a broader facing where it passes the breast pocket.
        auto facing=[&](float u,float v){
            float in=.029f+.045f*v+.011f*sinf(2.8f*v);
            float out=curve(v,{{0,.034f},{.11f,.057f},{.28f,.079f},{.62f,.141f},
                  {.791f,.181f},{.836f,.161f},{.869f,.110f},{.901f,.153f},{1,.088f}});
            float x=s*lerp(in,out,u);
            float y=.051f+v*.448f+u*.013f*sinf(v*pi*1.48f);
            float fold=.019f+.014f*sinf(pi*u)+.0057f*sinf(pi*.87f*v)+.004f*step(.6f,.93f,v);
            float sharp=.008f*g(v,.887f,.042f)*u;
            return cut.chest(x,y,fold+sharp)+B.x*(s*.004f*(1-u));
        };
        surface(res(15),res(44),facing,[&](float u,float v,int i,int j){
            return M(mix(V(48,37,46),V(26,20,31),.63f*u+.021f*noise(i,j)),SILK);
        },.13f);
        seam([&](float u){return facing(.016f,u);},36,.0024f,M(66,50,55,SILK));
        seam([&](float u){return facing(.98f,u);},46,.0018f,shade);
        seam([&](float u){return facing(.918f,u);},86,.00078f,piping,true);
        auto fold=[&](float u,float v){
            float x=s*(.026f+.094f*u+.013f*v);
            float y=.018f+.089f*v-.023f*u+.005f*sinf(u*pi);
            return cut.chest(x,y,.013f+.007f*sinf(pi*u));
        };
        patch(res(15),res(7),fold,cloth,.14f);
        seam([&](float t){return fold(t,.06f);},20,.0021f,satin);
        for(int k=0;k<3;k++){
            float y=.122f+k*.060f;
            V pin=cut.chest(s*(.111f+.0042f*k),y,.008f);
            V n=unit(B.z+B.x*(s*.65f));
            stud(pin,B.x-B.z*(.65f*s),B.y,{.0091f,.0091f,.0042f},jet,13,7);
            if(lod>1)line(pin+n*.0042f-B.y*.002f,pin+n*.0042f+B.y*.002f,.00082f,piping);
        }
    }
    for(int k=0;k<4;k++){
        float y=.097f+k*.077f;
        V p=cut.chest(-.004f,y,.0207f);
        stud(p,B.x,B.y,{.0074f,.0073f,.0043f},k<2?bronze:M(107,71,41,BRASS),13,7);
        stud(p+B.z*.0035f,B.x,B.y,{.0052f,.0053f,.0029f},k<2?jet:pearl,11,6);
    }
    if(lod>0){
        // A glint of folded pocket-watch chain disappears under a lapel.
        auto chain=[&](float u){return cut.chest(-.012f-.118f*u,.155f-.055f*sinf(u*pi)-.011f*u,.030f);};
        seam(chain,27,.00153f,bronze);
        for(int k=0;k<17;k++){
            float u=(k+.25f)/17;
            V p=chain(u),t=unit(chain(u+.01f)-chain(u-.01f));
            V v=k%2?B.z:cross(t,B.z);
            stud(p,t,v,{.0036f,.00187f,.00112f},k%2?bronze:M(205,154,80,BRASS),7,4);
        }
    }
    // Two folded muslin wings, alternate cut edges and a pinched centre.
    // Each half rolls over a lining which peeps through beneath the knot.
    V knot=B(.002f,.474f+f.breath,.152f);
    for(int j:{-1,1}){
        float s=j;
        auto silk=[&](float u,float v,float lin){
            float w=2*v-1;
            float d=.103f*(j<0?.971f:1.035f);
            float x=s*(.009f+u*d+.0043f*w+.0026f*sinf(3*pi*v)*u);
            float y=w*(.018f+.025f*u)+.0051f*u*s+.006f*sinf(4.72f*u+.45f*s)*w;
            float z=.009f*sinf(pi*v)+.0088f*sinf(pi*u)-.034f*u*u+.0074f*sinf(7.12f*v+u*1.01f)*u;
            z+=.008f*sinf(tau*v+1.5f*u)*(1-u)+.0037f*sinf(13.67f*v+2.11f*u);
            // The knot is wired fast. Only the two hems have any play.
            float bias=u*u*(.86f+.14f*s);
            y+=bias*(.0021f*f.hair-.0026f*abs(B.z.y));
            z+=bias*(-.010f*B.z.y+.0026f*s*f.hair);
            return knot+B.orient({x,y+lin*.004f,z+lin*.012f});
        };
        patch(res(15),res(14),[&](float u,float v){return silk(u,v,-1);},M(169,139,103,SILK),.18f);
        patch(res(19),res(19),[&](float u,float v){return silk(u,v,0);},M(232,214,179,SILK),.19f,false,false,.046f);
        for(int k:{0,1})seam([&](float u){return silk(u,float(k),.04f);},20,.00119f,ivory);
        seam([&](float u){return silk(.987f,u,0);},21,.00159f,pearl);
        seam([&](float u){return silk(.938f,u,.071f);},22,.00073f,linen,true);
        patch(res(7),res(13),[&](float u,float v){return silk(1,v,-u);},M(193,157,112,SILK),.17f);
    }
    tube({{knot-B.y*.027f,.014f,.012f},{knot-B.y*.023f,.022f,.019f},
          {knot-B.y*.011f+B.x*.002f,.021f,.022f},{knot+B.y*.006f,.023f,.022f},
          {knot+B.y*.020f-B.x*.002f,.025f,.015f},{knot+B.y*.026f,.014f,.012f}},
         B.x,M(230,212,177,SILK),18,2,.076f,.18f,15);
}
} // namespace maestro
