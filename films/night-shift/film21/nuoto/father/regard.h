#pragma once
#include "carving.h"
namespace father {
// Two corneas on a single sight line. The inner and outer canthi sit at
// different depths. Solve the curved intersection separately for each eye.
struct Inlay {
    const Frame& f;
    Wax wax;
    float s,span,centre,cx,cy,rx,ry;
    V ray;
    float seat(float x,float y)const{
        float u=(s*x-centre)/span,v=(y-cy)/.0107f;
        float front=.0794f-.00524f*u-.00426f*u*u-.0031f*v*v;
        return max(wax.local(x,y).z+.00039f,front);
    }
    V pupil()const{return f.head(rx,ry,seat(rx,ry)+.00149f);}
    V origin()const{return f.head(cx,cy,.0672f);}
    Inlay(const Frame&f,int side):f(f),wax{f},s(side),span(side<0?.01482f:.01521f),
       centre(.0321f-.00024f*s),cx(s*centre),cy(-.00042f+.00031f*s){
        V sight=f.head.rel(f.sight)-V(cx,cy,.0672f);
        ray=unit(sight);
        rx=cx;ry=cy;
        for(int k=0;k<6;k++){
            float scale=(seat(rx,ry)+.00149f-.0672f)/max(.017f,sight.z);
            float x=cx+clamp(sight.x*scale,-.00774f,.00774f);
            float y=cy+clamp(sight.y*scale,-.0054f,.0057f);
            rx=lerp(rx,x,.85f);ry=lerp(ry,y,.88f);
        }
    }
};
inline void Maker::eyes(int side)const{
    const float s=side,raise=f.brows[side>0];
    Inlay iris(f,side);const Wax& h=iris.wax;const auto& H=f.head;
    float span=iris.span,centre=iris.centre,cy=iris.cy,rx=iris.rx,ry=iris.ry;
    float closing=clamp(f.blink);
    float downward=step(.00038f,.00417f,cy-ry);
    bool close=stage::duetPortrait(f.shot);
    if(close){
        // On a downward look, keep the cap of the iris under the upper
        // lid as the opening narrows. Shade the last crescent of white.
        ry=lerp(ry,cy-.0014f,step(.22f,.94f,closing)*.63f);
        ry+=.00074f*downward*(1-closing);rx=lerp(iris.cx,rx,.91f);
    }
    float openness=(1-closing)*(.951f-.49f*f.lid+.14f*raise-.131f*f.smile-.094f*downward+.108f*f.terror);
    auto edge=[&](float u){
        float w=2*u-1,arch=powf(max(0.f,1-w*w),.723f);
        float seam=cy+(.46f+.173f*downward)*(ry-cy)*arch*(1-closing)+(.00043f*f.fret+.00028f)*w-.00023f*arch;
        float e=seam-.00184f*closing*arch+.00052f*arch*f.smile;
        float corner=step(-.48f,.909f,w);
        e+=.00176f*f.calm*corner;
        float top=e+(.00542f+.00123f*raise-.00093f*w+.00061f*f.terror)*openness*arch;
        float bottom=e-(.00438f+.0006f*w-.00113f*f.smile)*openness*arch;
        bottom+=f.calm*(.00097f+.00077f*corner)*arch*openness;
        return V(s*(centre+span*w),top,bottom);
    };
    auto pane=[&](float x,float y){
        return H(x,y,iris.seat(x,y)+.00112f*g(x,rx,.00641f)*g(y,ry,.00654f));
    };
    if(openness>.012f){
        surface(res(36,12),res(12,5),[&](float u,float v){
            V e=edge(u);return pane(e.x,lerp(e.z,e.y,v));
        },[&](float u,float v,int i,int j){
            float d=sq(2*u-1);
            V c=mix(V(209,198,179),V(181,124,103),.74f*d);
            c=mix(c,V(161,79,68),step(.115f,.012f,u)*.87f);
            if(close)c*=1.f-.57f*step(.19f,.84f,closing);
            return M(c*(.69f+.31f*step(.995f,.61f,v))*(.96f+.04f*step(.01f,.31f,v)),IVORY);
        },.019f,false,side<0);
        float sx=.00582f*sqrtf(1-.78f*sq(iris.ray.x)),sy=.00591f*sqrtf(1-.74f*sq(iris.ray.y));
        auto limbus=[&](float u,float r){
            float a=u*tau;
            float x=rx+cosf(a)*sx*r,y=ry+sinf(a)*sy*r;
            V e=edge(clamp(.5f+.5f*(s*x-centre)/span));
            return pane(e.x,clamp(y,e.z,e.y))+H.z*(.00021f+.00016f*(1-r*r));
        };
        surface(res(51,21),res(14,6),limbus,[&](float u,float r,int i,int j){
            if(r<(close?.477f:.409f))return M(19,15,13,PAINT);
            if(r>.917f)return M(51,37,31,LACQUER);
            float ray=.31f+.25f*noise(i,j,72)+.19f*sinf(u*171.36f)+.22f*sinf(u*43.9f-.7f);
            float hue=.24f-.195f*sinf(u*tau);
            return M(mix(V(58,37,27),V(158,103,52),clamp(ray*.72f+hue)),LACQUER);
        },.018f,true,true);
        if(lod>0)for(int k=0;k<2;k++){
            float x=rx+(k?.00232f:-.00175f),y=ry+(k?-.00161f:.00213f);
            V e=edge(clamp(.5f+.5f*(s*x-centre)/span));
            float r=k?.00031f:.00069f;
            if(y>e.z+r*.91f&&y<e.y-r*.92f)
                stud(pane(x,y)+H.z*.00062f,H.x,H.y,{r,r*.84f,r*.51f},k?M(170,129,82,IVORY):M(246,242,226,IVORY),9,5);
        }
    }
    for(int j:{-1,1}){
        float k=j;
        auto lid=[&](float u,float v){
            V e=edge(u);float y=j>0?e.y:e.z;
            float r=powf(max(0.f,sinf(pi*u)),.58f);
            V a=pane(e.x,y)+H.z*.00065f;
            float xx=e.x+s*(2*u-1)*.0037f;
            float yy=y+k*((j>0?(.01014f+.0021f*closing):.00862f)*r+.00093f);
            V b=h.P(xx,yy,-.00047f);
            V c=mix(a,b,.332f)+H.z*((j>0?.00278f:.00233f)*r+.00015f);
            V d=mix(a,b,.737f)+H.z*(.00089f*r);
            float groove=.00086f*g(v,j>0?.617f:.778f,.123f)*r;
            return bez(a,c,d,b,v)-H.z*groove;
        };
        surface(res(34),res(11),lid,[&](float u,float v,int i,int n){
            V c=mix(V(169,88,68),V(207,136,97),step(.039f,.73f,v));
            if(j<0)c=mix(c,V(141,75,58),.19f);
            c*=1-.104f*g(v,j>0?.64f:.78f,.109f)*sinf(pi*u);
            c=mix(c,V(187,115,84),.63f*step(.67f,1,v)+.32f*step(.26f,.01f,min(u,1-u)));
            return M(c*(.987f+.026f*noise(i,n,17)),SKIN);
        },.047f,false,side*j<0);
        seam([&](float u){return lid(u,.014f)+H.z*.00017f;},34,j>0?.00059f:.00032f,
             j>0?M(64,39,32,HAIR):M(139,75,59,SKIN));
        seam([&](float u){return lid(.08f+.82f*u,.161f);},22,.000235f,
             j>0?M(219,144,108,SKIN):M(235,169,128,SKIN));
        if(j<0){
            auto bag=[&](float u,float dy){
                float x=s*(centre-.0146f+.0337f*u);
                float y=cy-.0079f-.00616f*sinf(pi*(.858f*u+.051f))-.00174f*u+dy;
                y+=f.calm*(.00134f+.00123f*u)+.00147f*f.smile;
                return h.P(x,y,.00042f);
            };
            seam([&](float u){return bag(.021f+.94f*u,0);},24,.00026f,M(153,89,68,SKIN));
            seam([&](float u){return bag(.19f+.61f*u,.00137f);},17,.00019f,M(213,142,104,SKIN));
            seam([&](float u){return bag(.36f+.62f*u,-.00233f);},17,.00021f,M(177,107,82,SKIN));
        }else if(lod>=2){
            for(int i=0;i<trim(26);i++){
                float t=.12f+.86f*(i+.41f)/trim(26);
                V p=lid(t,.024f),q=p+H.z*(.00194f+.00086f*noise(i,1954))+
                            H.x*(s*.0019f*t)+H.y*(.00098f*(1-.81f*closing));
                line(p,q,.000121f,M(82,49,37,HAIR));
            }
        }
    }
    // The brow is a tapering pelt set into the brow ridge. Individual
    // grey hairs break the contour over the outer third.
    auto brow=[&](float u,float v){
        float x=s*(.0096f+.0524f*u);
        float arch=sinf(u*pi);
        float y=.0152f+.00537f*arch+.00121f*s-.0036f*step(.57f,1,u);
        y+=raise*(.00577f+.00863f*arch+.00141f*u)-f.fret*(.0053f-.0077f*u);
        // The inside tent lifts first. Let the tail fall away so a high
        // forehead reads as fear even when the chin is quite tucked in.
        y+=f.terror*(.0128f-.0162f*step(.026f,.813f,u)-.0031f*arch);
        y+=f.calm*(.0011f-.00219f*u);
        float w=.00377f*(.13f+.87f*step(0,.118f,u))*(1-.88f*powf(u,2.31f));
        return h.P(x,y+v*w,.00027f+.00137f*(1-v*v)*(.29f+.71f*arch));
    };
    surface(res(27),res(9),[&](float u,float v){return brow(u,2*v-1);},[&](float u,float v,int i,int k){
        float feather=step(.20f,1.f,abs(2*v-1));
        return fade(M(60,39,30,HAIR),M(129,85,59,HAIR),.27f*noise(i,k,72)+.61f*feather);
    },.083f,false,side<0);
    Random gen(727+side);
    for(int i=0;i<trim(111);i++){
        float u=gen(.001f,.938f),v=gen(-1.09f,1.054f);
        float rise=gen(.00034f,.00241f)*(1-.37f*u),length=gen(.051f,.169f);
        V a=brow(u,v)+H.z*gen(.00007f,.00063f);
        V d=brow(min(1.f,u+length),v+.19f)+H.z*gen(.00013f,.00077f)+H.x*(.00096f*s);
        M pigment=fade(coffee,chestnut,gen(.071f,1.f));
        if(i%14==0)pigment=fade(umber,M(167,147,116,HAIR),gen(.43f,.83f));
        cord(a,mix(a,d,.314f)+H.y*rise+H.z*.00084f,mix(a,d,.78f)+H.y*rise*.59f+H.z*.00075f,
             d,gen(.00019f,.00043f),.000071f,pigment,6);
    }
}
inline void Maker::ears(int side)const{
    float s=side;auto& H=f.head;
    V front=unit(H.z*.59f+H.x*(s*.862f)),span=unit(H.x*(s*.826f)-H.z*1.227f);
    V root=H(s*.0717f,-.0152f+.00097f*s,-.0064f);
    auto P=[&](float x,float y,float z){return root+front*(z*.763f)+span*(x*.747f)+H.y*(y*.791f);};
    auto ear=[&](float u,float r){
        float a=u*tau,ca=cosf(a),sa=sinf(a);
        float x=(.023f+.0041f*sa)*ca*r;
        float y=.0412f*sa*r;
        float z=.0035f+.0099f*g(r,.78f,.159f)-.0074f*g(r,.27f,.27f)-.013f*step(.87f,1.f,r);
        z+=.0038f*sa+.00097f*sinf(a*4+.087f*s)*r;
        return P(x+.178f*y,y+x*.084f*s,z);
    };
    stud(root-front*.0024f,span,H.y,{.0173f,.0317f,.0068f},M(193,104,72,SKIN),23,14);
    surface(res(43),res(16),ear,[&](float u,float v,int i,int j){
        return M(mix(V(145,69,52),V(231,143,98),step(.17f,.92f,v))*(.989f+.024f*noise(i,j,127)),SKIN);
    },.058f,true,side>0);
    stud(P(-.007f,-.0039f,.0079f),span,H.y,{.0053f,.0087f,.0022f},M(113,54,42,SKIN),13,8);
    tube({{P(-.0071f,-.022f,.0057f),.0023f},{P(.0035f,-.0179f,.0101f),.00361f},
          {P(.0087f,-.0047f,.0089f),.00241f},{P(.003f,.006f,.0094f),.00235f},
          {P(-.004f,.023f,.010f),.00191f},{P(-.008f,.0253f,.0097f),.00051f}},
          front,M(214,120,84,SKIN),11,3,.017f,.071f);
    stud(P(-.0125f,-.006f,.010f),span,H.y,{.0044f,.0066f,.0041f},M(209,116,81,SKIN),13,8);
    stud(P(.0006f,-.0302f,.004f),span,H.y,{.0088f,.0098f,.0062f},M(214,118,85,SKIN),15,10);
}
} // namespace father
