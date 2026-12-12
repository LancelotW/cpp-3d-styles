#pragma once
#include "boardwalk.h"
namespace summer {
namespace verdeggiare {
constexpr M olive{113,133,79,MATTE}, holly{50,95,70,MATTE}, dark{34,77,63,MATTE};
constexpr M sunlit{154,166,84,MATTE}, jade{66,126,92,MATTE}, lemon{210,148,52,MATTE};
constexpr M dates{182,104,38,MATTE}, trunk{141,98,64,WOOD}, knot{92,69,49,WOOD};
inline void tub(V p,float w,float ht,int style,int quality){
    V top=p+Y*ht;
    int n=quality?14:9;M m=style?warm:mattone;
    lathe(p,Y,X,m,{{.71f*w,0},{.72f*w,.081f*ht},{.648f*w,.144f*ht},
             {.723f*w,.25f*ht},{.915f*w,.73f*ht},{.961f*w,.761f*ht},{w,.913f*ht},{.99f*w,ht},
             {.84f*w,ht},{.849f*w,ht*.819f}},n);
    disc(top-Y*.069f*ht,X*(w*.867f),Z*(w*.867f),knot,n);
    rod(p+Y*(ht*.778f),p+Y*(ht*.849f),w*.971f,w*(.999f),style?verde:crema,n,false);
    if(quality)rod(p+Y*(ht*.198f),p+Y*(ht*.227f),w*.708f,w*.726f,style?verde:crema,n,false);
}
inline void spike(V p,float radius,float height,int seed,bool thick=false){
    Tin rng(seed);
    int n=thick?30:14;
    for(int i=0;i<n;i++){
        float a=i*2.399963f+.17f*seed,b=i/float(n-1);
        V D=horizontal(a),W=cross(D,Y);
        float r=radius*rng.r(.7f,1.16f)*(1-.83f*b);
        float h=height*(.32f+.68f*b)*rng.r(.73f,1.14f);
        float w=rng.r(.105f,.241f)*radius;
        V mid=p+D*(.42f*r)+Y*(.816f*h);
        V A=mid+W*w,B=mid-W*w,C=mid-D*w*.568f,
          T=p+D*r+Y*h;
        M m=glaze(jade,olive,rng.r(.15f,.91f))*rng.r(.844f,1.073f);
        tri(p,A,C,m*.862f);tri(p,C,B,m);tri(A,C,T,m*.921f);tri(B,C,T,m*1.16f);
        if(thick)line(A,T,.0028f,sunlit);
    }
}
// The pair at the entrance to the grandstand are variegated agaves.
// Low leaves bow over the rim. The inner lances stand almost upright.
inline void agave(V p,float width,float height,int seed){
    Tin rng(seed);
    constexpr M wax{101,157,137,MATTE},margin{220,201,111,MATTE};
    for(int i=0;i<23;i++){
        float a=i*2.399963f+.173f*seed,u=i/22.f;
        V D=horizontal(a),W=cross(Y,D);
        float sail=width*(1.1f-.974f*u)*rng.r(.84f,1.08f);
        float reach=height*(.292f+.708f*u)*rng.r(.857f,1.123f);
        float broad=width*rng.r(.113f,.193f)*(1-.464f*u);
        float yaw=rng.r(-.331f,.332f);
        M m=glaze(jade,wax,rng.r(.01f,.947f))*rng.r(.795f,1.004f);
        auto leaf=[&](float t,float v){
            float st=sinf(piS*t),crossing=(.287f+.756f*t)*t;
            V base=p+D*(sail*crossing)+Y*(t*reach+st*(.41f*sail+.048f*reach));
            V normal=unit(D*(reach+.44f*sail*cosf(piS*t))-Y*(sail*(.287f+1.512f*t)));
            float radius=broad*(.21f*(1-t)+.813f*powf(range(st),.71f));
            return base+W*(sail*yaw*t*t+v*radius)+normal*(radius*(.241f*(1-std::abs(v))+.071f*v));
        };
        int count=5;
        for(int j=0;j<count;j++){
            float t=j/float(count),q=(j+1.f)/count;
            for(float s:{-1.f,1.f}){
                float band=.873f*s;
                quad(leaf(t,0),leaf(t,band),leaf(q,band),leaf(q,0),m*(s<0?.897f:1.04f));
                quad(leaf(t,band),leaf(t,s),leaf(q,s),leaf(q,band),glaze(m,margin,.697f));
            }
        }
    }
}
// Zonal geraniums. A little woody fork grows from the soil. The fan
// leaves turn round the stems and have a darker horseshoe on the blade.
inline void geranium(V root,float rad,int seed){
    Tin rng(seed);
    V trunk=root+Y*(rad*.246f);
    banded(root-Y*.016f,trunk,.021f,.012f,dark,7);
    auto blade=[&](V heel,V dir,float length,float pitch,M m,int index){
        V longWay=unit(dir+Y*pitch),side=unit(cross(Y,longWay));
        V axis=unit(cross(longWay,side));
        V heart=heel+longWay*(length*.371f)+axis*(length*.079f);
        constexpr int steps=14;
        auto rim=[&](int u){
            float a=u*(turnS/steps);
            float v=cosf(a),d=sinf(a),w=(u%2?.893f:1.f)*(.934f+.128f*grainS(u%steps,index,seed));
            float fall=.079f*v-.11f*std::abs(d)+.047f*sinf(3*a+index);
            return heel+length*((longWay*(.51f+.494f*v*w)+side*(.512f*d*w))+axis*fall);
        };
        V last=rim(0);
        for(int u=1;u<=steps;u++){
            V next=rim(u);
            M paint=m*(u%2?.924f:1.041f);
            if(index%3==0&&(u<6||u>9)){
                V a=mix(heart,last,.55f),b=mix(heart,next,.55f);
                V c=mix(heart,last,.689f),d=mix(heart,next,.689f);
                tri(heart,a,b,paint);
                quad(a,b,d,c,glaze(paint,dark,.502f));
                quad(c,d,next,last,paint);
            }else tri(heart,last,next,paint);
            last=next;
        }
        line(heel,heart,.004f,m*.843f);
    };
    for(int i=0;i<15;i++){
        float u=(i+.5f)/15.f,turn=2.4f*i+.15f*seed;
        V d=horizontal(turn);
        float reach=(.562f-.423f*u)*rng.r(.763f,1.03f);
        V node=root+rad*(d*reach+Y*(.146f+.627f*u+rng.r(-.027f,.047f)));
        V base=mix(root,trunk,rng.r(.23f,1.f));
        V elbow=mix(base,node,.591f)+Y*(rad*.082f);
        banded(base,elbow,.0084f,.0069f,dark,5);
        banded(elbow,node,.0069f,.0044f,jade,5);
        for(int j=0;j<3;j++){
            float shift=(j-1)*1.189f+rng.r(-.21f,.21f);
            M m=glaze(holly,olive,rng.r(.025f,.887f))*rng.r(.88f,1.14f);
            blade(node,horizontal(turn+shift),rad*rng.r(.249f,.413f),rng.r(-.617f,.951f),m,3*i+j);
        }
        if(i%2==1)continue;
        V q=node+Y*rad*rng.r(.194f,.337f)+d*(.213f*rad);
        banded(node,q,.0053f,.0038f,jade,5);
        V axis=unit(d+Y*rng.r(.57f,1.074f)),R=unit(cross(Y,axis)),U=cross(axis,R);
        M petals=glaze(cinnabar,rose,rng.r(.054f,.561f));
        for(int j=0;j<5;j++){
            float a=j*2.4f;
            V c=q+(R*cosf(a)+U*sinf(a))*(j?.052f:0.f)+axis*(j?.018f:.055f);
            line(q,c,.0052f,holly);
            float size=rng.r(.033f,.047f);
            M m=petals*rng.r(.857f,1.146f);
            for(int l=0;l<5;l++){
                float az=turnS*l/5+a;
                V e=R*cosf(az)+U*sinf(az),w=U*cosf(az)-R*sinf(az);
                V shoulder=c+(e*.705f+axis*.219f)*size,tip=c+(e+axis*.411f)*size;
                tri(c,shoulder+w*(size*.52f),tip,m*.936f);
                tri(c,tip,shoulder-w*(size*.52f),m*1.11f);
            }
            V k=c+axis*.004f;
            tri(k-R*.008f,k+R*.008f,k+U*.011f,miele);
        }
    }
}
struct Phoenix {
    V p,drift;
    float height,s;
    int seed,detail;
    const Workshop& a;
    V spine(float t)const{
        return p+Y*(height*t)+drift*(t*(1.32f-t*.32f))+cross(Y,drift)*(.23f*sinf(t*piS));
    }
    float radius(float v)const{
        return s*(.171f+.111f*powf(range(1-v),8.f)+.077f*ease((v-.755f)/.25f)+.009f*sinf(v*9.233f));
    }
    // Successive leaf scars are half a diamond out of register. Each
    // projecting shoe casts a short shadow on the scale immediately below.
    void stem()const{
        int slices=detail?12:9,rows=std::max(9,int(height*(detail?4.1f:2.8f)));
        for(int i=0;i<rows;++i){
            float u=i/float(rows),v=(i+1.f)/rows;
            V lo=spine(u),hi=spine(v);
            float r=radius(u),q=radius(v);
            float a0=piS*i/slices+seed*.174f;
            M bark=glaze(trunk,knot,.39f*grainS(i,seed,4));
            for(int j=0;j<slices;++j){
                float a=a0+turnS*j/slices,b=a+piS/slices,c=b+piS/slices;
                V P=lo+horizontal(a)*r,Q=lo+horizontal(c)*r,R=hi+horizontal(b)*q,T=hi+horizontal(b+turnS/slices)*q;
                float value=grainS(i,j,seed);
                V K=P*.222f+Q*.222f+R*.556f+horizontal(b)*s*(.023f+.034f*value);
                M scale=bark*(.92f+.203f*value);
                tri(P,Q,K,scale*.799f);tri(Q,R,K,scale*1.12f);tri(P,R,K,scale*.98f);
                tri(Q,T,R,bark*.83f);
            }
        }
        if(detail){
            for(int i=0;i<15;i++){
                float y=.834f+i*.0101f;
                V p=spine(y);V v=horizontal(2.4f*i);
                V w=cross(Y,v);V q=p+v*(radius(y)+.091f);
                tri(p+w*.087f,q+Y*.228f,p-w*.087f,trunk*1.2f);
            }
        }
    }
    void frond(int k,int count)const{
        // A long, dropping rachis carries opposed folded leaflets. The
        // distal tips lag behind the air current; the petioles stay put.
        Tin rng(seed*647+k*103);
        float u=(k+.1f)/count,angle=2.39996323f*k+seed*.53f+rng.r(-.093f,.093f);
        float time=a.t;
        V D=horizontal(angle),W=cross(D,Y);
        float span=s*(2.88f-1.301f*u*u)*rng.r(.848f,1.098f);
        float pitch=(1.075f+.793f*u)*rng.r(.875f,1.036f);
        float fall=(1.707f-.955f*u)*rng.r(.923f,1.082f);
        float kink=rng.r(-.51f,.51f);
        V start=spine(.954f)+D*(.127f*s)+Y*(.351f*u*s);
        float wave=2.008f*time+angle*2.17f+p.x*.23f;
        float surge=.038f*sinf(wave)+.021f*sinf(.65f*wave+.37f*time);
        auto core=[&](float t){
            float e=t*t;
            return start+D*(span*(1.125f*t-.125f*e))
              +Y*(span*(pitch*t-fall*e))+W*(s*kink*e)
              +V{.853f,.073f,.443f}*(e*s*(surge+.014f*sinf(wave-3.27f*t)));
        };
        int n=detail==2?23:detail?17:12;
        M colour=glaze(holly,olive,.29f+rng.r(-.27f,.36f)+u*.16f);
        if(k%5==0)colour=glaze(colour,jade,.72f);
        if(u<.122f)colour=glaze(colour,dates,.27f);
        M midrib=glaze(colour,sunlit,.39f);
        V previous=core(0);
        for(int j=1;j<=n;++j){
            float t=j/float(n),ts=(j-1.f)/n;V next=core(t);
            float w=s*(.036f*(1-ts)+.0041f),dw=s*(.036f*(1-t)+.0041f);
            quad(previous-W*w,previous+W*w,next+W*dw,next-W*dw,midrib);
            if(detail||j<n/2)quad(previous-Y*w,previous+Y*w,next+Y*dw,next-Y*dw,midrib*.831f);
            previous=next;
            if(t<.125f)continue;
            for(float side:{-1.f,1.f}){
                float b=t-rng.r(.125f,.755f)/n;V Q=core(b);
                float fill=powf(range(sinf((b-.043f)*piS)),.64f);
                float width=s*(.117f+.458f*fill)*rng.r(.88f,1.073f)*(1-.21f*u);
                float ad=len(core(b+.5f/n)-core(b-.5f/n));
                float pale=rng.r(.73f,1.086f);
                float flutter=.027f*sinf(wave+b*12.67f+side*2.1f)*b;
                V along=unit(core(b+.013f)-core(b-.013f));
                V out=W*side*width;
                V lead=D*(width*(.376f+.629f*b))+along*(.119f*s+.08f*fill);
                V droop=Y*(width*(.59f+.377f*b)+s*flutter);
                V tip=Q+out+lead-droop;
                V elbow=Q+out*.535f+lead*.426f-droop*.224f;
                V left=Q-along*(ad*.614f),right=Q+along*(ad*.741f);
                V ridge=elbow+Y*(.046f*s);
                M shade=colour*(pale*(1.04f+.079f*side));
                if(detail){
                    V P=elbow-along*ad*.407f,M=elbow+along*ad*.416f;
                    quad(left,Q,ridge,P,shade*.839f);quad(Q,right,M,ridge,shade*1.149f);
                    tri(P,ridge,tip,shade*.906f);tri(ridge,M,tip,shade*1.13f);
                }else{
                    tri(left,right,ridge,shade);tri(left,ridge,tip,shade*.866f);tri(ridge,right,tip,shade*1.109f);
                }
            }
        }
    }
    void plant()const{
        bool foreground=height<8.01f;
        if(a.casting(spine(.468f),height*.56f))stem();
        if(foreground){
            if(a.sees(p,1.005f)){
                sill(p+Y*.057f,X,Z,1.306f,1.306f,.117f,.207f,crema);
                sill(p+Y*.126f,X,Z,1.226f,1.226f,.049f,.18f,salt);
                sill(p+Y*.153f,X,Z,1.043f,1.043f,.027f,.137f,knot);
                for(int i=0;i<6;i++){
                    V d=horizontal(i*turnS/6);
                    spike(p+Y*.156f+d*.379f,.283f,.431f,seed*6+i);
                }
            }
        }
        if(!a.casting(spine(.99f),3.575f*s))return;
        int n=detail==2?32:detail?26:22;
        for(int j=0;j<n;++j)frond(j,n);
        if(detail)for(int k=0;k<6;k++){
            V r=horizontal(k*2.4f+seed*.61f),p=spine(.931f)+r*(.271f*s);
            egg(p,{.111f*s,.229f*s,.128f*s},k%2?dates:trunk,r,Y,6,4);
        }
    }
};
} // namespace verdeggiare
inline void Workshop::gardens()const{
    using namespace verdeggiare;
    struct PalmMark{float x,z,y,dx,dz,spread;int seed;};
    static constexpr PalmMark palms[]={
        {-19.03f,-8.47f,6.62f,-.547f,.34f,.931f,47},
        {-19.03f,8.47f,6.76f,-.428f,-.22f,.956f,49},
        {18.68f,10.54f,5.57f,.437f,.257f,.854f,95},
        {17.624f,-10.56f,6.47f,.639f,.031f,.914f,96},
        {8.017f,-13.922f,6.35f,.471f,-.237f,.941f,41}
    };
    for(const auto& q:palms){
        V p{q.x,.16f,q.z};if(!casting(p+Y*(q.y*.62f),q.y*.624f+2.61f))continue;
        float k=px(p+Y*q.y);
        // The advancing axial camera crosses a detail threshold halfway
        // through the push. Its framing palms keep the same leaf count.
        int quality=k>105.f?2:k>49.f&&sees(p+Y*q.y,4.1f)?1:0;
        if(c.shot==LIDO)quality=q.x<0?1:0;
        if(c.shot==SWAN||c.shot==PIKE)quality=q.x<0&&q.z>0?1:0;
        if(c.shot==ARRIVAL)quality=q.x>0?1:2;
        Phoenix{p,{q.dx,0,q.dz},q.y,q.spread,q.seed,quality,*this}.plant();
    }
    struct Pot{float x,z,w,h;int k;};
    static constexpr Pot pots[]={
        {-4.95f,11.87f,.286f,.514f,1},{4.962f,11.87f,.286f,.514f,2},
        {-13.466f,13.289f,.296f,.463f,3},{16.177f,13.496f,.347f,.499f,4},
        {-21.354f,11.973f,.371f,.552f,5},{7.056f,13.307f,.302f,.511f,6},
        {-11.18f,-12.192f,.383f,.513f,7},{-20.783f,-12.552f,.419f,.614f,8},
        {14.657f,9.588f,.289f,.52f,9},{20.156f,-3.883f,.342f,.54f,10}
    };
    for(auto& b:pots){
        V p{b.x,.16f,b.z};
        if(!casting(p+Y*.62f,.863f))continue;
        bool detail=c.shot==LIDO||px(p)>72;
        tub(p,b.w,b.h,b.k%2,detail);
        V soil=p+Y*(b.h*.929f);
        if(b.k%3==0)geranium(soil,.557f,47*b.k);
        else if(b.k<=2)agave(soil,b.w*1.549f,b.h*1.627f,b.k*791);
        else spike(soil,b.w*1.65f,b.h*1.679f,b.k*791,detail);
    }
}
} // namespace summer
