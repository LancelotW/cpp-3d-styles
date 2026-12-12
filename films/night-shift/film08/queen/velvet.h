#pragma once
#include "studio.h"
namespace loge {
// The extra dressings belong to the same box in both angles. They follow
// the original curved profile of the balcony and the same bolster seam.
inline void upholstery(const Act& act){
    const auto& B=act.space;
    layer=HALL;
    float width=2*sqrtf(sq(6.6f)+sq(8.25f))*tanf(.144f);
    auto rolled=[&](float x,float y,float z){
        float t=x/width;
        float top=.026f*(1-cosf(pi*t))-.056f;
        float mould=.068f*cosf(pi*1.75f*t)-.057f;
        float edge=.096f+.0017f*cosf(tau*(t+.5f)*31.f);
        float r=sqrtf(max(.000001f,edge*edge-y*y));
        return B(x,top+y,mould+r+z);
    };
    // A soft cable of three gold threads over a worn ebony welt.
    int n=act.far?88:280;
    const float stop=width*.5f;
    auto rail=[&](float y,float dz,float thickness,M pigment){
        V last=rolled(-stop,y,dz);
        for(int i=1;i<=n;i++){
            V p=rolled(lerp(-stop,stop,i/float(n)),y,dz);
            rod(last,p,thickness,pigment,act.far?5:8,false);last=p;
        }
    };
    rail(.044f,.0031f,.0111f,M(74,35,20,WOOD));
    rail(.022f,.0051f,.0145f,M(65,28,18,VARNISH));
    rail(.0081f,.0072f,.00291f,stage::oldGold);
    rail(.0323f,.0077f,.00281f,stage::leaf);
    if(!act.far)for(int k=0;k<3;k++){
        auto twist=[&](float x){
            float a=x*303.f+tau*k/3;
            return rolled(x,.0527f+.0023f*sinf(a),.004f+.00221f*cosf(a));
        };
        V last=twist(-.893f);
        for(int i=1;i<=814;i++){
            V next=twist(lerp(-.893f,.893f,i/814.f));
            rod(last,next,.00187f,k==1?gold:k==0?bronze:bronzeLight,5,false);last=next;
        }
    }
    for(int i=-35;i<=35;i++){
        float x=i*.0424f+.0008f*sinf(3.72f*i);
        V base=rolled(x,.02187f,.019f);
        boss(base,B.z,.0061f,.00281f,stage::oldGold,8);
        egg(base+B.z*.0024f,{.0053f,.0052f,.0028f},stage::leaf,B.x,B.y,9,5);
    }
    // Two tied-back wings. A few heavy vertical folds take the moving
    // circle. The twin tassels remain at the edge of the camera.
    for(int j:{-1,1}){
        float sign=j;
        auto fold=[&](float u,float v){
            float waist=g(v,.492f,.127f);
            float x=.593f+.294f*u+.083f*waist*(1.36f-.76f*u)+.064f*sinf(pi*v);
            // The top is caught in the gilded arch above the swag.
            float y=lerp(-.242f,1.579f,v)+.959f*step(.612f,1.f,v);
            x+=.183f*step(.593f,.877f,v)*(.93f-u*.21f);
            float s=(u+.0261f*cosf(6.7f*v+u*5+.912f*sign))*tau*4.67f;
            float ripple=.033f*sinf(s)+.014f*sinf(s*2.01f+.6f)+.00361f*cosf(s*3.5f+v);
            float z=-.712f+.153f*u+(1-.56f*waist)*ripple;
            return B(sign*x,y,z);
        };
        clothMesh(act.far?31:69,act.far?23:53,fold,[&](float u,float v){
            return M(105,16,34,VELVET)*(.87f+.17f*cosf(u*24.2f)+.12f*stage::grain(u*39.7f,7.69f*v));});
        V edge=fold(0,0);
        for(int k=1;k<=48;k++){
            V q=fold(0,k/48.f);
            rod(edge,q,.00323f,M(154,93,43,SILK),5,false);edge=q;
        }
        for(float y:{.433f,.445f,.454f}){
            auto over=[&](float u){return fold(u,y+.062f*u*u)+B.z*.0211f;};
            V last=over(0);
            for(int k=1;k<=61;k++){
                V q=over(k/61.f);
                rod(last,q,.0057f,y<.440f?bronze:gold,5,false);last=q;
            }
        }
        V top=fold(.0f,.443f)+B.z*.022f;
        V knot=top-B.y*.142f-B.x*(.044f*sign)+B.z*.052f;
        for(int k=0;k<2;k++){
            V a=top+B.x*(.0082f*k*sign),b=top-B.x*(.066f*sign)+B.z*.046f;
            curve(a,b,knot+B.y*.085f,knot,.00471f,k?bronze:gold,21,7);
        }
        lathe(knot,-B.y,B.x,1.f,gold,{{-.016f,.0023f},{-.012f,.0102f},{-.006f,.0147f},
            {.0031f,.0142f},{.007f,.0101f},{.012f,.0102f},{.015f,.0163f},{.021f,.017f}},13);
        rod(knot-B.y*.0192f,knot-B.y*.117f,.01239f,.0253f,M(147,87,31,SILK),16);
        Random rnd(710+j);
        for(int i=0;i<(act.far?17:77);i++){
            float a=tau*rnd();
            V s=B.x*cosf(a)+B.z*sinf(a);
            V q=knot-B.y*.022f+s*.013f;
            V tip=knot-B.y*rnd(.109f,.123f)+s*rnd(.022f,.031f);
            line(q,tip,rnd(.00054f,.0016f),fade(bronze,bronzeLight,rnd()));
        }
    }
}
}
