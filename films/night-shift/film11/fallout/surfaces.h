#pragma once
#include "loaf.h"
namespace pompeii {
struct Grain {
    float ash,dot,dx,dy;
    Grain operator+(Grain b)const{return {ash+b.ash,dot+b.dot,dx+b.dx,dy+b.dy};}
    Grain operator*(float a)const{return {ash*a,dot*a,dx*a,dy*a};}
};
inline Grain mix(Grain a,Grain b,float u){return a*(1-u)+b*u;}
struct PoreMap{
    static constexpr int N=512;
    std::array<vector<Grain>,6> cells;
    PoreMap(){
        cells[0].resize(N*N);
        vector<float>height(N*N);
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            auto dust=[](int x,int y,unsigned seed){return h2(x&(N-1),y&(N-1),seed);};
            auto band=[&](int k){
                int period=N/k,x=i/k,y=j/k;
                float u=float(i%k)/k,v=float(j%k)/k;u=u*u*(3-2*u);v=v*v*(3-2*v);
                int x1=(x+1)%period,y1=(y+1)%period;
                return lerp(lerp(dust(x,y,k),dust(x1,y,k),u),lerp(dust(x,y1,k),dust(x1,y1,k),u),v);
            };
            float z=.137f*band(32)+.273f*band(16)+.289f*band(8)+.173f*band(4)+.128f*dust(i,j,717);
            float r=dust(i,j,519),pit=smooth(.962f,1,r);
            height[j*N+i]=z-.27f*pit+.04f*r;
            cells[0][j*N+i]={z,r,0,0};
        }
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            auto h=[&](int x,int y){return height[(x&(N-1))+(y&(N-1))*N];};
            auto&t=cells[0][j*N+i];
            t.dx=h(i+1,j)-h(i-1,j);t.dy=h(i,j+1)-h(i,j-1);
        }
        for(int j=1;j<int(cells.size());j++){
            int m=N>>j;
            auto&src=cells[j-1];auto&to=cells[j];to.resize(m*m);
            for(int y=0;y<m;y++)for(int x=0;x<m;x++){
                auto a=&src[4*m*y+2*x];to[m*y+x]=(a[0]+a[1]+a[m*2]+a[m*2+1])*.25f;
            }
        }
    }
    Grain get(float u,float v,float footprint)const{
        auto level=[&](int l){int n=N>>l;float x=u*n,y=v*n;
            int i=int(floorf(x)),j=int(floorf(y));float a=x-i,b=y-j;
            int k0=i&(n-1),k1=(i+1)&(n-1);
            auto&t=cells[l];int r=n*(j&(n-1)),s=n*((j+1)&(n-1));
            return mix(mix(t[r+k0],t[r+k1],a),mix(t[s+k0],t[s+k1],a),b);
        };
        float l=min(4.999f,max(0.f,log2f(max(1.f,N*footprint))-.11f));
        int k=int(l);return l<=.045f?level(0):mix(level(k),level(k+1),l-k);
    }
};
struct Skin{V al,n;float rough,metal,ao,heat;};
inline const PoreMap& pores(){static const PoreMap g;return g;}
inline Skin material(const M&m,V p,V n,const T&tr,float unit){
    float u=p.x+.429f*p.y,v=p.z-.7171f*p.y;
    V al=m.base;float rough=m.rough,metal=m.metal,ao=1,emit=m.emit;
    auto tag=m.tex;
    if(tag==RAW||tag==SUNKEN||tag==WINE||tag==POUR||tag==WET||tag==WAX||tag==SHADE||tag==CEILING)return {al,n,rough,metal,ao,emit};
    float scale=tag==BRONZE||tag==OXIDE||tag==BRASS?.37f:tag==PLINTH?.089f:tag==MARBLE?.045f:.082f;
    auto g=pores().get(u*scale,v*scale,unit*scale);
    float d=g.ash-.5f,r=g.dot-.5f,amount=.279f;
    if(tag==BRONZE||tag==OXIDE||tag==BRASS){
        float old=fbm(u*3.88f+.617f*r,v*3.879f+d*.415f);
        float rubbed=noise(u*1.237f+.21f*d,v*1.343f);
        float pits=smooth(.502f,.713f,old+.211f*d+.076f*r);
        float tarnish=smooth(.467f,.698f,old*.721f+.279f*rubbed+d*.13f);
        float green=(tag==BRASS?.35f:.736f)*tarnish;
        float stipple=smooth(.39f,.486f,r);
        float scratch=fall(line((u+.053f*v)*.964f,.0213f),.00133f)*smooth(.11f,.003f,unit);
        al*=.77f+rubbed*.512f+.74f*d-.64f*pits-.181f*stipple+.18f*scratch;
        al=mix(al,V(.052,.149,.115)*(.413f+1.249f*g.ash),green*.943f);
        rough+=.191f*tarnish+.083f*d+.063f*stipple-.072f*rubbed;
        metal*=1-.749f*green;amount=.413f+.324f*pits;
        if(tag==BRONZE||tag==OXIDE){
            // A floury thumb caught on the wing of the die. A bent loop
            // and three forked ridges trail off into a partial wipe.
            float flour=0;
            if(p.x>1.06f&&p.x<2.968f&&abs(p.z)<1.23f&&p.y>.319f&&p.y<.724f){
                float x=p.x-1.983f,z=p.z-.096f;
                float hz=z*.797f+x*.335f, hx=x-.366f*z+.516f*hz*hz-.171f*hz*x;
                hx+=.031f*(noise(7.12f*hx,7.31f*hz)-.53f)+.0068f*d;
                float flex=lerp(.873f,.328f,smooth(.038f,-.243f,hz));
                float rr=sqrtf(sq(hx)+sq(hz*flex)+.00071f);
                float phi=rr*146.24f+hz*10.51f+1.316f*d+.65f*r
                    +atan2f(hz-.081f,hx-.289f)-atan2f(hz+.252f,hx-.417f)
                    +atan2f(hz-.389f,hx+.128f)+.76f*sinf(hz*12.4f+hx*8.95f);
                float lines=smooth(-.48f,.466f,sinf(phi)+.269f*d);
                float drag=smooth(.084f,.351f,hz)*smooth(.38f,.736f,hx+.46f*old);
                float pressure=smooth(.763f,.307f,sqrtf(sq(x-.135f*z)+sq(z*.647f)))
                    *smooth(.143f,.577f,.733f*old+rubbed*.307f+d*.43f+r*.21f);
                pressure*=smooth(.341f,.435f,p.y)*smooth(.713f,.538f,p.y);
                flour=pressure*(lines*(1-.682f*drag)+drag*.692f);
            }
            flour+=.65f*smooth(.659f,.802f,old+.162f*r+.284f*d);
            flour*=.847f*smooth(.035f,.283f,abs(p.x));
            al=mix(al,wheat.base,sat(flour)*.813f);metal*=1-sat(flour);rough+=.27f*flour;
        }
    }else if(tag==BLACKWOOD||tag==OAK||tag==PEEL||tag==LEATHER){
        float x=tag==PEEL?p.z:p.x,z=(tag==PEEL?p.x:p.z)+.278f*p.y;
        float warp=noise(x*.024f,z*.117f)-.5f;
        if(tag==OAK||tag==PEEL){
            float x0=x-(tag==PEEL?22.01f:-4.611f),z0=z-(tag==PEEL?-7.038f:15.147f);
            float rr=sq(.373f*x0)+sq(1.141f*z0);
            float bend=1.134f/(1.f+.128f*rr);
            z+=bend*z0*.483f;
            float ring=noise(.074f*x,.71f*z)+.691f*d;
            al*=1-.473f*bend*smooth(.333f,.719f,ring);
            float knot=fall(sqrtf(rr),1.041f);
            al*=1-.68f*knot;
            if(tag==OAK){
                float cup=sqrtf(sq(x+18.961f)+sq(z-10.126f));
                float stain=fall(cup-2.201f+.176f*d,.087f)*smooth(.059f,.72f,ring);
                float old=smooth(.467f,.723f,noise(x*.151f,z*.314f)+.183f*d)*smooth(.136f,.384f,ring);
                al*=1-.411f*stain-.294f*old;
                rough+=.091f*old-.157f*stain;
            }
        }
        z+=warp*.627f+.17f*sinf(x*.121f+.684f*z)+d*.087f;
        float vein=noise(x*.117f+11,z*3.72f),fine=noise(x*.346f,z*16.343f);
        float ray=smooth(.59f,.84f,.467f*vein+.533f*fine+.171f*d);
        float pore=smooth(.817f,.988f,g.dot)*smooth(.37f,.54f,g.ash);
        al*=max(.116f,1.17f+(.48f-vein)*.76f-.554f*ray-.39f*pore+d*.568f+r*.124f);
        float rings=fall(line(z*.164f+warp,.157f),.0132f);
        al*=1-.171f*rings;
        amount=.693f;
        n=norm(n+tr.vec(tag==PEEL?X:Z)*(.115f*(vein-.5f)+.093f*(fine-.5f)));
        if(tag==PEEL){
            float scorch=smooth(11.f,.011f,p.z+3.249f*d+2.71f*warp)+.443f*smooth(8.51f,12.63f,abs(p.x)+1.7f*d);
            al*=max(.031f,1.f-.846f*scorch);rough+=scorch*.127f;
            float flour=smooth(.42f,.743f,noise(.29f*u,.28f*v)+d*.746f)*smooth(24.f,5.f,p.z);
            al=mix(al,wheat.base,.33f*flour);
        }
    }else if(tag==CLAY||tag==GLAZED||tag==KYLIX||tag==LUCERNA||tag==GRIT){
        float k=fbm(.638f*u+.278f*d,.642f*v);
        float grooves=.48f*sinf(p.y*34.f+k*3.8f)+.23f*sinf(p.y*19.f+d)+.29f*sinf(58.f*p.y+1.24f*k);
        float speck=smooth(.381f,.479f,r+.29f*d);
        al*=max(.18f,.655f+.613f*k+.062f*grooves+.386f*d-.44f*speck);
        amount=tag==GLAZED?.115f:.373f;rough+=.126f*d+.021f*grooves;
        if(tag==KYLIX){
            float angle=atan2f(p.z,p.x);
            float burn=smooth(.546f,.819f,noise(1.941f*angle,1.28f*p.y)+.097f*k+.193f*d);
            float worn=smooth(4.096f,4.411f,p.y+.213f*d)*smooth(.341f,.714f,noise(angle*13.7f,p.y*2.471f)+.293f*r);
            float groove=fall(p.y-3.716f-.018f*sinf(6.77f*angle)+d*.061f,.029f);
            al*=mix(V(1.102f,.952f,.917f),V(.641f,.481f,.39f),.573f*burn);
            al=mix(al,V(.591,.329,.149)*(.894f+.536f*d),.783f*worn);
            al*=1-.204f*groove;
            rough+=.311f*worn+.107f*burn+.039f*groove;
            amount=.163f+.327f*worn+.061f*burn;
        }
        n=norm(n+tr.y*(grooves*.047f));
    }else if(tag==STUCCO||tag==FRESCO||tag==WALL||tag==MARBLE||tag==OVENBRICK||tag==FLOOR||tag==TUFF){
        float k=fbm(.157f*u+.213f*d,.161f*v);
        float wear=smooth(.427f,.682f,k+.391f*d+.143f*r);
        float pits=smooth(.763f,.946f,g.dot+g.ash*.174f);
        al*=.652f+.661f*k+.452f*d-.429f*pits;
        if(tag==FRESCO)al=mix(al,V(.523,.34,.213),wear*.224f);
        if(tag==OVENBRICK||tag==TUFF){al*=1-.681f*wear;amount=.942f;}
        else amount=.416f;
    }else if(tag==LINEN||tag==CORD){
        float stripe=.5f+.5f*sinf(62.6f*(u+.027f*d)),weft=.5f+.5f*sinf(58.f*(v+.047f*d));
        al*=.735f+.214f*(stripe+weft)+.527f*d+.153f*r;
        amount=.526f;rough+=.035f*r;
    }else if(tag==LOG||tag==CHARCOAL||tag==CINDER||tag==COALBED||tag==EMBER||tag==ASH){
        float k=fbm(.973f*u,.714f*v);
        amount=.865f;
        float fragment=smooth(.514f,.68f,k+.331f*d+.117f*r);
        al*=.621f+.541f*k+.483f*d;
        if(tag==CINDER||tag==COALBED||tag==LOG){
            float felt=smooth(.453f,.681f,k+.141f*r+.191f*d);
            float split=fall(k-.418f+.117f*d,.032f)*smooth(.17f,.719f,g.ash);
            al=mix(al,V(.143,.109,.083),.572f*fragment);
            emit*=.021f+1.489f*sq(1-felt)+1.064f*split;
            if(tag==LOG)emit*=.796f;
        }
    }else{
        al*=1+.291f*d+.098f*r;
        if(tag==FIG){
            float angle=atan2f(p.z,p.x);
            float streak=.571f*noise(9.73f*angle+.13f*sinf(3.71f*p.y),p.y*.713f)+.429f*g.ash;
            float shine=smooth(.314f,.722f,streak+.066f*d);
            float bloom=smooth(.581f,.782f,streak+.147f*r);
            al=mix(al,V(.169,.164,.027),smooth(3.384f,4.573f,p.y+.41f*streak)*.739f);
            al=al*(.78f+.391f*shine)+V(.023,.025,.029)*bloom;
            rough+=.19f*bloom;amount=.325f;
        }
        if(tag==CUTFIG||tag==SEED){amount=.371f;rough+=.147f*d;}
        if(tag==OLIVE){
            float vein=fbm(4.191f*u,4.871f*v);
            al*=.614f+.738f*vein-.514f*smooth(.651f,.835f,vein+.173f*r);
            rough+=.15f*d;
        }
        if(tag==OLIVE||tag==LEAF||tag==STEM)amount=.177f;
        if(tag==PLINTH){amount=.21f;al*=.898f+.18f*noise(.82f*u,.792f*v);}
    }
    V scratch=tr.vec({g.dx,.513f*g.dx-.473f*g.dy,g.dy});
    n=norm(n+scratch*amount);
    return {tone(al),n,min(.997f,max(.046f,rough)),metal,ao,emit};
}
}
