#pragma once
#include "bill.h"
namespace thief {
// The sloping crown of a little shorebird. The loral feathers gather to a
// point at the commissure. Below that, the pale chin creeps along the bill.
inline float hairline(float a){
    float c=cosf(a);
    return 3.179f+.566f*gaussian(c*2.29f)-.176f*ss(-.045f,-.91f,c)
             +.023f*sinf(11*a)+.016f*sinf(23*a+.4f);
}
inline V skullSurface(float x,float a){
    float c=cosf(a),w=sinf(a),q=hairline(a);
    float t=sat((x-q)/1.781f);
    float run=(1.f-sq(1-t))*.82f+.18f*sinf(.5f*PI*t);
    float ca=cosf(a),chin=ss(.261f,-.478f,ca);
    float width=(.374f+1.092f*run)*(.994f+.061f*chin);
    float rise=(.491f+1.073f*run)*(.893f+.189f*ss(-.33f,.41f,ca));
    float neck=ss(4.714f,6.524f,x);
    float bottom=ss(.71f,-.63f,c);
    float y=rise*c+.041f+.172f*run+neck*(-.172f-.415f*bottom)+.046f*ss(3.3f,4.5f,x);
    float z=width*w*(1-.072f*neck);
    return {x,y,z};
}
inline PN faceAt(const Axes&b,float x,float a){
    V p=skullSurface(x,a);
    V u=skullSurface(x+.003f,a)-skullSurface(x-.003f,a);
    V v=skullSurface(x,a+.002f)-skullSurface(x,a-.002f);
    V n=un(cross(v,u));
    return {b.at(p),un(n.x*b.x+n.y*b.y+n.z*b.z),x,a};
}
inline V pigment(float x,float a){
    float u=x*1.94f,v=a*9.51f;
    float k=noise(u,v,7116),d=noise(x*11.2f,a*26.4f,3627);
    float c=cosf(a)+.054f*(k-.53f)+.043f*(d-.42f);
    float e=x-4.21f;
    float lower=.034f-.112f*e+.032f*sinf(e*4.04f);
    float upper=.524f+.123f*e-.04f*sq(e);
    V slate=mix(rgb(68,54,45),rgb(109,93,69),sat(.31f*k+.62f*d));
    V buff=mix(rgb(155,119,70),rgb(216,183,121),.32f*k+.61f*d);
    V milk=mix(rgb(193,169,137),rgb(247,243,222),sat(.269f+.383f*k+.32f*d));
    V black=mix(rgb(20,20,19),rgb(55,51,48),.48f*k+.45f*d);
    V mantle=mix(slate,buff,.39f*ss(.671f,.916f,c));
    float streak=ss(upper-.013f,upper+.053f,c)*ss(upper+.24f,upper+.109f,c);
    mantle=mix(mantle,mix(buff,milk,.33f),streak*(1-.41f*ss(4.64f,5.41f,x)));
    V below=mix(milk,buff,ss(lower-.219f,lower+.016f,c)*.631f+.119f);
    V mask=mix(black,slate,ss(4.584f,5.861f,x)*.81f);
    V cheek=mix(below,mask,ss(lower-.041f,lower+.053f,c));
    return mix(cheek,mantle,ss(upper-.04f,upper+.05f,c));
}
inline void down(Texel&t){
    float x=t.u,a=t.v,fine=ss(.026f,.0033f,t.pixel);
    float move=noise(x*3.14f,a*7.17f,927);
    float v=a+.056f*x+.083f*move;
    float barb=noise(x*8.07f,v*297.f,817);
    float bar=noise(x*5.11f,v*116.36f,412);
    float feather=noise(x*3.73f,a*26.1f,417);
    float ruffle=noise(x*1.38f,v*69.f,319);
    float grain=noise(x*128.27f,v*317.f,53);
    float tone=.723f+.31f*feather+.233f*bar+.209f*(ruffle-.51f)+.57f*fine*(barb-.50f)+.19f*fine*(grain-.5f);
    float white=ss(.86f,.99f,barb)*.22f*ss(.8f,.43f,grain)*fine;
    t.c=pigment(x,a)*tone*t.m.a;
    t.c=mix(t.c,rgb(237,223,195),white);
    t.m.e+=t.c*(.061f+.031f*bar);
    V u=ortho(t.n),v0=cross(t.n,u);
    t.n=un(t.n+u*(.189f*(bar-.45f)+.071f*(barb-.51f))+v0*(.169f*(feather-.52f)+.09f*fine*(grain-.484f)));
    t.m.rough=.638f+.174f*barb;
}
inline void plumage(Stage&g,const Strike& pose){
    auto& b=pose.skull;
    M mantle(rgb(122,96,62),MATTE,8031,.681f,.03f,down);
    mantle.a=.839f;
    constexpr int steps=108;
    PN p[steps+1],q[steps+1];
    for(int i=0;i<=65;i++){
        float u=float(i)/65;
        for(int k=0;k<=steps;k++){
            float a=TAU*k/steps;
            float x=mix(hairline(a),7.37f,u*(.467f+.533f*u));
            q[k]=faceAt(b,x,a);
            if(i&&k){
                g.facet(p[k-1],q[k-1],q[k],mantle);
                g.facet(p[k-1],q[k],p[k],mantle);
            }
            if(i==0&&k){
                V anchor=b.at(3.87f,-.072f,0);
                g.facet({anchor,un(q[k].n+q[k-1].n),3.68f,a},q[k-1],q[k],mantle);
            }
        }
        std::copy(q,q+steps+1,p);
    }
    // Shingled vanes follow the skull, with two unequal margins, a bent
    // rachis and a scattering of longer individual barbs on the silhouette.
    for(int i=0;i<4169;i++){
        RNG rnd(key(i,194,9311));
        float a=rnd(-.61f,3.681f);
        float x=hairline(a)+2.317f*sq(rnd())-.021f;
        auto f=faceAt(b,x,a);
        if(!g.visible(f.p,.79f))continue;
        float run=ss(3.336f,4.818f,x);
        float reach=rnd(.131f,.362f)*(.623f+.52f*run);
        float deflect=rnd(-.059f,.039f)+.044f*sinf(a*2.f)+.019f*cosf(x*4.319f);
        float rise=rnd(.004f,.074f);
        float wide=rnd(.009f,.046f)*(.58f+.59f*run);
        float wiggle=rnd(-.031f,.035f);
        float ragged=rnd(.638f,1.213f);
        bool fringe=x<hairline(a)+.041f;
        if(fringe){reach*=rnd(-.67f,.81f);deflect*=.614f;rise*=.832f;}
        auto pt=[&](float u,float lam){
            float y=x+u*reach;
            float c=a+u*deflect+wiggle*u*(1.f-u);
            float w=wide*(.349f+.694f*sinf(u*PI))*(1-u*u*u);
            auto node=faceAt(b,max(y,hairline(c)),c);
            V side=un(cross(node.n,b.x));
            node.p+=node.n*(rise*u*(1.31f-.31f*u)+.0141f*sin(PI*u)-.012f);
            node.p+=b.x*min(0.f,y-hairline(c));
            node.p+=side*(w*lam*(lam<0?1.f:ragged));
            node.n=un(node.n+side*(.228f*lam)-b.x*(rise*1.36f));
            node.v+=lam*w*.67f;
            return node;
        };
        PN a0=pt(0,-1),a1=pt(0,1);
        M material=mantle;
        material.a=rnd(.679f,1.394f);
        for(int n=1;n<=3;n++){
            float t=float(n)/3;
            PN c0=pt(t,-1),c1=pt(t,1);
            g.facet(a0,a1,c0,material);
            if(n<3)g.facet(a1,c1,c0,material);
            a0=c0;a1=c1;
        }
        if(rnd.test(.381f)||fringe){
            V ash=pigment(x,a)*rnd(.63f,1.27f);
            float size=rnd(.0018f,.0057f);
            int count=fringe?5:2;
            for(int h=0;h<count;h++){
                float w=rnd(-1.f,1.f);
                auto p0=pt(.28f,w),p1=pt(.729f,w),p2=pt(.993f,w);
                V tail=un(p2.p-p1.p);
                V end=p2.p+tail*rnd(.011f,.068f)+p2.n*rnd(-.002f,.019f);
                M hair(ash,MATTE,i,.74f);
                hair.e=ash*.109f;
                g.wire(p0.p,p1.p,size,hair);
                g.wire(p1.p,end,size*.65f,hair);
            }
        }
    }
}
inline void iris(Texel&t){
    float r=t.u,v=t.v;
    float hair=noise(42.77f*v,r*1.66f,951);
    float ray=noise(v*116.71f+r*.34f,r*12.7f,61);
    float rings=noise(v*3.19f,r*78.9f,117);
    float ink=.46f*hair+.413f*ray+.197f*rings;
    V brown=mix(rgb(52,31,15),rgb(182,115,36),sat(.09f+ink)*ss(.72f,-.83f,sinf(v)));
    V depth=rgb(7,5,5)*(.909f+.352f*ray);
    float pupil=.497f+.011f*sinf(9*v)+.014f*hair;
    V col=mix(depth,brown,ss(pupil-.024f,pupil+.012f,r));
    col=mix(col,rgb(20,16,11),ss(.637f+.041f*hair,.758f,r));
    if(r>.755f){
        float skin=ss(.759f,.821f,r)*ss(1.084f,.934f,r);
        float q=noise(r*8.71f,v*31.1f,882);
        col=mix(col,mix(rgb(56,29,16),rgb(221,145,59),sat(.69f*ink+.384f*q)),skin);
        col*=.89f+.26f*q;
        t.m.k=MATTE;t.m.rough=.47f;t.m.wet=.17f;
    }else{
        float close=pulse(t.s,6.255f,6.309f,6.336f,6.419f);
        float lid=ss(.08f,-.04f,r*cosf(v)+.922f-1.48f*close);
        col=mix(col,rgb(125,122,98),lid*.473f);
        V n=un(t.n),mirror=n*(2*dot(n,t.view))-t.view;
        float strip=ss(.112f,.016f,abs(mirror.y-.011f));
        float sky=ss(.012f,.172f,mirror.y);
        float surf=ss(.181f,.027f,abs(mirror.y+.011f));
        float cap=gaussian((mirror.x-.382f)*13.6f)*gaussian((mirror.y+.217f)*29.f);
        t.m.e+=V(.099f,.166f,.189f)*(.208f*sky+.124f*surf)+V(.273f,.389f,.456f)*(.201f*strip);
        t.m.e+=V(.009f,.046f,.123f)*cap;
        t.m.e+=V(.61f,.726f,.773f)*gaussian((r*cosf(v)+.064f)*17.9f)*gaussian((r*sinf(v)-.385f)*21.f);
    }
    t.c=col;
}
inline void eye(Stage&g,const Strike&pose){
    auto& b=pose.skull;
    PN base=faceAt(b,4.329f,1.299f);
    if(!g.visible(base.p,.68f))return;
    V n=base.n;
    V x=un(b.x-n*dot(b.x,n));
    V y=un(cross(n,x));
    auto point=[&](float r,float a){
        float X=cosf(a)*r,Y=sinf(a)*r;
        float sclera=ss(.77f,1.f,r);
        float w=.412f*(.957f+.21f*sq(X)*sclera);
        float h=.392f*(1.f-.178f*sq(X)*sclera);
        float z=.177f-.152f*r*r+.061f*gaussian((r-.865f)/.067f)
                -.055f*ss(.713f,.79f,r)+.014f*sinf(39*a)*sclera*(.59f+.35f*sinf(117*a));
        return base.p+x*(w*X)+y*(h*Y+.021f*X)+n*z;
    };
    M glass(rgb(17,11,7),EYE,148,.119f,.72f,iris);
    constexpr int sides=100;
    PN prev[sides+1],row[sides+1];
    for(int j=0;j<=38;j++){
        float r=mix(.00001f,1.147f,j/38.f);
        for(int i=0;i<=sides;i++){
            float a=TAU*i/sides;
            V along=point(r+.0014f,a)-point(r-.0014f,a);
            V across=point(r,a+.008f)-point(r,a-.008f);
            V direction=j?un(cross(along,across)):n;
            row[i]={point(r,a),direction,r,a};
            if(i&&j){
                g.facet(prev[i-1],row[i-1],row[i],glass);
                g.facet(prev[i-1],row[i],prev[i],glass);
            }
        }
        std::copy(row,row+sides+1,prev);
    }
    for(int i=0;i<87;i++){
        RNG r(key(i,6317,217));
        float a=r(.118f,3.062f);
        V a0=point(.904f,a),a1=point(.879f,a)+n*r(.008f,.057f);
        V b=a1+un(a1-a0)*r(.008f,.054f)+y*r(.004f,.011f);
        M dark(rgb(33,27,23),MATTE);
        g.wire(a0,a1,.0041f,dark);g.wire(a1,b,.0021f,dark);
    }
}
inline void mouth(Stage&g,const Strike&b){
    // A triangular root of soft tissue is exposed only in the wider gape.
    if(b.gap<.04f)return;
    M m(rgb(103,44,29),MATTE,9404,.331f,.26f);
    for(int k=0;k<21;k++){
        float a=mix(2.893f,3.891f,k/21.f),d=mix(2.893f,3.891f,(k+1.f)/21);
        auto pt=[&](float u,int j){
            return b.jaw[j].at(u,section(u).g+(j?-.013f:.005f),.023f+.433f*ss(2.89f,3.796f,u));
        };
        g.quad(pt(a,0),pt(a,1),pt(d,1),pt(d,0),m);
    }
}
}
