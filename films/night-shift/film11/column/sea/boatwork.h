#pragma once
#include "navigation.h"

namespace littoral {

// Small changes in the albedo of a plank become broad silver streaks
// where the tar has gone. The grain follows the strake, including at
// either of the rising ends of the boat.
inline void timber(Texel&t){
    float px=t.pixel;
    float u=t.u,v=t.v;
    float coarse=fb(.57f*u,8.3f*v,t.m.seed+119);
    float knots=noise(2.07f*u+coarse,8.33f*v,t.m.seed+123);
    float stripe=noise(3.51f*u,48.3f*v+.96f*knots,t.m.seed+117);
    float open=ss(.69f,.86f,.46f*stripe+.31f*coarse+.23f*knots);
    float wear=ss(.43f,.04f,t.p.y+.154f*(knots-.5f));
    float fade=ss(.02f,.0021f,px);
    float s=sin(972.f*v+16.4f*coarse+7.f*stripe+1.16f*u);
    float crack=ss(.953f,1.f,s)*ss(.465f,.77f,knots)*fade;
    t.c=mix(t.c,rgb(170,147,109),.48f*open);
    t.c*=1.f+.27f*(coarse-.51f)-.55f*crack-.23f*wear;
    t.rough=.54f-.31f*wear-.09f*stripe;
    t.n+=V(knots-.5f,s,stripe-.5f)*(.067f*fade);
}
inline void sisal(Texel&t){
    float diam=t.m.a;
    float detail=ss(.94f,.036f,t.pixel/diam);
    float abrasion=noise(9.17f*t.u,3.7f*t.v,t.m.seed+34);
    float strand=3*t.v-1.16f*t.u/diam+.096f*abrasion;
    float a=cosf(TAU*strand);
    float grain=noise(t.u*56.5f,t.v*26.1f,t.m.seed);
    float hair=noise(34.4f*strand,43.6f*t.u,t.m.seed+146);
    float seam=ss(-.481f,-.99f,a);
    float fuzz=ss(.011f,.0014f,t.pixel);
    t.c*=1.f+detail*(.171f*a-.193f*seam+.22f*(grain-.5f)+.127f*(abrasion-.45f))
             +.289f*fuzz*(hair-.5f);
    t.n+=V(a,sinf(strand*TAU),.341f*a)*(.169f*detail)+
         V(hair-.5f,grain-.5f,hair-.5f)*(.112f*fuzz);
    t.rough=.74f;
}
inline void woven(Texel&t){
    float u=t.u,v=t.v,px=t.pixel,W=t.m.a,H=t.m.b;
    float life=fb(.82f*u,1.26f*v,t.m.seed+936);
    float r=noise(u*6.41f,v*5.88f,t.m.seed+928);
    float cut=u+.0067f*(r-.5f)+.025f*(life-.503f);
    float drop=v+.009f*(life-.46f)+.0038f*(r-.5f);
    float edge=min(min(cut,W-cut),min(drop,H-drop));
    float number=floorf(cut/.729f);
    float fibre=ss(.024f,.0031f,px);
    float d=.729f*(.5f-tooth(cut/.729f));
    float e=1.49f*(.5f-tooth((drop-.19f)/1.49f));
    float seam=max(ss(.022f+px,.012f-px,d)*ss(.117f,.019f,px),
                  ss(.018f+px,.006f-px,e)*ss(.134f,.025f,px));
    float hem=ss(.085f+px,.062f-px,edge);
    float stain=ss(.47f,.82f,.773f*life+.227f*r);
    float grain=noise(106.41f*u,116.f*v,t.m.seed+82);
    float slub=fb(39.6f*u,13.34f*v,t.m.seed+87);
    float tone=.84f+.206f*life+.075f*h(int(number),int(floorf(drop/1.49f)),t.m.seed);
    tone*=1.f+fibre*(.23f*(grain-.5f)+.31f*(slub-.5f));
    V cloth=t.c*V(1.f,.977f,.931f);
    cloth*=tone*(1.f-.28f*stain);
    float foot=ss(.454f+px,.418f-px,drop)*ss(.126f-px,.158f+px,drop);
    float thread=ss(.059f+px,.028f-px,abs(drop-.56f));
    if(t.m.seed==1||t.m.seed==21||t.m.seed==10||t.m.seed==7){
        V red=t.m.seed==21?rgb(84,122,121):rgb(153,66,41);
        float dye=max(.875f*foot,.795f*thread);
        cloth=mix(cloth,red*tone,clip(dye*(.63f+.36f*slub),0,1));
    }
    // One scrap survives from another bolt. The old dyed border shows
    // faintly through it. Stitches across each edge vary in spacing.
    float dx=.981f*u-.19f*v-W*.317f+.014f*(r-.5f);
    float dy=.981f*v+.19f*u-(.321f+.084f*W)+.011f*(life-.5f);
    float fix=max(abs(dx)-.341f,abs(dy)-.214f);
    float patch=ss(.004f+px,-.004f-px,fix);
    float stitch=ss(.006f+px,.0014f-px,abs(fix+.022f))*fibre*
                    ss(-.41f,.12f,sinf((dx+dy)*185.f+slub*2.53f));
    float wear=ss(.88f,.16f,v)*(.56f*life+.44f*slub);
    float rim=max(hem,seam*.89f);
    float lapped=ss(.018f+px,.002f-px,abs(fix));
    if(patch>.0f){
        float salvage=noise(76.2f*dx+11.3f*dy,23.62f*dy,t.m.seed+259);
        V offcut=t.c*V(.813f,.714f,.568f)*(.811f+.32f*salvage+.136f*r);
        cloth=mix(cloth,offcut,patch*(.594f+.146f*life));
    }
    float transmission=.792f-.328f*rim-.213f*patch-.189f*stain-.118f*foot;
    if(t.m.seed==1||t.m.seed==21){
        // Doubled canvas behind each brail. Short triangular gussets
        // spread the load into the bolt rope at the foot of the sail.
        float step=W*.1205f;
        float a=(u-W*.018f+.005f*(r-.5f))/step;
        int column=int(floorf(a+.5f));
        float band=abs(a-column)*step;
        float down=ss(.356f,.092f,v);
        float width=.037f+.076f*down+.004f*(life-.5f);
        float backing=ss(width+.011f+px,width-.008f-px,band);
        float rep=sinf(202.4f*v+slub*2.54f);
        float hemstitch=ss(.006f+px,.001f-px,abs(band-width+.011f))
                    *fibre*ss(-.167f,.437f,rep);
        float course=(1-v/H)/.167f;
        float tier=floorf(course+.5f);
        float tab=abs(course-tier)*(.167f*H);
        float tabShadow=ss(.079f+px,.028f-px,tab+band*.31f)*ss(.084f+px,.024f-px,band)
            *ss(.34f,.82f,tier)*ss(5.83f,5.23f,tier);
        float tired=ss(.46f,.82f,.63f*r+.37f*life);
        cloth*=1.f-.102f*backing-.249f*hemstitch-.191f*tabShadow-.067f*down*tired;
        transmission-=.148f*backing+.174f*tabShadow+.097f*down;
        if(t.m.seed==1){
            // Tangled flax, sun-thinned areas, the narrow low spots on
            // either side of a seam and the softer puckers beside a ring.
            float warp=noise(165.7f*cut,9.53f*drop,t.m.seed+168);
            float weft=noise(10.33f*cut,174.9f*drop,t.m.seed+173);
            float nap=noise(266.1f*cut+3.72f*slub,281.7f*drop,t.m.seed+176);
            float fade=ss(.0084f,.0011f,px);
            float fray=ss(.639f,.856f,.67f*warp+.33f*weft);
            float ridge=ss(.018f+px,.003f-px,abs(d-.023f));
            float sep=ss(.006f+px,.002f-px,abs(e-.013f))*ss(-.39f,.16f,
                     sinf(cut*237.4f+2.31f*slub))*fibre;
            float crease=sin(19.27f*cut+1.92f*r+1.63f*drop)*cosf(3.1f*cut-2.58f*drop);
            float pucker=cosf(146.7f*band+23.41f*drop+2.93f*r)*ss(.26f,.042f,band)
                         *ss(.4f,.093f,tab);
            float clothGrain=.376f*(warp-.5f)+.282f*(weft-.5f)+.359f*(nap-.5f);
            cloth*=1.f+fade*(clothGrain-.163f*fray)+.064f*crease+
                     .109f*pucker-.164f*sep+.113f*ridge;
            transmission+=.099f*crease+.072f*pucker-.15f*fray*fade+
                         .083f*(weft-.5f)*fade+.076f*(r-.5f);
            t.n+=V(pucker,crease,weft-.5f)*(.094f*fibre);
        }
    }
    t.c=cloth*(1.f-.135f*rim-.106f*wear-.421f*stitch-.156f*lapped);
    t.thin=clip(transmission-.157f*lapped,.126f,.904f);
    t.rough=.83f;
    t.n+=V(r-.5f,slub-.5f,grain-.5f)*(.114f*fibre);
}

struct Boatyard{
    Stage&g;
    const Keel&b;
    const float s,L,B,rail;
    int quality;
    M spar,tar,oak,hemp,line,white,red,copper,iron,pin;
    Boatyard(Stage&g,const Keel&b):g(g),b(b),s(g.s),L(b.L),B(b.B),rail(b.rail),
        quality(b.id==1||b.id==20||b.id==21?2:b.id==2||b.id==3||b.id==6||b.id==7||b.id==22?1:0),
        spar(rgb(146,98,57),WOOD,471,0,0,timber),
        tar(rgb(59,40,28),PITCH,178),oak(rgb(106,66,38),PLANK,71,0,0,timber),
        hemp(rgb(156,120,79),ROPE,192),line(rgb(91,65,40),ROPE,131),
        white(rgb(191,167,123),WOOD,132),red(rgb(142,57,32),PLANK,662,0,0,timber),
        copper(rgb(169,106,51),BRONZE,853),iron(rgb(79,67,54),IRON,324),
        pin(rgb(194,141,78),WOOD,334){}
    V P(V p)const{return b.to(p);}
    V P(float x,float y,float z)const{return b.to(x,y,z);}
    V D(V p)const{return b.r*p.x+b.u*p.y+b.f*p.z;}
    void plank(V p,V u,V v,V w,M m){g.block(P(p),D(u),D(v),D(w),m);}
    void lump(V p,V d,M m,int n=10){
        g.oval(P(p),b.r*d.x,b.u*d.y,b.f*d.z,m,n,max(4,n*2/3));
    }
    void rod(V a,V d,float r,M m,int n=7,float r2=-1,bool capped=true){
        if(len2(a-d)<1.e-10f)return;
        if(!quality&&r<.039f&&r2<.044f){g.wire(P(a),P(d),r*2,m);return;}
        g.cyl(P(a),P(d),r,m,n,r2,capped);
    }
    void bind(V a,V d,float radius,float thick,M m,int n=5){
        V D=un(d-a);
        for(int i=0;i<n;i++){
            V mid=mix(a,d,(i+.46f)/n);
            rod(mid-D*.46f*thick,mid+D*.46f*thick,radius+thick*.41f,m,8,-1,true);
        }
    }
    // Catenaries are swept with an unbroken length coordinate so that
    // individual laid strands do not appear to slide between joints.
    template<class Curve>void twine(Curve path,int count,float dia,M m,bool braided=false){
        V a=P(path(0.f));
        bool tube=braided&&quality==2;
        if(!tube){
            for(int j=1;j<=count;j++){
                V d=P(path(j/float(count)));g.wire(a,d,dia,m);a=d;
            }
            return;
        }
        constexpr int sides=7;
        m.a=dia;m.paint=sisal;
        V tangent=un(P(path(.002f))-a);
        // Transport from a fixed starting frame. Re-selecting an axis
        // as a rope swings produces a quarter turn in its spiral lay.
        V home=un(b.r*.286f-b.u*.873f-b.f*.424f);
        V ref=un(cross(home,b.f));
        float align=1.f+dot(home,tangent);
        V r=align>.0001f?un(ref-(home+tangent)*(dot(ref,tangent)/align)):ortho(tangent);
        PN ring[sides+1];
        float run=0;
        for(int j=0;j<=count;j++){
            float f=j/float(count);V d=P(path(f));
            V t=un(P(path(min(1.f,f+.002f)))-P(path(max(0.f,f-.002f))));
            if(len2(t)<.01f)t=tangent;
            V v=un(cross(t,r));r=cross(v,t);tangent=t;run+=len(d-a);
            PN older,old;
            for(int k=0;k<=sides;k++){
                float u=k/float(sides);
                V n=r*cosf(TAU*u)+v*sinf(TAU*u);
                PN cut{d+n*(dia*.5f),n,run,u};
                if(j>0&&k>0){
                    g.facet(older,ring[k],cut,m);g.facet(older,cut,old,m);
                }
                older=ring[k];ring[k]=cut;old=cut;
            }
            a=d;
        }
    }
    void cord(V a,V d,float dia,float sag,M m,V move=0,int n=7,bool solid=false){
        if(len2(a-d)<1.e-10f)return;
        twine([&](float t){return mix(a,d,t)+(move-Y*sag)*(4*t*(1-t));},
              n,dia,m,solid);
    }
    void eye(V p,V u,V v,float r,float d,M m,int n=14){
        twine([&](float q){float t=q*TAU;return p+(u*cosf(t)+v*sinf(t))*r;},n,d,m);
    }
    void pulley(V p,V axle,V up,float scale){
        V u=un(axle),v=un(up),w=un(cross(u,v));v=cross(w,u);
        float s=scale;
        if(quality<2){
            g.oval(P(p),D(u)*(.062f*s),D(v)*(.117f*s),D(w)*(.077f*s),oak,7,5);
            rod(p-u*(.079f*s),p+u*(.079f*s),.024f*s,copper,7);
            return;
        }
        // Two cheeks, the sheave between them, its through-pin and the
        // strop returning over a seized throat. Only the pin is metal.
        V h=p-v*(.016f*s);
        rod(h-u*(.034f*s),h+u*(.034f*s),.077f*s,tar,11);
        for(int sign:{-1,1}){
            V a=p+u*(.039f*sign*s);
            g.oval(P(a),D(u)*(.027f*s),D(v)*(.126f*s),D(w)*(.080f*s),spar,12,9);
            rod(h+u*(.062f*sign*s),h+u*(.071f*sign*s),.027f*s,iron,10);
            rod(h+u*(.071f*sign*s),h+u*(.077f*sign*s),.018f*s,copper,8);
            V z=a+v*(.071f*s);
            rod(z+u*(.018f*sign*s),z+u*(.029f*sign*s),.012f*s,oak,7);
        }
        twine([&](float t){
            float a=TAU*t;
            float k=1-.34f*ss(.42f,.93f,cosf(a));
            return p+w*(.083f*k*sinf(a)*s)+v*(.138f*cosf(a)*s);
        },27,.024f*s,line,true);
        bind(p+v*(.121f*s),p+v*(.155f*s),.027f*s,.011f*s,hemp,3);
        eye(p+v*(.169f*s),w,v,.027f*s,.013f*s,copper,11);
    }
    void coil(V p,V f,V r,float rad,float dia,int turns){
        int n=turns*22;
        V u=un(cross(f,r));
        twine([&](float q){
            float a=TAU*q*turns;
            float b=(.51f+.49f*q)*rad;
            return p+f*(cosf(a)*b)+r*(sinf(a)*b*.83f)+
               u*(.17f*dia*sinf(a*2+.25f)+q*dia*.37f);
        },n,dia,hemp,quality==2&&b.id==1);
    }
};
}
