#pragma once
#include "loom.h"
namespace capua {
inline void ochreSlip(Texel&t){
    float angle=t.u,height=t.v,u=angle*TAU;
    float warp=height+.0038f*sinf(2.f*u)+.00124f*sinf(5*u);
    float A=fb(angle*21.783f,warp*9.52f,t.m.seed);
    float B=fb(angle*44.39f,warp*51.31f,t.m.seed+48);
    float C=noise(angle*89.3f,warp*169.f,t.m.seed+93);
    float D=noise(angle*531.9f,warp*351.8f,t.m.seed+1913);
    float filter=ss(.00233f,.00068f,t.pixel);
    float wheel=sin(TAU*(warp*128.45f+.7f*A+.12f*B))*filter;
    float ridge=sinf(TAU*(warp*61.18f+.21f*A));
    t.c*=.716f+.381f*A+.214f*B+.087f*(C-.5f);
    t.c*=1+.026f*wheel+.031f*ridge;
    float slip=ss(.41f,.089f,D)*ss(.44f,.176f,C);
    t.c=mix(t.c,V(.169f,.076f,.034f),slip*.571f);
    float edge=ss(.073f,.031f,abs(height-.649f));
    edge+=ss(.007f,.0027f,abs(warp-.752f))+ss(.015f,.008f,abs(warp-.531f));
    float blot=ss(.372f,.668f,.42f*A+.333f*C+.32f*B);
    float chip=ss(.73f,.902f,B+.13f*D);
    if(t.m.a==0){
        float bands=ss(.027f,.021f,abs(warp-.668f))+.76f*ss(.0081f,.005f,abs(warp-.716f));
        bands+=.931f*ss(.0041f,.0022f,abs(warp-.630f));
        V sienna=rgb(108,50,32)*(.52f+.785f*A);
        t.c=mix(t.c,sienna,sat(bands)*(.93f-.25f*blot)*(1-chip));
        t.c*=1-.159f*edge*blot;
        float salt=ss(.614f,.792f,.411f*B+.439f*A+.201f*C);
        float scar=ss(.797f,.947f,D)*ss(.61f,.791f,C);
        float terra=ss(.028f,.003f,abs(warp-.174f+.03f*B));
        V exposed=rgb(223,174,121)*(.62f+.613f*D);
        t.c=mix(t.c,exposed,sat(.41f*salt+.86f*scar+.18f*terra));
        float scratch=ss(.009f,.0017f,abs(warp-.361f+.131f*angle+.011f*B));
        t.c*=1.f-.37f*scratch*ss(.11f,.79f,blot);
        t.rough=.626f-.237f*sat(bands)-.146f*salt;
    }else if(t.m.a==1){
        V slipColor=mix(rgb(68,37,26),rgb(98,45,28),B);
        float glaze=ss(.262f,.284f,warp)*(.973f-.92f*chip);
        t.c=mix(t.c,slipColor,glaze);
        t.rough=.519f-.246f*glaze;
        t.c*=1+.52f*ss(.0024f,.0011f,abs(warp-.719f));
    }else if(t.m.a==2){
        float patina=ss(.381f,.766f,.66f*A+.21f*C+.11f*B);
        t.rough=.224f+.193f*patina+.062f*(B-.5f);
        t.metal=.937f-.557f*patina;
        t.c=mix(t.c,rgb(92,87,52),patina*.481f);
        t.c*=1+.018f*sinf(474.61f*warp+.47f*B)*filter;
        wheel*=.043f;ridge*=.113f;
        t.n+=V(.194f*(B-.5f),.094f*(C-.5f),.116f*(A-.5f));
    }
    if(t.m.b>.01f)t.c*=mix(.154f,.799f,ss(.04f,1.f,height));
    t.n+=V(B-.5f,.255f*wheel+.31f*ridge+D-.5f,C-.5f)*.107f;
    t.n+=Y*(.042f*wheel+.007f*sinf(675.87f*warp)*filter);
    float dry=.922f+.176f*C;
    t.c*=dry;
}
inline void oxidized(Texel&t){
    float wax=fb(t.p.x*12.7f+.41f*t.p.z,t.p.y*9.36f,t.m.seed+67);
    float mark=noise(t.p.x*114.3f,t.p.z*109.4f,t.m.seed+53);
    float brow=fb(t.p.x*38.34f,t.p.z*53.36f,213);
    float black=ss(.64f,.811f,wax+.22f*(mark-.5f)+.113f*(brow-.5f));
    t.c=mix(t.c,rgb(31,73,63),black*.86f);
    t.rough=.193f+.291f*black+.063f*brow;t.metal=1-.79f*black;
    t.n+=V(brow-.51f,wax-.4f,mark-.5f)*.051f;
}
using Course=pair<float,float>;
// Build a continuous turned profile from measured sections. The profile
// doubles back into the throat so the aperture has a true occluding lip.
inline void vessel(Stage&g,V at,float H,float R,int id,int kind,V colour,const vector<Course>&profile,int inside,bool spout=false,int n=88){
    M clay(colour,kind==2?BRONZE:POTTERY,id,float(kind),0,ochreSlip);
    auto draw=[&](float v,float u){
        int j=min(int(profile.size())-2,max(0,int(floorf(v))));
        float s=clip(v-j,0,1);
        auto knot=[&](int k){auto[a,r]=profile[std::clamp(k,0,int(profile.size())-1)];return V(a,r,0);};
        V a=knot(j-1),b=knot(j),c=knot(j+1),d=knot(j+2);
        V k=b+((c-a)+((2*a-5*b+4*c-d)+(3*b-a-3*c+d)*s)*s)*(.5f*s);
        float y=k.x,r=k.y;
        float theta=TAU*u;
        float collar=ss(.831f,1.01f,y);
        float roll=.0091f*sinf(5.f*theta+y*3.61f)+.012f*cosf(3*theta+.85f*y)+.0051f*sinf(19*theta+2*y);
        float splay=spout?collar*(.183f*cosf(3*theta+.746f)-.113f*cosf(theta+1.09f)):0.f;
        float radius=R*r*(1+.65f*roll+splay);
        float lift=spout?.016f*sinf(theta*3+.43f)*collar:0;
        return at+(horizon(theta)*radius)+Y*H*(y+lift+.0018f*sinf(4*theta+1.19f)*ss(.053f,.184f,y))+
          X*(.0121f*R*sinf(y*3.83f))+Z*(.026f*R*cosf(y*3.842f));
    };
    auto vertex=[&](float v,float u){
        V p=draw(v,u),a=draw(v,u+.00051f)-draw(v,u-.00051f);
        V b=draw(v+.0082f,u)-draw(v-.0082f,u);
        return PN{p,un(cross(b,a)),u,(p.y-at.y)/H};
    };
    vector<PN>last(n+1),next(n+1);
    int tracks=2;
    for(int j=0;j<=(int(profile.size())-1)*tracks;j++){
        for(int i=0;i<=n;i++)next[i]=vertex(j/float(tracks),i/float(n));
        clay.b=j>=inside*tracks?1:0;
        if(j>0)for(int i=0;i<n;i++){
            g.facet(last[i],last[i+1],next[i+1],clay);g.facet(last[i],next[i+1],next[i],clay);
        }
        swap(last,next);
    }
}
inline void handle(Stage&g,V p,V dir,float H,float R,int id,int kind,V c,float width=.117f){
    M m(c,kind==2?BRONZE:POTTERY,id);
    V lateral=un(cross(Y,dir));
    V bottom=p+dir*R*.909f+Y*(H*.571f),top=p+dir*R*.236f+Y*(H*.862f);
    V a=bottom+dir*R*.571f+Y*(H*.036f),b=top+dir*R*1.19f+Y*(H*.384f);
    auto center=[&](float t){
        float q=1-t;return bottom*q*q*q+a*3*q*q*t+b*3*t*t*q+top*t*t*t;
    };
    auto point=[&](float t,float u){
        V d=un(center(t+.001f)-center(t-.001f)),up=un(cross(d,lateral));
        V outward=up*cosf(TAU*u)+lateral*sinf(TAU*u);
        float f=1+.341f*sq(2*t-1)+.13f*cosf(TAU*t*3.11f);
        return PN{center(t)+(up*cosf(TAU*u)*.784f+lateral*sinf(TAU*u))*(R*width*f),outward,u,t};
    };
    for(int j=0;j<36;j++)for(int i=0;i<12;i++){
        float a=j/36.f,b=(j+1.f)/36.f,u=i/12.f,v=(i+1.f)/12.f;
        PN P=point(a,u),Q=point(a,v),T=point(b,u),S=point(b,v);
        g.facet(P,Q,T,m);g.facet(T,Q,S,m);
    }
    V join=bottom-dir*(.018f*R)-Y*(.032f*H);
    g.oval(join,dir*(.145f*R),Y*(.071f*H)+dir*(-.031f*R),lateral*(.153f*R),m,18,11);
    if(kind==2){
        g.oval(join+dir*(.176f*R),lateral*(.067f*R),Y*(.063f*R),dir*(.054f*R),
            M(rgb(179,132,62),BRONZE,id+12,0,0,oxidized),12,8);
    }
}
inline void ewer(Stage&g,V p,float H,float R,V dir,int id,int style=0){
    V c=style==2?rgb(166,112,49):style==1?rgb(172,87,48):rgb(199,125,75);
    vector<Course> profile={{0,.08f},{0,.412f},{.017f,.432f},{.039f,.394f},{.086f,.469f},
        {.136f,.612f},{.204f,.747f},{.351f,.949f},{.464f,1.f},{.534f,.974f},{.624f,.862f},{.711f,.563f},
        {.745f,.416f},{.769f,.351f},{.797f,.325f},{.853f,.337f},{.911f,.371f},{.965f,.491f},
        {.971f,.534f},{.991f,.541f},{1.f,.517f},{.998f,.452f},{.983f,.421f},{.941f,.36f},
        {.896f,.302f},{.846f,.276f},{.799f,.259f},{.758f,.307f},{.717f,.436f},
        {.633f,.761f},{.471f,.93f},{.264f,.74f},{.091f,.396f},{.064f,.073f},{.063f,0.f}};
    if(style==2){
        vector<Course> wine={{0,.061f},{0,.436f},{.029f,.464f},{.063f,.429f},{.081f,.341f},
          {.134f,.541f},{.237f,.813f},{.349f,.958f},{.461f,.995f},{.491f,.999f},{.548f,.941f},
          {.611f,.817f},{.689f,.447f},{.724f,.338f},{.734f,.373f},{.754f,.382f},{.763f,.292f},
          {.84f,.258f},{.926f,.278f},{.957f,.355f},{.958f,.474f},{.991f,.473f},{1.f,.411f},
          {1.f,.328f},{.95f,.252f},{.889f,.214f},{.824f,.212f},{.772f,.221f},{.647f,.513f},
          {.471f,.898f},{.281f,.789f},{.112f,.397f},{.096f,0}};
        vessel(g,p,H,R,id,style,c,wine,23,false,103);
        M copper(c,BRONZE,id,0,0,oxidized);
        for(int k=0;k<2;k++){
            V pt=p+Y*(H*(.717f+.026f*k));
            g.cyl(pt,pt+Y*.0038f,R*.386f,copper,51,R*.386f,false);
        }
    }else vessel(g,p,H,R,id,style,c,profile,22,true,110);
    handle(g,p,dir,H,R,id,style,c,.121f);
}
inline void oilBowl(Stage&g,V p,float H,float R,int id,int style=1){
    V c=style==2?rgb(176,133,74):rgb(172,85,53);
    vector<Course> ground={{.01f,.07f},{0,.387f},{.076f,.397f},{.154f,.391f},{.211f,.541f},
       {.364f,.741f},{.593f,.896f},{.816f,.973f},{.956f,.991f},{.982f,1.007f},{1,.971f},
       {.951f,.942f},{.793f,.899f},{.61f,.811f},{.398f,.659f},{.321f,.524f},{.289f,.217f},{.269f,0}};
    vessel(g,p,H,R,id,style,c,ground,13,false,109);
}
inline void figskin(Texel&t){
    float ribs=.5f+.5f*sinf(17*TAU*t.u+3.74f*t.v);
    float grain=fb(t.u*26.f,t.v*21.f,t.m.seed);
    float ripe=ss(.547f,.815f,grain);
    t.c=t.c*(.761f+.419f*grain+.193f*ribs)+rgb(156,108,64)*(.141f*ripe);
    t.n+=V(.15f*ribs,.058f*grain,.054f*ribs);
    t.rough=.42f+.19f*grain;
}
#include "fruit.h"
}
