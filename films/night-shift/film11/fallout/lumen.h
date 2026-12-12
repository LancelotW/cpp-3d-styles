#pragma once
#include "image.h"
namespace pompeii {
// Project the single finite flame onto the domestic setting, so a change of
// draught swings the shadows of the handles and legs across the warm oak.
struct WaxLight{
    int n;float scale;V o;
    vector<float> depth;
    V uv(V p)const{
        V q=p-o;float z=1/(-q.y);
        return {n*.5f+q.x*scale*z,n*.5f+q.z*scale*z,z};
    }
    WaxLight(const Scene&s,V origin,int w):n(min(2158,max(1280,w))),scale(n*.106f),o(origin),depth(n*n,0){
        for(const auto&f:s.faces){
            Texture tex=f.m.tex;
            if(tex==OAK||tex==WINE||tex==POUR||tex==WICK||tex==LINEN||tex==SUNKEN||tex==WALL||tex==FRESCO||tex==STUCCO||tex==SHADE||tex==GRIT)continue;
            if(max({f.a.y,f.b.y,f.c.y})>=o.y-.061f)continue;
            V u=uv(f.a),v=uv(f.b),w=uv(f.c);
            if(max({u.x,v.x,w.x})<0||max({u.y,v.y,w.y})<0||min({u.x,v.x,w.x})>n-1||min({u.y,v.y,w.y})>n-1)continue;
            fill<true>(depth,nullptr,n,n,u,v,w,0);
        }
    }
    float sample(V p,float cosine)const{
        if(p.y>=o.y-.06f)return 1;
        V q=uv(p);
        int i=int(q.x),j=int(q.y);if(i<7||j<7||i>=n-8||j>=n-8)return 1;
        float fade=smooth(8,n*.11f,min(min(q.x,q.y),min(n-1-q.x,n-1-q.y)));
        const float *src=depth.data()+j*n+i;
        float bias=q.z*(1+(.003f+.164f/max(.19f,abs(cosine)))*q.z);
        float u=q.x-i,v=q.y-j;
        auto lit=[&](int o){
            return lerp(lerp(src[o]<bias,src[o+1]<bias,u),lerp(src[o+n]<bias,src[o+n+1]<bias,u),v);
        };
        float near=(lit(0)+lit(-1)+lit(1)+lit(-n)+lit(n))*.2f;
        float broad=(lit(4+2*n)+lit(-4-2*n)+lit(2-4*n)+lit(-2+4*n))*.25f;
        return lerp(1.f,near*.674f+broad*.326f,fade);
    }
};
inline float shutters(V p,V dir,const Beat&a){
    // Sun through the lintel, one half-closed shutter and an olive tree
    // across the court. The same shadows climb in the blast.
    float u=p.x-dir.x*(p.y/dir.y),v=p.z-dir.z*(p.y/dir.y);
    float t=a.t;
    float w=u+.459f*v-.668f*sinf(t*.67f)-.36f*sinf(t*1.271f);
    if(evening(a.shot)){
        float jump=17.81f*smooth(69.254f,70.072f,t)+21.47f*smooth(81.363f,82.041f,t);
        return .14f+.86f*smooth(-.3f,2.1f,w+31.28f-jump)*smooth(23.f,19.f,w-jump);
    }
    float span=smooth(-21.46f,-18.857f,w)*smooth(21.183f,18.377f,w)*smooth(26.7f,21.814f,v+.39f*u);
    float pattern=w+.314f*sinf(.451f*t+u*.732f)+v*.299f;
    float louvre=fall(pattern+13.683f,.992f)+.714f*fall(pattern-16.784f,1.463f);
    float leaf=noise(.136f*u+.087f*sinf(t*.618f)+.074f*sinf(.511f*v+1.82f*t),v*.097f-.131f*float(sin(.871f*t)));
    float fruit=noise(.554f*u-.164f*sinf(2.17f*t),v*.484f+.128f*cosf(1.738f*t));
    float foliage=smooth(.43f,.661f,.749f*leaf+.251f*fruit)*smooth(3.6f,28.117f,abs(pattern)+max(0.f,v-.586f*u));
    float gap=smooth(21.213f,25.176f,w)*smooth(31.367f,28.167f,w)*smooth(9.473f,5.214f,v-.231f*u);
    float glade=gap*(.218f+.772f*smooth(.216f,.62f,fruit*.391f+.609f*leaf));
    return .013f+.987f*max(span*(1-.859f*louvre)*(1-.874f*foliage),glade);
}
inline V vinum(V p,V v,V n,const Beat&a,float shade){
    V q=a.cup.local(p);float r=sqrtf(sq(q.x)+sq(q.z));
    V h=refl(v,n);
    float rayz=-min(-.046f,h.z);
    float x=p.x+(55+p.z)*h.x/rayz,y=p.y+(55+p.z)*h.y/rayz;
    float mu=sat(dot(v,n));float fres=.028f+.729f*pow5(1-mu);
    float height=smooth(.21f,3.73f,p.y);
    float border=smooth(4.05f,4.73f,r);
    V base=V(.076,.003,.0049)*(.431f+.49f*height+.263f*border);
    float ceiling=smooth(.01f,.41f,h.y);
    float window=smooth(-52,-46,x)*smooth(-32,-37,x)*smooth(-4,5,y)*smooth(36,28,y);
    float edge=(fall(x+45,.826f)+fall(x+27.7f,.371f)+fall(y-17.3f,.672f));
    float soft=smooth(-.422f,.744f,h.x+.21f*h.y-.32f*h.z);
    float glint=fall(h.x+.417f*h.y+.314f,.018f)*smooth(.727f,.128f,h.y);
    V reflection=V(.013,.009,.007)*ceiling+V(.116f,.036f,.019f)*soft;
    if(!evening(a.shot)){
        float cloud=.434f+.39f*noise(.136f*x,.091f*y)+.173f*noise(x*.352f,y*.363f);
        reflection+=V(1.42,.976,.671)*(max(0.f,window*(.039f+.324f*cloud)-.431f*edge)+glint*.727f);
        reflection+=V(.596,.392,.272)*fall(h.y-.331f+.217f*h.x,.028f)*smooth(.894f,-.25f,h.x+.327f*h.y);
        float aperture=smooth(-.441f,-.07f,h.x)*smooth(.319f,.246f,h.x)*smooth(.017f,.127f,h.y);
        reflection+=V(.228f,.119f,.062f)*aperture*fall(h.y-.417f,.146f);
        base*=.731f+.752f*shade;
    }else{
        reflection*=.093f+.204f*a.order;
        V ray=a.lampTip+Y*.827f-p;
        V lamp=norm(ray);float dist=dot(ray,ray);
        float bulb=sq(h.x-lamp.x)+.34f*sq(h.y-lamp.y)+sq(h.z-lamp.z);
        float spec=fall(sqrtf(bulb),.043f);
        float lens=peak(bulb,.047f);
        reflection+=V(1,.446,.119)*((7.134f*spec+.468f*lens)*a.fire);
        base*=.224f+183.381f*a.fire/(dist+157.3f);
        if(abs(n.y)<.78f&&r>4.62f)base+=V(.112f,.017f,.007f)*(.32f+.864f*a.fire);
        float side=fall(.793f*h.x+.286f*h.y-.219f*h.z+.115f,.059f);
        reflection+=V(1.667,.872,.398)*a.fire*side*.72f;
        reflection+=V(.112,.134,.239)*(window*.892f+.167f*soft);
    }
    // Reflected rays that skim the liquid hit the inner wall first.
    V d=a.cup.localDir(h);
    float c=dot(q*V(1,0,1),d),u=max(.0001f,d.x*d.x+d.z*d.z);
    float reach=(-c+sqrtf(max(0.f,c*c+u*(sq(4.718f)-r*r))))/u;
    float inner=smooth(4.49f,4.309f,q.y+reach*d.y);
    V bronzeWall=V(.106f,.023f,.007f)*(.61f+sat(d.y))*(evening(a.shot)?.246f+a.fire*.327f:1.147f);
    reflection=mix(reflection,bronzeWall,inner*.931f);
    base*=1-.393f*inner;
    float g=smooth(.007f,.24f,p.y);
    return tone(base*(1-.77f*fres)*(.27f+.73f*g)+reflection*fres*(.64f+.36f*g));
}
inline V pooledWine(V p,V v,V n,const Beat&a){
    V r=refl(v,n);
    V source=norm(a.lampTip-p+Y*.646f);
    float sheen=.031f+.532f*pow5(1-sat(dot(v,n)));
    float temp=.281f+a.fire*.788f;
    float hot=fall(1-dot(source,r),.018f);
    float low=fall(r.x-.481f*r.y+.319f,.081f);
    float t=float(a.t)-(a.shot==TREMOR?67.65f:81.83f);
    float active=a.shot==TREMOR?1-smooth(.57f,2.8f,t):smooth(0,.142f,t);
    float weight=.37f+.63f*active;
    float streak=noise(1.344f*p.x,14.37f*p.z);
    V reflection=V(1,.498,.165)*a.fire*(.032f+.258f*low+1.147f*hot);
    return V(.0337,.00421,.00137)*temp*(.442f+.741f*streak)+reflection*(sheen*weight);
}
inline float furniture(V p,const Beat&a){
    V d=p-a.loaf.p;
    float v=1-.916f*fall(length(V(d.x,0,d.z)),9.127f);
    d=p-a.cup.p;
    float rim=length(V(d.x,0,d.z));
    v*=(1-.792f*fall(rim,4.287f))*(1-.881f*smooth(2.397f,1.953f,rim));
    d=p-a.tray.p;
    v*=1-.893f*smooth(8.09f,3.22f,length(V(d.x,0,d.z)));
    V n=a.lamp.local(p);v*=1-.513f*fall(length(V(n.x,0,n.z)),5.631f);
    for(int i=0;i<3;i++){
        float q=tau*i/3+.41f;
        float k=sq(n.x-4.151f*sinf(q))+sq(n.z-4.151f*cosf(q));
        v*=1-.916f/(1+3.872f*k);
    }
    return v;
}
}
