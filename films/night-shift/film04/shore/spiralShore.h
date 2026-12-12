#pragma once
#include "spiralDebris.h"
#include "spiralDew.h"
namespace shellwork {
struct Site{V p,n,t,b;float T,Vp,u,v;};
inline Site onTurn(const Mount&m,int id,float t,float v){
    Ring g(id,t);
    V p=g.point(v);
    V d=g.point(v+.002f)-g.point(v-.002f);
    V a=Ring(id,t+.002f).point(v)-Ring(id,max(0.f,t-.002f)).point(v);
    V n=un(cross(d,a)),tan=un(a);
    V across=d-tan*dot(d,tan);
    return {m.at(p),un(m.spin(n)),m.spin(tan),m.spin(un(across)),
        .004f/max(.000003f,len(a)*m.d),.004f/max(.000003f,len(across)*m.d),t,v};
}
inline void acorn(Stage&g,Site s,float radius,RNG&rng,int level){
    // Six plates around a chalky cone. Its eroded outer wall catches the sun,
    // while the deeply set paired opercular valves stay in shade.
    float stem=radius*rng(.574f,.93f),ph=rng(0,TAU),oblique=rng(.72f,.97f);
    V A=s.t*cosf(ph)+s.b*sinf(ph),B=un(cross(A,s.n))*oblique;
    V tip=s.p+s.n*stem+(A*rng(-.23f,.23f)+B*rng(-.25f,.15f))*radius;
    int n=level>2?24:12;
    V root[25],mid[25],lip[25],cleft[25],inside[25];
    M gap(rgb(45,34,24),MATTE,812,.73f,.42f);
    M plate(rgb(151,123,86),CORAL,271,.58f,.33f);
    M tooth(rgb(204,176,149),CORAL,714,.53f,.32f);
    M rim(rgb(241,224,187),CORAL,621,.36f,.33f);
    float shear=rng(-.13f,.13f);
    for(int k=0;k<=n;++k){
        float theta=TAU*k/n,mark=.5f+.5f*cosf(6*theta);
        V ray=(A*cosf(theta)+B*sinf(theta))*radius;
        float stone=.95f+.043f*cosf(6*theta+.117f)+.026f*cosf(11*theta+ph);
        float dz=.13f*sinf(theta*3+ph)+shear*sinf(theta);
        V f=tip+s.n*(stem*dz);
        root[k]=s.p+ray*(stone*1.17f)-s.n*(.28f*radius);
        mid[k]=mix(s.p,tip,.41f)+ray*(stone*(.866f+.074f*mark));
        lip[k]=f+ray*(stone*.572f);
        cleft[k]=f+ray*(.348f+.031f*mark)-s.n*(stem*.036f);
        inside[k]=f+ray*.319f-s.n*(stem*.447f);
        if(k){
            float rock=rng(.70f,1.18f);
            M m=plate;m.c*=rock;
            M h=tooth;h.c*=rock;
            if(k%(n/6)==0){m.c*=.54f;h.c*=.64f;}
            g.quad(root[k-1],mid[k-1],mid[k],root[k],m);
            g.quad(mid[k-1],lip[k-1],lip[k],mid[k],h);
            g.quad(lip[k-1],cleft[k-1],cleft[k],lip[k],rim);
            g.quad(cleft[k-1],inside[k-1],inside[k],cleft[k],gap);
            g.tri(tip-s.n*stem*.45f,inside[k],inside[k-1],gap);
        }
    }
    if(level>=3){
        M valve(rgb(136,97,68),CORAL,244,.54f,.27f);
        V c=tip-s.n*(.189f*stem);
        for(float side:{-1.f,1.f}){
            V d=B*(side*radius);
            g.tri(c+A*(.34f*radius)+d*.054f,c-A*(.34f*radius)+d*.051f,c+d*.315f+s.n*stem*.093f,valve);
        }
    }
}
inline void colony(Stage&g,const Mount&m,int id,int level,float t0,float v0,float r0,int count,int seed){
    RNG rng(seed);
    for(int k=0;k<count;++k){
        float a=k*2.39996f+rng(-.29f,.29f),r=k?r0*(1.37f+.353f*k):0;
        float t=t0+cosf(a)*r*2.44f,v=v0+sinf(a)*r*3.54f;
        Site s=onTurn(m,id,t,v);
        float size=m.d*r0*(k?rng(.34f,.69f):1.f);
        acorn(g,s,size,rng,level);
    }
    for(int k=0;k<14;++k){
        float a=rng(0,TAU),r=r0*rng(.71f,3.76f);
        Site s=onTurn(m,id,t0+cosf(a)*r*2.43f,v0+sinf(a)*r*3.42f);
        fragment(g,s.p,s.n,m.d*r0*rng(.067f,.34f),rng(.7f,1.87f),rng,level,true);
    }
}
inline void hitchhikers(Stage&g,const Mount&m,int id,int level){
    if(id==2){
        colony(g,m,id,level,.616f,.27f,.024f,4,672);
        colony(g,m,id,level,3.896f,.606f,.019f,2,621);
        colony(g,m,id,level,2.722f,-.58f,.015f,3,953);
    }else if(id==3){
        colony(g,m,id,level,4.954f,-.42f,.021f,5,771);
        colony(g,m,id,level,1.122f,-.612f,.027f,3,1357);
        colony(g,m,id,level,1.388f,-.762f,.012f,2,4431);
        colony(g,m,id,level,1.849f,.624f,.017f,4,4432);
    }else if(id==4){
        colony(g,m,id,level,.739f,.385f,.034f,6,9962);
        colony(g,m,id,level,.474f,.175f,.019f,2,9967);
        colony(g,m,id,level,4.36f,.251f,.024f,5,5103);
        colony(g,m,id,level,4.58f,.368f,.012f,3,4435);
        colony(g,m,id,level,1.973f,.173f,.018f,2,663);
        colony(g,m,id,level,6.53f,.362f,.013f,4,292);
    }
}
// A pinned bead refracts the hue of the surface it rests on. A small asymmetry
// in its base makes an irregular caustic rim, most apparent in the reveal shot.
inline void dew(Stage&g,Site s,float r,float drag,float density,float wet,int level,V c,int id){
    M m=dropletInk(c,s.n,wet);
    V U=s.t*r,VV=s.b*(r*drag);
    V n=s.n*r;
    int n0=level>2?10:7;
    if(r<.020f||level<2){
        g.oval(s.p-n*.175f,U,VV,n*(.762f+.24f*density),m,n0,level>2?6:4);
        return;
    }
    m.paint=refract;m.seed=id;
    int ringN=r>.039f?16:11,latN=7;
    float height=.731f+.162f*density;
    Row a,b;
    for(int j=0;j<=latN;++j){
        float theta=mix(-.19f,1.57042f,j/float(latN));
        float w=cosf(theta),z=sinf(theta);
        b.resize(ringN+1);
        for(int i=0;i<=ringN;++i){
            float angle=TAU*i/ringN;
            float x=w*cosf(angle),y=w*sinf(angle);
            float warp=1+.142f*y+.042f*cosf(3*angle)*w;
            V p=s.p+U*(x*warp)+VV*(y-.058f*z)-n*(.138f-z*height);
            V normal=un(s.n*(z/height)+s.t*(x/warp)+s.b*(y/drag));
            b[i]={p,normal,s.u+x*(.707f*r*s.T),s.v+y*(.707f*r*drag*s.Vp)};
        }
        if(j)connect(g,a,b,m);
        swap(a,b);
    }
}
inline void droplets(Stage&g,const Mount&m,int id,int level,float wet,float seconds){
    if(level<1||wet<.06f)return;
    RNG rng(34382+710*id);
    int count=id==1?136:id==5?124:23;
    float amount=id==1?ss(.195f,.94f,wet):id==5?ss(.09f,.83f,wet):.22f;
    for(int i=0;i<count;++i){
        float u=rng(),v=rng(-1.15f,1.086f),t=.024f+q4(u)*6.61f;
        if(i%3==1)t=rng(.49f,5.84f);
        // After the little surge one runnel finds its way across the cinnamon stripe.
        float after=id==1?ss(69.42f,75.15f,seconds):0.f;
        if(i%19==3){t=.343f+.083f*(i/19);v=.61f-.09f*(i/19)-.347f*after;}
        float size=(.0021f+.011f*q4(rng()))*(id==5?.83f:1.f);
        float ad=ss(0,.17f,amount-rng(-.18f,.78f));
        float drag=rng(.84f,1.49f),op=rng(.27f,.92f);
        if(i%19==3)size*=1.37f;
        if(id==1&&i<21){
            float a=1.871f*i;
            t=.493f+(.33f+.031f*i)*sinf(a*.713f);
            v=.352f+.457f*cosf(a)+.061f*sinf(.137f*i)-.107f*after;
            t=max(.015f,t);
            if(i%5==1)size=.0095f+.0081f*op;
        }
        if(id==1&&i>=21&&i<50){
            // Several small trapped beads, a larger one working its way over the belt.
            float a=i*2.39996f;
            t=4.578f+.705f*sinf(a*.89f)+.041f*sinf(3.7f*a);
            v=.537f+.599f*cosf(a)+.011f*(i%4);
            size=.0027f+.007f*sq(op);
            if(i==21||i==31||i==39||i==44)size=.0112f+.0059f*op;
            if(i==21){
                float slip=.181f*ss(71.88f,72.81f,seconds)+.273f*ss(73.37f,74.06f,seconds)+.215f*ss(74.29f,74.71f,seconds);
                t=4.493f+.068f*slip+.007f*sinf(11.3f*slip);
                v=.841f-slip;
                drag=1.17f+.15f*sinf(slip*17.27f);
                size=.0203f;
            }
            if(i==31)t+=.078f;
            if(i==39)t-=.04f;
            ad=ss(.02f,.81f,amount);
        }
        if(id==5&&i<18){
            t=3.088f+.981f*sinf(2.2f*i)+.191f*cosf(.7f*i);
            v=.461f+.64f*cosf(2.495f*i);
            if(i==4||i==9||i==15)size=.0097f+.001f*i/16.f;
        }
        if(ad<.03f||size*m.d*ad<.004f||(level==1&&size<.006f))continue;
        Site q=onTurn(m,id,t,v);
        M shell(V(.34f),SHELL,id,.33f,wet);
        shell.b=m.d;
        Texel ink{q.p,q.n,un(g.cam.p-q.p),shell.c,t,v,.002f,seconds,shell};
        paintShell(ink);
        dew(g,q,m.d*size*ad,drag,op,wet,level,ink.c,id);
    }
}
inline void deposit(Stage&g,const Mount&m,int id,int level,float wet,float seconds){
    if(level<1)return;
    hitchhikers(g,m,id,level);
    droplets(g,m,id,level,wet,seconds);
    if(level<2)return;
    RNG rng(8387+143*id);
    int amount=id==5?145:id==1?151:186;
    for(int k=0;k<amount;++k){
        float r=mix(.0028f,.0161f,q4(rng())),v=rng(-1.18f,1.19f),t=rng(.031f,6.47f);
        if(k%3==0){v=rng(-2.73f,-.43f);t=mix(.005f,.19f,sq(rng()));}
        else if(k%5==2){v=rng(.82f,1.23f);}
        Site s=onTurn(m,id,t,v);
        float ratio=rng(.7f,1.78f);
        fragment(g,s.p,s.n,r,ratio,rng,level,false);
    }
    // Places where a few quartz grains have stuck to the margin as a clump.
    for(int k=0;k<(id==5?8:13);++k){
        float shift=rng(-.118f,.14f);
        float t=k%3==2?rng(.15f,5.8f):rng(.012f,.115f);
        float v=k%3==2?rng(-.68f,.61f):(-1.47f+.41f*sinf(.84f*k)+shift);
        int n=5+rng.i(15);
        for(int j=0;j<n;++j){
            float x=max(.001f,t+rng(-.013f,.013f)),y=v+rng(-.051f,.051f);
            Site s=onTurn(m,id,x,y);
            fragment(g,s.p,s.n,rng(.0032f,.013f),rng(.71f,1.66f),rng,level,k%5==0);
        }
    }
}
}
