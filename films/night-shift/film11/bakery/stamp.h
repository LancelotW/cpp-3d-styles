#pragma once
#include "loaf.h"
namespace pompeii {
// The die is read on the dough, so the raised letters beneath this heavy
// bronze face are already correct when seen from underneath.
inline void markPlate(const Pen&p) {
    constexpr float half=2.65f,side=.90158f;
    struct Edge{float inset,y;M metal;};
    const Edge rims[]={{.015f,-.001f,bronze},{0,.027f,gold},{0,.106f,bronze},{.018f,.12f,oxide},
       {.013f,.134f,gold},{.007f,.149f,bronze},{.009f,.349f,bronze.dim(.792f)},
       {-.011f,.391f,bronze},{-.025f,.406f,gold.dim(.896f)},{-.026f,.44f,bronze},
       {-.012f,.472f,gold},{.029f,.492f,bronze},{.071f,.497f,bronze.dim(1.21f)},
       {.102f,.47f,oxide},{.102f,.452f,bronze},{.13f,.441f,oxide.dim(.49f)},
       {.179f,.446f,bronze},{.212f,.462f,bronze}};
    auto band=[](float e,float y){
        vector<V> v;
        for(int corner=0;corner<4;corner++){
            float edge=corner*1.57079633f,rad=min(.107f,.128f-.378f*e);
            V centre=V((corner==0||corner==3?1:-1)*(half-e-rad),y,(corner<2?1:-1)*(side-e-rad));
            for(int j=0;j<=12;j++)v.push_back(centre+ground(edge+j*(pi/24))*rad);
            int count=corner%2?19:47;
            V t=v.back();V d=(corner==0?-X:corner==1?-Z:corner==2?X:Z)*(corner%2?2*(side-e-rad):2*(half-e-rad));
            for(int i=1;i<count;i++)v.push_back(t+d*(float(i)/count));
        }
        for(auto&q:v){
            float t=q.x+q.z*.781f;
            q.y+=.0091f*sinf(4.34f*t)+.0028f*sinf(38.21f*q.x+7.84f*q.z);
            q.z+=.0054f*sinf(9.11f*t)+.0024f*sinf(39.f*q.z-14.12f*q.x);
        }
        return v;
    };
    vector<V> line;
    for(auto&l:rims){
        auto next=band(l.inset,l.y);
        for(int i=0;i<int(line.size());i++){int j=(i+1)%line.size();p.quad(line[i],line[j],next[j],next[i],l.metal);}
        line.swap(next);
    }
    for(size_t i=0;i<line.size();i++)p.tri(line[i],line[(i+1)%line.size()],{0,.464f,0},bronze);
    constexpr int nx=332,nz=114;
    vector<V> row(nx+1);
    for(int i=0;i<=nz;i++){
        float z=(2.f*i/nz-1)*(side-.012f);V last;
        float border=half-.012f;
        if(abs(z)>side-.12f)border-=.108f-sqrtf(max(0.f,sq(.108f)-sq(abs(z)-side+.12f)));
        for(int j=0;j<=nx;j++){
            float x=(2.f*j/nx-1)*border;
            float yy=-baker::relief(x,z);
            V v{x,yy,z};
            if(j&&i)p.quad(row[j-1],row[j],v,last,yy<-.01f?gold.dim(.73f):bronze.dim(.51f));
            if(j)row[j-1]=last;
            if(j==nx)row[j]=v;
            last=v;
        }
    }
}
// Crown with a thumb-worn casting loop, dressed rather coarsely on one
// flank. The tail of the grip exits the gate above the lens.
inline void crown(const Pen&p) {
    for(int k:{-1,1}){
        p.bulb({.969f*k,.473f,0},{.527f,.163f,.346f},bronze,63,18);
        p.bulb({1.261f*k,.49f,.042f},{.61f,.094f,.181f},bronze,42,15);
        p.bulb({1.729f*k,.476f,.002f},{.182f,.083f,.131f},brass,27,11);
        p.shift({1.729f*k,.54f,.002f}).shift(rx(-pi/2)).torus(.106f,0,.024f,gold.dim(.74f),38,7);
    }
    auto ring=[&](float q,float v,float f){
        float offset=.018f*sinf(3*q+.12f)+.004f*cosf(11*q+.36f);
        float r=.246f+.051f*sq(sinf(q))+.008f*sinf(q*5.91f)+.0031f*noise(6.94f*q,8.11f*v);
        V a=radial(q),b=V(a.x*1.179f,a.y*1.252f,0);
        V n=norm(a*cosf(v)+Z*(sinf(v)*1.077f));
        V pt=V(.02f,1.482f,0)+b+a*(offset+cosf(v)*r)+Z*(sinf(v)*r*1.165f+.036f*a.x);
        pt+=n*f;
        return std::pair<V,V>{pt,n};
    };
    auto loop=[&](float q,float q1,float v,float v1,float h,M m){
        auto [a,na]=ring(q,v,h);auto[b,nb]=ring(q1,v,h);auto[c,nc]=ring(q1,v1,h);auto[d,nd]=ring(q,v1,h);
        p.smooth(a,b,c,d,na,nb,nc,nd,m);
    };
    for(int i=0;i<155;i++)for(int j=0;j<38;j++)loop(tau*i/155,tau*(i+1)/155,tau*j/38,tau*(j+1)/38,0,bronze);
    for(int k=0;k<2;k++){
        float u=(k?pi-.194f:.194f);
        for(int i=0;i<4;i++)for(int j=0;j<46;j++){
            float v=j*tau/46,w=(j+1)*tau/46;
            loop(u+i*.056f,u+i*.056f+.027f,v,w,.013f,i%2?brass:gold.dim(.725f));
        }
    }
    for(int k:{-1,1}){
        p.rope({k*1.04f,.527f,.208f},{k*1.39f,.51f,.423f},{k*1.87f,.472f,.47f},{k*2.123f,.458f,.316f},.036f,bronze.dim(1.23f),34,9);
        p.rope({k*1.05f,.487f,-.13f},{k*1.41f,.521f,-.312f},{k*1.77f,.469f,-.287f},{k*2.021f,.465f,-.401f},.034f,bronze.dim(.816f),33,8);
    }
    p.profile({{0,2.51f},{.543f,2.51f},{.612f,2.834f},{.713f,3.023f},{.697f,3.173f},{.511f,3.366f},{.492f,4.33f},{.53f,6.47f}},bronze,81,.007f);
    p.rod({0,3.68f,0},{0,11,0},.583f,burnt,63);
}
// A few gluten tacks keep their feet in the flour as the bronze rises.
// Follow the deformed surface in its unfolded coordinates, including the
// brief catch under the heel of the die. Widths and lengths are in cm.
inline void damp(const Pen&p,const Beat&a) {
    if(a.t<2.27||p.s.loaves.empty())return;
    struct Tack{float x,z,r,when,fork,lean;};
    static constexpr Tack lifts[]={
        {-2.297f,.873f,.027f,2.482f,.389f,.24f},
        {-1.814f,.835f,.046f,2.754f,.614f,-.39f},
        {-1.761f,.861f,.019f,2.724f,.352f,.63f},
        {-1.654f,.849f,.068f,3.632f,.558f,.74f},
        {-1.587f,.836f,.036f,3.229f,.483f,-.71f},
        {-.771f,.865f,.019f,2.548f,.637f,-.24f},
        {-.307f,.822f,.031f,2.713f,.354f,.42f},
        {.412f,.833f,.053f,3.183f,.472f,-.89f},
        {.443f,.847f,.016f,2.719f,.513f,.67f},
        {1.277f,.863f,.029f,2.814f,.409f,.33f},
        {1.948f,.863f,.051f,3.381f,.65f,-.79f},
        {2.342f,.852f,.032f,2.747f,.612f,.55f}
    };
    constexpr int count=int(sizeof(lifts)/sizeof(Tack));
    struct Point{float x,z,error=.37f;const Vertex* at=nullptr;};
    Point pins[count];
    V up=norm(cross(a.mark.down,a.mark.right));
    const Mesh&loaf=*p.s.loaves.front().mesh;
    for(int i=0;i<count;i++){
        const Tack&k=lifts[i];
        V bed=a.mark.p+X*k.x+a.mark.down*k.z;
        float fx=bed.x/.899f,fz=bed.z/.899f,r=sqrtf(fx*fx+fz*fz);
        float stretch=1+.034f*sq(max(0.f,r-7.19f))/r;
        pins[i]={fx*stretch,fz*stretch};
    }
    for(auto&v:loaf.verts){
        if(v.b.z<-.1f||v.a.y<7.931f||v.a.y>8.731f||v.a.z>9.25f)continue;
        for(auto&point:pins){
            float d=sq(v.a.x-point.x)+sq(v.a.y-point.z);
            if(d<point.error){point.error=d;point.at=&v;}
        }
    }
    for(int i=0;i<count;i++){
        const auto &pin=pins[i];if(!pin.at)continue;
        const Tack&k=lifts[i];
        float t=float(a.t),phase=3.81f*i+.739f,age=t-k.when;
        float recoil=smooth(0,.135f+.038f*k.lean,age);
        float pinch=smooth(-.216f,.003f,age);
        float crown=k.r*(1-.09f*pinch);
        V base=a.loaf(pin.at->p)-up*(.313f*k.r);
        V cap=a.press({k.x,.012f-baker::relief(k.x,k.z),k.z});
        V span=cap-base;
        float height=dot(span,up);
        if(height<.012f&&age<0) continue;
        float wet=smooth(.013f,.092f,height);
        float neck=(.262f+.052f*k.lean)/sqrtf(.41f+1.73f*max(0.f,height));
        V paste=mix(baker::crust(*pin.at,a.recipe,.006f).color,V(.761f,.569f,.349f),.79f);
        // A sub-millimetre layer transmits some light from the opening.
        float through=smooth(.09f,.729f,height)*(.219f-.187f*recoil);
        M m(paste,.009f,.391f+.041f*k.lean,FLOUR,through);
        float lightness=1+.051f*sinf(phase);
        // Each half returns to its own root. The loose tip doubles back
        // under tension and settles as a small bead on the broken skin.
        for(int end=0;end<2;end++) {
            V foot=end?cap:base;
            float delay=end?0:.014f;
            float back=end?recoil:smooth(delay,.162f+.021f*k.lean,age);
            V lead=(end?-up:up),side=X*k.lean+Z*(.27f*sinf(phase));
            V resting=foot+lead*(crown*(end?.66f:.869f))+
                   side*((end?-1.f:1.f)*crown*.89f);
            V pivot=base+span*k.fork+side*(k.r*.878f);
            V tip=mix(pivot,resting,back);
            tip+=side*(crown*3.7f*back*(1-back)*(end?-1:1));
            V spine=tip-foot;
            V axis=norm(spine);
            V ex=norm(cross(axis,Z)),ey=cross(axis,ex);
            constexpr int rings=13,n=11;
            V points[2][n],normals[2][n];
            for(int j=0;j<=rings;j++){
                float s=float(j)/rings,front=smooth(.66f,1.f,s);
                float glue=s*(1-s)*(end?-1.f:1.f);
                V mid=foot+spine*s+side*(glue*k.r*(1.36f+.817f*sinf(phase+s*1.81f)))+
                            lead*(glue*k.r*.44f);
                float w=neck*(1.f-.917f*pinch*front)+(.913f-.169f*end)*fourth(1-s);
                w=lerp(w,(1-.206f*end)*(.087f+.81f*sqrtf(max(0.f,1-s*s))),back);
                float bud=.069f*fall(s-.883f,.059f)*4*back*(1-back);
                float radius=crown*(w+bud)*(.452f+.548f*wet);
                float slope=crown*(3.66f*sq(1-s)+pinch*.18f*front)/max(.02f,length(spine));
                slope=lerp(slope,s*1.81f,back);
                for(int jv=0;jv<n;jv++){
                    float f=tau*jv/n;
                    float swell=1+.071f*sinf(3*f+phase+1.18f*s)+.039f*cosf(5*f+phase*3.2f);
                    V outward=ex*cosf(f)+ey*sinf(f);
                    V warp=ex*(1.37f*cosf(f))+ey*(.823f*sinf(f));
                    points[j&1][jv]=mid+mix(outward,warp,.73f-.513f*s)*(swell*radius);
                    normals[j&1][jv]=norm(outward+axis*slope);
                }
                if(j)for(int jv=0;jv<n;jv++){
                    int next=(jv+1)%n,now=j&1,last=1-now;
                    p.smooth(points[last][jv],points[last][next],points[now][next],points[now][jv],
                             normals[last][jv],normals[last][next],normals[now][next],normals[now][jv],
                             m.dim(lightness*(.89f+.139f*s)));
                }
            }
            if(age>=0)for(int jv=0;jv<n;jv++)
                p.tri(points[rings&1][jv],points[rings&1][(jv+1)%n],tip+axis*(crown*.033f),m);
        }
    }
}

inline void press(const Pen&p,const Beat&a){
    Pen die=p.local(a.press);
    markPlate(die);crown(die);
    damp(p,a);
    Rand seeds{152587};
    for(int i=0;i<2046;i++){
        float x=seeds(-2.574f,2.562f),z=seeds(-.861f,.84f);
        float k=max(abs(x)-2.65f,abs(z)-.902f);
        float c=fbm(x*1.941f+13.6f,z*2.178f);
        float y=k>-.085f?.493f:k>-.178f?.446f:.463f;
        if(k<-.208f&&c<.637f)continue;
        float r=seeds(.0031f,.014f)*(i%17==0?1.614f:1);
        auto q=die.shift({x,y-.003f+.011f*seeds(),z});
        q.bulb({},{r,r*.791f,r*1.117f},wheat.dim(seeds(.624f,1.087f)),4,3);
    }
}
}
