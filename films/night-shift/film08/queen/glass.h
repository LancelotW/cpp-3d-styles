#pragma once
#include "studio.h"
namespace loge {
// A hand-cut brilliant, with a thin girdle, a ring of kites and an
// octagonal table. The underside has its own foil, still visible between
// the claws when a jewel turns out of the light.
inline void Maker::gem(V p,V right,V up,V size,M body,int n,float turn)const{
    right=unit(right);up=normalTo(up,right);
    V normal=unit(cross(right,up));
    if(dot(normal,f.space.rel(cameraPosition())-p)<0)normal=-normal;
    auto stone=[&](float i,float rad,float height){
        float a=tau*i/n+turn;
        return p+right*(cosf(a)*size.x*rad)+up*(sinf(a)*size.y*rad)+normal*(size.z*height);
    };
    bool clear=body.rgb.x>144;
    float strength=clear?.81f:.17f;
    for(int k=0;k<n;k++){
        float w=noise(k,37,n);
        V a=stone(k,1,.083f),b=stone(k+1,1,.083f);
        V c=stone(k+.5f,.748f,.689f);
        V u=stone(k,.469f,.937f),v=stone(k+1,.469f,.937f);
        tri(a,b,c,body*(.59f+.57f*w));
        tri(u,v,c,body*(.69f+.51f*noise(k,28,n)));
        quad(a,c,u,stone(k-.5f,.748f,.689f),fade(body,pearl,strength*(.27f+.49f*noise(k,842))));
        tri(u,v,p+normal*size.z,body*(.906f+.111f*noise(k,27,n)));
        tri(a,b,p-normal*size.z*.65f,body*.54f);
        if(k%2==0&&lod>1)rod(a-normal*size.z*.23f,a+normal*size.z*.25f,
              min(size.x,size.y)*.088f,clear?silver:gold,5,true);
    }
}
inline void Maker::ear(int side)const{
    auto&H=f.head;float s=side;
    Axis lobe{H(.1127f*s,-.037f,-.0093f),unit(H.x*s+H.z*.22f),H.y,unit(H.z-H.x*(.22f*s))};
    auto p=[&](float x,float y,float z){return lobe(x,y,z);};
    stud(p(.0048f,.004f,.0f),lobe.x,lobe.y,{.0209f,.034f,.0159f},flesh,20,13);
    stud(p(.0081f,-.0213f,.004f),lobe.x,lobe.y,{.0129f,.0168f,.0116f},fade(cheek,blush,.32f),15,9);
    stud(p(.0063f,.003f,.0128f),lobe.x,lobe.y,{.0101f,.0219f,.00481f},M(140,66,53,SKIN),15,11);
    tube({{p(-.010f,.015f,.012f),.0019f},{p(-.004f,.029f,.009f),.0057f},
          {p(.008f,.0309f,.006f),.0058f},{p(.0182f,.0228f,.0041f),.0059f},
          {p(.0213f,.0041f,.0038f),.0049f},{p(.0168f,-.015f,.0054f),.0042f},
          {p(.0117f,-.023f,.0068f),.00133f}},H.z,fade(cheek,blush,.24f),11,3,.024f,.18f);
    // The earring hangs on a freely pivoted pin. The head turns first.
    V root=p(.0082f,-.0256f,.0154f);
    stud(root,H.x,H.y,{.0061f,.0062f,.00431f},gold,11,7);
    gem(root+lobe.z*.00382f,H.x,H.y,{.0051f,.0053f,.0033f},enamel,8,.15f);
    V plumb=unit(V{.098f*f.pearlSwing+.041f*s,-1.f,.036f*s+.033f*f.alarm}-.079f*H.y);
    V hinge=root+plumb*.0123f+H.z*.0018f;
    rod(root,hinge,.00142f,.00105f,gold,res(7,4));
    V r=normalTo(H.x,plumb);
    gem(hinge,r,-plumb,{.0038f,.0059f,.00331f},enamel,7,-.24f);
    V bead=hinge+plumb*.0183f;
    rod(hinge,bead,.00119f,gold,res(6,4));
    auto drop=[&](float u,float v){
        float a=u*tau,rad=.01029f*(.901f-.21f*cosf(pi*v))*powf(max(0.f,sinf(pi*v)),.92f);
        return bead+plumb*((v-.5f)*.028f)+r*(rad*cosf(a))+cross(r,plumb)*(rad*sinf(a));
    };
    surface(res(17,9),res(13,7),drop,[&](float u,float v,int i,int j){
        return M(mix(V{248,238,219},V{197,168,136},.43f*v),IVORY);
    },.055f,true);
    stud(bead-plumb*.0121f,r,plumb,{.00431f,.00269f,.0043f},gold,10,6);
}
inline void Maker::diadem()const{
    const auto& H=f.head;
    // An articulated crescent resting in the hair. Seven points catch
    // the lamps. Diamonds form the leaves, the central emerald is the
    // one small answering green to the bright piece of cellophane.
    auto band=[&](float t,float h,float d=0.f){
        float angle=t*1.29f;
        float rad=.147f-.0301f*step(.059f,.121f,h);
        V p{(.154f+.012f*h+d)*sinf(angle),
            .124f-.026f*t*t+h+.0041f*t,
            (rad+d)*cosf(angle)-.023f-.29f*h};
        return H(p);
    };
    auto xAxis=[&](float t){return unit(band(t+.001f,.0f)-band(t-.001f,0));};
    auto up=[&](float t){return unit(band(t,.023f)-band(t,0));};
    auto mount=[&](float t,float h,float d,float r,float v,M mat,float angle=0.f){
        V p=band(t,h,d),x=xAxis(t),y=up(t);
        gem(p,x,y,{r,v,r*.72f},mat,8,angle);
    };
    auto channel=[&](float y,float z,float width,M metal){
        V last=band(-1,y,z);
        int n=res(78,29);
        for(int i=1;i<=n;i++){
            V p=band(-1+2.f*i/n,y,z);rod(last,p,width,metal,res(7,4),false);last=p;
        }
    };
    patch(res(78,31),res(6,3),[&](float u,float v){return band(u*2-1,.0126f*v-.0041f,.0014f);},bronze,.13f);
    channel(-.0041f,.0017f,.00232f,gold);channel(.00871f,.0021f,.0023f,silver);
    channel(.00013f,.0038f,.00113f,pearl);
    int count=lod==3?39:27;
    for(int j=0;j<count;j++){
        float t=(2.f*j/(count-1)-1.f)*.987f;
        mount(t,.00281f,.0051f,.00411f,.00448f,enamel,.29f);
    }
    auto point=[&](int k){return .278f*k;};
    auto height=[&](int k){
        int i=abs(k);
        return i==0?.108f:i==1?.079f:i==2?.069f:.048f;
    };
    // Raised spear tips and the two opposing scrolls that support each.
    for(int k=-3;k<=3;k++){
        float t=point(k),h=height(k);
        auto stem=[&](float v){return band(t,h*v,.00324f);};
        rod(stem(.071f),stem(.993f),.00292f,.00193f,silver,res(7,4));
        for(float side:{-1.f,1.f}){
            auto trace=[&](float q,float offset=0.f){
                float spread=.119f*(.85f+.14f*(3-abs(k))/3.f);
                float x=spread*(.17f+.81f*sinf(pi*powf(q,.774f)))*(1-.23f*q);
                float y=.011f+(.843f*h-.011f)*q;
                return band(t+side*x,y,.0027f+offset);
            };
            V last=trace(0);int row=res(18,9);
            for(int j=1;j<=row;j++){
                V p=trace(j/float(row));rod(last,p,.00199f,silver,res(6,4),false);last=p;
            }
            seam([&](float v){return trace(v,.0014f);},17,.00088f,pearl);
            int stones=lod>1?7:3;
            for(int j=0;j<stones;j++){
                float u=(j+.61f)/stones;
                V q=trace(u,.00261f);
                float r=.00341f+.00138f*sinf(pi*u);
                gem(q,xAxis(t),up(t),{r,r*1.08f,.00291f},enamel,7,.4f);
            }
            float pivot=t+side*.088f;
            V a=band(pivot,.026f,.0029f);
            V b=a+H.x*(side*.0088f)+H.y*.0117f;
            V c=band(t+side*.139f,.008f,.0023f);
            cord(a,b,c+H.y*(.02f+.077f*h),c,.00138f,.00189f,gold,11,true);
        }
        float z=k==0?.0118f:.00813f;
        float r=k==0?.0137f:.0092f;
        float v=k==0?.0207f:.0141f;
        mount(t,.459f*h,z-.003f,r+.0025f,v+.0021f,silver,.39f);
        mount(t,.459f*h,z+.00074f,r,v,k==0?emerald:enamel,.39f);
        mount(t,.785f*h,.0083f,.0065f,.0092f,enamel,.37f);
        V cap=stem(1);
        stud(cap,H.x,H.y,{.0064f,.0068f,.0064f},pearl,12,8);
        rod(cap-H.y*.0082f,cap-H.y*.004f,.0037f,.0053f,gold,res(8,5));
        if(k<3){
            float mid=t+.139f;
            float h2=.217f*(h+height(k+1));
            V a=band(mid-.11f,.0108f,.0039f),b=band(mid,h2,.0043f),c=band(mid+.11f,.0108f,.0039f);
            rod(a,b,.00182f,silver,res(7,4));rod(b,c,.00182f,silver,res(7,4));
            mount(mid,h2,.0061f,.00486f,.00621f,enamel,.2f);
        }
    }
}
} // namespace loge
