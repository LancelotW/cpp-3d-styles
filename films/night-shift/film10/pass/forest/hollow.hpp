#pragma once
namespace forest {
// A folded mountain stream just below the inside of the hairpin. The bed
// is meshed in world metres, independent of the normals of the road ribbon.
namespace hollow {
inline float brook(float x){
    return -454.f+4.8f*sinf((x+326.f)*.216f)+1.93f*sinf((x+315.f)*.42f+.67f)+.95f*sinf(x*.768f);
}
inline float channel(float x){return 1.31f+.73f*n2(x*.138f,813,3)+.23f*sinf(x*.627f);}
inline float water(float x){
    // Hard rock steps split the downhill run into a sequence of dark pools.
    return 14.86f-(x+322.f)*.104f-.64f*smooth(-319,-314,x)-.41f*smooth(-302,-299,x)
        +.53f*smooth(-333.8f,-334.97f,x)+.32f*smooth(-326.32f,-327.01f,x);
}
struct Plot {float x,z,y,d,roadY,offset;};
inline Plot terrain(float x,float z){
    float d=1.e10f;Road nearest;
    static const auto spine=[](){
        std::array<Road,155> all;
        for(int i=0;i<155;i++)all[i]=road(-813.f+i*2.f);
        return all;
    }();
    for(const Road&q:spine){
        float l=sq(q.p.x-x)+sq(q.p.z-z);
        if(l<d){d=l;nearest=q;}
    }
    float side=dot(nearest.r,V(x,0,z)-nearest.p);
    d=sqrtf(d);
    float base=nearest.p.y;
    float rough=fb(x*.113f,z*.106f,815);
    float w=n2(x*.051f,z*.059f,333);
    float dist=fabsf(z-brook(x));
    float creek=water(x)-.81f+smooth(channel(x)-.67f,channel(x)+2.71f,dist)*(1.59f+rough*2.53f);
    float top=base-.42f-std::max(0.f,d-4.91f)*.48f;
    float y=mix(top,19.27f+4.46f*(w-.49f),smooth(9,24,d));
    y+=smooth(4.f,9.f,d)*((rough-.44f)*3.64f);
    float bank=smooth(1.1f,9.1f,dist-channel(x));
    y=mix(y,mix(creek,y,bank),smooth(9.41f,19.38f,d));
    y=std::min(y,base-.32f);
    if(d<8.14f)y-=smooth(8.14f,6.49f,d)*4.9f;
    if(side<0)y=base-11.f;
    return {x,z,y,d,base,side};
}
inline void fans(Scene&s,V p,float h,int seed){
    Random r(seed);
    float phase=r(0,TAU);
    V c=mix(rgb(0x1d483f),rgb(0x5f6639),r())*r(.52f,1.55f);
    float spring=hash(seed,115,782);
    c=mix(c,rgb(0x8d8953)*.79f,smooth(.81f,.97f,spring)*.71f);
    Mat leaves=cryptomeria(c);
    for(int j=0;j<24;j++){
        float t=(j+r())/24.f;
        float a=phase+j*2.39996f;
        float length=h*(.294f-.18f*t)*r(.68f,1.23f);
        float height=h*(.42f+.53f*t);
        V dir=radial(a);
        V start=p+UP*height;
        V tip=start+dir*length+UP*(length*r(-.41f,.18f));
        V across=norm(cross(dir,UP)+UP*r(-.53f,.62f))*length*.62f;
        Mat layer=leaves;layer.base*=.57f+.71f*t;layer.rough=.51f-.16f*t;
        s.sprig(start-across,tip-across,tip+across,start+across,layer,r.index(2));
    }
}
inline void build(Scene&s){
    if(!between(s.car[0].station,-877,-464))return;
    if(!s.visible(V(-311,20,-451),72))return;
    constexpr int nx=83,nz=91;
    constexpr float dx=1.47f;
    struct Field {
        std::vector<Plot> f;
        Field():f(nx*nz){
            for(int j=0;j<nz;j++)for(int i=0;i<nx;i++)
                f[i+j*nx]=terrain(-367+i*dx,-519+j*dx);
        }
        V p(int i,int j)const{auto&a=f[std::clamp(i,0,nx-1)+std::clamp(j,0,nz-1)*nx];return {a.x,a.y,a.z};}
        V n(int i,int j)const{return norm(cross(p(i,j+1)-p(i,j-1),p(i+1,j)-p(i-1,j)));}
    };
    static const Field field;
    Mat earth=mineral(rgb(0x4d442f),BASALT,.48f);
    for(int j=0;j<nz-1;j++)for(int i=0;i<nx-1;i++){
        const auto&a=field.f[i+j*nx];
        if(a.d<4.f||a.offset<0)continue;
        V o=field.p(i,j);
        if(!s.visible(o,5.1f))continue;
        s.quad(o,field.p(i+1,j),field.p(i+1,j+1),field.p(i,j+1),field.n(i,j),field.n(i+1,j),field.n(i+1,j+1),field.n(i,j+1),earth);
    }
    Mat run=Mat(V(.0031f,.0112f,.014f),.128f,.18f,.71f,V(.0036f,.0093f,.014f),K_TERRAIN,RIPPLE);
    auto wat=[&](float x,float a){
        float c=brook(x),width=channel(x);
        float lift=.062f*(n2(3.1f*x-2.1f*s.time,a*3.12f,771)-.5f);
        return V(x,water(x)+lift,c+a*width*1.48f);
    };
    for(int j=0;j<406;j++){
        float x=-347+j*.25f;
        if(!s.visible(wat(x,0),4.f))continue;
        V l=wat(x,-1),r=wat(x+.25f,-1);
        for(int k=-1;k<=2;k++){
            V a=wat(x,k*.5f),b=wat(x+.25f,k*.5f);
            s.quad(l,r,b,a,run);
            l=a;r=b;
        }
        Random q(311798+j);
        if(j%2==0)for(int sign:{-1,1}){
            V p=wat(x,.73f*sign*q(.92f,2.14f));
            shingle(s,p-UP*.14f,q(.24f,1.24f),j+65537*sign);
        }
        if(q()<.17f){
            float a=q(-.76f,.76f),radius=q(.21f,.86f);
            V p=wat(x,a);
            shingle(s,p-UP*(radius*.24f),radius,j+78761,true);
            Mat white=run;white.emit=V(.032f,.056f,.066f)*q(.12f,.71f);
            for(int side:{-1,1}){
                float length=q(.13f,.49f)+radius*.86f;
                float width=q(.032f,.091f);
                V p0=wat(x-.21f,a)+UP*.092f;
                V p1=wat(x+.22f,a+side*radius*.38f)+UP*.081f;
                V p2=wat(x+length,a+side*radius*.22f)+UP*.067f;
                V lateral=V(0,0,width);
                s.tri(p0,p1+lateral,p1-lateral,white);
                s.tri(p2,p1+lateral,p1-lateral,white);
            }
        }
    }
    for(int i=0;i<nx-2;i+=2)for(int j=0;j<nz-2;j+=2){
        int seed=int(hash32(uint32_t(i)*0xe915b7u+uint32_t(j)*0x12b7e1u));
        Random q(seed);
        float x=-367+(i+q(.11f,1.91f))*dx,z=-519+(j+q(.11f,1.91f))*dx;
        if(!s.visible(V(x,20,z),17.f))continue;
        Plot site=terrain(x,z);
        if(site.d<6.85f||site.offset<0)continue;
        float ds=fabsf(z-brook(x));
        V p(x,site.y-.39f,z);
        if(ds<channel(x)+.6f)continue;
        float h=std::min(q(7.1f,18.2f),site.roadY-p.y-1.34f+.31f*(site.d-4.73f));
        float open=smooth(7.72f,2.31f,ds-channel(x))*smooth(-349,-336,x)*smooth(-308,-322,x);
        h*=1-.67f*open;
        float composition=n2(x*.086f,z*.093f,41)*.53f+.47f*q();
        if(h>3.23f&&composition>.281f){
            float radius=q(.095f,.234f);
            cedar(s,p,h,radius,seed,-.051f,true);
            fans(s,p,h,seed+51);
        }
        for(int k=0;k<3;k++){
            Random q(uint32_t(seed)+k*0x31776213u);
            float a=x+q(-1.33f,1.33f),b=z+q(-1.31f,1.31f);
            Plot root=terrain(a,b);
            V v(a,root.y-.15f,b);
            if(!s.visible(v,3.f))continue;
            float h=q(.57f,2.07f);
            thicket(s,v,h,h*q(.53f,.96f),seed+71+k,5+q.index(2),3);
            if(k==0&&q()<.56f)shingle(s,v,q(.32f,1.53f),seed+71);
        }
    }
}
} // namespace hollow
} // namespace forest
