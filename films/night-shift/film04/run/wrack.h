#pragma once
#include "score.h"
namespace lowtide {
// A salt-eaten, overturned leaf. The broad blade arches across a stem
// pinned in the damp sand. The two rims have dried at different rates.
struct Scar{float u,v,w,h,slope;};
constexpr Scar bites[]={
    {.263f,-.991f,.022f,.206f,-.041f},{.297f,-.984f,.018f,.127f,.013f},
    {.454f,-.971f,.032f,.167f,.035f},{.487f,-.986f,.028f,.177f,-.08f},
    {.572f,-.942f,.021f,.098f,-.029f},{.603f,-.977f,.021f,.132f,.02f},
    {.153f,-.691f,.020f,.083f,-.072f},{.318f,-.527f,.023f,.080f,.061f},
    {.374f,-.557f,.012f,.061f,-.012f},{.386f,-.619f,.009f,.038f,.02f},
    {.565f,-.468f,.023f,.156f,.08f},{.589f,-.332f,.021f,.082f,-.06f},
    {.692f,-.982f,.065f,.32f,.069f},{.746f,-.926f,.027f,.121f,.035f},
    {.821f,-.67f,.019f,.095f,.2f},{.122f,.821f,.032f,.201f,-.066f},
    {.211f,.494f,.037f,.172f,.133f},{.478f,.511f,.019f,.062f,.2f},
    {.481f,.832f,.014f,.091f,-.085f},{.662f,.714f,.033f,.171f,.143f},
    {.713f,.861f,.031f,.141f,.052f},{.881f,.982f,.043f,.266f,.075f}};
inline float openBlade(float u,float v){
    float cut=25.f;
    for(auto&q:bites){
        if(abs(q.u-u)>.127f||abs(q.v-v)>.41f)continue;
        float x=(u-q.u+q.slope*(v-q.v))/q.w,y=(v-q.v)/q.h;
        cut=min(cut,x*x+y*y);
    }
    return cut+(noise(u*108.f,v*43.f,3491)-.5f)*.81f;
}
inline void veins(Texel& x){
    float u=x.u,v=x.v,b=abs(v);
    float vein=ss(.032f,.012f,b);
    float oxid=fb(u*9.f,v*3.61f,1731);
    float ginger=noise(u*26.f+3.7f*v,v*16.21f,3176);
    float zone=u+.139f*b-.041f*sq(v)+.014f*sinf(v*4.7f);
    float rush=noise(u*16.f,v*10.f,799);
    float lines=fr(zone*9.67f+sin(zone*3.61f)*.826f+(v>0?.311f:0.f)+rush*.064f);
    float shaft=ss(.026f,.001f,min(lines,1-lines))*(1.f-.77f*b);
    float lace=fr((v+.7f*fabsf(lines-.45f))*16.1f+u*22.f+ginger*.94f);
    float thin=ss(.071f,.004f,min(lace,1-lace))*(1.f-b*.55f);
    float t=fb(107.f*u+7*v,49.f*v,232);
    float paper=noise(512*u,236*v,870);
    float scale=ss(.032f,.0064f,x.pixel);
    float blunt=ss(.69f,.987f,b+.052f*ginger);
    float heat=ss(.24f,.76f,oxid+.22f*(rush-.5f));
    V olive=rgb(91,87,32),amber=rgb(199,107,26),gold=rgb(215,154,48);
    V c=mix(olive,amber,heat);
    c=mix(c,gold,.61f*ss(.17f,.82f,ginger+.16f*v));
    float edge=ss(1.12f,1.001f,openBlade(u,v));
    float marble=ss(.335f,.173f,t+.10f*oxid+.077f*u);
    c=mix(c,rgb(93,38,15),sat(.49f*blunt+.51f*marble+.61f*edge));
    float speck=ss(.756f,.942f,noise(u*52.6f,v*28.6f,871)+.074f*ginger);
    c=mix(c,rgb(88,36,17),.81f*speck);
    c=mix(c,rgb(235,162,71),.54f*max(vein,shaft));
    c*=.861f+.197f*t+.114f*oxid+scale*(.165f*(paper-.50f)+.131f*thin);
    float back=.38f+.62f*ss(-.44f,.88f,abs(dot(x.n,sunlight)));
    float transmission=(.034f+.216f*back)*ss(1.f,.02f,shaft);
    x.m.e+=c*transmission*V(.817f,.649f,.317f);
    x.n=un(x.n+V(ginger-.49f,t-.51f,paper-.48f)*(.11f*scale+.031f));
    x.c=c;
}
struct Leaf {
    float f;
    float flap,pressure,rock,wind,turning,roll,peel;
    V anchor,fall;
    Leaf(float k):f(k){
        float t=(k-120)/24.f;
        float da=ss(132,146,k);
        pressure=pulse(k,139,147,151,159);
        float drum=gaussian((k-157.8f)*.375f)*.19f+gaussian((k-169.5f)*.319f)*.16f;
        float clamp=pulse(k,164,172,179,183);
        float tense=ss(170,182,k);
        wind=.088f+.92f*ss(177,185,k);
        flap=.019f*sinf(6.71f*t)+.028f*sinf(4.11f*t+.39f)+.31f*pressure+drum
          +.04f*da+.061f*tense-.127f*clamp+.052f*clamp*sinf(31.9f*t);
        float lift=max(0.f,(k-181.6f)/24.f);
        float air=max(0.f,(k-183.1f)/24.f);
        rock=-.96f*ss(0,.184f,lift)-.244f*sinf(17.3f*air)*ss(.02f,.19f,air);
        peel=ss(181.34f,185.24f,k);
        turning=.25f*peel+2.86f*air*air+1.13f*air;
        roll=.022f*flap+.086f*ss(178,184,k)+.81f*sinf(air*11.56f)*ss(0,.22f,air);
        anchor=wrack+V(1.55f,.041f,.37f);
        fall=V(5.23f*air+15.37f*air*air,4.86f*air+4.19f*air*air,1.61f*air+2.73f*air*air);
    }
    V carry(V p)const{
        V v=p-anchor;
        return anchor+fall+turn(turn(turn(v,Z,rock),X,roll),Y,turning);
    }
    V spot(float u,float v)const{
        float center=sin(PI*u);
        float width=powf(sat(center),.493f)*(1.43f-.25f*u);
        float seam=gaussian(v*12.6f);
        float n=noise(35*u,43*v,77);
        float t=f/24.f;
        float side=.037f*sinf(62.5f*u+.41f*v)+.019f*sinf(142.71f*u+v)+.046f*(n-.5f);
        float s=v*(1.f+side*sq(v));
        float x=(u-.52f)*3.59f+.113f*s+.154f*s*s-.11f*sinf(v*3.42f)*center;
        float z=.347f+.133f*sinf(6.34f*u+.11f)+s*width*(v<0?1.071f:.981f);
        float tip=ss(.98f,.615f,u);
        float spine=.96f+.206f*center+.077f*sinf(5.1f*u+.91f);
        float section=spine-.774f*v*v-.258f*v+.054f*v*sinf(5.7f*u+.66f)+.028f*seam;
        float waviness=.039f*sinf(40.08f*u+v*7.1f)+.019f*sin(89.f*u-3.7f*v);
        float curl=.062f*sq(v)*sinf(16.7f*u+3.72f*s)+.043f*sq(v)*sinf(8.7f*u+4.8f*s);
        float flapEdge=flap*(1.f-ss(.65f,1.f,u))*ss(.64f,-.73f,v);
        float drag=wind*(.053f*sin(4.f*v+21.f*u-17.f*t)+.067f*sin(23.f*t-14.f*u))*sq(v);
        float y=.047f+(section+waviness*sq(v)+curl+drag+flapEdge)*tip;
        y+=.027f*ss(.73f,.994f,abs(v))*(n-.353f)+.029f*noise(22*u,3.2f*v);
        y+=.27f*ss(.28f,.03f,u)*(-v+.036f)+.173f*pressure*ss(.69f,.15f,u);
        y+=.072f*ss(.63f,.974f,u)*sq(v);
        // Close the pointed tips of the blade and kiss the wet sand.
        float taper=ss(.0f,.044f,u)*ss(1,.972f,u);
        x=mix((u-.52f)*3.59f,x,taper);z=mix(.347f+.133f*sinf(6.34f*u+.11f),z,taper);
        y=mix(.035f+.967f*tip+.025f*sinf(4.86f*t)*tip+.196f*pressure*tip,y,taper);
        // The rear curled lip bears against the flat. Only the forward
        // half of the brittle blade rings and rebounds when he pushes.
        y-=.101f*ss(.59f,1.f,v)*ss(.051f,.126f,u)*(1-ss(.81f,1.f,u));
        y-=.042f*ss(.41f,.52f,u)*(1-ss(.71f,.94f,u));
        y+=.028f*sq(v)*ss(.167f,.033f,u)*sinf(f*.306f+u*21.f);
        y-=.06f*ss(.93f,.672f,u)*ss(.025f,.13f,u)*ss(.63f,1.f,v);
        y=mix(y,.007f+.068f*sq(v),ss(.935f,.992f,u));
        // The seaward end has dried into a flaring curl. It gives
        // him a broad entrance, even while the tail end is pinned.
        float curlUp=ss(.463f,.054f,u);
        float bow=.974f-.076f*sq(v)-.127f*v+.731f*flapEdge+
                  .105f*sin(11.f*u+1.32f*v)+.056f*drag;
        y=mix(y,bow,.881f*curlUp);
        y+=.099f*pulse(f,133.8f,138.37f,140.74f,145.3f)*ss(.38f,-.19f,v)*ss(.76f,.46f,u);
        // The first and last row meet at points. Reconcile the two
        // differently curled edges before they meet the midrib.
        y-=.092f*ss(-.56f,.51f,v)*tip;
        // Thinner where the raised claw takes the weight. A slight rise
        // on this serration leaves a window on his second eye.
        y+=.083f*ss(.378f,.413f,u)*ss(.626f,.554f,u)*ss(-.616f,-.955f,v);
        float taperEnd=ss(.001f,.104f,u);
        y=mix(1.171f+.493f*flap+.021f*sinf(5.93f*t)-1.04f*u,y,taperEnd);
        y=mix(y,.022f,ss(.963f,.999f,u));
        z-=.123f*(1-taperEnd);
        x-=.116f*(1-taperEnd);
        float floor=ground(wrack.x+x,wrack.z+z)+.008f;
        return carry(wrack+V(x,max(floor,y),z));
    }
    PN point(float u,float v)const{
        V p=spot(u,v),a=spot(min(1.f,u+.001f),v)-spot(max(.0f,u-.001f),v);
        V b=spot(u,min(1.f,v+.001f))-spot(u,max(-1.f,v-.001f));
        return {p,un(cross(b,a)),u,v};
    }
    void build(Stage&g)const{
        if(f<120||f>210)return;
        int w=g.w>=1400?157:92,h=g.w>=1400?85:48;
        vector<PN> mesh((w+1)*(h+1));
        vector<float> phi(mesh.size());
        auto witness=[](float x,float y){return sqrtf(max(.00001f,openBlade(x,y)))-1;};
        for(int j=0;j<=h;j++)for(int i=0;i<=w;i++){
            int k=j*(w+1)+i;
            mesh[k]=point(float(i)/w,2.f*j/h-1.f);
            phi[k]=witness(mesh[k].u,mesh[k].v);
        }
        M blade(rgb(159,96,35),LEAF,1173,.461f,.219f,veins);
        M dyedEdge(rgb(133,71,24),LEAF,1175,.521f,.213f);
        // Intersect each eaten-away contour with the surface, retaining
        // submillimetre scallops and backlit fibres along the bitten edge.
        auto clipper=[&](int ia,int ib,int ic){
            if(phi[ia]>=0&&phi[ib]>=0&&phi[ic]>=0){g.facet(mesh[ia],mesh[ib],mesh[ic],blade);return;}
            if(phi[ia]<0&&phi[ib]<0&&phi[ic]<0)return;
            PN poly[6];int count=0;
            V rim[3];int n=0;
            int prev=ic;
            for(int i:{ia,ib,ic}){
                if((phi[i]<0)!=(phi[prev]<0)){
                    auto&a=mesh[prev];auto&b=mesh[i];
                    float lo=0,hi=1,l=phi[prev],h=phi[i];
                    float t=0;
                    for(int it=0;it<3;it++){
                        t=mix(lo,hi,l/(l-h));
                        float q=witness(mix(a.u,b.u,t),mix(a.v,b.v,t));
                        if((q<0)==(l<0)){lo=t;l=q;}else{hi=t;h=q;}
                    }
                    V p=mix(a.p,b.p,t);rim[n++]=p;
                    poly[count++]={p,un(mix(a.n,b.n,t)),mix(a.u,b.u,t),mix(a.v,b.v,t)};
                }
                if(phi[i]>=0)poly[count++]=mesh[i];
                prev=i;
            }
            for(int j=2;j<count;j++)g.facet(poly[0],poly[j-1],poly[j],blade);
            if(n==2&&len2(rim[0]-rim[1])>.000003f)
                g.cyl(rim[0],rim[1],.00291f,dyedEdge,5,.00281f,false);
        };
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            int k=j*(w+1)+i;
            clipper(k,k+w+1,k+w+2);clipper(k,k+w+2,k+1);
        }
        M tibia(rgb(154,67,28),WOOD,1147,.46f,.30f);
        M cut(rgb(202,126,54),LEAF,6125,.56f,.27f);
        M lit(rgb(227,160,63),LEAF,1437,.62f,.29f);
        auto track=[&](float u,float v,float r0,float r1,int steps,M m,auto fun){
            auto a=fun(0.f);
            for(int j=1;j<=steps;j++){
                float s=float(j)/steps;
                auto b=fun(s);
                float t=(s-.5f/steps);
                if(openBlade((a.u+b.u)*.5f,(a.v+b.v)*.5f)>1.1f){
                    float r=mix(r0,r1,t);
                    g.cyl(a.p+a.n*r*.31f,b.p+b.n*r*.31f,r*1.051f,m,5,r*.98f,false);
                }
                a=b;
            }
        };
        track(0,0,.005f,.027f,72,cut,[&](float s){return point(.018f+.979f*s,0);});
        for(float j:{-1.f,1.f}){
            for(int n=0;n<10;n++){
                float u=.15f+.0792f*n+.014f*j;
                track(u,j,.0083f,.00161f,18,lit,[&](float s){
                    return point(u-s*(.096f+.04f*u)+.006f*sinf(6.1f*s+n),j*s*.981f);
                });
            }
            for(int pass=0;pass<2;pass++)
              track(0,j,.0046f,.0053f,w,pass?cut:tibia,[&](float s){
                  return point(s,j*(pass?.996f:.974f));
              });
        }
        V stem=spot(1,0);
        V prev=stem;
        for(int j=1;j<=17;j++){
            float s=j/17.f;
            V p=stem+(carry(anchor+V(.57f*s,-.046f*s+.123f*sq(s),-.161f*s+.043f*s*s))-carry(anchor));
            g.cyl(prev,p,.028f-.007f*s,tibia,8,.027f-.009f*s,false);prev=p;
        }
        // Overturned glints of dried salt and a scattering of attached grit.
        RNG r(7587331);
        for(int i=0;i<337;i++){
            float u=r(.018f,.992f),v=r(-1.f,.99f);
            if(openBlade(u,v)<1.12f)continue;
            auto a=point(u,v);
            if(v>.41f&&i%4)continue;
            V tangent=ortho(a.n);
            float d=.0021f+.0149f*sq(r());
            V point=a.p+a.n*(d*.42f);
            M m(i%5?rgb(216,163,97):rgb(80,40,15),SAND,i,.39f,.23f);
            g.oval(point,tangent*d,a.n*d*.664f,cross(a.n,tangent)*d*1.42f,m,5,3);
        }
    }
};
inline V leafEdge(float f){return Leaf(f).spot(.367f,-.983f)-Y*(.063f-.011f*gaussian((f-168.f)*.481f));}
}
