#pragma once
#include "touch.h"
#include "probe.h"
namespace lowtide {
// Rotate groups about the actual ocular sockets. There is no painted gaze.
// The long antenna on his right volunteers a little before the left one.
template<class F> inline void moveGroup(Stage& g,size_t first,F fun){
    for(size_t i=first;i<g.faces.size();i++){
        auto &t=g.faces[i];fun(t.a,t.m);fun(t.b,t.m);fun(t.c,t.m);
    }
}
inline void scan(coenobita::Animal&a,int side,float f){
    Stage& g=a.g;
    float d=side>0?2.77f:0.f;
    float k=f-d;
    float tilt=-.18f*pulse(k,3,7,13,19)+.20f*pulse(k,18,23,25,31)
            -.277f*pulse(k,32,38,43,51)-.35f*pulse(k,40,46,52,55)
            +.31f*pulse(k,55,59,68,74)-.326f*pulse(k,81,88,96,104)
            +.204f*pulse(k,105,115,126,132)-.293f*pulse(k,132,139,143,151)
            -.146f*pulse(k,159,165,170,175)+.363f*pulse(k,178,184,193,201)
            -.153f*pulse(k,202,205,210,218)-.437f*pulse(k,219,224,233,239)
            +.37f*pulse(k,235,241,249,256)+.242f*pulse(k,258,264,272,283)
            +.13f*pulse(k,288,293,303,310)-.24f*pulse(k,349,353,356,361)
            +.233f*pulse(k,359,364,371,379);
    float raise=(.135f+.192f*side)*pulse(k,2,7,14,22)+.289f*pulse(k,37,43,47,56)
          -.341f*pulse(k,84,89,95,107)-.268f*pulse(k,114,132,142,151)
          +.361f*pulse(k,171,181,194,200)-.463f*pulse(k,192,203,208,214)
          +.186f*pulse(k,215,222,229,236)+.337f*pulse(k,241,246,251,259)
          -.256f*pulse(k,277,284,291,297)+.236f*pulse(k,295,300,307,314);
    float saved=a.eyes;
    if(f>331&&f<364){
        // Avoid easing twice. ocular() already eases the joint travel.
        // Let each crest glint beneath the rim before its stem clears.
        float v=side>0?ss(343.4f,346.61f,f):sat((f-344.662f)/4.14f);
        a.eyes=side>0?.33f+.67f*v:v;
    }
    size_t from=g.faces.size();
    a.ocular(side);a.eyes=saved;
    auto p=a.world(a.face(side*.046f,.036f,.058f));
    V fwd=a.normal(a.headF),tan=a.normal(a.headX);
    float alive=(1.f-pulse(f,310,317,347,360))*saved;
    auto turnTo=[&](V v){return turn(turn(v,fwd,-tilt*alive),tan,-raise*alive);};
    moveGroup(g,from,[&](PN&q,M& m){
        q.p=p+turnTo(q.p-p);q.n=turnTo(q.n);
    });
    if(side>0 && f>343.4f && f<356.91f){
        // The second eye is folded back high in the shade. First bring
        // it round the socket, then down and forward under the lip. The
        // cornea remains round and clears both the brow and the seal.
        auto& sh=a.c.aperture;
        V eye=0;int nr=0;
        for(size_t j=from;j<g.faces.size();++j){
            auto& t=g.faces[j];if(t.m.k!=EYE)continue;
            eye+=t.a.p+t.b.p+t.c.p;nr+=3;
        }
        if(nr){
            V old=eye/float(nr)-p;
            float reach=ss(348.62f,354.1f,f);
            float tilt=ss(349.12f,352.95f,f);
            float take=pulse(f,343.4f,345.68f,353.1f,356.91f);
            V local(.193f-.087f*reach,-.044f+.163f*reach,-.303f+.421f*tilt);
            V here=mix(old,sh.r()*local.x+sh.u()*local.y+sh.f()*local.z,take);
            V before=un(old),after=un(here),crossing=cross(before,after);
            float d=len(old),den=max(1+dot(before,after),.0001f);
            auto turn=[&](V v){auto a=cross(crossing,v);return v+a+cross(crossing,a)/den;};
            moveGroup(g,from,[&](PN&q,M&){
                V v=q.p-p;
                float u=ss(.069f*d,.727f*d,dot(v,before));
                q.p=p+turn(v)+after*(u*(len(here)-d));q.n=turn(q.n);
            });
        }
    }
    if(f>357&&f<365){
        auto& sh=a.c.aperture;
        Rim(sh,capD).brace(g,from,p,sh.f(),.108f,.211f,.0044f);
    }
}
inline void feel(coenobita::Animal&a,int side,float k){
    Stage& g=a.g;
    float save=a.feel;
    if(k>329&&k<355)a.feel=side<0?ss(336.76f,340.4f,k):ss(348,353.f,k);
    if(k>305&&k<320)a.feel*=ss(side>0?316.f:318.f,306.f,k);
    size_t from=g.faces.size();
    a.antenna(side);a.feel=save;
    if(g.faces.size()==from)return;
    float survey=pulse(k,215,221,222,226)+pulse(k,239,242,249,253);
    float inspect=.19f*pulse(k,37,43,48,58)+.27f*pulse(k,174,184,198,202);
    float test=pulse(k,337,339,346,351);
    float tap=gaussian((k-341.f)/.74f)+gaussian((k-345.f)/.78f);
    float pivot=.079f*survey*sinf(.89f*k+side)+.204f*pulse(k,218,225,232,238)
              -.218f*pulse(k,236,242,249,257)+test*(.073f*sinf(.609f*k)-.471f);
    V anchor=a.world(a.face(.079f*side,.004f,.073f));
    V forward=a.normal(a.headF);
    moveGroup(g,from,[&](PN&q,M& m){
        V v=q.p-anchor;float d=len(v)/a.D;
        float extent=ss(.168f,.584f,d);
        v=turn(v,Y,pivot*extent);
        q.p=anchor+v;
        q.p.y+=a.D*extent*inspect;
        if(test>0&&side<0){
            float t=ss(.348f,.712f,d);
            float h=ground(q.p.x,q.p.z)+.007f+.143f*(1-tap)+.051f*(1-t)+.059f*tap*sinf(t*PI);
            q.p.y=mix(q.p.y,h,test*ss(.21f,.681f,d));
            if(!m.paint&&m.k==CHITIN)q.p+=q.n*(.00111f*test*t);
        }
        if(k>=275&&k<313){
            // A whip hitting the cap glances off tangentially. It folds
            // down its side before the hand lifts the rim clear of it.
            auto& sh=a.c.aperture;
            auto p=sh.to(q.p)/capD;
            float r=sqrtf(p.x*p.x+p.y*p.y);
            float reach=ss(.076f,.012f,p.z)*ss(310,301,k)*ss(276,281,k);
            if(r<.582f&&r>.056f&&reach>.0001f){
                V edge=shellwork::capPoint(atan2f(p.y,p.x),{.499f,.007f,0.f},4);
                float extent=max(.508f,sqrtf(sq(edge.x)+sq(edge.y))+.0064f);
                float R=extent+.0075f*log1pf(expf((r-extent)/.0075f));
                float q0=reach*(R-r)/r;
                q.p+=(sh.r()*p.x+sh.u()*p.y)*(capD*q0);
            }
        }
        if((k>=292&&k<310)||(k>=337&&k<351)){
            auto& sh=a.c.aperture;V v=sh.to(q.p)/capD;
            float r=sqrtf(v.x*v.x+v.y*v.y);
            if(r>.413f&&r<.603f&&-v.z>-.069f&&-v.z<.13f){
                float theta=atan2f(v.y,v.x);
                auto point=shellwork::capPoint(theta,{.499f,.0f,0},4);
                float slope=point.z+.017f;
                float extent=sqrtf(sq(point.x)+sq(point.y));
                float tow=ss(extent+.069f,extent+.008f,r)*ss(.414f,.453f,r);
                // Bend only the distal curve. The flagellum runs beneath
                // the plastic lip, including the bent tongue of the seal.
                float lower=ss(-.129f,-.068f,v.z)*ss(.066f,.041f,v.z);
                q.p+=sh.f()*(max(0.f,slope-v.z)*capD*tow*lower);
            }
        }
        float floor=ground(q.p.x,q.p.z)+.0052f;
        q.p.y=max(q.p.y,floor);
    });
    if(side<0)feeler(a,from,k,tap);
    float light=.301f+.611f*ss(330,343,k)*ss(368,360,k);
    for(size_t j=from;j<g.faces.size();j++){
        auto&m=g.faces[j].m;
        if(m.k==CHITIN||m.k==HAIR)m.e+=V(.068f,.024f,.0054f)*light;
    }
}
inline void sandBounce(Texel& tex){
    coenobita::cuticle(tex);
    V n=un(tex.n);
    float bounced=sat(.43f-.41f*n.y-.36f*n.z+.17f*n.x);
    float h=ss(.01f,.54f,tex.p.y);
    float v=.13f+.87f*h;
    float soft=.67f+.33f*surfShade(tex.p,tex.s);
    float sun=.5f+.5f*sinf(2.671f*tex.s+.15f*tex.p.x-1.21f*tex.p.z);
    tex.m.e+=tex.c*V(.171f,.204f,.152f)*(bounced*v*soft*(.848f+.152f*sun));
}
struct Pieces { size_t stop[12]={}; };
inline void crab(Stage&g,const CrabPose&c,const Slate&cue,Pieces* inspection=nullptr){
    size_t beginning=g.faces.size();
    int part=0;
    auto mark=[&](){if(inspection)inspection->stop[part++]=g.faces.size();};
    float k=cue.k;
    CrabPose rig=c;
    coenobita::Animal a(g,rig);
    a.lod=g.w>=1130?3:g.w>=570?2:1;
    a.brine=.277f+.331f*ss(133.f,11.f,k);
    float fear=shock(k);
    float breath=(.0021f+.0081f*fear)*sinf(.502f*k+1.34f*sinf(.119f*k));
    float stiff=ss(316,303,k)+ss(356,366,k);
    float bow=tuck(k);
    float fall=ss(310,316,k);
    float shiver=.0071f*fear*sinf(2.21f*k)+.0063f*c.gait*sinf(TAU*c.phase);
    a.H+=V(shiver,-bow+breath*stiff,.0043f*sinf(.343f*k)*stiff);
    a.B+=V(-shiver*.31f,-bow*.74f+breath*.45f*stiff,0);
    float rise=.172f*pulse(k,35,44,48,55)-.076f*pulse(k,59,67,77,88)
        -.165f*pulse(k,136,148,164,171)+.244f*pulse(k,175,186,193,201)
        -.157f*pulse(k,198,205,209,216)+.173f*pulse(k,238,245,254,262)
        +.152f*pulse(k,288,299,302,306);
    float yawn=-.127f*pulse(k,34,42,47,55)+.188f*pulse(k,179,188,197,204)
         -.28f*pulse(k,215,223,229,237)+.229f*pulse(k,235,242,249,258);
    a.headF=un(a.headF+a.headY*rise+a.headX*yawn);
    a.headX=coenobita::perp(a.headX,a.headF);a.headY=un(cross(a.headF,a.headX));
    size_t abdomen=g.faces.size();
    covecrab::torso(a,bare(k),fear,.6f*sinf(k*.237f)*c.gait+.61f*pulse(k,40,49,57,63));
    if(k>=307){
        // The curl is soft. Displace the folds uniformly into the free
        // volume when they flatten against the underside of the cap.
        V up=-c.aperture.f();
        moveGroup(g,abdomen,[&](PN&q,M&){
            float d=dot(q.p-c.aperture.p,up)/capD;
            if(d<=.291f)return;
            float limit=.291f+.051f*tanhf((d-.291f)/.051f);
            q.p+=up*((limit-d)*capD*ss(307,311,k));
        });
    }
    mark();
    for(int side:{-1,1}){
        float deploy=a.legs;
        // A folded walking leg bears the load. One foot remains in
        // contact with the floor until the shell has taken his full weight.
        if(k>=312&&k<=362)a.legs=1.f;
        a.walkLeg(side,1);mark();
        a.legs=deploy;
        size_t start=g.faces.size();
        a.walkLeg(side,0);
        if(k>281&&k<319){
            V joint=a.world(a.face(side*.094f,-.056f,-.028f));
            auto& cap=c.aperture;
            if(side>0){
                // The forward foot braces slightly wider, clear of the
                // chamfer, then draws itself inside once he has the lift.
                V radial=un(flat(cap.u()*.91f-cap.r()*.422f));
                float curl=pulse(k,286.21f,292.87f,297.58f,300.04f);
                moveGroup(g,start,[&](PN&q,M&){
                    float h=q.p.y-ground(q.p.x,q.p.z);
                    q.p+=radial*(.181f*curl*ss(.108f,.419f,len(q.p-joint)));
                    q.p.y=mix(q.p.y,ground(q.p.x,q.p.z)+h,ss(.28f,.051f,h));
                    q.p.y-=.151f*pulse(k,296.71f,298.82f,299.43f,302.38f)
                        *ss(.29f,.631f,h)*ss(.027f,.321f,len(q.p-joint));
                });
                if(k<302)Rim(cap,capD).brace(g,start,joint,radial,.317f,.167f,.0046f);
            }else if(k>310){
                V push=un(cap.f()+Y*.093f);
                Rim(cap,capD).brace(g,start,joint,push,.202f,.083f,.0071f);
            }
        }
        mark();
        hold(a,rig,side,k);mark();
        scan(a,side,k);mark();
        float touch=1.f-.736f*pulse(k,147,157,211,223)-.731f*pulse(k,276,288,306,315);
        rig.bigWeight=c.bigWeight*touch;rig.smallWeight=c.smallWeight*touch;
        feel(a,side,k);mark();rig.bigWeight=c.bigWeight;rig.smallWeight=c.smallWeight;
    }
    a.eat();mark();
    for(size_t i=beginning;i<g.faces.size();++i){
        auto& m=g.faces[i].m;
        if(m.paint==coenobita::cuticle&&m.k==CHITIN)m.paint=sandBounce;
    }
}
} // namespace lowtide
