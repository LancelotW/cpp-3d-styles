#pragma once
#include "portrait.h"

namespace staff {
struct Cap {
    const Head& h;
    bool harbour=true;
    bool captain=false;
    int seed=9;
    V pt(float x,float y,float z)const{return h.place({x,y,z});}
    float g()const{return h.p.scale;}
    // A clipped, swept-back edge over the ears. The little islands of
    // grey remain in the shade of the crown when the head inclines.
    void temples()const{
        auto& k=h.k;auto& q=h.q;
        M base=harbour?M(69,57,48,HAIR):h.p.hair;
        M salt=harbour?M(183,162,134,HAIR):h.p.hair*1.61f;
        auto growth=[&](float a){
            float t=abs(a);
            return .067f-.045f*sstep(.78f,1.12f,t)-.051f*bell(t,1.129f,.114f)
                   -.089f*sstep(1.32f,2.06f,t)+.0042f*sinf(12*a)+.0021f*cosf(8*a);
        };
        auto lock=[&](float u,float v,float margin){
            float a=lerp(.74f,tau-.74f,u);if(a>pi)a-=tau;
            float y=lerp(growth(a),.106f,v);
            return h.shell(a,y,margin+.0038f+.003f*sinf(pi*v)+.00073f*sinf(36*a+v*5));
        };
        k.field(k.n(11,18,28,67),k.n(3,4,6,13),[&](float u,float v){return lock(u,v,0.f);},
                [&](float u,float v,int i,int j){
                    float silver=speck(i,j/4,seed)*(.16f+.44f*bell(abs(u-.5f),.398f,.077f));
                    return dye(base,salt,silver);
                },.21f);
        if(k.level<2)return;
        Roller t(4157+seed);int n=k.n(0,0,22,215);
        for(int j=0;j<n;j++){
            float u=j%2?t(.040f,.258f):t(.741f,.965f);
            float v=t(.20f,1.f),delta=(u<.5f?1:-1)*t(.021f,.083f);
            float end=max(-.04f,v-t(.20f,.72f));
            V a=lock(u,v,.001f),b=lock(u+delta*.24f,v*.92f,.0036f);
            V c=lock(u+delta*.78f,lerp(v,end,.79f),.0024f),d=lock(u+delta,end,t(.0002f,.0022f));
            k.braid(a,b,c,d,t(.00047f,.0014f)*g(),.00021f*g(),dye(base,salt,sq(t(.15f,1))),k.n(0,0,3,5));
        }
        for(float s:{-1.f,1.f}){
            auto flank=[&](float u){return h.shell(s*(1.025f+.158f*u+.028f*sinf(pi*u)),.051f-.085f*u,.0036f);};
            k.tube({{flank(0),.008f*g(),.006f*g()},{flank(.34f),.011f*g(),.0074f*g()},
                    {flank(.61f),.010f*g(),.006f*g()},{flank(.90f),.0044f*g(),.0039f*g()},
                    {flank(1),.00041f*g()}},q.z,base,10,2,.031f,.12f);
            for(int j=0;j<k.n(0,0,4,21);j++){
                V a=flank(.12f)+q.z*t(-.011f,.008f)*g()+q.x*(s*.004f*g());
                V b=flank(.94f)+q.z*t(-.002f,.002f)*g()+q.x*(s*.004f*g());
                k.braid(a,flank(.40f)+q.x*(.008f*s*g())+q.z*t(-.011f,.011f)*g(),flank(.69f)+q.x*(s*.007f*g()),b,
                        t(.00042f,.0011f)*g(),.00018f*g(),dye(base,salt,t(.12f,.96f)),6);
            }
        }
    }
    void peak()const{
        auto& k=h.k;
        M bill=harbour?M(25,47,57,LEATHER):M(27,36,42,LACQUER);
        auto brim=[&](float u,float v,float lift){
            float a=(u*2-1)*1.31f,s=sinf(a),c=cosf(a);
            float width=.121f+.0157f*v;
            float length=.111f+(.077f+.0061f*c)*v;
            float bow=.016f*c*c-.009f+.0026f*s;
            float x=width*s,y=.071f+bow-(.0083f+.0041f*c)*v-.0019f*sinf(pi*v)+lift;
            return pt(x,y,c*length+.0018f);
        };
        k.plane(k.n(7,12,20,40),k.n(2,3,4,8),[&](float u,float v){return brim(u,v,0);},bill,.047f);
        k.plane(k.n(7,12,20,40),k.n(2,3,4,7),[&](float u,float v){return brim(u,v,-.0052f);},bill*.62f,.047f);
        k.plane(k.n(7,12,20,40),1,[&](float u,float v){return brim(u,1,-.0053f*v);},bill*1.13f,.052f);
        k.seam([&](float u){return brim(u,.987f,-.00035f);},k.n(9,14,24,43),g()*.00142f,harbour?M(79,58,44,LEATHER):gild);
        if(k.level>=2)k.seam([&](float u){return brim(u,.913f,.00025f);},k.n(0,0,48,110),.00053f*g(),M(135,111,76,SILK),true);
    }
    void badge()const{
        auto& k=h.k;auto& q=h.q;
        float top=harbour?.139f:.146f;
        V a=pt(0,top,harbour?.169f:.156f),x=q.x*g(),y=q.y*g(),z=q.z*g();
        auto at=[&](float r,float t,float d){return a+x*r+y*t+z*d;};
        if(!harbour){
            // Coin backing and a pierced lyre stamping.
            k.marble(a,V(.028f,.031f,.006f)*g(),q.x,q.y,cord,18,10);
            k.marble(a+z*.003f,V(.022f,.025f,.004f)*g(),q.x,q.y,navy,17,9);
            for(float i:{-1.f,1.f}){
                k.braid(at(.015f*i,.013f,.007f),at(.022f*i,-.007f,.008f),
                    at(.009f*i,-.016f,.008f),at(0,-.012f,.008f),.0024f*g(),.0019f*g(),gild,7);
                line(at(.004f*i,.008f,.008f),at(.004f*i,-.012f,.008f),.001f*g(),gild);
            }
            line(at(-.016f,.009f,.008f),at(.016f,.009f,.008f),.0021f*g(),brass);
            line(at(-.010f,-.016f,.008f),at(.010f,-.016f,.008f),.0028f*g(),brass);
            return;
        }
        k.marble(a,V(.031f,.0305f,.0051f)*g(),q.x,q.y,M(38,64,71,WOOL),20,10);
        k.ring(a+z*.004f,x*.028f,y*.028f,.00175f*g(),cord,k.n(10,15,21,37),k.level==3?5:0);
        for(float i:{-1.f,1.f}){
            k.braid(at(0,-.016f,.007f),at(.009f*i,-.014f,.008f),at(.017f*i,-.009f,.007f),
                    at(.018f*i,-.004f,.008f),.0023f*g(),.0017f*g(),gild,k.n(3,4,6,10));
            tri(at(.012f*i,-.005f,.007f),at(.0204f*i,.001f,.007f),at(.021f*i,-.009f,.007f),gild);
        }
        k.ring(at(0,.0148f,.007f),x*.0045f,y*.0045f,.00154f*g(),gild,k.n(6,8,12,18));
        line(at(0,.0103f,.007f),at(0,-.017f,.007f),.0021f*g(),gild);
        line(at(-.0102f,.0051f,.008f),at(.0102f,.0051f,.008f),.0019f*g(),gild);
        if(k.level==3){
            for(int j=0;j<37;j++){
                float t=tau*j/37.f;
                line(at(.0266f*cosf(t),.0266f*sinf(t),.0054f),
                     at(.0291f*cosf(t+.042f),.0291f*sinf(t+.042f),.0051f),.00043f,M(142,89,38,SILK));
            }
        }
    }
    void crown()const{
        auto& k=h.k;
        auto& q=h.q;
        M white=harbour?snow:captain?cream:M(26,62,79,WOOL);
        M band=harbour?M(178,40,29,WOOL):captain?M(28,60,74,WOOL):M(177,52,36,WOOL);
        // The cloth overhang is first flared, pressed down at the sides,
        // then stitched to the wire ring. A thumb-sized dent in the
        // starboard edge breaks the symmetry as the crown turns.
        static constexpr V panels[]={
          {.120f,.071f,.112f},{.132f,.078f,.128f},{.140f,.098f,.138f},
          {.151f,.118f,.148f},{.155f,.137f,.152f},{.153f,.146f,.151f},
          {.149f,.151f,.148f},{.125f,.156f,.121f},{.093f,.161f,.089f},
          {.047f,.164f,.046f},{.0003f,.165f,.0004f}
        };
        auto cap=[&](float u,float v,float margin=0.f){
            float a=tau*u,s=sinf(a),c=cosf(a);V p=through(panels,int(sizeof(panels)/sizeof(*panels)),v);
            float high=sstep(.07f,.50f,v),dimple=bell(s,.72f,.24f)*bell(c,.62f,.47f)*bell(v,.45f,.16f);
            float bend=.00092f*sinf(13*a+v*2)+.0018f*cosf(7*a-1.67f*v);
            float R=margin+(bend-.0041f*dimple)*sstep(.98f,.45f,v);
            float angle=c*.021f*high+.009f*high*s-.0021f*dimple;
            angle+=(.0126f+.007f*c)*(1-sstep(.07f,.54f,v));
            R-=.0064f*(1-sstep(.10f,.42f,v));
            if(!harbour){angle=.009f*c+.018f*high+.004f*s;R-=.0083f*high;}
            return pt((p.x+R)*s-.0056f*high,p.y+angle+.0023f*cosf(3*a+3.1f*v)*(1-v),
                      (p.z+R)*c+.009f*high);
        };
        k.field(k.n(12,18,29,59),k.n(6,8,10,21),[&](float u,float v){return cap(u,v);},
            [&](float u,float v,int i,int j){return white*(.98f+.03f*speck(i,j,91)+.013f*sinf(7*tau*u+v*2));},.106f,true);
        auto ribbon=[&](float u,float v,float margin=0.f){
            float a=tau*u,s=sinf(a),c=cosf(a);
            float y=.051f+.019f*c+.0039f*s+.034f*v;
            return pt((.133f+.0125f*v+margin)*s,y,(.129f+.0151f*v+margin)*c);
        };
        k.plane(k.n(12,20,32,62),k.n(2,3,5,7),[&](float u,float v){return ribbon(u,v);},band,.056f,true,.045f);
        for(float j:{.022f,.962f}){
            k.seam([&](float u){return ribbon(u,j,.0016f);},k.n(15,20,32,68),.00166f*g(),harbour?cream:cord);
        }
        k.seam([&](float u){return cap(u,.518f,.00094f);},k.n(14,23,47,87),.00192f*g(),harbour?M(227,212,176,LINEN):cord);
        if(k.level>=2)for(int j=0;j<6;j++){
            k.seam([&](float v){return cap((j+.5f)/6.f,.16f+v*.343f,.00053f);},k.face(17,8),
                   .00061f*g(),white*.76f);
            if(k.level==3)k.seam([&](float v){return cap((j+.513f)/6.f,.16f+v*.343f,.00068f);},
                                 23,.00046f*g(),white*1.03f,true);
        }
        // The braided chin strap is stowed above the peak.
        auto strap=[&](float u,float margin=0.f){
            float a=lerp(-1.24f,1.24f,u);
            float v=.47f-.24f*sinf(pi*u);
            return ribbon(a/tau,v,.005f+margin)-q.y*(.0017f*sinf(pi*u));
        };
        int count=k.n(8,12,22,39);
        k.seam([&](float u){return strap(u);},count,.0048f*g(),cord*.78f);
        k.seam([&](float u){return strap(u,.001f)+q.y*.0015f*g();},count,.0029f*g(),gild);
        if(k.level==3)for(int i=0;i<49;i++){
            float u=(i+.4f)/49.f;
            line(strap(u,.0049f)-q.y*.0026f,strap(u+.0097f,.0046f)+q.y*.002f,.00054f,cord*.74f);
        }
        for(int j:{0,1}){
            V p=strap(float(j),.0025f);
            k.marble(p,V(.0078f,.0082f,.0053f)*g(),q.z,q.y,brass,13,9);
        }
        peak();badge();
    }
    void draw()const{temples();crown();}
};
} // namespace staff
