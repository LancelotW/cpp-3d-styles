#pragma once
#include "shark-spine.h"
namespace animals::cow {
// Hexanchus has an unusually broad rostrum. At the underside the skin
// separates into two swept lips. The rear sheet rides the moving jaw,
// then blends into the throat behind the second branchial aperture.
constexpr float joint=.43f,trunk=.793f,terminal=3.111f;
inline float sideAngle(float theta){return PI-abs(theta-PI);}
struct Lip {
    float x,gap,mask;
    Lip(float theta){
        float a=abs(PI-theta),u=min(1.f,a/1.165f);
        x=.121f+.256f*sq(u)*(.668f+.332f*u)+.0014f*sinf(9*theta)*ss(.35f,.9f,u);
        mask=ss(1.164f,.864f,a);
        gap=.0049f*mask*(1.f+.128f*cosf(theta*19.f+.2f));
    }
};
inline float chin(const Spine& body,float theta,float x){
    return body.gape*arc(abs(theta-PI),-1.f,-.1f,.49f,1.207f)*ss(.663f,.154f,x);
}
inline V eyeSpace(float x,float y){
    float t=(x-.216f)*26.71f;
    return V(t,(y-.04f+.00444f*t)*33.91f,0);
}
inline float aperture(float a,float d){
    return .818f+.125f*ss(.5f,1.f,a)-.064f*ss(.68f,.994f,-a)
            -.204f*ss(-.29f,.881f,d)-.032f*a+.0147f*sinf(a*4.432f+1.037f);
}
inline V shaft(float x,float theta,float extra=0,float jaw=0){
    Band k=profile(x);
    float top=cosf(theta),side=sinf(theta),mid=abs(side);
    float skull=ss(.785f,.303f,x),end=ss(1.622f,2.85f,x);
    float t=skull*ss(.001f,.059f,x);
    float y=top*((top>=0?k.rise:k.fall)*(1.f+sq(side)*(.107f*t+.036f*end))+extra);
    float z=mid*(k.width*(1.f+sq(top)*(.153f*skull+.022f))+extra);
    if(x<.455f){
        // The crown is very slightly concave between the supraorbital ridges.
        float brow=gaussian((z-.142f)*23.f)*gaussian((x-.223f)*9.61f);
        y+=.009f*brow*ss(.02f,.94f,top);
        y-=.0058f*gaussian(z*16.21f)*ss(.445f,.069f,x)*ss(.001f,.037f,x)*ss(.03f,.88f,top);
        if(mid>.5f){
            float dx=x-.216f,dy=y-.04f;
            V eye=eyeSpace(x,y);float r=len(eye);
            float socket=-.0258f*ss(1.425f,.501f,r)-.00384f*gaussian(r*.976f)
                         +.00211f*gaussian((r-1.395f)*4.96f);
            float ridge=dy-.0303f+.096f*dx+.004f*sq(dx*20.32f);
            float ledge=.00717f*gaussian(ridge*46.16f)*gaussian((dx-.004f)*16.41f)
                       -.00146f*gaussian((ridge-.019f)*103.74f)*gaussian((dx-.003f)*17.2f);
            float cheek=.0049f*gaussian((x-.286f)*10.34f)*gaussian((y+.026f-.033f*sinf(7.61f*x))*39.78f);
            float canal=-.0028f*gaussian((x-.326f)*18.39f)*gaussian((y-.006f)*143.22f);
            z+=ss(.51f,.817f,mid)*(socket+ledge+cheek+canal);
        }
    }
    if(x>.309f){
        float a=sideAngle(theta);
        // Hint at hypaxial muscle, lateral canal and the keel of the tail stock.
        float scale=ss(.31f,.84f,x)*ss(3.095f,2.296f,x);
        float l=1.394f-.081f*sinf(x*3.f-.62f);
        float relief=.006f*gaussian((a-l+.293f)*4.5f)-.0027f*gaussian((a-l)*27.f);
        relief+=.0061f*gaussian((a-1.91f)*6.f)-.00366f*gaussian((a-2.07f)*12.45f);
        relief+=.0097f*gaussian((x-1.036f)*6.7f)*gaussian((a-1.998f)*4.12f);
        z+=mid*(scale*relief+.00438f*gaussian((a-1.61f)*10.45f)*arc(x,2.33f,2.63f,2.845f,2.97f));
    }
    // True surface irregularity is small compared with the lacquer of light.
    float wear=(.00107f*sinf(42.37f*x+.57f*sinf(17*theta))*cosf(13*theta+2.97f)
             + .00044f*sinf(28.18f*x-34*theta))*ss(.001f,.114f,x)*ss(2.723f,1.47f,x);
    return {x,y+wear*top-jaw,(side<0?-1.f:1.f)*z+wear*side};
}
inline V rim(const Spine&b,float theta,bool bottom,float r=0){
    Lip lip(theta);
    float x=lip.x+(bottom?lip.gap:0);
    return shaft(x,theta,r,bottom?chin(b,theta,x):0.f);
}
struct Slit {
    float open,x1,x2,r1,r2;
    Slit(const Spine&b,int i,float theta){
        if(i<0||i>5){
            x1=x2=i<0?joint:trunk;r1=r2=open=0;return;
        }
        float bias=(sinf(theta)<0?.65f:1.89f)+i*1.631f;
        float a=sideAngle(theta)-1.582f-.017f*i-.021f*sinf(bias);
        float f=a/(.935f-.0594f*i+.029f*sinf(bias+.71f)),u=clip(f,-1.f,1.f);
        float bow=-.0224f*u*u+.0169f*u+.0024f*sinf(5.6f*u+bias);
        float pump=.117f+.693f*b.vent+.142f*sinf(2.221f*b.s-.471f*i+.73f);
        float a1=sqrtf(sat(1-u*u))*ss(1.f,.86f,abs(u));
        float fine=.00081f*sinf(17.53f*u+bias)+.00054f*sinf(38.13f*u+3.74f*bias);
        float scar=0;
        if(i==2)scar=.0029f*gaussian((u+.29f)*25.1f);
        if(i==4)scar=.0022f*gaussian((u-.55f)*21.45f);
        if(i==0)scar=.0009f*gaussian((u-.103f)*34.7f);
        open=(.0049f+.00693f*pump-.39f*fine+scar)*(1.f-.0536f*i)*a1;
        x1=branchial[i]+bow+.00192f*cosf(bias)-.484f*open+(fine-scar)*a1;
        x2=x1+open;
        r1=(.0031f+.0036f*pump+.73f*fine-.66f*scar)*a1;
        r2=-(.0034f+.0032f*pump-.47f*fine)*a1;
    }
};
inline void casing(Scene&s,const Spine&b,int lod){
    Mat skin(b.who?rgb(104,98,89):rgb(102,102,95),.333f,HIDE,.402f);
    Mat interior(rgb(46,31,34),.285f,WEB,.445f);
    int bands=lod==3?176:lod==2?104:lod==1?62:38;
    int nose=lod==3?89:lod==2?59:lod==1?39:25;
    // Forehead and muzzle. Extra rings at station zero preserve its blunt curve.
    net(s,nose,bands,skin,[&](float u,float v){
        float theta=TAU*v;
        float q=v<.5f?2.f*v:2.f*(1-v);
        u-=.103f*(sinf(TAU*(u-.591f))+sinf(TAU*.591f));
        float f=u*u*(1.921f-.921f*u);
        float crowd=.106f*(sinf(TAU*(q-.434f))+sinf(TAU*.434f))*arc(f,.123f,.397f,.716f,.983f);
        theta-=(v<.5f?PI:-PI)*crowd;
        Lip lip(theta);
        float x=lip.x*f;
        float pull=lip.mask*gaussian((x-lip.x)*149.3f);
        return b.bind(shaft(x,theta,.001f*pull));
    });
    net(s,nose/2+1,bands,skin,[&](float u,float v){
        float theta=TAU*v;Lip lip(theta);
        float x=mix(lip.x+lip.gap,joint,u*(.611f+.389f*u));
        float j=chin(b,theta,x);
        float pull=(.0024f+.002f*ss(.983f,.39f,abs(theta-PI)))*gaussian((x-lip.x-.023f)*24.f)*lip.mask;
        return b.bind(shaft(x,theta,pull,j));
    });
    // Across the open jaw the lining folds inward rather than filling the opening flat.
    net(s,lod>1?9:4,bands,interior,[&](float u,float v){
        float theta=TAU*v;Lip lip(theta);V hi=rim(b,theta,false,.001f*lip.mask);
        V low=rim(b,theta,true,lip.mask*(.0024f+.002f*ss(.983f,.39f,abs(theta-PI)))*gaussian((lip.gap-.023f)*24.f));
        float radius=lip.mask*sinf(PI*u)*(.016f+.55f*b.gape);
        V p=mix(hi,low,u)+V(.94f*radius,.831f*radius,-radius*sinf(theta));
        return b.bind(p);
    });
    // Six ventilating pockets per side. Each dark web is really at the rear
    // of the notch, with the next plate eased out from underneath the first.
    for(int i=0;i<=6;i++){
        net(s,lod==3?14:lod==2?9:lod==1?6:3,bands,skin,[&](float u,float v){
            float theta=TAU*v;
            Slit previous(b,i-1,theta),next(b,i,theta);
            float f=.44f*u+.56f*sm(u);
            float x=mix(previous.x2,next.x1,f);
            float relief=previous.r2*sq(1-f)+next.r1*(.287f*sq(f)+.713f*sm(f));
            relief+=.0029f*(previous.open+next.open)*13.6f*sinf(PI*f);
            return b.bind(shaft(x,theta,relief,chin(b,theta,x)));
        });
        if(i==6)continue;
        Mat lining(rgb(48,36,38),.265f,GILL,.453f);
        net(s,lod>=2?6:3,bands,lining,[&](float u,float v){
            float theta=TAU*v;
            Slit slit(b,i,theta);
            float x=mix(slit.x1,slit.x2,u)+.197f*slit.open*sinf(u*TAU);
            float r=mix(slit.r1,slit.r2,ss(.065f,.75f,u))-slit.open*(.427f*sinf(PI*u));
            V p=shaft(x,theta,r,chin(b,theta,x));
            return Point{b.put(p),V(u,theta,i+slit.open*31.f)};
        });
    }
    // Mid-body mesh and caudal peduncle. A single lower frequency mesh
    // carries the scar tissue and denticle coordinates into the tail.
    int nx=lod>=2?87:lod==1?61:38,ny=bands;
    net(s,nx,ny,skin,[&](float u,float v){
        float x=mix(trunk,terminal,u);
        return b.bind(shaft(x,TAU*v));
    });
}
}
