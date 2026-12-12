#pragma once
#include "api.h"

// A squall beyond the reef.  The small lower scraps of cloud move faster than
// the bank behind them.  The patch of blue between them is left open for the title.
namespace wash {
inline float cumulus(float x,float y,float w){
    float i=noise(x*2.1f,y*1.7f,610);
    float j=noise(x*5.2f-y*1.13f,y*4.f+x*1.2f,711);
    float k=noise(x*12.3f+y*3.6f,y*13.1f-x*3.8f,613);
    return .58f*i+.235f*j+.13f*k+.055f*w;
}
inline V atmosphere(V d,float s){
    float a=d.x/(.954f+.046f*abs(d.z)),e=d.y;
    float pr=ss(-.82f,-.15f,-a);
    float sun=dot(d,V(-.545f,.685f,.483f));
    V c=mix(V(.74f,.99f,1.04f),V(.039f,.285f,.604f),ss(-.032f,.174f,e));
    c=mix(c,V(.023f,.137f,.363f),ss(.082f,.39f,e));
    c+=V(.52f,.415f,.255f)*(q8(sat(sun))+.17f*pr);
    if(e<-.012f) return V(.217f,.57f,.586f);
    if(e>.437f)return c+V(.9f,.747f,.571f)*(q8(q8(sat(sun)))*3.4f);
    float z=s*.00057f;
    float x=a+z;
    float high=fb(x*6.3f,e*37.f+.73f,983);
    c+=V(.86f,.861f,.843f)*(.31f*ss(.47f,.86f,high)*ss(.061f,.195f,e));
    // The towers have rounded heads and layered, very flat undersides.
    float bank=.011f+.066f*gaussian((x-.272f)*6.45f)+.116f*gaussian((x+.325f)*5.98f);
    bank+=.036f*gaussian((x-.51f)*4.2f)+.055f*gaussian((x+.63f)*4.65f);
    if(e>bank*1.68f+.033f)return c;
    float u=x*7.55f,v=e*9.02f;
    float m=fb(u*2.2f,v*2.1f,111);
    float f=fb((u+.145f*m)*11.2f,(v-.089f*m)*10.8f,77);
    u+=.145f*m;v-=.094f*m;
    float body=cumulus(u,v,f);
    float top=bank*(.265f+body*1.217f)+.029f*(m-.48f)+.015f*(f-.5f);
    float bottom=.0035f+(.68f-m)*.014f+.004f*(.5f-f);
    float d0=min(top-e,e-bottom)*92.f;
    float cloud=ss(-.29f,.21f,d0);
    float light=body-cumulus(u-.043f,v+.069f,f);
    float billow=sat(.086f+3.92f*light+.79f*(f-.5f)+.71f*ss(.27f,.91f,e/max(.0002f,top)));
    float white=ss(-.24f,.98f,billow)*.82f+.14f*ss(.2f,.68f,body);
    V mist=mix(V(.074f,.118f,.186f),V(.356f,.473f,.57f),sat(.06f+.25f*pr+.48f*m));
    V puff=mix(mist,V(1.75f,1.643f,1.39f),white*white);
    puff+=V(.83f,.731f,.55f)*(ss(.52f,-.25f,d0)*ss(.37f,.93f,e/max(.0002f,top))*(.51f+.52f*pr));
    c=mix(c,puff,cloud*.965f);
    // Ragged rain curtains on the far right, and fast scraps over the flat base.
    float veil=ss(.11f,.45f,x)*ss(.064f,.018f,e);
    c=mix(c,V(.121f,.22f,.312f),veil*(.39f+.38f*noise(123*x-17*e,e*4.f,100)));
    float scud=fb(25*(x+.00035f*s),e*157.f-3.1f,21);
    c=mix(c,V(.474f,.567f,.64f),.44f*ss(.57f,.77f,scud)*ss(.035f,.008f,e));
    return mix(c,V(.482f,.681f,.744f),ss(.026f,-.005f,e)*.44f);
}

// Coordinates follow the incoming beam to a common plane under the canopy.
// Penumbrae are integrated into this little shadow map once for each instant.
struct Canopy{
    static constexpr int W=810,H=450;
    static constexpr float scale=7.5f;
    Mask light;
    float t=-1000;
    void leaf(float x,float z,float u,float v,float l,float r,float opa,float feather){
        float a=x*scale+W*.5f,b=z*scale+H*.5f;
        float dx=(abs(u)*l+abs(v)*r+feather)*scale;
        float dz=(abs(v)*l+abs(u)*r+feather)*scale;
        float L=1/(l*scale),R=1/(r*scale);
        float d=1/(max(.05f,feather)*scale);
        for(int j=max(0,int(b-dz));j<=min(H-1,int(b+dz));j++){
            for(int i=max(0,int(a-dx));i<=min(W-1,int(a+dx));i++){
                float q=(i-a)*u+(j-b)*v,p=(j-b)*u-(i-a)*v;
                float t=q*L;
                float edge=(1-sqrtf(sq(t)+sq(p*R)))*r*scale;
                float k=sm(.5f+edge*d*.5f);
                light(i,j)=min(light(i,j),1-k*opa);
            }
        }
    }
    void blade(V a,V b,float width,float bend,float soft,float dense){
        V e=b-a;float L=len(e);
        e=e/max(.0001f,L);
        float margin=(width+abs(bend)+soft+.19f)*scale;
        float x0=a.x*scale+W*.5f,z0=a.z*scale+H*.5f;
        float x1=b.x*scale+W*.5f,z1=b.z*scale+H*.5f;
        int top=max(0,int(min(z0,z1)-margin)),end=min(H-1,int(max(z0,z1)+margin));
        int left=max(0,int(min(x0,x1)-margin)),right=min(W-1,int(max(x0,x1)+margin));
        for(int z=top;z<=end;z++)for(int x=left;x<=right;x++){
            float u=((x-x0)*e.x+(z-z0)*e.z)/scale;
            float v=((z-z0)*e.x-(x-x0)*e.z)/scale;
            float t=sat(u/L);
            float size=width*(.61f+.42f*(4*t*(1-t)))*(1-t*t*t);
            float edge=min(min(u,L-u),size-abs(v-bend*4*t*(1-t)));
            float occ=sm(.5f+.5f*edge/soft);
            light(x,z)=min(light(x,z),1-dense*occ);
        }
    }
    void build(float s){
        if(t==s)return;
        t=s;
        light.w=W;light.h=H;light.a.assign(W*H,1.f);
        RNG rnd(2517);
        float queueBeat=ss(34.33f,39.22f,s)*ss(42.15f,39.31f,s);
        float canopy=ss(29.9f,34.7f,s)*ss(44.f,40.52f,s);
        // Folded leaflets fanning out from curved rachises. The last gust moves
        // the left tip to the end of the line as the littlest crab stops.
        V stems[][2]={
            {{-38,0,-18},{-15.4f+4.3f*canopy,-0.f,-4.28f+1.88f*queueBeat}},
            {{-40,0,15.5f},{-18.1f+4.23f*canopy,0,7.7f-3.f*queueBeat}},
            {{37,0,21},{14.3f-3.8f*canopy,0,4.9f-.66f*queueBeat}},
            {{29,0,-23},{13.1f-4.09f*canopy,0,-6.41f+1.45f*queueBeat}},
            {{-23,0,-27},{-1.3f,0,-12.1f+4.4f*canopy}}};
        for(int f=0;f<5;f++){
            V a=stems[f][0],b=stems[f][1],e=un(b-a),u=cross(Y,e);
            float side=f%2?1:-1;
            float wind=.72f*sinf(.71f*s+f*2.f)+.24f*sinf(1.67f*s+f*3.3f);
            b+=u*(1.92f*wind)+e*(.53f*wind);
            int count=18+rnd.i(6);
            V prev=a;
            for(int i=0;i<count;i++){
                float q=(i+.2f)/count;
                V p=mix(a,b,q)+u*(side*2.89f*q*(1-q)+.45f*wind*q);
                blade(prev,p,mix(.27f,.09f,q),0,.36f,.66f);prev=p;
                for(float side:{-1.f,1.f}){
                    float skew=rnd(.73f,1.27f)-.38f*q+.12f*wind+.093f*sinf(s*1.63f+f+q*5);
                    float span=(4.23f+4.4f*sinf(PI*q))*(1-.69f*q*q)*rnd(.76f,1.31f);
                    float w=rnd(.26f,.68f)*(1-.42f*q*q);
                    if(rnd.test(.081f))span*=.39f;
                    V end=p+(e*cosf(skew)+u*(sinf(skew)*side))*span;
                    float bend=side*span*rnd(.052f,.167f);
                    blade(p,end,w,bend,rnd(.34f,.59f),rnd(.63f,.91f));
                }
            }
        }
        // High patches of broader penumbra reach across the sand behind the queue.
        for(int i=0;i<10;i++){
            float phi=i*2.4f+.22f*sinf(1.04f*s+.2f*i);
            float x=-15.3f+i*3.21f+1.1f*sinf(.63f*s+i*.3f);
            float z=10.71f-5.86f*canopy+1.62f*cosf(.76f*s+1.44f*i);
            leaf(x,z,cosf(phi),sinf(phi),rnd(2.25f,4.6f),rnd(1.13f,2.68f),rnd(.51f,.76f),rnd(.84f,1.76f));
        }
        // Round, overlapping sea-grape leaves. Each cluster sways about a branch.
        for(int i=0;i<12;i++){
            float x=(i%2?-1.f:1.f)*rnd(9.5f,37.f),z=rnd(-24.f,22.f);
            if(abs(x)<22&&z>-6&&z<6)z-=12.1f;
            float angle=rnd(-PI,PI),w=.65f*sinf(1.12f*s+i)+.3f*sinf(2.34f*s+i*1.41f);
            int leaves=4+rnd.i(5);
            for(int j=0;j<leaves;j++){
                float k=angle+j*2.36f+.14f*w;
                float l=rnd(1.24f,3.41f),p=rnd(.5f,5.6f);
                float u=cosf(k),v=sinf(k);
                leaf(x+p*u+.89f*w,z+p*v+.4f*w,u,v,l,l*rnd(.56f,.94f),rnd(.69f,.96f),rnd(.56f,1.28f));
            }
        }
    }
    inline float get(V p,float s)const{
        float x=(p.x+.795f*p.y)*scale+W*.5f;
        float y=(p.z-.705f*p.y)*scale+H*.5f;
        float a=1;
        if(x>0&&x<W-1&&y>0&&y<H-1&&light.w)
            a=mix(1.f,light.sample(x,y),sat(.012f*min(min(x,W-x),min(y,H-y))));
        if(s>66.6f&&s<72.9f){
            float q=.032f*(p.x+15)-.044f*(p.z-2);
            a*=1-.77f*ss(67.09f,67.82f,s-q)*(1-ss(70.33f,72.32f,s+q));
        }
        return a;
    }
};
inline Canopy foliage;
} // namespace wash
inline V surfSky(V d,float s){return wash::atmosphere(d,s);}
inline float surfShade(V p,float s){return wash::foliage.get(p,s);}
