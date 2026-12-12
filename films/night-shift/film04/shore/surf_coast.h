#pragma once
#include "stage.h"
#include "surf_forest.h"
namespace wash {
// A low, undercut cay a little way beyond the outer break. The crowns and the
// limestone are real geometry. Their local colours include the long air path.
inline void coconut(Stage&g,V p,float H,float lean,unsigned seed){
    RNG r(seed);
    float yaw=r(-1.8f,1.3f);
    V left=un(cross(Y,p-g.cam.p));
    V fore=un(V(p.x,0,p.z));
    auto trunk=[&](float t){
        return p+left*(H*(lean*(.24f*t+.76f*t*t)+.046f*sinf(PI*t)))+Y*(H*t)
               +fore*(.084f*H*t*t*sinf(yaw));
    };
    V tint=V(.024f,.052f,.06f)*r(.88f,1.19f);
    float w0=r(.012f,.022f);
    for(int j=0;j<7;j++){
        float a=j/7.f,b=(j+1)/7.f;
        V A=trunk(a),B=trunk(b);
        V wa=left*(w0*H*(1.06f-.32f*a)),wb=left*(w0*H*(1.06f-.32f*b));
        g.quad(A-wa,A+wa,B+wb,B-wb,haze(tint+V(.056f,.045f,.026f)*r(.73f,1.28f)));
    }
    V c=trunk(1);
    int n=10+r.i(7);
    for(int i=0;i<n;i++){
        float angle=2.399963f*i+yaw;
        float extent=H*r(.214f,.44f),size=H*r(.046f,.085f);
        float bx=r(.044f,.225f),end=r(-.24f,.116f);
        float direct=cosf(angle);
        V axis=left*direct+fore*sinf(angle);
        V side=un(cross(axis+Y*(end+.1f),fore)+Y*.03f);
        V col=tint+mix(V(.006f,.027f,.008f),V(.091f,.121f,.023f),r(.04f,.89f));
        auto stem=[&](float t){
            float sway=.036f*t*t*sinf(1.3f*g.s+angle+.51f*seed);
            return c+axis*(extent*t)+left*(sway*H)+Y*(H*(end*t*t+bx*(4.f*t*(1-t))));
        };
        V last=c;
        for(int k=1;k<=8;k++){
            float t=k/8.f,prev=(k-1)/8.f;
            V next=stem(t);
            V wa=side*(size*(.08f+.6f*sinf(PI*prev))),wb=side*(size*(.08f+.6f*sinf(PI*t)));
            g.quad(last-wa,last+wa,next+wb,next-wb,haze(col*r(.87f,1.1f)));
            if(k>1&&k<8){
                V fringe=next+axis*(size*r(.21f,.78f))-Y*(size*r(.68f,1.36f));
                g.tri(last-wa,next+wb,fringe,haze(col*r(.74f,1.29f)));
            }
            last=next;
        }
    }
}
inline void cay(Stage&g){
    RNG r(813);
    auto shore=[](float a){
        float z=6130.f+342.f*sinf(20.1f*a)+131.f*sinf(57.3f*a);
        float atoll=ss(.261f,.396f,a);
        float y=3.2f+atoll*(101+43*sinf(a*44)+64*noise(a*28.f,4.355f,432))
                +74*gaussian((a-.62f)*9.7f)+29*noise(a*104.f,1.05f,36);
        return V(a*z,y,z);
    };
    if(!g.visible({3190,218,6100},2300))return;
    V previous[6]={};
    for(int j=0;j<=199;j++){
        float a=.215f+.662f*j/199;
        V p=shore(a);
        float top=p.y;
        V axis=un(V(p.x,0,p.z));
        V now[6]={p+Y*(r(-28,4)-top)-axis*548.f,p+Y*(.081f*top-top)-axis*r(316,455),
                p+Y*(.339f*top-top)-axis*r(215,327),p+Y*(.751f*top-top)-axis*r(85,211),
                p+Y*r(-17.f,11.f)-axis*79.f,p+Y*r(1,39)};
        if(j>0){
            V cols[]={V(.43f,.482f,.421f),V(.129f,.176f,.176f),V(.184f,.217f,.156f),
                      V(.247f,.254f,.17f),V(.064f,.116f,.087f)};
            for(int k=0;k<5;k++){
                V hue=cols[k]*r(.84f,1.08f);
                g.quad(previous[k],previous[k+1],now[k+1],now[k],haze(hue));
            }
        }
        for(int k=0;k<6;k++)previous[k]=now[k];
        if(a>.303f&&j%2==1){
            // Low wind-pruned casuarina and sea grape above the ironshore.
            int count=1+r.i(3);
            for(int k=0;k<count;k++){
                float rad=r(36,133);
                V center=p+V(r(-38,39),r(1,29),r(-12,126));
                V c=mix(V(.027f,.064f,.056f),V(.113f,.154f,.072f),r(.14f,.95f));
                V anchor=center-Y*rad*.52f;
                for(int q=0;q<6;q++){
                    float t=q/6.f,th=(q+1)/6.f;
                    V v0=center+X*((t-.5f)*rad*2)+Y*(rad*sqrtf(max(0.f,4*t*(1-t)))*r(.63f,1.1f));
                    V v1=center+X*((th-.5f)*rad*2)+Y*(rad*sqrtf(max(0.f,4*th*(1-th)))*r(.63f,1.1f));
                    g.tri(anchor-X*(.34f*rad),v0,v1,haze(c*r(.83f,1.18f)));
                }
            }
        }
    }
    float groups[][3]={{.357f,208.f,-.34f},{.391f,362.f,-.19f},{.427f,296.f,-.16f},{.444f,219.f,.08f},
        {.473f,209.f,-.055f},{.525f,396.f,-.27f},{.541f,243.f,-.14f},{.576f,188.f,.098f},{.625f,411.f,-.26f},
        {.646f,344.f,-.08f},{.683f,311.f,-.27f},{.725f,209.f,-.15f},{.787f,263.f,-.07f}};
    for(int i=0;i<13;i++){
        V foot=shore(groups[i][0]);
        if(g.visible(foot,790))coconut(g,foot-Y*21,groups[i][1],groups[i][2],650+i*7);
    }
}
inline void leafTex(Texel&t){
    float q=noise(t.u*37.f,t.v*6.f,t.m.seed);
    float veins=ss(.42f,.5f,tooth(t.u*33+t.v*.82f));
    float light=ss(.376f,.492f,abs(t.u-.5f))*.26f+ss(.08f,.0f,abs(t.u-.5f))*.38f;
    float salt=ss(.68f,.93f,t.v)*ss(.37f,.83f,q);
    t.c=mix(t.c*(.86f+.26f*q+.21f*veins+light),rgb(122,81,23),salt);
    t.m.e=t.c*(.133f+.08f*light);
}
inline void whisper(Stage&g){
    // The tip of an overhanging young palm touches only the upper left of the
    // wide lens as it slides back. Each leaflet twists away from its neighbour.
    float s=g.s;
    RNG rng(57);
    for(int j=0;j<22;j++){
        float t=(j+.5f)/22.f;
        V base=V(-19.31f+7.78f*t,6.47f+1.18f*t,-5.14f+1.37f*t);
        base.x+=.16f*sinf(s*1.31f+1.6f*t);base.y+=.11f*sinf(s*.94f+.6f*t);
        float arc=rng(.28f,1.77f)-.34f*t;
        float reach=rng(2.62f,3.94f)*(1-.67f*ss(.38f,1.f,t));
        float w=rng(.127f,.216f),tip=rng(.87f,1.012f);
        float drift=rng(-.21f,.16f);
        V tint=mix(rgb(19,40,17),rgb(93,119,27),rng(.17f,.85f));
        M mat(tint,LEAF,58+j,.517f,.11f,leafTex);
        auto leaf=[&](float u){
            float sway=(.37f*sinf(s*1.27f+1.85f*t+u)+.155f*sinf(s*2.27f+2.01f*t+2.69f*u))*u*u;
            V p=base+V(arc*(u*1.65f-.42f*u*u)+sway,-reach*(.35f*u+.65f*u*u)+sway*.38f,
                     .63f*u-.84f*u*u+drift*u+sway*.26f);
            float width=w*sqrtf(max(0.f,1-sq(u/tip)))*(.79f+.22f*sinf(PI*u));
            V cross=un(V(.86f+.22f*drift,.26f,.42f*cosf(3.2f*u+drift*7.6f)));
            V curl=un(V(.29f,-.2f,-.92f));
            V normal=un(cross*.23f+curl);
            return array<PN,3>{{{p-cross*width,normal-cross*.21f,0,u},{p+curl*(width*.29f),normal,.5f,u},
                                 {p+cross*width,normal+cross*.21f,1,u}}};
        };
        auto a=leaf(0);
        for(int k=1;k<=13;k++){
            auto b=leaf(k/13.f*tip);
            for(int u=0;u<2;u++){
                g.facet(a[u],a[u+1],b[u],mat);
                if(k<12||rng.test(.82f))g.facet(b[u],a[u+1],b[u+1],mat);
            }
            a=b;
        }
    }
}
inline void shoreline(Stage&g,const Blocking&b){
    if(g.cam.f.y>-.52f)cay(g);
    if(g.s>=8&&g.s<14)whisper(g);
    (void)b;
}
} // namespace wash
