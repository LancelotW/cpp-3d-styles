#pragma once
#include "embrace.h"
namespace quay {
// Lofts are in the pose's rotating frame. Cosine and sine describe a
// cross section, not the angle of the limb in the direction of travel.
template<class Function,class Dye>
inline void loom(Stage& g,int cols,int rows,Function profile,Dye colour,bool close=true){
    constexpr int limit=65;
    PN grid[limit*28];
    int width=cols+1;
    for(int j=0;j<=rows;j++)for(int i=0;i<width;i++){
        float u=float(i)/cols,v=float(j)/rows;
        grid[i+width*j]={profile(i,j,u,v),0,u,v};
    }
    for(int j=0;j<=rows;j++)for(int i=0;i<width;i++){
        int l=i?i-1:close?cols-1:0,r=i==cols?close?1:cols:i+1;
        V a=grid[r+width*j].p-grid[l+width*j].p,
          b=grid[i+width*min(j+1,rows)].p-grid[i+width*max(0,j-1)].p;
        grid[i+width*j].n=unit(cross(a,b),Y);
    }
    for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
        auto a=&grid[i+width*j];M m=colour(i,j);
        g.facet(a[0],a[1],a[width],m);
        g.facet(a[width],a[1],a[width+1],m);
    }
}
struct Band{float along,wide,high=1.f,drift=0;};
template<int N>
inline void limb(Stage&g,V a,V b,V side,float size,int n,const Band(&section)[N],M m){
    V pole=un(b-a),width=unit(along(side,pole),ortho(pole)),f=cross(pole,width);
    loom(g,n,N-1,[&](int,int j,float u,float){
        Band s=section[j];float a1=u*TAU;
        return mix(a,b,s.along)+(width*(cosf(a1)*s.wide)+f*(s.drift+sinf(a1)*s.wide*s.high))*size;
    },[&](int,int){return m;});
}
inline void wash(Texel&t){
    // A trace of light scattered back from the tossing, copper-coloured
    // sea. It catches old cloth and the profiles of fingers and jowls.
    float fres=sq(1.f-sat(dot(t.n,t.view)));
    float rim=.25f+.75f*sat(dot(t.n,un(V(.52f,.727f,-.59f)))+.2f);
    float sun=t.m.a;
    if(t.m.k==LINEN){
        float grain=fb(t.u*13.74f,t.v*7.261f,t.m.seed);
        float stain=ss(.329f,.163f,grain);
        float crease=sin(48.13f*t.u+.891f*cosf(t.v*7.81f));
        t.c*=.764f+.371f*grain+.048f*crease-.151f*stain;
        t.c=mix(t.c,V(luma(t.c)),.047f+.076f*stain);
    }
    t.e+=V(1.f,.686f,.428f)*(t.c*(sun*(.234f+.21f*t.n.y))+(t.c+.042f)*(sun*2.f*fres*rim));
    if(t.m.k==SKIN){t.rough=.64f;t.thin=.18f;}
}
struct Dyes {
    M cloth,wrap,belt,trim,skin,hair,sole,lining,shadow,plait;
    bool hood,band,mantle,shorter;
    Dyes(const Figure& a){
        bool mother=a.id==0,daughter=a.id==1;
        int q=a.id+812;
        const V cloths[]={rgb(170,132,92),rgb(203,178,134),rgb(121,108,70),rgb(121,74,51),
            rgb(174,154,121),rgb(178,98,57),rgb(117,137,138),rgb(142,126,98),rgb(213,197,159),rgb(167,152,132)};
        const V wraps[]={rgb(111,38,26),rgb(124,95,73),rgb(67,82,89),rgb(158,95,50),rgb(179,149,99),rgb(64,74,60)};
        V base=mother?rgb(245,225,181):daughter?rgb(230,163,68):cloths[(q*7)%10];
        V drape=mother?rgb(162,50,36):daughter?rgb(167,69,38):wraps[(q*5)%6];
        V skin=mix(rgb(132,74,44),rgb(190,123,78),h(q,2));
        if(a.id>=2&&a.id<7){
            base=mix(base,V(luma(base)),.319f)*.644f;
            drape=mix(drape,V(luma(drape)),.231f)*.741f;
        }
        if(daughter)skin=rgb(201,127,77);
        if(mother)skin=rgb(171,98,65);
        float bounce=mother?.151f:daughter?.153f:.034f;
        cloth=M(base,LINEN,q,bounce,0,wash);
        wrap=M(drape,LINEN,q+231,bounce*1.26f,0,wash);
        shadow=M(drape*.504f,LINEN,q+312,bounce*.63f,0,wash);
        lining=M(base*.477f,LINEN,q+123,bounce*.84f,0,wash);
        belt=M(rgb(95,56,29),LEATHER,q+417,bounce*.61f,0,wash);
        trim=M(mother?rgb(125,44,31):base*.427f,LINEN,q+111,bounce*.69f,0,wash);
        this->skin=M(skin,SKIN,q+1,bounce*.854f,0,wash);
        hair=M(rgb(45,31,23)*(.605f+.903f*h(q,58)),SKIN,q+17,bounce*.619f,0,wash);
        plait=M(hair.c*2.147f,SKIN,q+4,bounce*.543f,0,wash);
        sole=M(rgb(67,39,24),LEATHER,q+61,bounce*.38f,0,wash);
        hood=mother||(!daughter&&h(a.id,94)<.25f);
        mantle=mother||(!daughter&&h(a.id,53)<.473f);
        band=mother||(!daughter&&h(a.id,21)<.369f);
        shorter=daughter||(!mother&&h(a.id,597)<.649f);
    }
};
struct Wardrobe {
    Stage& g;
    const Figure& a;
    Axes head,hip,chest;
    Dyes d;
    float t,k,w,phase;
    bool close,child;
    int n,m;
    Wardrobe(Stage& g,const Figure& a):g(g),a(a),head(a.head),hip(a.hip),chest(a.chest),d(a),
        t(a.t),k(a.k),w(a.k*a.body),phase(a.id*7.317f),close(a.id<=1),child(a.child),n(close?16:7),m(close?48:15){}
    void flesh(){
        // A small silhouette of a brow and a bridged nose. Eyelids are
        // in the shade of the hair. No painted eyes at this distance.
        float l=a.face;
        V p=head.p;
        g.cyl(chest.P(0,-.016f*k,-.018f*k),head.P(0,.093f*l,-.016f*l),k*.065f,d.skin,n,.055f*l);
        if(!close){
            g.oval(p+head.u*(.114f*l),head.r*(l*.084f),head.u*(l*.121f),head.f*(l*.106f),d.skin,8,5);
            g.oval(head.P(0,.158f*l,-.029f*l),head.r*(.096f*l),head.u*(.094f*l),head.f*(.105f*l),d.hood?d.wrap:d.hair,9,5);
            if(d.hood)g.oval(head.P(0,.078f*l,-.09f*l),head.r*(.078f*l),head.u*(.108f*l),head.f*(.065f*l),d.wrap,8,4);
            return;
        }
        struct Ring{float y,x,back,front;};
        constexpr Ring skull[]={{-.008f,.008f,.041f,.066f},{0,.037f,.006f,.089f},{.027f,.065f,-.044f,.094f},
            {.044f,.073f,-.082f,.092f},{.077f,.081f,-.101f,.091f},{.091f,.084f,-.111f,.091f},
            {.111f,.082f,-.118f,.084f},{.127f,.087f,-.12f,.094f},{.159f,.089f,-.116f,.09f},
            {.198f,.073f,-.098f,.071f},{.222f,.049f,-.067f,.045f},{.235f,.002f,-.013f,-.01f}};
        M shade=d.skin;shade.c*=child?.757f:.653f;shade.a*=.291f;
        loom(g,24,11,[&](int,int j,float u,float){
            float v=u*TAU;Ring s=skull[j];
            float x=cosf(v)*s.x,y=s.y,z=mix(s.back,s.front,.5f+.5f*sinf(v));
            if(j>=4&&j<=6)z+=(j==4?.022f:j==5?.016f:.009f)*q8(q4(sat(sinf(v))));
            return head.P(V(x,y,z)*l);
        },[&](int,int j){return j>8?d.hair:shade;});
        for(int sign:{-1,1}){
            g.oval(head.P(V(sign*.081f,.089f,-.018f)*l),head.r*(.011f*l),head.u*(.024f*l),head.f*(.014f*l),d.skin,7,5);
        }
        // Uneven, broken hairline. The child's curls make a quite
        // different outline to the older woman's wound braid.
        g.oval(head.P(V(0,.155f,-.019f)*l),head.r*(.093f*l),head.u*(.093f*l),head.f*(.114f*l),d.hair,n,9);
        RNG r(4197+a.id);
        for(int i=0;i<(child?49:24);i++){
            float az=i*2.39996f,lat=r(-.421f,.964f),q=sqrtf(1.f-lat*lat),h=r(.014f,.029f);
            float front=q*sinf(az);
            if(!child&&front<.37f)continue;
            V rel(.091f*q*cosf(az),.159f+.085f*lat-.061f*sat(-front)+.036f*sat(front),-.021f+.106f*front);
            g.oval(head.P(rel*l),head.r*(h*l),head.u*(h*l*1.22f),head.f*(h*l*.991f),r.test(.198f)?d.plait:d.hair,7,4);
        }
        if(!child){
            g.oval(head.P(V(0,.127f,-.122f)*l),head.r*(.069f*l),head.u*(.077f*l),head.f*(.067f*l),d.hair,n,9);
            // Cloth drawn around the back of the head and off to one
            // shoulder, with a visible rolled edge and a little pleat.
            // Wool on top of the head follows the rounded skull. The
            // rolled selvage shades the forehead and the far cheek.
            loom(g,34,9,[&](int,int,float u,float v){
                float a=TAU*u,excess=.211f*cosf(a*3.0f)-.097f*cosf(a*5.f);
                float polar=(.046f+v*(1.731f-.691f*sinf(a)+excess*.263f));
                float folds=.009f*(sinf(a*6+v*1.166f)+.43f*cosf(a*11.f))*v;
                float x=(.111f+folds)*cosf(a)*sinf(polar);
                float y=.133f+.136f*cosf(polar)-.005f*sinf(a*3.f);
                float z=-.032f+(.14f+.64f*folds)*sinf(a)*sinf(polar);
                return head.P(V(x,y,z)*l);
            },[&](int,int j){return j==7?d.shadow:d.wrap;});
            loom(g,25,10,[&](int,int,float u,float v){
                float theta=(u-.5f)*(PI*1.206f-.242f*v);
                float rad=(.113f+.009f*cosf(3*theta)+.018f*v);
                V h=head.P(V(rad*sinf(theta)+.014f*v, .181f-.122f*v+.009f*abs(theta)-.009f*cosf(theta*3),-.027f-rad*1.452f*cosf(theta)-.029f*v)*l);
                V q=chest.P((u-.5f)*.42f*w,.023f*k-.056f*k*cosf(theta),-.055f*k-.117f*k*cosf(theta));
                return mix(h,q,ss(.44f,1.006f,v));
            },[&](int i,int j){return i==1||j==2?d.shadow:d.wrap;},false);
        }
    }
    void armMesh(int j){
        float sign=side(j);
        V e=a.elbow[j],r=a.wrist[j],f=a.arm[j],p=a.hand[j],s=chest.r;
        if(!close){
            g.cyl(mix(f,e,.361f),e,.059f*w,d.skin,6,.045f*w);
            g.cyl(e,r,.046f*w,d.skin,6,.031f*w);
            g.cyl(f-chest.r*(sign*.025f*k),mix(f,e,.48f),.081f*w,d.cloth,7,.097f*w);
            g.ell(p,V(.045f,.064f,.052f)*w,d.skin,6);g.cyl(r,p,.029f*w,d.skin,5);return;
        }
        constexpr Band upper[]={{-.13f,.022f},{.047f,.075f},{.301f,.068f},{.612f,.060f},{.941f,.044f},{1.06f,.039f},{1.106f,.017f}};
        constexpr Band lower[]={{-.098f,.032f},{.043f,.044f},{.201f,.046f},{.385f,.044f},{.816f,.029f},{1.08f,.028f}};
        limb(g,mix(f,e,.33f),e,s,.942f*w,12,upper,d.skin);
        limb(g,e,r,s,w,11,lower,d.skin);
        V axis=un(e-f),left=unit(along(chest.f,axis),ortho(axis)),bottom=cross(axis,left);
        loom(g,26,7,[&](int,int j,float u,float v){
            float angle=TAU*u,depth=(.098f+.009f*v+.011f*sinf(angle*6.f+v*2.77f));
            V outside=(left*cosf(angle)+bottom*sinf(angle));
            float hang=(.035f+.14f*v)*sat(-outside.y+.17f);
            float q=ss(.0f,.41f,v);
            V start=f-chest.r*(sign*k*.108f)+chest.u*(.017f*k);
            float d=(j==0?.794f:j==1?.967f:1.f);
            return mix(start,mix(f,e,.439f+.038f*cosf(angle)),v)+outside*(depth*d*w)-Y*(hang*.263f*w*q);
        },[&](int,int v){return v==6?d.lining:d.cloth;});
        // Tapered palms with separated terminal fingers. One hand opens
        // into a broad silhouette only after it has relinquished the child.
        V ahead=unit(p-r,-Y),axisHand=unit(mix(a.finger[j],ahead,.44f),ahead);
        float open=(a.id==0&&j==0)?ss(3.527f,3.823f,t):child?.381f:.193f;
        V wide=unit(along(mix(s,chest.u,.21f),axisHand),ortho(axisHand));
        V normal=cross(wide,axisHand);
        V middle=mix(r,p,.717f);
        g.oval(middle,wide*(.04f*w),ahead*(.065f*k),normal*(.024f*w),d.skin,n,8);
        g.cyl(r,p,.025f*w,d.skin,9,.029f*w);
        V tip=p+axisHand*(.021f*k);
        for(int i=0;i<4;i++){
            float d0=(i-1.5f)/1.5f;
            V a0=p+wide*(.024f*d0*w);
            V end=tip+wide*(.032f*d0*w*(1+open*.541f))+axisHand*((.035f+.022f*open-.009f*sq(d0))*k)-normal*(.028f*(1-open)*k);
            V hinge=mix(a0,end,.49f)+normal*((1-open)*.017f*w);
            g.cyl(a0,hinge,.012f*w,d.skin,6,.009f*w);
            g.cyl(hinge,end,.009f*w,d.skin,6,.006f*w);
        }
        g.cyl(middle-wide*(.017f*sign*w),tip-wide*((.041f+.021f*open)*sign*w)-normal*(.021f*w),.017f*w,d.skin,8,.011f*w);
    }
    void legMesh(int j){
        const Foot& b=a.shoe[j];
        V r=cross(b.up,b.dir);
        V p=a.thigh[j],e=a.knee[j],o=b.ankle;
        if(!close){
            if(d.shorter)g.cyl(mix(p,e,.561f),e,.073f*w,d.skin,6,.063f*w);
            g.cyl(e,o,.062f*w,d.skin,6,.034f*w);
            g.oval(b.point(0,.043f*k,.057f*k),r*(.048f*w),b.up*(.052f*k),b.dir*(.117f*k),d.sole,7,4);
            return;
        }
        constexpr Band upper[]={{-.132f,.047f},{.041f,.103f,1.14f},{.22f,.102f,1.19f},{.67f,.078f,1.153f},{.924f,.067f},{1.026f,.064f},{1.121f,.023f}};
        constexpr Band lower[]={{-.084f,.049f},{.013f,.063f},{.17f,.058f,1.14f},{.299f,.060f,1.28f,.011f},{.501f,.051f,1.23f,.007f},{.751f,.035f,1.14f},{.891f,.031f},{1.088f,.034f}};
        // Only the portion below the short tunic can be seen. Omitting
        // hidden skin is also what keeps the inner thigh out of a fold
        // when one knee drives much farther forward than the other.
        if(d.shorter)limb(g,mix(p,e,.724f),e,hip.r,w*.731f,n,upper,d.skin);
        limb(g,d.shorter?e:mix(e,o,.139f),o,r,w,n,lower,d.skin);
        float scale=a.height;
        struct Last{float z,x,h;};
        constexpr Last shoes[]={{-.054f,.011f,.052f},{-.046f,.031f,.094f},{-.025f,.038f,.108f},{.031f,.041f,.093f},{.074f,.046f,.068f},{.118f,.048f,.046f},{.154f,.043f,.039f},{.169f,.019f,.03f}};
        loom(g,14,7,[&](int,int j,float u,float){
            Last q=shoes[j];float c=cosf(TAU*u),s=sinf(TAU*u);
            float y=(s<-.391f?0:q.h*(.391f+s)/1.391f);
            return b.point(c*q.x*w,y*scale,q.z*scale);
        },[&](int i,int j){return !child&&(i>=7||j==4)?d.sole:d.skin;});
        // Rounded toes close both ends of the last. They become
        // silhouettes when the child's shins swing toward the lens.
        for(int i:{0,7}){
            auto end=shoes[i];
            g.oval(b.point(0,.39f*end.h*scale,end.z*scale),r*(end.x*w),
                   b.up*(.414f*end.h*scale),b.dir*(.012f*scale),child?d.skin:d.sole,8,5);
        }
        if(!child){
            V a0=b.point(-.041f*w,.019f*k,.122f*k),a1=b.point(.041f*w,.019f*k,.122f*k);
            V b0=b.point(-.031f*w,.071f*k,.029f*k),b1=b.point(.031f*w,.071f*k,.029f*k);
            g.cyl(a0,b1,k*.008f,d.belt,6);g.cyl(a1,b0,k*.008f,d.belt,6);
        }
    }
    void tunic(){
        // The belt is a separate compression zone. Gathered fabric bridges
        // the turning rib cage to the pelvis, with the long warp caught up
        // on the leading knee and lifted at the back by the headwind.
        struct S{float z,w,b,hang;};
        constexpr S upper[]={
            {-.066f,.197f,.161f,-.01f},{.046f,.191f,.152f,-.009f},{.111f,.165f,.124f,-.021f},
            {.147f,.151f,.117f,-.008f},{.163f,.155f,.121f,.0f},{.189f,.191f,.151f,-.03f},
            {.221f,.174f,.152f,-.032f},{.303f,.188f,.161f,-.021f},{.379f,.203f,.171f,-.019f},
            {.458f,.223f,.142f,-.026f},{.503f,.205f,.109f,-.035f},{.516f,.153f,.093f,-.031f},
            {.532f,.086f,.074f,-.042f},{.534f,.058f,.048f,-.043f}};
        int rings=close?13:7;
        constexpr int shortMap[]={0,2,3,5,8,9,11,13};
        float neck=child?.449f:.498f;
        loom(g,m,rings,[&](int,int j,float u,float){
            int row=close?j:shortMap[j];auto b=upper[row];
            float z=b.z*neck/.498f;
            float angle=u*TAU;
            float c=cosf(angle),s=sinf(angle);
            float fade=ss(.112f,.384f,z),top=ss(.294f,.493f,z);
            V width=un(mix(hip.r,chest.r,fade)),f=un(mix(hip.f,chest.f,fade));
            V anchor=mix(hip.P(0,z*k,0),chest.P(0,k*(z-neck),0),ss(.061f,.472f,z));
            float hem=(.008f+.006f*sat(s))*sinf(angle*11.f+.473f*cosf(z*21.4f)+phase);
            hem+=.007f*sinf(angle*17.f-.894f*z)+.004f*cosf(angle*4.f+phase);
            float roll=hem*(row==3||row==4?.144f:1.f);
            V point=anchor+width*((b.w+roll)*c*w)+f*(s*(b.b+roll)*w);
            point+=chest.u*((b.hang*sq(s)+.006f*cosf(angle*4+phase))*k);
            point+=chest.f*((.012f*sat(s)+.003f)*fade*w);
            return point+chest.u*(.009f*w*c*top);
        },[&](int i,int j){
            int row=close?j:shortMap[j];
            if(row==3)return d.belt;
            if(row==12)return d.trim;
            if(d.band&&(i==int(m*.14f)||i==int(m*.35f)))return d.trim;
            return d.cloth;
        });
        int pieces=close?13:5;
        V width=hip.r,dir=hip.f;
        float length=child?.34f:d.shorter?.383f:close?.578f:.579f;
        float wobble=.027f*sinf(t*8.3f+phase)*sat(abs(a.speed)*.3f);
        V breeze=R*.19f+D*.31f;
        loom(g,m,pieces,[&](int,int j,float u,float v){
            float ang=u*TAU,c=cosf(ang),s=sinf(ang);
            auto edge=[&](int n){
                V p=a.thigh[n],knee=a.knee[n],o=a.shoe[n].ankle;
                float along=(v*(length+.048f)-.055f)*k;
                float q=along/(.456f*a.height);
                return q<1.f?mix(p,knee,q):mix(knee,o,min(1.f,(q-1)*1.062f));
            };
            V l=edge(0),r=edge(1),mid=mix(l,r,.5f);
            V d=(r-l)*.5f;
            V axis=width*c+dir*s;
            float mask=ss(.01f,.976f,v);
            float blend=sat(dot(plane(d),axis)*3.91f/max(.17f,w)+.5f);
            float carry=mix(c,2*sm(blend)-1,ss(.0f,.412f,v)*.94f);
            float pick=ss(.0f,.5f,v)*ss(1.09f,.732f,v);
            V point=mid+d*carry;
            float rad=.143f+.015f*mask-.006f*pick;
            float stretch=1.f-.317f*sq(c)*(1.f-.667f*mask);
            float amplitude=.010f+.021f*ss(.09f,1.014f,v);
            float fold=ang*11.f+.517f*sinf(5*ang+1.7f*v)+.713f*sin(ang*3.0f+v*3.741f+t*4.09f)*mask+phase;
            float ripple=amplitude*(.713f*cosf(fold)+.392f*cosf(ang*16.f-v*1.71f+phase));
            float dy=(.017f*sinf(ang*5.f+.41f*t)+.029f*sinf(ang*2+3.571f*t+phase)+.023f*sq(c))*mask;
            V tail=breeze*mask*.16f+dir*(wobble*mask-.158f*mask*ss(.67f,-.43f,s)*sat(abs(a.speed)*.221f));
            point+=axis*((rad+ripple)*w*stretch);
            point-=Y*(.029f*w*pick);
            point+=Y*(dy*k)+tail*k;
            if(j==pieces)point+=Y*(.008f*w*sin(6*ang+4.481f*t));
            return point;
        },[&](int,int j){
            if(j==pieces-2&&close)return d.trim;
            if(j==pieces-1)return d.lining;
            return d.cloth;
        });
    }
    void cloak(){
        if(!d.mantle&&!d.hood)return;
        // The palla comes across the back, clears the elbow at the turn,
        // and trails to the inshore side. Sample the motion at the earlier
        // time that each successive length of the trailing edge went taut.
        int width=close?20:6,rows=close?16:5;
        loom(g,width,rows,[&](int,int,float u,float v){
            float j=u*2.f-1.f;
            float slouch=.027f*(1-j*j);
            V tie=chest.P(-.024f*w+.203f*w*j,(.027f-slouch-.021f*j)*k,(-.132f+.061f*sq(j))*w);
            V peak=chest.P((-.051f+.187f*j)*w,(-.344f-.094f*j)*k,(-.206f+.047f*sq(j))*w);
            float tail=ss(.241f,1.f,v);
            float q=v*(.766f+.226f*u);
            float elapsed=clip(t-.136f*q,-.4f,7.993f);
            float retreat=close?track(elapsed)-track(t):-.33f*v;
            V drag=close?D*retreat:-hip.f*(.264f*v*k);
            V air=R*((.118f+.067f*sinf(4.37f*t+phase-v*5.76f))*v*k);
            float s1=5.f*u+v*3.961f-7.13f*t+phase;
            V trailing=hip.P(w*(-.104f+j*.192f),(-.187f+.073f*j)*k,-.157f*w);
            trailing+=drag*.832f+air+.069f*w*D;
            trailing+=Y*((.097f*cosf(s1)+.085f+.061f*sinf(4.453f*t+u*3.717f))*k);
            V p=mix(mix(tie,peak,ss(0,.551f,v)),trailing,tail);
            float fold=.016f*cosf(7.5f*PI*u+.69f*sin(s1)+phase)+.017f*cosf(15.717f*u+2.28f*v);
            p+=chest.f*(w*fold);
            p+=Y*(w*tail*.019f*sinf(s1*1.4f));
            return p;
        },[&](int i,int j){return (i==width-2||j==rows-2||i==0)&&close?d.shadow:d.wrap;},false);
        // A wide fold over the left shoulder, descending toward the belt.
        loom(g,close?11:4,close?13:5,[&](int,int,float u,float v){
            float theta=PI*(2.116f*v-.524f);
            float m=sat((v-.34f)/.66f),q=sm(m);
            V a=chest.P((-.152f+(u-.5f)*.157f)*w,k*(.074f*cosf(theta)-.019f),w*.132f*sinf(theta));
            V p=mix(chest.P((-.148f+.173f*(u-.5f))*w,-.078f*k,.132f*w),hip.P((.094f+.125f*(u-.5f))*w,.158f*k,.106f*w),m);
            p+=chest.f*(.052f*w*sin(PI*m));
            p+=chest.u*((u-.5f)*q*.137f*w);
            return mix(a,p,ss(.304f,.48f,v))+chest.f*(.011f*w*sinf(5.7f*PI*u+v*1.708f));
        },[&](int i,int){return i==0&&close?d.shadow:d.wrap;},false);
    }
    void dress(){
        for(int j=0;j<2;j++){legMesh(j);armMesh(j);}
        tunic();flesh();cloak();
    }
};
}
