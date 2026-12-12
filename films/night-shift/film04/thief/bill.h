#pragma once
#include "pickup.h"

namespace thief {
struct Axes{
    V nose,x,y,z;
    V at(float a,float b=0,float c=0)const{return nose+x*a+y*b+z*c;}
    V local(V p)const{V v=p-nose;return {dot(v,x),dot(v,y),dot(v,z)};}
    V at(V v)const{return at(v.x,v.y,v.z);}
};
// Local x runs from the abraded tip back towards the skull. Each half of the
// bill swings about the quadrate, never about the point where it seizes the lid.
struct Strike;
inline void seat(Strike&,float);
struct Strike {
    Axes skull,jaw[2];
    float gap,attack,roll,azimuth;
    V target;
    bool enter,first;
    explicit Strike(float s){
        first=s<8.f;
        enter=(first?s>5.897f&&s<7.023f:s>68.422f&&s<70.384f);
        V right,far;
        if(first){
            right=flank;far=outsea;
            float d=s-peck;
            float plunge=sat((s-6.018f)/(.27366667f));
            float above=4.097f*(1-plunge*(.54f+.46f*plunge));
            float up=ss(.022f,.164f,d);
            float kick=sinf(max(0.f,d)*39.f)*expf(-max(0.f,d)*14.7f);
            float pull=ss(.248f,.682f,d);
            float glance=ss(.092f,.235f,d);
            float height=above-.061f+.357f*up+.052f*kick+.071f*glance+5.721f*sq(pull);
            target=miss()+Y*height-right*(.795f*above+.043f*up-.113f*glance+2.012f*pull)
                        +far*(.131f*above-.104f*up-.089f*glance+.792f*pull);
            attack=.686f+.209f*ss(-.433f,-.16f,d)-.253f*ss(-.173f,.093f,d)
                    -.088f*glance+.252f*pull+.018f*kick;
            roll=-.078f+.132f*up-.14f*pull;
            azimuth=.189f-.044f*up-.101f*glance+.237f*pull;
            gap=.007f+.514f*pulse(d,-.29f,-.112f,-.082f,.001f)
                     +.216f*pulse(d,.042f,.192f,.277f,.436f);
        }else{
            right=back;far=across;
            auto cap=stole(s);
            float d=s-tap,t=s-pinch;
            float fall=sat((s-68.559f)/(.27433333f));
            float high=3.713f*(1-fall*(.552f+.448f*fall));
            float search=pulse(d,-.018f,.114f,.174f,.361f);
            float lift=ss(.107f,.647f,t);
            float approach=ss(-.037f,.127f,d);
            float close=ss(-.132f,.001f,t);
            float tremor=sinf(max(0.f,d)*42.f)*expf(-max(0.f,d)*11.4f);
            V pick=bitePoint(cap);
            target=pick+Y*(high+.283f*search+.067f*tremor)
                     -right*(.382f*high+.036f*search+.018f*tremor)
                     +far*(.12f*high-.109f*search);
            attack=1.067f+.081f*approach+.058f*close+.654f*lift+.052f*tremor
                     +.075f*gaussian((d+.023f)*14.f);
            roll=-.077f-.096f*close+.237f*lift;
            azimuth=-.102f+.037f*approach-.069f*close+.229f*lift;
            gap=.112f+.411f*ss(.032f,-.128f,d)+.328f*pulse(d,.026f,.131f,.199f,.373f);
        }
        V n=un(-right*cosf(attack)+Y*sinf(attack)+far*azimuth);
        V a=un(right*sinf(attack)+Y*cosf(attack));
        a=turn(a,n,roll);V v=un(cross(n,a));
        skull={target,n,a,v};
        if(!first&&s>pinch-.087f&&s<gone+.3f)seat(*this,s);
        articulate();
    }
    void articulate(){
        V n=skull.x,a=skull.y,v=skull.z;
        constexpr float hinge=3.862f;
        for(int j=0;j<2;j++){
            float sign=j?-1.f:1.f;
            float sn=gap*sign/(hinge*2.f),cs=sqrtf(1-sn*sn);
            V x=n*cs-a*sn,y=a*cs+n*sn;
            jaw[j]={target+(n-x)*hinge,x,y,v};
        }
    }
};
// Monotone slopes keep the profile fair at the change in thickness just
// behind the tip. The low, slightly blunt underside takes the abrasion.
struct Form {
    float d,h,l,w,g;
    Form operator+(Form b)const{return {d+b.d,h+b.h,l+b.l,w+b.w,g+b.g};}
    Form operator-(Form b)const{return {d-b.d,h-b.h,l-b.l,w-b.w,g-b.g};}
    Form operator*(float f)const{return {d*f,h*f,l*f,w*f,g*f};}
};
inline Form section(float x){
    static constexpr Form p[]={
        {-.03f,.000f,.000f,.001f,-.010f},
        {.000f,.036f,.023f,.029f,-.006f},
        {.054f,.061f,.043f,.048f,.001f},
        {.142f,.087f,.064f,.061f,.009f},
        {.311f,.119f,.095f,.085f,.016f},
        {.544f,.145f,.113f,.108f,.019f},
        {.811f,.173f,.132f,.141f,.018f},
        {1.210f,.217f,.164f,.171f,.011f},
        {1.543f,.249f,.187f,.198f,.004f},
        {1.947f,.294f,.217f,.243f,-.007f},
        {2.294f,.343f,.237f,.281f,-.019f},
        {2.728f,.419f,.278f,.327f,-.038f},
        {2.994f,.476f,.309f,.357f,-.054f},
        {3.297f,.519f,.337f,.388f,-.068f},
        {3.661f,.578f,.353f,.455f,-.079f},
        {4.189f,.610f,.373f,.536f,-.113f},
        {4.691f,.610f,.410f,.56f,-.124f}
    };
    int i=1;
    while(i<int(std::size(p))-1&&x>p[i].d)i++;
    auto a=p[i-1],b=p[i],before=p[max(0,i-2)],after=p[min(i+1,int(std::size(p))-1)];
    float w=b.d-a.d,t=sat((x-a.d)/w);
    Form da=(b-before)*(w/(b.d-before.d));
    Form db=(after-a)*(w/(after.d-a.d));
    return mix(a,b,sm(t))+da*(t*sq(1-t))-db*(sq(t)*(1-t));
}
inline V horn(float u,float a,int j){
    Form q=section(u);
    float sign=j?-1.f:1.f,sa=sinf(a),ca=cosf(a);
    float outside=max(0.f,ca);
    float x=u+(j?.042f:.0f)*ss(.76f,-.04f,u);
    float ht=j?q.l:q.h;
    float radial=sign*ht;
    float raised=outside*(1+.191f*(1-outside));
    float groove=.035f*gaussian((outside-.257f)*14.f)*ss(.81f,2.73f,u);
    float valve=ss(.038f,.187f,u);
    float gap=(.0016f+.0051f*ss(.014f,.732f,u))*(1-.61f*ss(2.947f,4.192f,u));
    float width=q.w*(j?.932f:.998f);
    float wear=ss(.875f,.032f,u);
    float asym=.0083f*sinf(8.31f*u+2.74f*sa)+.0078f*sinf(3.97f*u+4.1f*sa);
    float chip=gaussian((u-.216f)*47.f)*ss(.27f,.91f,sa)*ss(.617f,.026f,outside);
    float nick=gaussian((u-.457f)*73.f)*ss(.13f,.61f,sa)*ss(.71f,.027f,outside);
    float inset=gaussian((u-2.75f)/.438f)*gaussian((outside-.518f)*6.08f)*(!j);
    float bevel=1.f-.141f*ss(.12f,-.19f,ca);
    float w=width*(bevel-.143f*inset-groove+.08f*valve*outside+asym);
    float inside=min(0.f,ca);
    float y=q.g+radial*(raised+.040f*inside*inside)+sign*gap;
    y+=sign*(.0087f*chip+.0051f*nick+.0026f*wear*sinf(56.f*u+sa*3.8f)*outside);
    y+=.0034f*sinf(u*4.14f)*sa;
    float z=w*sa+.007f*sinf(u*2.24f)*ss(1.09f,.03f,u)+.007f*sq(u*.29f);
    return {x,y,z};
}
// Bring both inside edges to bear on the actual moulding, even through the
// swing. Sampling the first 1.7 mm of horn is sufficient for this narrow lip.
inline void seat(Strike& bird,float s){
    ShellPose cap=stole(s);
    V radial=biteDirection(cap);
    float alignment=max(.45f,-dot(bird.skull.y,radial));
    Strike fit=bird;fit.target=bitePoint(cap);fit.gap=.112f;
    for(int it=0;it<3;it++){
        fit.articulate();
        float dist[2]={.17f,.17f};
        for(int j=0;j<2;j++){
            for(int k=0;k<43;k++)for(int a=0;a<18;a++){
                V v=fit.jaw[j].at(horn(-.029f+k*.0041f,PI*(.427f+1.154f*a/17.f),j));
                V q=cap.to(v)/cap.D;
                float u=atan2f(q.y,q.x),r=sqrtf(q.x*q.x+q.y*q.y);
                V wall=shellwork::capPoint(u,{j?.4987f:.4635f,.031f,0},4);
                float gap=(r-sqrtf(wall.x*wall.x+wall.y*wall.y))*(j?1.f:-1.f);
                float dz=max(q.z-wall.z-.0242f,wall.z-q.z-.0224f);
                dist[j]=min(dist[j],max(gap,dz)*cap.D);
            }
        }
        fit.target-=radial*(.50f*(dist[1]-dist[0]));
        fit.gap=clip(fit.gap-(dist[0]+dist[1]+.0017f)/alignment,.069f,.186f);
    }
    float commit=ss(pinch-.087f,pinch,s);
    bird.target+=(fit.target-bitePoint(cap))*commit;
    bird.skull.nose=bird.target;
    bird.gap+=(fit.gap-.112f)*commit;
}
// A thin, translucent tomial edge over a darker core, hard growth lines,
// a slit running into the nasal groove, and lime wear concentrated on the tip.
inline void keratin(Texel& t){
    float u=t.u,v=t.v;
    int j=t.m.seed-9201;
    float a=cosf(v),lado=sinf(v),q=abs(lado);
    float c=max(0.f,a);
    float fine=ss(.026f,.0027f,t.pixel);
    float grain=noise(172.f*u,114.f*v,382)-.50f;
    float fibre=noise(u*4.4f+.59f*grain,v*86.4f+u*1.53f,8793);
    float wash=fb(u*3.46f+v*.68f,8.71f*v,91+j);
    float pore=fb(u*31.6f,v*25.4f,946+j);
    float longCut=noise(3.48f*u,132.5f*v+u*6.28f+wash*.49f,8121);
    float satin=noise(5.31f*u,53.07f*v+u*1.4f,9077);
    float flake=noise(71.1f*u+v*37.f,55.f*v,5624);
    float gap=ss(.12f,-.05f,a);
    float side=ss(.029f,.181f,c)*ss(.916f,.601f,c);
    float nick=ss(.582f,.898f,.23f*wash+.37f*pore+.52f*flake);
    float root=ss(2.47f,3.67f,u);
    float cut=ss(.456f,.962f,u+.138f*wash+.117f*pore+.053f*fibre+.143f*j-.272f*c);
    V dark=mix(rgb(30,23,20),rgb(73,64,54),.21f+.32f*wash+.31f*pore+.29f*satin);
    V orange=mix(rgb(203,79,18),rgb(246,164,34),sat(.173f+.468f*wash+.35f*satin+.149f*j));
    orange=mix(orange,rgb(176,57,21),.37f*root);
    V color=mix(dark,orange,cut);
    float culmen=ss(.739f,.998f,c)*(!j)*ss(3.61f,1.43f,u);
    color=mix(color,mix(rgb(54,42,28),rgb(117,73,34),root),.54f*culmen);
    float edge=ss(.018f,.047f,a)*ss(.157f,.052f,a);
    float tip=ss(1.43f,.184f,u);
    float blade=ss(.217f,.022f,c)*ss(-.071f,.031f,a);
    float bladeWear=blade*(.46f+.27f*satin+.21f*fibre)+edge*.23f;
    color=mix(color,mix(rgb(156,111,60),rgb(245,196,102),cut),sat(bladeWear)*.738f);
    float mark=ss(.762f,.957f,longCut)*ss(.35f,.67f,satin)*fine;
    float scuff=ss(.622f,.919f,.24f*wash+.42f*pore+.322f*flake+.292f*longCut-.103f);
    color=mix(color,rgb(217,199,167),sat(.486f*mark+.33f*scuff+.292f*nick*tip));
    color*=.872f+.12f*satin+.134f*(fibre-.38f)+.073f*(wash-.5f)+.184f*grain*fine;
    float band=gaussian((c-.249f-.032f*wash)*39.f)*side;
    color*=1-.329f*band*ss(.9f,2.7f,u);
    if(j==0&&u>1.39f&&u<3.57f){
        float u0=(u-2.757f)*2.462f;
        float h=(c-.537f-.091f*u0-.066f*cosf(2.3f*u0))*8.41f;
        float rad=u0*u0+h*h;
        color=mix(color,rgb(245,162,60),ss(2.347f,1.54f,rad)*.43f);
        color=mix(color,rgb(99,47,19),ss(1.561f,.879f,rad)*.86f);
        color=mix(color,rgb(24,14,12),ss(.963f,.494f,rad));
        color=mix(color,rgb(15,15,13),.53f*ss(.392f,.0f,h*h)*ss(1.432f,.047f,u0*u0));
        float fold=ss(.227f,.021f,abs(h-1.04f))*ss(1.2f,.51f,abs(u0));
        color+=V(.179f,.093f,.031f)*fold;
    }
    V inner=mix(rgb(43,22,18),rgb(155,63,38),ss(.43f,3.17f,u))*(.73f+.32f*wash);
    color=mix(color,inner,gap);
    t.c=color;
    V along=ortho(t.n),across=cross(t.n,along);
    t.n=un(t.n+(along*(.038f*(pore-.49f)+.037f*grain*fine)+across*(.052f*(fibre-.5f)+.043f*mark+.096f*(flake-.53f)*fine)));
    t.m.rough=.313f+.094f*pore+.109f*root-.062f*tip+.115f*scuff;
    t.m.wet=.224f+.403f*tip+.181f*gap;
    t.m.e+=color*((.096f+.029f*fibre)*cut*(1-.86f*gap)+.022f*tip);
}
inline PN skinPoint(const Axes& a,float x,float v,int j){
    V r=horn(x,v,j);
    V along=horn(x+.002f,v,j)-horn(x-.002f,v,j);
    V around=horn(x,v+.013f,j)-horn(x,v-.013f,j);
    V n=un(cross(around,along))*(j?-1.f:1.f);
    return {a.at(r),un(a.x*n.x+a.y*n.y+a.z*n.z),x,v};
}
inline void bill(Stage&g,const Strike& bird,int j){
    auto&basis=bird.jaw[j];
    M m(rgb(188,89,28),MATTE,9201+j,.37f,.31f,keratin);
    constexpr int halves=34,rows=137;
    PN prev[halves*2+1],row[halves*2+1];
    for(int i=0;i<=rows;i++){
        float t=float(i)/rows;
        float x=-.0298f+4.344f*(t*.178f+t*t*.822f);
        for(int k=0;k<=halves*2;k++){
            float angle=PI*(float(k)/halves-1.f);
            row[k]=skinPoint(basis,x,angle,j);
            if(i&&k){
                g.facet(prev[k-1],prev[k],row[k],m);
                g.facet(prev[k-1],row[k],row[k-1],m);
            }
        }
        std::copy(row,row+halves*2+1,prev);
    }
    // Dried salt, two dimples of water and the fresh sand on the leading edge.
    for(int i=0;i<118;i++){
        RNG r(key(i,j,3871));
        float u=(i<41?.052f+1.071f*sq(r()):r(.31f,3.5f));
        float v=(r.test(.86f)?1.f:-1.f)*r(.108f,1.538f);
        auto a=skinPoint(basis,u,v,j);
        float ra=r(.0019f,.0081f);
        bool live=i<22;
        if(live){
            float expose=bird.first?ss(peck-.014f,peck+.012f,g.s):1.f;
            ra*=expose*1.68f;
        }
        if(ra<.0002f)continue;
        if(i%11==3){
            auto m=shellwork::dropletInk(rgb(146,84,21),a.n,.62f);
            g.ell(a.p+a.n*(ra*.131f),V(ra*1.32f),m,10);
        }else{
            V col=mix(rgb(87,54,28),rgb(231,216,167),r(.19f,.998f));
            g.oval(a.p+a.n*(ra*.09f),basis.x*(ra*1.15f),basis.y*(ra*.78f),basis.z*ra,M(col,MATTE,111,.51f,.14f),6,4);
        }
    }
}
}
