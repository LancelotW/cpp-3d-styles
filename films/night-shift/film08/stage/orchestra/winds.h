#pragma once
#include "tailoring.h"

namespace orchestra { namespace shop {

// A spun bell has wall thickness, rolled lip and a hollow throat. The
// concave inside retains a little of the warmth of the stage floor.
inline void flared(V throat,V axis,float length,float bore,float mouthRadius,M metal=brass) {
    axis=unit(axis);
    V radial=orth(std::abs(axis.y)<.83f?Y:X,axis), side=unit(cross(axis,radial));
    const int N=mouthRadius>.115f?18:13,divisions=7;
    M inside=color(metal,nut,.32f)*.72f;
    for(int k=0;k<divisions;++k){
        float u=k/float(divisions),v=(k+1)/float(divisions),r1=bore+(mouthRadius-bore)*u*u*u*u;
        float r2=bore+(mouthRadius-bore)*v*v*v*v;
        V c0=throat+axis*(length*u),c1=throat+axis*(length*v);
        float slope1=(mouthRadius-bore)*(4*u*u*u)/length;
        float slope2=(mouthRadius-bore)*(4*v*v*v)/length;
        for(int j=0;j<N;++j){
            float a=tau*j/N,b=tau*(j+1)/N;
            V f=radial*cosf(a)+side*sinf(a),g=radial*cosf(b)+side*sinf(b);
            V A=c0+f*r1,B=c1+f*r2,C=c1+g*r2,D=c0+g*r1;
            V nA=unit(f-axis*slope1),nB=unit(f-axis*slope2),nC=unit(g-axis*slope2),nD=unit(g-axis*slope1);
            smooth(A,B,C,nA,nB,nC,metal);smooth(A,C,D,nA,nC,nD,metal);
            float wall=.002f+.006f*mouthRadius;
            V shift=(k>2?axis*-.001f:V{});
            A+=shift-f*wall;B+=shift-f*wall;C+=shift-g*wall;D+=shift-g*wall;
            smooth(A,B,C,-nA,-nB,-nC,inside);smooth(A,C,D,-nA,-nC,-nD,inside);
        }
    }
    V lip=throat+axis*length;
    loop(lip,radial*mouthRadius,side*mouthRadius,.0025f+.012f*mouthRadius,metal*1.31f,N,0,tau,true);
    rod(throat-axis*.002f,throat,bore*.97f,pitch,N);
}
inline void mouthpiece(V at,V forward,M metal=silver) {
    rod(at-forward*.006f,at+forward*.013f,.0136f,.0123f,metal,8);
    rod(at+forward*.011f,at+forward*.044f,.0113f,.0049f,metal,8);
}
struct Wind {
    float offered;
    Basis frame;
    V at,throat;
    Hand left,right;
};
inline float ready(const Member& a,const Beat& b) {
    float t=b.time,k=.34f*rnd(a.i,130);
    if(t<14.f) return 1-.28f*bell(10.96f+k,12.36f+k,13.3f,13.99f,t);
    if(t<26.f)return 1-sm(18.42f+k,19.61f+k,t);
    if(t<46.f)return .26f*bell(25.9f,26.31f,26.46f,26.94f,t)+sm(45.19f+k,45.98f,t);
    return 1-sm(55.37f+k,56.41f+k,t);
}
inline void reeds(const Member& a,const Player& p,const Beat& b,Wind& v){
    bool flute=a.job==Flute,bss=a.job==Bassoon,clar=a.job==Clarinet;
    Basis r=a.seat;V L=r.l,U=r.u,F=r.f;
    float live=v.offered,play=b.active?1.f:0.f;
    V lip=v.at;
    if(flute) {
        V along=unit(-L+F*(.18f+.24f*(1-live))-U*(.107f+.54f*(1-live)));
        V at=lip+F*.016f;
        rod(at-along*.122f,at+along*.578f,.0147f,.0139f,silver,10);
        for(float station:{-.113f,-.018f,.063f,.213f,.439f,.512f,.574f}){
            V centre=at+along*station;
            rod(centre-along*.0035f,centre+along*.004f,.0167f,station<.1f?foil:silver,8);
        }
        V back=orth(F,along),up=unit(cross(back,along));if(dot(up,U)<0)up=-up;
        line(at+back*.018f+along*.109f,at+back*.018f+along*.562f,.0027f,silver);
        for(int j=0;j<14;++j){
            float z=.108f+j*.0314f;
            V c=at+along*z+back*.009f+up*.013f;
            rod(c-up*.003f,c+up*.0041f,.0087f,j%5==1?foil:silver,6);
            line(c,c+back*.014f-up*.011f,.0018f,silver);
        }
        egg(at,{.021f,.012f,.014f},silver,along,up,8,4);
        v.left={at+along*.146f+back*.017f-up*.036f,up-back*.22f,along,.82f};
        v.right={at+along*.419f-back*.021f-up*(.028f+.005f*play*b.fingers),up+back*.28f,along,.86f};
    } else if(!bss) {
        float length=clar?.664f:.59f;
        V d=unit(F*((clar?.465f:.63f)+.12f*b.lean-.28f*(1-live))-U+L*.04f);
        V transverse=orth(L,d),up=orth(F,d);
        rod(lip,lip+d*.091f,.0076f,.0145f,clar?ebony:nut,7);
        V start=lip+d*.087f,end=lip+d*(length-.112f);
        rod(start,end,.0142f,.0267f,ebony,10);
        flared(end,d,.113f,.0267f,clar?.055f:.043f,ebony);
        for(int j=0;j<5;++j) {
            V pos=mix(start,end,j*.246f);
            rod(pos-d*.0031f,pos+d*.0035f,.0171f+.0033f*j,silver,8);
        }
        for(float sign:{-1.f,1.f}) {
            V off=transverse*(sign*.023f)+up*.012f;
            line(start+off+d*.034f,end+off,.0021f,silver);
        }
        for(int j=0;j<13;++j) {
            float z=.09f+j*.0695f;
            V centre=mix(start,end,z)+up*(.016f+.012f*z)+transverse*((j%2)?.009f:-.009f);
            rod(centre-up*.002f,centre+up*.0025f,.0066f,j%2?silver:brass,6);
            line(centre,centre+transverse*((j%2)?.016f:-.016f)-up*.006f,.0016f,silver);
        }
        v.left={lip+d*.213f+L*.033f+up*.013f,-L+up*.29f,d,.88f};
        v.right={lip+d*(.392f+.012f*play*b.fingers)-L*.035f+up*.016f,L+up*.24f,d,.92f};
    } else {
        V end=p.hip+r.vec(.021f,-.235f,.336f),axis=unit(U+L*(.227f+.082f*b.drift)-F*.045f);
        V big=end+axis*1.281f,small=end+axis*.781f-L*.067f;
        rod(end,big,.041f,.046f,mahog,11);
        rod(end-L*.062f,small,.027f,.017f,rosin,9);
        rod(end-L*.021f,end-L*.021f+axis*.177f,.056f,.055f,nut,10);
        rod(big-axis*.036f,big+axis*.02f,.048f,gut,11);
        rod(big,big+axis*.021f,.031f,onyx,10);
        for(float z:{.025f,.215f,.504f,.895f,1.046f}){
            V station=end+axis*z;
            rod(station,station+axis*.016f,.046f,silver,9);
        }
        for(int j=0;j<13;++j) {
            V at=end+axis*(.236f+j*.044f)+F*.042f-L*((j&1)?.068f:.033f);
            rod(at,at+F*.004f,.008f,silver,6);line(at,at+L*.035f,.0023f,silver);
        }
        line(end+axis*.22f+F*.044f,end+axis*.81f+F*.044f,.0028f,silver);
        ribbon(small,small+Y*.229f-L*.09f,lip+F*.067f,.0051f,.0038f,silver,8,5);
        rod(lip+F*.068f,lip,.0061f,.004f,paper,7);
        v.left={end+axis*.715f+F*.018f+L*.051f,-L-F*.12f,axis,.91f};
        v.right={end+axis*.449f+F*.026f-L*.089f,L+F*.28f,axis,.93f};
    }
}
inline void pistonBank(Basis r,V centre,int count,float width,float height,float phase) {
    for(int j=0;j<count;++j) {
        V p=centre+r.l*((j-(count-1)*.5f)*width);
        rod(p-r.u*(height*.55f),p+r.u*(height*.42f),width*.412f,brass,8);
        V valve=p+r.u*(height*(.63f+.045f*sinf(phase+j*1.37f)));
        rod(p,valve,.0037f,silver,6);
        rod(valve-r.u*.0021f,valve+r.u*.0021f,.0091f,gut,8);
        V beading=p-r.u*(height*.48f);
        rod(beading,beading+r.u*.0091f,width*.46f,foil,7);
    }
}
// A continuously drawn bent tube. Rings share vertices and normals at
// each bend, so reflected footlights travel right round the brass.
template<class Path>inline void tubing(Path path,V normal,float start,float stop,M alloy,int divisions=14) {
    constexpr int sides=8;
    V prev[sides],n0[sides];
    for(int j=0;j<=divisions;++j) {
        float s=float(j)/divisions;
        V axis=unit(path(std::min(1.f,s+.003f))-path(std::max(0.f,s-.003f)));
        V x=orth(normal,axis),y=unit(cross(axis,x));
        V ring[sides],n1[sides];V centre=path(s);
        for(int k=0;k<sides;++k) {
            float theta=tau*k/sides;
            n1[k]=x*cosf(theta)+y*sinf(theta);
            ring[k]=centre+n1[k]*lerp(start,stop,s);
        }
        if(j)for(int k=0;k<sides;++k) {
            int next=(k+1)%sides;
            smooth(prev[k],prev[next],ring[next],n0[k],n0[next],n1[next],alloy);
            smooth(prev[k],ring[next],ring[k],n0[k],n1[next],n1[k],alloy);
        }
        for(int k=0;k<sides;++k){prev[k]=ring[k];n0[k]=n1[k];}
    }
}
inline void crook(V a,V p,V q,V b,V facing,float start,float stop,M mat,int n=13) {
    tubing([&](float u){return cubic(a,p,q,b,u);},facing,start,stop,mat,n);
}
inline void horns(const Member& a,const Player& p,const Beat& b,Wind& v) {
    Basis r=a.seat;V L=r.l,U=r.u,F=r.f;
    float live=v.offered,beat=b.active?b.note*tau:0.f;
    V lip=v.at;
    V d=unit(F+U*(.022f+.38f*b.lean-.53f*(1-live)));
    V e=orth(U,d);
    mouthpiece(lip,d);
    if(a.job==Trumpet){
        V in=lip+d*.042f,knee=lip+d*.384f;
        rod(in,knee,.0079f,brass,8);
        ribbon(knee,knee+d*.082f-e*.014f,knee-e*.078f,.0072f,.0072f,brass,6,6);
        rod(knee-e*.078f,lip+d*.132f-e*.078f,.0081f,brass,7);
        V base=lip+d*.149f-e*.029f+L*.031f;
        V curve0=lip+d*.088f-e*.077f+L*.017f;
        ribbon(lip+d*.132f-e*.077f,curve0,base,.0081f,.0085f,brass,6,6);
        rod(base,base+d*.211f,.011f,.0143f,brass,8);
        flared(base+d*.199f,d,.17f,.0145f,.071f,foil);
        Basis along={base,d,e,L};
        pistonBank(along,lip+d*.236f-e*.034f,3,.026f,.114f,beat);
        v.right={lip+d*.227f-e*.011f-L*.057f,L+e*.25f,d,.81f};
        v.left={lip+d*.228f-e*.089f+L*.042f,-L+e*.42f,d,.94f};
    } else if(a.job==Trombone){
        V front=lip+d*.062f,bell=lip+L*.119f+e*.058f;
        V end=bell+d*.371f;
        float pulse=b.active?(.5f+.5f*sinf(beat*.307f+.32f)):.48f;
        float reach=.242f+.131f*pulse;
        V slide=lip+d*reach;
        rod(front,front+d*.564f,.0087f,silver,8);
        rod(front-e*.091f,front-e*.091f+d*.564f,.0084f,silver,8);
        rod(slide,slide+d*.424f,.0114f,brass,8);
        rod(slide-e*.091f,slide-e*.091f+d*.424f,.0112f,brass,8);
        loop(slide+d*.424f-e*.0455f,e*.0455f,d*.053f,.011f,brass,10,0,3.14159265f,true);
        rod(slide,slide-e*.091f,.0068f,brass,7);
        V back=bell-d*.215f;
        rod(back,end,.012f,.023f,brass,9);
        flared(end,d,.23f,.023f,.113f,brass);
        rod(back-e*.097f,front-e*.091f,.012f,brass,8);
        loop(back-e*.0485f,e*.0485f,-d*.060f,.011f,brass,9,0,3.14159f,true);
        rod(front,front-e*.091f,.0083f,brass,7);
        rod(front,bell+d*.06f,.0076f,brass,7);
        v.left={front+L*.061f-e*.026f,-L+e*.06f,e,.91f};
        v.right={slide-e*.039f-L*.028f,L-e*.24f,e,.94f};
    } else if(a.job==Horn) {
        V centre=p.chest(0,-.179f,.306f)+e*(live*.06f);
        V across=unit(L*.96f-F*.27f);
        V facing=unit(cross(U,across));
        auto point=[&](float x,float y,float z=0.f){return centre+across*x+U*y+facing*z;};
        auto turn=[&](float s) {
            float phase=4.013f-(1-s)*tau*1.618f;
            float radius=lerp(.129f,.187f,s);
            return point(cosf(phase)*radius,sinf(phase)*radius*.957f,.013f*(1-s));
        };
        tubing(turn,facing,.0095f,.0148f,brass,39);
        V elbow=turn(1),tip=elbow-L*.076f+F*.053f;
        crook(elbow,elbow-U*.013f-F*.058f,tip+L*.021f-F*.033f,tip,U,.0146f,.025f,brass,8);
        V bellAxis=unit(-L*.69f+F*.63f-U*.27f);
        flared(tip,bellAxis,.175f,.025f,.124f,foil);
        V start=point(.078f,.104f,.045f);
        ribbon(lip+d*.041f,lip+U*.018f+L*.128f,start,.0055f,.009f,brass,7,6);
        crook(start,point(-.012f,.135f,.032f),point(-.068f,.138f,.026f),
              point(-.102f,.072f,.021f),facing,.009f,.0101f,brass,10);
        crook(point(-.102f,.072f,.021f),point(-.177f,-.109f,.021f),point(.061f,-.168f,.037f),
              point(.067f,-.05f,.03f),facing,.01f,.0119f,brass,16);
        crook(turn(0),point(.151f,.05f,.023f),point(.124f,-.041f,.029f),
              point(.067f,-.05f,.03f),facing,.0095f,.0119f,brass,12);
        for(int j=0;j<3;++j) {
            V at=point(.043f-.035f*j,.055f+.009f*j,.044f);
            V below=at-U*(.142f-.028f*j)-across*.017f;
            crook(at+across*.014f,below+across*.027f,below-across*.027f,
                   at-across*.014f,facing,.0062f,.0062f,foil,10);
            rod(at-facing*.012f,at+facing*.009f,.0171f,brass,9);
            rod(at+facing*.009f,at+facing*.012f,.0134f,brassDark,9);
            V lever=at+U*.008f+across*.063f+facing*.019f;
            rod(at+facing*.012f,lever,.0037f,silver,6);
            egg(lever,{.0117f,.0068f,.0095f},gut,across,U,7,3);
        }
        v.left={point(.092f,.061f,.064f),-across-U*.35f,U,.76f};
        v.right={tip+bellAxis*.095f-U*.005f,-bellAxis+U*.15f,U,.75f};
    } else {
        V centre=p.hip+F*.328f+U*.319f;
        auto at=[&](float x,float y,float z=0.f) {return centre+L*x+U*y+F*z;};
        // A great bottom bow, then two returns and staggered tuning crooks.
        // The bore grows continuously towards the upright flared bell.
        V top=at(.131f,.174f),heel=at(.122f,.003f);
        crook(at(-.157f,.144f),at(-.245f,-.422f),at(.152f,-.483f),heel,F,.027f,.048f,brass,20);
        rod(heel-U*.008f,top,.048f,.067f,brass,11);
        V axis=unit(U+L*.206f+F*.159f);
        flared(top,axis,.374f,.066f,.196f,foil);
        crook(at(-.157f,.144f),at(-.154f,.303f),at(.045f,.295f,.036f),at(.045f,.128f,.044f),
                F,.027f,.0206f,brass,13);
        crook(at(.045f,.128f,.044f),at(.091f,-.311f,.047f),at(-.134f,-.344f,.038f),at(-.122f,.036f,.047f),
                F,.0206f,.0178f,brass,15);
        crook(at(-.122f,.036f,.047f),at(-.107f,.206f,.05f),at(-.026f,.174f,.039f),at(-.018f,.059f,.074f),
                F,.0178f,.0135f,brass,12);
        V lead=at(-.138f,.129f,.027f);
        ribbon(lead,lead+U*.168f-L*.085f,lip+d*.043f,.014f,.0084f,brass,8,6);
        rod(at(-.136f,-.012f,.028f),lead,.015f,brass,7);
        for(int j=0;j<3;++j) {
            V A=at(-.069f+.048f*j,-.021f,.091f);
            V bottom=A-U*(.209f-j*.028f);
            crook(A+L*.018f,bottom+L*.041f,bottom-L*.041f,A-L*.018f,F,.0097f,.0097f,
                  j==1?foil:brass,11);
            V stop=A-U*.075f+L*.018f;
            rod(stop,stop-U*.01f,.0117f,brassDark,7);
        }
        pistonBank(r,at(-.016f,.016f,.103f),4,.036f,.132f,beat);
        for(float y:{-.143f,-.025f,.057f,.164f}){
            V c=at(.131f,y);
            if(y>=0)rod(c,c+U*.008f,.055f+y*.085f,foil,12);
            rod(at(-.163f,y,.005f),at(-.163f,y+.008f,.005f),.0297f,brassDark,8);
        }
        v.left={at(.179f,-.049f,.04f),-L-F*.2f,U,.88f};
        v.right={at(-.091f,.063f,.121f),L-U*.26f,U,.69f};
    }
}
inline void winds(const Member& a,const Player& p,const Beat& b) {
    Wind v={}; v.offered=ready(a,b);v.frame=a.seat;
    if(a.job==Flute&&b.time<53.333334f){
        float quarter=b.note-(b.time>=50?12.f:0.f);
        float phrase=bell(2.42f,3.f,7.68f,8.38f,quarter);
        v.offered*=.841f+.159f*phrase;
    }
    V rest=(a.job==Clarinet||a.job==Oboe)?
        p.chest(-.008f,-.079f,.225f):p.chest(0,-.134f,.263f);
    v.at=mix(rest,p.lip,v.offered);
    if(a.job<=Bassoon)reeds(a,p,b,v);else horns(a,p,b,v);
    glove(a,p,0,v.right);glove(a,p,1,v.left);
}
} }
