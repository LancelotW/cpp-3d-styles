#pragma once
#include "api.h"
#include "cloud/axis.h"

namespace capua {
inline V stucco(int i){
    static const V s[]={rgb(228,209,168),rgb(201,164,107),rgb(224,195,144),rgb(184,129,76),
        rgb(162,68,43),rgb(222,210,174),rgb(196,107,65),rgb(198,184,151),rgb(204,158,86),
        rgb(216,179,137),rgb(221,195,152),rgb(233,218,186),rgb(208,195,174),rgb(195,174,144)};
    return s[U(i)%std::size(s)];
}
inline V slip(int i){
    static const V s[]={rgb(181,90,52),rgb(158,74,42),rgb(212,118,71),rgb(196,106,56),rgb(169,79,47),
        rgb(144,78,51),rgb(178,101,68),rgb(169,83,52),rgb(191,124,83),rgb(162,94,68)};
    return s[U(i)%std::size(s)];
}
inline V timber(int i){
    static const V s[]={rgb(99,66,41),rgb(97,61,39),rgb(123,84,53),rgb(92,51,27),rgb(117,76,38),rgb(83,53,32)};
    return s[U(i)%std::size(s)];
}
inline V leaf(int i){
    static const V s[]={rgb(92,102,48),rgb(84,98,53),rgb(85,108,57),rgb(120,115,66),rgb(70,86,52),rgb(83,108,63)};
    return s[U(i)%std::size(s)];
}
inline const V lime=rgb(229,209,169),ochre=rgb(188,112,36),red=rgb(156,54,34),soot=rgb(46,34,28);
inline const V cream=rgb(212,182,127),chert=rgb(137,111,80),seashale=rgb(123,97,77);
inline const V dust=rgb(181,149,112),green=rgb(53,86,71),skyblue=rgb(39,96,112);
inline float distance101(V p,V q){V d=p-q;return sqrtf(d.x*d.x+d.z*d.z);}
inline float grade(float x,float z){
    float slope=max(0.f,z-21)*.097f;
    float hill=ss(32,114,z)*(.19f*sinf(x*.08f)+.81f*sinf(z*.073f+.91f)+1.32f*sinf(x*.055f+z*.046f));
    float frost=ss(86.f,271.f,abs(x))*(2.73f*sinf(x*.037f-z*.014f)+3.9f*noise(x*.0153f,z*.0213f,51));
    return 8.392f+slope+hill+frost;
}
inline float gale(const Stage&g){
    if(g.shot==COAST)return .76f+.24f*sinf(g.s*1.216f);
    if(g.shot==TERRACE)return .78f+.33f*sinf(g.s*1.36f)+.78f*gaussian((g.s-25.71f)*4.8f);
    if(g.shot==TREE)return .81f+.45f*sinf(g.s)+1.41f*gaussian((g.s-48.87f)*5.04f)+.54f*g.t;
    if(g.shot==RUN)return 1.16f+.46f*sinf(g.s)+1.82f*g.t;
    return 1.4f+.5f*sinf(g.s*1.7f)+2.4f*g.t;
}
inline float dusk(const Stage&g){
    return g.shot==SURGE?1.f:g.shot==RUN?.78f*ss(.47f,1.f,g.t):0.f;
}
// Time of the turbulent front at a given point on the bluff. The same
// sweep drives extinction, the pressure gust and a few loose scraps.
inline float arrival(V p){
    return vesuvio::at(p)+.068f*sinf(p.x*.233f);
}
inline float gust(const Stage&g,V p){
    if(g.shot!=SURGE||g.s<75.31f||p.z>119.f)return 0;
    float t=g.s-arrival(p);
    return ss(-.481f,-.097f,t)*ss(.73f,.144f,t);
}
inline float lampWeight(const Stage&g,V p,int seed){
    float turn=1;
    if(g.shot==SURGE){
        float t=arrival(p)+.315f*(h(seed,81)-.5f);
        turn=ss(t+.073f,t-.034f,g.s)*(1.f+.42f*gaussian((g.s-t+.066f)*15.f));
    }
    float flicker=.877f+.16f*noise(g.s*9.24f,71,seed)+.147f*noise(g.s*5.19f,391,seed);
    return dusk(g)*turn*flicker;
}
inline void wick(Stage&g,V p,int id,float power=1,V d=0){
    float l=lampWeight(g,p,id)*power;
    if(l<.0005f)return;
    V c=V(1.31f,.488f,.115f)*l;
    g.lum(p,c,.062f,3.8f,d,len2(d)>.08f?-.43f:-1.f);
    float broad=.047f+.009f*noise(g.s*9.1f,1,id);
    g.oval(p,X*broad,Y*(.106f+.027f*sinf(g.s*8+id)),Z*broad,M(c*6.7f,LUMEN,id),6,4);
}
inline void beam(Stage&g,V a,V b,float w,float h,M m,V up=Y){
    V d=un(b-a),n=un(cross(d,up)),v=cross(n,d);
    if(len2(n)<.01f){n=ortho(d);v=cross(n,d);}
    g.block((a+b)*.5f,b-a,n*w,v*h,m);
}
inline void vineWire(Stage&g,V a,V b,float d,float slack,M m,int n=9){
    auto at=[&](float t){
        float sag=4*t*(1-t);
        return mix(a,b,t)+V(.017f*sinf(g.s*2.47f+11.2f*t),-slack,.016f*cosf(g.s*3.86f+t*5.72f))*sag;
    };
    V p=a;
    for(int i=1;i<=n;i++){V q=at(float(i)/n);g.wire(p,q,d,m);p=q;}
}
struct Plane{
    V p,r,d;
    Plane(V p,float angle=0):p(p),r(cosf(angle),0,-sinf(angle)),d(sinf(angle),0,cosf(angle)){}
    Plane(V p,V r,V d):p(p),r(r),d(d){}
    V at(float x,float y=0,float z=0)const{return p+r*x+Y*y+d*z;}
    void block(Stage&g,float x,float y,float z,float w,float h,float l,M m)const{
        g.block(at(x,y,z),r*w,Y*h,d*l,m);
    }
    void wall(Stage&g,float x,float y,float z,float w,float h,M m)const{
        g.face(at(x,y,z),r*w,Y*h,m);
    }
};
inline void arch(Stage&g,const Plane&l,float radius,float spring,float top,float bottom,float depth,M face,M reveal,M stone,int steps=18,float width=.311f){
    // Since the intrados is real, the oblique waterline camera sees a dark,
    // receding vault and the masonry piers retain their apparent thickness.
    for(int i=0;i<steps;i++){
        float a=PI*i/steps,b=PI*(i+1)/steps;
        auto q=[&](float k,float x,float z){return l.at(cosf(k)*x,spring+sinf(k)*x,z);};
        V A=q(a,radius,0),B=q(b,radius,0);
        V A1=l.at(cosf(a)*radius,top),B1=l.at(cosf(b)*radius,top);
        g.quad(A,B,B1,A1,face);
        g.quad(A,B,B+l.d*depth,A+l.d*depth,reveal);
        if(width<=0)continue;
        float out=radius+width;
        float offset=-.089f-.017f*h(i,stone.seed);
        V p=q(a+.003f,radius,offset),s=q(b-.003f,radius,offset);
        V u=q(a+.003f,out,offset),v=q(b-.003f,out,offset);
        M chip=stone;chip.c*=.828f+.29f*h(i,stone.seed+2);
        g.quad(p,s,v,u,chip);g.quad(p,s,B,A,chip);
        g.quad(u,v,v-l.d*offset,u-l.d*offset,chip);
        if(i>0)g.quad(u,p,A,u-l.d*offset,chip);
    }
    if(bottom<spring){
        float y=(spring+bottom)*.5f,H=spring-bottom;
        for(float a:{-radius,radius}){
            g.face(l.at(a,y,depth*.5f),l.d*depth,Y*H,reveal);
            if(width>0)l.block(g,a+(a<0?-1:1)*width*.5f,y,-.041f,width,H,.109f,stone);
        }
    }
}
inline void column(Stage&g,V foot,float H,float r,int id,bool colour=true,int detail=1){
    float k=H/3.75f;
    M marble(rgb(222,206,174)*(.921f+.114f*h(id,10)),MARBLE,id);
    M fluted(colour?rgb(177,62,37):marble.c,PLASTER,id);
    float footH=.256f*k;
    int N=detail==2?23:detail?10:6;
    g.box(foot+Y*(.065f*k),V(r*2.77f,.13f*k,r*2.77f),marble);
    if(detail)g.cyl(foot+Y*(.118f*k),foot+Y*footH,r*1.31f,marble,N,r*1.103f);
    V a=foot+Y*footH,b=foot+Y*(H-.387f*k),q=mix(a,b,.336f);
    g.cyl(a,q,r,fluted,N,r*.959f,false);
    g.cyl(q,b,r*.959f,marble,N,r*.825f,false);
    if(colour&&detail){
        g.cyl(q-Y*(.039f*k),q+Y*(.011f*k),r*.97f,M(red*.48f,PAINT,id),N,r*.97f,false);
    }
    if(detail==2){
        for(int j=0;j<18;j++){
            V dir=horizon(j*TAU/18.f);
            g.cyl(q+dir*(r*.951f),b+dir*(r*.819f),.0084f*k,M(marble.c*.786f,MARBLE,id),4,-1,false);
        }
    }
    g.cyl(b,foot+Y*(H-.159f*k),r*.891f,marble,N,r*1.326f,true);
    if(detail){
        g.cyl(b-Y*.07f*k,b+Y*.011f*k,r*.98f,marble,N);
        g.cyl(foot+Y*(H-.233f*k),foot+Y*(H-.112f*k),r*1.32f,marble,N,r*1.46f,true);
    }
    g.box(foot+Y*(H-.07f*k),V(r*2.87f,.151f*k,r*2.87f),marble);
}
#include "imbrices.h"
inline void roof(Stage&g,const Plane&L,float W,float D,float lift,int id,int detail=0,bool hip=false){
    M clay(slip(id),ROOF,id),rim(slip(id+1)*.879f,TILE,id);
    M wood(timber(id),WOOD,id);
    float half=W*.5f,depth=D*.5f,q=hip?min(depth*.719f,half*.674f):0;
    float eave=detail? .158f:.195f;
    V A=L.at(-half,0,-depth),B=L.at(half,0,-depth),C=L.at(half,0,depth),D0=L.at(-half,0,depth);
    V P=L.at(-half+q,lift),Q=L.at(half-q,lift);
    for(int side=0;side<2;side++){
        V a=side?D0:A,b=side?C:B;
        float wave=sqrtf(depth*depth+lift*lift);
        V top=un((P+Q-a-b)*.5f);
        V n=un(cross(L.r,top));if(n.y<0)n=-n;
        if(detail>=2){clay.a=W/max(2,int(W/.356f));clay.b=1;}
        PN U{a,n,0,0},R{b,n,W,0},S{Q,n,W-q,wave},T{P,n,q,wave};
        g.facet(U,R,S,clay);g.facet(U,S,T,clay);
        if(detail>=2)eaveStrip(g,a,b,top,n,id,eave);
        else g.quad(a,b,b-Y*eave,a-Y*eave,rim);
        if(detail){
            if(detail<2)g.quad(a-Y*eave,b-Y*eave,b+top*.69f-Y*eave,a+top*.69f-Y*eave,wood);
            beam(g,a-Y*.149f+top*.087f,b-Y*.149f+top*.087f,.17f,.13f,wood);
        }
        if(detail>=2){
            int strips=max(2,int(W/.356f));
            bool full=detail>=3;
            for(int i=0;i<strips;i++){
                float dx=(i+.5f)*W/strips+(h(i,id,7)-.5f)*.014f,t=min(dx,W-dx);
                float l=q>.01f?min(1.f,t/q):1;
                V p=a+L.r*dx+n*(.0051f*h(i,id));
                V base=p-top*(.036f+.028f*h(i,id,31));
                float r=.057f+.015f*h(i,id,33);
                float run=wave*l+.061f;
                int seed=3011+int(key(i,id,31)%870117u);
                V tint=slip(id)*(.818f+.371f*h(i,id,19));
                bool visible=dot(n,g.cam.p-p)>-.131f&&g.visible(p+top*run*.5f,.56f*run+1.21f);
                if(visible)rolls(g,base,top,L.r,n,run,r,seed,tint,detail,true);
                if(i%2==1){
                    V rafter=p+top*.164f-Y*.223f;
                    g.block(rafter,L.r*.093f,Y*.146f,top*.578f,wood);
                    if(full){
                        V end=rafter-top*.287f;
                        g.block(end,L.r*.096f,Y*.142f,top*.017f,M(timber(id+i)*.67f,PLANK,id+i));
                        g.wire(end-top*.011f-Y*.029f,end-top*.011f+Y*.014f+L.r*.011f,.008f,M(soot,WOOD,id));
                    }
                }
            }
        }
    }
    if(hip){
        M tile=clay;tile.a=0;tile.b=0;
        for(int side=0;side<2;side++){
            V a=side?B:A,b=side?C:D0,c=side?Q:P;
            V n=un(cross(b-a,c-a));if(n.y<0)n=-n;
            float len0=len(c-(a+b)*.5f);
            PN U{a,n,0,0},R{b,n,D,0},T{c,n,D*.5f,len0};
            g.facet(U,R,T,tile);
            if(detail>=2){
                int strips=max(2,int(D/.356f));V top=un(c-(a+b)*.5f);
                for(int i=0;i<strips;i++){
                    float t=(i+.5f)/strips;
                    float l=2.f*min(t,1.f-t)*len0;
                    V p=mix(a,b,t)-top*.03f;
                    if(dot(n,g.cam.p-p)>-.131f&&g.visible(p+top*l*.5f,l*.59f+.8f))
                        rolls(g,p,top,L.d,n,l+.03f,.061f,15371+i+id,slip(id),2,true);
                }
            }
        }
        if(detail){for(auto pair:{std::pair<V,V>{A,P},{D0,P},{B,Q},{C,Q}})g.cyl(pair.first,pair.second,.113f,rim,7);}
    }else{
        for(float p:{-half,half}){
            V a=L.at(p,0,-depth),b=L.at(p,lift),c=L.at(p,0,depth);
            g.tri(a,b,c,M(stucco(id+218)*.891f,PLASTER,id));
            if(detail){
                beam(g,a,b,.143f,.193f,rim);beam(g,b,c,.143f,.193f,rim);
                beam(g,a-Y*.038f,c-Y*.038f,.163f,.191f,wood);
            }
        }
    }
    if(detail>=2)rolls(g,P+Y*.044f,L.r,L.d,Y,len(Q-P),.138f,id+983,rim.c*1.24f,3,true);
    else if(detail)g.cyl(P+Y*.027f,Q+Y*.027f,.126f,rim,7);
}
inline void opening(Stage&g,const Plane&L,float width,float height,int id,int detail,bool shutter=true,bool human=false){
    RNG r(key(id,6));float D=.143f;
    bool active=r.test(human?.508f:(g.shot==SURGE?.232f:.187f));
    M trim(timber(id),WOOD,id),dark(rgb(42,29,22)*r(.53f,1.24f),WINDOW,id,.41f);
    V p=L.at(0,height*.5f,-.014f);
    float energy=active?lampWeight(g,p,id)*r(.418f,1.24f):0.f;
    if(energy>.0001f){
        if(g.shot==SURGE)energy*=1.368f+.71f*ss(121,341,len(p-g.cam.p));
        dark.b=energy;
        g.lum(p-L.d*.24f,V(1.213f,.447f,.095f)*(.581f*energy),0,2.37f,-L.d,-.78f);
    }
    g.quadUV(L.at(-width*.5f,0,-.024f),L.at(width*.5f,0,-.024f),L.at(width*.5f,height,-.024f),L.at(-width*.5f,height,-.024f),dark,0,0,1,1);
    if(detail<=0)return;
    M ledge(r.test(.77f)?rgb(192,168,129):timber(id),PLASTER,id);
    L.block(g,0,-.037f,-.093f,width+.29f,.126f,.233f,ledge);
    L.block(g,0,height+.053f,-.047f,width+.277f,.112f,.157f,trim);
    for(float sign:{-1.f,1.f}){
        L.block(g,sign*width*.5f,height*.5f,-.073f,.072f,height+.083f,D,trim);
        if(shutter&&r.test(.775f)){
            float a=r(.031f,1.53f);
            if(r.test(.216f))a=r(1.796f,2.848f);
            V hinge=L.at(sign*width*.5f,height*.508f,-.131f);
            V span=(L.r*sign*cosf(a)-L.d*sinf(a))*width*.509f;
            V norm=un(cross(Y,span));
            V panel=hinge+span*.5f;
            M item(r.test(.243f)?green:timber(id+1),PLANK,id);
            g.block(panel,span,Y*(height*.983f),norm*.042f,item);
            if(detail>1){
                for(float y:{-.31f,.293f})g.block(panel+Y*(height*y)-norm*.031f,span,Y*.076f,norm*.047f,trim);
                for(int i:{1,2})g.wire(hinge+span*(i/3.f)-Y*(height*.49f),hinge+span*(i/3.f)+Y*(height*.49f),.019f,M(soot,WOOD,id));
            }
        }
    }
    if(detail>=2&&r.test(.597f)){
        int n=max(2,int(width/.23f));
        for(int i=1;i<n;i++)L.block(g,width*(i/float(n)-.5f),height*.5f,-.082f,.032f,height,.024f,trim);
    }
}
}
