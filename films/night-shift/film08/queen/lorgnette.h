#pragma once
#include "likeness.h"
namespace loge {
// Each iris is a slice of grey-blue glass with a small brown inclusion
// near the pupil. The eyelids and the top of the inset share one surface.
struct Eye {
    const Act& f;
    Mask mask;
    float sign,half,cx,cy,rise,rx,ry,left,right,open;
    Eye(const Act& f,int side):f(f),mask{f},sign(side),half(.0251f+.00069f*side),
        cx(.0466f+.00154f*side),cy(-.0037f+.0014f*side),rise(f.brows[side>0]){
        left=mask.local(sign*(cx-half),cy-.0007f).z;
        right=mask.local(sign*(cx+half),cy+.0004f).z;
        // The two enamelled irises swivel together. In front view the
        // shallow aperture foreshortens the vertical arc of rotation.
        // Use the direction on the globe, even on the steep look down at
        // the sweet, so the further pupil does not hit its stop first.
        V d=unit(f.head.rel(f.sight)-pivot());
        rx=sign*cx+.02095f*d.x;
        ry=cy+.01484f*d.y;
        open=clamp((1-f.shut)*(.884f+.226f*rise-.51f*f.lid-.22f*f.cheek),0,1.29f);
    }
    V pivot()const{return {sign*cx,cy,.082f};}
    V gaze()const{
        float dx=(rx-sign*cx)/.02095f,dy=(ry-cy)/.01484f;
        return f.head.orient({dx,dy,sqrtf(max(0.f,1-dx*dx-dy*dy))});
    }
    float seat(float x,float y)const{
        float q=(sign*x-cx)/half,v=(y-cy)/.0196f;
        float z=lerp(left,right,.5f+.5f*q)+.0101f*(1-q*q)-.0061f*v*v+.00103f;
        return max(z,mask.local(x,y).z+.00086f);
    }
    V pane(float x,float y,float extra=0)const{
        float swell=.00213f*g(x,rx,.012f)*g(y,ry,.012f);
        return f.head(x,y,seat(x,y)+swell+extra);
    }
    V rim(float u)const{
        float q=2*u-1,arch=powf(max(.0f,1-q*q),.693f);
        float line=cy+(.00071f-.00124f*sign)*q-.00153f*arch-.0017f*step(.73f,.95f,u);
        line+=(.351f+.137f*step(.0041f,.0101f,abs(ry-cy)))*(ry-cy)*arch*(1-f.shut)-.00341f*f.shut*arch+.0019f*f.cheek*u;
        float upper=line+(.01173f-.00178f*q+.0018f*rise)*arch*open;
        float lower=line-(.00837f+.00171f*q-.0027f*f.cheek)*arch*open;
        return {sign*(cx+half*q),upper,lower};
    }
};
inline void Maker::eyes(int side)const{
    const auto&H=f.head;float s=side;
    Eye e(f,side);Mask h{f};
    if(e.open>.0091f){
        surface(res(39,15),res(16,6),[&](float u,float v){
            V edge=e.rim(u);return e.pane(edge.x,lerp(edge.z,edge.y,v));
        },[&](float u,float v,int i,int j){
            V white=mix(V(228,214,181),V(180,106,90),.72f*sq(2*u-1));
            return M(white*(.936f+.049f*noise(i,j,35)-.29f*step(.68f,1.f,v)),IVORY);
        },.029f,false,side<0);
        float a=e.rx,b=e.ry;
        // Horizontal scanlines in the iris stop at the observed width
        // of the lid. The centre of the ring is fixed while she blinks.
        for(int ring=0;ring<3;ring++){
            float rad=ring==0?1.06f:ring==1?.946f:.574f+.026f*f.alarm;
            auto slice=[&](float u,float v){
                float t=(u-.5f)*pi,x=a+.0114f*rad*sinf(t);
                float h=.01192f*rad*cosf(t);
                V slot=e.rim(clamp(.5f+.5f*(s*x-e.cx)/e.half));
                float y=lerp(clamp(b-h,slot.z,slot.y),clamp(b+h,slot.z,slot.y),v);
                return V(slot.x,y,(y-slot.z)/max(.00001f,slot.y-slot.z));
            };
            surface(res(ring==1?48:31,15),res(ring==1?23:13,6),[&](float u,float v){
                V q=slice(u,v);
                return e.pane(q.x,q.y,.00021f+.000174f*ring);
            },[&](float u,float v,int i,int j){
                if(ring==0)return M(41,32,32,PAINT);
                if(ring==2)return M(16,13,16,PAINT);
                V q=slice(u,v);
                float x=(q.x-a)/.0114f,y=(q.y-b)/.01192f;
                float theta=atan2f(y,x),dist=sqrtf(x*x+y*y);
                float fleck=.41f+.19f*sinf(37*theta+1.95f*dist)+.23f*noise(i,j,12)-.28f*y;
                V sea=mix(V(33,45,46),V(117,144,148),clamp(fleck));
                sea=mix(sea,V(152,92,38),.62f*step(.82f,.61f,dist));
                return M(sea*(1-.38f*step(.71f,.98f,q.z)),LACQUER);
            },.026f);
        }
        for(int i=0;i<2;i++){
            float x=a+(i?.00361f:-.00321f),y=b+(i?-.0028f:.0037f);
            V edge=e.rim(clamp(.5f+.5f*(s*x-e.cx)/e.half));
            float r=i?.00073f:.00176f;
            if(y<edge.y-r*.76f&&y>edge.z+r*.71f){
                stud(e.pane(x,y,.00131f),H.x,H.y,{r,.913f*r,.51f*r},
                   i?M(195,159,101,IVORY):M(249,235,213,IVORY),10,6);
            }
        }
    }
    for(int lid:{-1,1}){
        auto fringe=[&](float u,float v){
            V edge=e.rim(u);float y=lid>0?edge.y:edge.z;
            float arc=powf(max(0.f,sinf(pi*u)),.583f);
            float heavy=.0052f*(.87f+.23f*f.shut);
            V a=e.pane(edge.x,y,.00109f);
            float x=edge.x+s*.0063f*(2*u-1);
            float yy=y+lid*(.00217f+(lid>0?.0157f+.0048f*f.shut:.0137f)*arc);
            V d=h.on(x,yy,-.00062f);
            V b=mix(a,d,.31f)+H.z*((lid>0?heavy:.00457f)*arc+.00033f);
            V c=mix(a,d,.704f)+H.z*(.00183f*arc);
            return bez(a,b,c,d,v);
        };
        surface(res(32,14),res(12,5),fringe,[&](float u,float v,int i,int j){
            V colour=mix(V(144,75,56),V(208,139,103),step(.042f,.81f,v));
            if(lid>0)colour=mix(colour,V(94,59,65),.43f*g(v,.251f,.287f));
            else colour=mix(colour,V(175,95,77),.41f);
            return M(colour*(.97f+.061f*noise(i,j,35)),SKIN);
        },.115f,false,lid*side<0);
        seam([&](float u){return fringe(u,.004f)+H.z*.00016f;},36,lid>0?.00123f:.00071f,
            lid>0?M(52,31,32,HAIR):M(123,65,53,SKIN));
        seam([&](float u){return fringe(u,.281f)+H.z*.00043f;},29,lid>0?.00042f:.00052f,
            lid>0?M(151,94,93,SKIN):M(227,155,108,SKIN));
        if(lid>0){
            seam([&](float u){return fringe(.051f+.91f*u,.674f)+H.z*.00047f;},31,.00068f,crease);
            Random jitter(side+937);
            for(int i=0;i<trim(32);i++){
                float t=.139f+.842f*(i+jitter(.26f,.77f))/trim(32);
                V root=fringe(t,.016f)+H.z*.00058f;
                V tip=root+H.x*(s*(.00174f+.0035f*t)*t)+H.z*jitter(.0031f,.0061f)+
                      H.y*((.00241f+.00183f*t-.00647f*f.shut)*jitter(.66f,1.36f));
                cord(root,mix(root,tip,.28f)-H.y*.00117f,mix(root,tip,.76f)-H.y*.00123f,
                     tip,jitter(.00021f,.00053f),.0001f,M(53,33,29,HAIR),4);
            }
        }else{
            auto hollow=[&](float u,float dy){
                float x=s*(e.cx-.022f+.049f*u);
                float y=e.cy-.0127f-.0095f*sinf(pi*(.79f*u+.103f))-.00273f*u+dy+.00271f*f.cheek;
                return h.on(x,y,.00095f);
            };
            seam([&](float u){return hollow(u,.0f);},27,.00074f,M(138,76,59,SKIN));
            seam([&](float u){return hollow(.069f+.89f*u,.00156f);},25,.00056f,M(231,160,118,SKIN));
            seam([&](float u){return hollow(.142f+.819f*u,-.00381f+.00153f*u);},24,.00044f,M(167,94,76,SKIN));
        }
    }
    // Pencil and a few silver hairs on a surprisingly expressive arch.
    auto brow=[&](float u,float shift){
        float x=s*(.0148f+.0761f*u);
        float arc=sinf(u*pi);
        float y=.0225f+.0113f*arc+.0031f*s+.0037f*u-.008f*step(.63f,1,u);
        y+=e.rise*(.0091f+.01311f*arc+.003f*u)+.0019f*sinf(6.7f*u+.81f*s);
        return h.on(x,y+shift,.00233f+.0027f*arc);
    };
    tube({{brow(0,0),.00083f,.00161f},{brow(.13f,0),.00405f,.00367f},
          {brow(.36f,0),.00441f,.00381f},{brow(.57f,0),.0038f,.0029f},
          {brow(.73f,0),.00286f,.00236f},{brow(.89f,0),.00175f,.00152f},{brow(1,0),.00034f,.00041f}},
          H.y,eyebrow,12,3,.071f,.21f,7*s);
    Random rnd(side+19);
    for(int i=0;i<trim(53);i++){
        float t=rnd(.024f,.941f),v=rnd(-.0032f,.00312f)*(1-.55f*t);
        V a=brow(t,v)+H.z*rnd(.0018f,.0035f);
        V d=brow(min(.999f,t+rnd(.062f,.199f)),.76f*v+.00071f)+H.z*rnd(.00164f,.00391f);
        float lift=rnd(.00071f,.0033f);
        M dye=fade(charcoal,i%11==0?grey:eyebrow,rnd(.31f,1));
        cord(a,mix(a,d,.31f)+H.y*lift+H.z*.0011f,mix(a,d,.72f)+H.y*.46f*lift,d,
             rnd(.00022f,.00066f),.00011f,dye,5);
    }
}
} // namespace loge
