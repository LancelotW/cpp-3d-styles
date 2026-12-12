#pragma once
#include "atelier.h"

namespace father {
// Mr Bellini's summer suit is cut a little close through the waist. The
// front and back use a different depth and the skirt follows his hips.
// All the facings, darts, pockets and buttons are fitted to these panels.
struct Canvas {
    const Frame& f;
    struct Draft{float y,width,fore,back;};
    inline static constexpr Draft paper[]={
      {-.133f,.187f,.137f,.133f},{-.114f,.188f,.138f,.133f},
      {-.080f,.184f,.133f,.131f},{-.039f,.182f,.125f,.130f},{.017f,.179f,.127f,.126f},
      {.077f,.173f,.133f,.119f},{.129f,.166f,.139f,.112f},{.181f,.164f,.142f,.111f},
      {.238f,.172f,.148f,.111f},{.306f,.187f,.155f,.120f},{.366f,.199f,.155f,.125f},
      {.410f,.210f,.148f,.124f},{.454f,.225f,.139f,.121f},{.491f,.228f,.124f,.118f},
      {.527f,.227f,.108f,.110f},{.548f,.212f,.098f,.102f},{.564f,.178f,.092f,.096f},
      {.574f,.126f,.089f,.086f},{.582f,.073f,.062f,.066f},{.585f,.039f,.040f,.042f}};
    static Draft section(float y){
        constexpr int n=sizeof(paper)/sizeof(Draft);int i=0;
        while(i<n-2&&paper[i+1].y<y)i++;
        auto a=paper[max(i-1,0)],b=paper[i],c=paper[i+1],d=paper[min(n-1,i+2)];
        float t=clamp((y-b.y)/(c.y-b.y));
        return {y,spline(a.width,b.width,c.width,d.width,t),spline(a.fore,b.fore,c.fore,d.fore,t),
            spline(a.back,b.back,c.back,d.back,t)};
    }
    V release(V p)const{
        if(!f.ceremony||f.h.wrap<=.004f)return p;
        auto& h=f.h;V d=p-h.capCentre;float r=.102f;
        float squash=step(.128f,.022f,abs(d.x))*step(.192f,.049f,abs(d.y));
        float maxFront=h.capCentre.z-h.capRadii.z-.029f+.069f*sq(clamp(abs(d.x)/r));
        float soft=.016f,delta=p.z-maxFront;
        float lift=.5f*(delta+sqrtf(delta*delta+soft*soft));
        p.z-=squash*h.wrap*lift;
        return p;
    }
    V shell(float angle,float y,float extra=0)const{
        float sn=sinf(angle),cs=cosf(angle),side=sn>0?1.f:-1.f;
        const Arm& arm=f.hand(sn>0?1:-1);
        auto p=section(y);
        float belly=g(y,.152f,.180f);
        p.fore+=.077f*belly+.016f*g(y,-.047f,.127f)+.012f*g(y,.209f,.097f);
        p.back+=.009f*belly;
        p.width+=.0324f*belly;
        float x=sn*p.width,d=abs(x);
        float shoulder=(arm.shrug-.0061f)*step(.304f,.55f,y)*step(.043f,.201f,d);
        float arch=.0067f*g(d,.151f,.042f)*g(y,.551f,.046f)+f.breath*step(.124f,.491f,y);
        float blade=step(.21f,-.74f,cs),under=step(.064f,.178f,d);
        float high=step(.169f,.479f,y);
        float strain=clamp(3.4f*(arm.elbow.y-arm.shoulder.y+.261f));
        float back=.014f*blade*g(d,.123f,.052f)*g(y,.408f,.14f)*(1+.91f*strain);
        back-=.0071f*blade*g(x,.003f,.018f)*g(y,.289f,.18f);
        float crease=.0014f*sinf(18.f*angle+7.14f*y+.17f*side)+.00121f*cosf(27*angle-6.76f*y);
        crease+=g(y,.122f,.089f)*(.0021f*sinf(96.1f*y+5.44f*sn)+.0015f*cosf(166*y+9.46f*sn));
        crease+=under*high*(.0027f+.0029f*strain)*sinf(105*y-34*d+1.33f*sn);
        crease+=under*high*.005f*g(y,.409f,.058f)*cosf(27*y-10*sn+.9f);
        crease+=f.wind*.002f*sn*sinf(43*y+f.pulse-.8f)*g(y,.098f,.124f);
        float skirt=step(.064f,-.135f,y);
        float flap=f.wind*skirt*(.0234f+.009f*side*sinf(f.pulse*2-.13f)+.006f*f.hair);
        float off=extra+crease+back;
        x+=sn*(off+skirt*.008f);
        float z=(cs>0?p.fore:p.back)*cs+cs*off+.011f*high-flap;
        float sway=-.0033f*skirt*cosf(angle*3+.11f)+.014f*flap*sinf(angle*4);
        V local{x,y+shoulder+arch+sway,z};
        float keep=step(-.134f,.277f,y);
        return release(mix(f.pelvis(local),f.coat(local),.31f+.69f*keep));
    }
    V front(float x,float y,float thick=0)const{
        float a=asinf(clamp(x/(section(y).width+.0324f*g(y,.152f,.180f)),-.998f,.998f));
        return shell(a,y)+f.coat.z*thick;
    }
    V back(float x,float y,float thick=0)const{
        float a=asinf(clamp(x/(section(y).width+.0324f*g(y,.152f,.180f)),-.998f,.998f));
        return shell(pi-a,y)-f.coat.z*thick;
    }
};
inline void Maker::jacket()const{
    Canvas cut{f};auto& H=f.coat;
    auto shape=[&](float u,float v){
        float a=(u-.5f)*tau,cs=cosf(a);
        float hem=-.126f+.008f*step(.84f,1.f,cs)+.015f*step(-.91f,-1.f,cs);
        return cut.shell(a,lerp(hem,.585f,v));
    };
    surface(res(76,28),res(54,17),shape,[&](float u,float v,int i,int j){
        float web=1+.019f*(noise(i,j,158)-.5f)+.0062f*sinf(24*pi*u+v*8);
        return M(V(226,215,191)*web,LINEN);
    },.131f,true);
    // A turned hem and a curved front overlap. The stitch line is set in
    // from the chalk edge by three millimetres of real cloth.
    auto edge=[&](float u){float a=(u-.5f)*tau;return shape(u,0)+H.orient({.0018f*sinf(a),0,.0018f*cosf(a)});};
    seam(edge,92,.0022f,linen);
    seam([&](float u){return edge(u)+H.y*.0038f;},149,.00076f,piping,true);
    patch(res(62),res(4),[&](float u,float v){
        V q=shape(u,0);return mix(q,H(0,-.112f,0),v*.241f)-H.y*(.002f*sinf(pi*v));
    },M(174,146,108,LINEN),.11f,true);
    auto placket=[&](float u,float v){
        float y=lerp(-.115f,.247f,v);
        float x=lerp(.012f+.061f*step(0,.38f,v),-.113f-.015f*v,u);
        return cut.front(x,y,.0042f+.00166f*cosf(pi*u)+.002f*sinf(v*pi));
    };
    patch(res(15),res(29),placket,cloth,.128f);
    seam([&](float q){return placket(0,q);},35,.00142f,M(190,169,135,LINEN));
    seam([&](float q){return placket(.019f,q);},48,.00079f,piping,true);
    seam([&](float u){return cut.back(.0002f,.026f+.50f*u,.0023f);},45,.00128f,stitch);
    seam([&](float u){return cut.back(-.0029f,.029f+.494f*u,.0028f);},66,.00071f,piping,true);
    for(int j:{-1,1}){
        float s=j;
        auto dart=[&](float u,float dx){
            float x=.079f+.041f*u+.021f*sinf(3.165f*u+.19f);
            return cut.back(s*(x+dx),.023f+.384f*u,.0021f);
        };
        seam([&](float u){return dart(u,0);},32,.0012f,M(181,161,128,LINEN));
        seam([&](float u){return dart(u,.0029f);},54,.00081f,piping,true);
        auto shoulder=[&](float u){
            return cut.shell(s*lerp(2.56f,1.061f,u),.534f+.014f*sinf(pi*u),.00191f);
        };
        seam(shoulder,29,.00153f,M(199,179,146,LINEN));
        seam([&](float u){return shoulder(u)+H.y*.0025f;},39,.00089f,piping,true);
        // Slanted hip pockets and their padded flaps.
        auto pocket=[&](float u,float v){
             float x=s*(.07f+.095f*u-.004f*v),y=.077f-.019f*u-.047f*v;
             return cut.front(x,y,.0076f+.0024f*v+.0022f*sinf(pi*u));
        };
        patch(res(16),res(7),pocket,M(226,214,191,LINEN),.102f);
        seam([&](float u){return pocket(u,1);},24,.00132f,piping);
        seam([&](float u){return pocket(u,.91f);},27,.00076f,M(179,154,122,LINEN),true);
        seam([&](float u){return pocket(u,0)-H.y*.0012f;},21,.00141f,stitch);
        for(int k:{0,1})seam([&](float u){return pocket(k,u);},9,.00114f,ivory);
    }
    // A swivelling neck, set back into the occiput. The front reaches the
    // Adam's apple and the back vanishes into the short dark hair.
    V neck=f.shoulder+H.orient({-.004f,.038f,.009f});
    V jaw=f.head(.001f,-.042f,-.018f);
    V mid=mix(neck,jaw,.47f)-H.z*.005f;
    tube({{neck-H.y*.033f,.076f,.071f},{neck,.072f,.069f},{mix(neck,mid,.56f),.066f,.062f},
          {mid,.059f,.061f},{mix(mid,jaw,.51f),.058f,.060f},{jaw,.057f,.060f}},
          H.x,fade(flesh,sienna,.18f),25,2,.024f,.152f);
    // Ivory collar lining, rolled jacket collar and a sliver of shirt.
    auto band=[&](float u,float v,float out){
        float a=lerp(.57f,tau-.57f,u),sn=sinf(a),cs=cosf(a);
        float drop=step(.24f,.87f,cs);
        float y=lerp(.516f-.021f*drop,.607f-.019f*drop,v)+f.breath;
        float swell=.0058f*sinf(v*pi);
        float x=.103f-.019f*v+swell;
        float z=.101f-.019f*v+swell;
        return H((x+out)*sn,y,(z+out)*cs+.014f);
    };
    patch(res(44),res(9),[&](float u,float v){return band(u,v,.003f);},M(215,199,173,LINEN),.13f);
    seam([&](float u){return band(u,.988f,.004f);},59,.00204f,piping);
    seam([&](float u){return band(u,.915f,.0048f);},75,.00083f,stitch,true);
    patch(res(44),res(7),[&](float u,float v){return band(u,.76f+.443f*v,-.006f);},pearl,.136f);
    seam([&](float u){return band(u,1.192f,-.006f);},53,.00188f,ivory);
    finery();
}
inline void Maker::finery()const{
    Canvas cut{f};auto& B=f.coat;
    auto shirt=[&](float u,float v){
        float x=2*u-1,y=.184f+.383f*v;
        float width=.040f+.055f*v;
        return cut.front(x*width,y,.0079f+.0012f*cosf(16.72f*pi*u)+.00072f*sinf(43*v+11*u));
    };
    surface(res(23),res(26),shirt,[&](float u,float v,int i,int j){
        return M(V(239,237,222)*(.988f+.021f*noise(i,j,61)),LINEN);
    },.14f);
    for(int side:{-1,1}){
        float s=side;
        V a=B(s*.054f,.601f+f.breath,.074f),b=B(s*.019f,.588f+f.breath,.120f);
        V c=cut.front(s*.064f,.480f,.034f),d=B(s*.108f,.533f+f.breath,.077f);
        auto tab=[&](float u,float v){
             return mix(mix(a,b,u),mix(d,c,u),v)+B.z*(.009f*sinf(pi*u)+.012f*sinf(pi*v));
        };
        patch(res(10),res(12),tab,pearl,.122f);
        seam([&](float u){return tab(1,u);},13,.00124f,piping);
        seam([&](float u){return tab(u,1);},14,.00119f,ivory);
    }
    // Narrow knit tie. The knot is slightly asymmetric, with a dimple
    // pressed out of the darker strip beneath it. It works loose by the
    // final kiss but remains tucked under both layers of the suit.
    float crooked=f.loose*.014f+.0019f*f.toss;
    auto blade=[&](float u,float v){
        float y=.225f+.299f*v;
        float w=lerp(.033f,.021f,v)+.0028f*g(v,.43f,.23f);
        float q=2*u-1;
        float x=w*q+crooked*v+.0026f*sinf(v*4.34f)+.0053f*f.wind*sinf(pi*v);
        float roll=.021f+.0036f*(1-q*q)-.0051f*bell((q-.081f)/.195f)*step(.74f,1,v);
        return cut.front(x,y,roll);
    };
    surface(res(18),res(46),blade,[&](float u,float v,int i,int j){
        return M(V(30,53,79)*(.924f+.117f*noise(i,j,372)+.032f*(j%2)),SILK);
    },.11f);
    if(lod)for(int j=0;j<trim(57);j++){
        float v=(j+.31f)/trim(57);
        seam([&](float u){return blade(.029f+.94f*u,v+.003f*sinf(tau*u))+B.z*.00051f;},8,.00034f,M(57,77,91,WOOL));
    }
    V knot=cut.front(crooked,.538f-.021f*f.loose,.044f);
    V collarPoint=B(crooked,.581f+f.breath,.125f);
    tube({{knot,.017f,.014f},{knot+B.y*.014f,.024f,.014f},
          {collarPoint-B.y*.011f,.024f,.012f},{collarPoint,.018f,.008f}},
          B.x,M(31,50,74,SILK),15,2,.021f,.12f);
    tube({{knot-B.y*.027f,.012f,.009f},{knot-B.y*.024f,.016f,.013f},
          {knot-B.y*.013f,.019f,.014f},{knot+B.y*.006f,.025f,.016f},
          {knot+B.y*.020f,.028f,.014f},{knot+B.y*.024f,.025f,.014f},{knot+B.y*.026f,.013f,.008f}},
          B.x,M(35,58,82,SILK),19,2,.051f,.14f,13);
    cord(knot+B.orient({-.020f,.017f,.011f}),knot+B.orient({-.014f,.011f,.016f}),
         knot+B.orient({.008f,-.007f,.018f}),knot+B.orient({.016f,-.017f,.012f}),
         .00075f,.00043f,M(65,87,101,SILK),9);
    for(int side:{-1,1}){
        float s=side;
        // Unequal peaked lapels. The longer one continues across the
        // body into the top fastening of a six-button, two-to-close cut.
        auto lapel=[&](float u,float v){
            float low=side>0?.231f:.171f;
            float y=lerp(low,.566f,v)+u*(.005f*sinf(4.74f*v)+.0082f*g(v,.80f,.038f));
            float inner=lerp(side>0?.009f:-.062f,.072f,v)+.0064f*sinf(3.68f*v);
            // The edge has one unbroken bias from the button to the
            // peak. Both corners of the gorge land on a row of stitches.
            float q=clamp(v/.80f);
            float outer=lerp(side>0?.019f:-.052f,.183f,q)+(.006f+(side<0?.030f:0))*sinf(pi*q);
            if(v>.80f)outer=v<.84f?lerp(.183f,.112f,(v-.80f)/.04f):
                v<.88f?lerp(.112f,.149f,(v-.84f)/.04f):lerp(.149f,.091f,(v-.88f)/.12f);
            float fold=.016f+.012f*sinf(pi*u)+.0048f*sinf(pi*v)+.0053f*g(v,.84f,.062f)*u;
            fold+=(side<0?.014f:.009f)*step(.48f,.13f,v);
            float x=s*lerp(inner,outer,u);
            V p=cut.front(x,y,fold);
            return p+B.x*(s*.0027f*(1-u));
        };
        surface(res(14),res(50),lapel,[&](float u,float v,int i,int j){
            return M(mix(V(239,229,207),V(215,201,178),u*.76f+.042f*noise(i,j,72)),LINEN);
        },.116f);
        seam([&](float u){return lapel(.018f,u);},46,.00208f,piping);
        seam([&](float u){return lapel(.991f,u)+B.z*.00121f;},100,.00208f,piping);
        seam([&](float u){return lapel(.938f,u);},100,.00063f,M(181,156,119,LINEN),true);
        seam([&](float u){return lapel(1,u)-B.z*.0034f;},75,.00151f,stitch);
        patch(res(3),res(50),[&](float u,float v){return lapel(1,v)-B.z*(.0041f*u);},linen,.112f);
        for(int k=0;k<3;k++){
            float y=.042f+.092f*k;
            float x=s*(.079f+.011f*k);
            V p=cut.front(x,y,.0117f);
            V n=unit(B.z+B.x*(s*.57f)),right=normalTo(B.x,n),up=unit(cross(n,right));
            stud(p,right,up,{.0126f,.0126f,.0048f},M(117,79,49,LEATHER),16,8);
            stud(p+n*.0036f,right,up,{.0108f,.0108f,.0023f},M(183,134,81,VARNISH),15,8);
            stud(p+n*.0051f,right,up,{.0077f,.0077f,.00157f},M(116,76,43,VARNISH),13,6);
            if(lod>=1)for(int j:{-1,1}){
               line(p+n*.0068f+right*.0027f+up*(j*.0021f),p+n*.0068f-right*.0027f+up*(j*.0021f),
                     .00092f,linen);
            }
        }
    }
    // A welt, a folded square and one carnation in the buttonhole.
    auto welt=[&](float u,float v){
        return cut.front(-.082f-.102f*u,.342f+.017f*u+.022f*v,.009f+.0032f*sinf(v*pi));
    };
    patch(res(15),res(6),welt,cloth,.098f);
    seam([&](float u){return welt(u,1);},21,.00121f,piping);
    seam([&](float u){return welt(u,.06f);},23,.00076f,stitch,true);
    auto square=[&](float u,float v){
        float q=.012f+.014f*g(u,.47f,.26f)+.0081f*g(u,.79f,.10f);
        return cut.front(-.091f-.086f*u,.365f+.013f*u+q*v,.0087f+.0027f*sinf(9.9f*u));
    };
    patch(res(16),res(7),square,pearl,.117f);
    seam([&](float t){return square(t,1);},21,.00087f,piping);
    V rose=cut.front(-.122f,.439f,.0485f);
    V n=unit(B.z-B.x*.37f+B.y*(.18f+.16f*f.hair)),a=normalTo(B.x,n),b=unit(cross(n,a));
    auto P=[&](float x,float y,float z){return rose+a*x+b*y+n*z;};
    for(int j:{-1,1}){
        float s=j;
        auto leaf=[&](float u,float v){
            float w=(u-.5f)*sinf(v*pi)*.022f;
            return P(w+s*.027f*v,-.059f*v-.003f*s,.006f*sinf(v*pi)-.009f-.0033f*abs(u-.5f));
        };
        patch(res(6),res(8),leaf,M(59,92,62,VELVET),.17f);
        seam([&](float u){return leaf(.49f,u);},10,.00064f,M(125,139,77,WOOL));
    }
    stud(rose,a,b,{.029f,.028f,.018f},M(151,40,24,VELVET),15,9);
    for(int i=0;i<(lod>=2?19:12);i++){
        float phi=2.39996f*i+.28f;
        float q=clamp(i/(lod>=2?18.f:11.f));
        float size=lerp(.010f,.026f,q);
        auto petal=[&](float u,float v){
            float t=phi+(u-.5f)*(1.93f-.61f*q)+.29f*v;
            float r=q*.013f+v*size*(.84f+.15f*sinf(u*pi)+.048f*sinf(t*18+1.04f*i));
            float z=.007f+.013f*(1-q)+.015f*v-.0092f*q*v*v+.0031f*sinf(5*pi*u+i)*v;
            return P(r*cosf(t),r*sinf(t),z);
        };
        M dye=fade(M(148,22,19,VELVET),M(227,53,33,VELVET),.31f+.61f*noise(i,221));
        patch(res(10,4),res(6,3),petal,dye,.179f);
        if(lod>=2)seam([&](float u){return petal(u,1);},15,.00057f,M(237,79,44,VELVET));
    }
}
} // namespace father
