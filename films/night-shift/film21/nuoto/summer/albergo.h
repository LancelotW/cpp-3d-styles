#pragma once
#include "gardens.h"

namespace summer::borgo {
constexpr M arsenale{59,98,100,MATTE},bosco{52,102,86,WOOD},latte{239,211,160,MATTE};
constexpr M rustico{207,102,65,MATTE},ciliegia{220,133,102,MATTE},vaniglia{242,197,120,MATTE};
constexpr M marmo{234,215,183,MATTE},calce{247,231,196,MATTE},veronese{117,152,125,PAINT};
constexpr M iron{40,70,67,PAINT},delft{56,108,116,PAINT},biscotto{202,141,89,MATTE};
// The curved and straight sections share a balustrade pattern. Scrolls
// are fitted to the actual width of each bay; none extend past the end post.
inline void ferro(Front f,float w,float h,M colour,int quality){
    f.block(0,h,0,w+.052f,.052f,.052f,colour);
    f.block(0,.104f,0,w+.018f,.032f,.033f,colour);
    int n=std::max(2,int(w/.359f+.49f));
    for(int j=0;j<=n;++j){
        float x=along(-w*.5f,w*.5f,j/float(n)),r=w/(2*n);
        f.pane(x,h*.50f,0,j==0||j==n?.042f:.028f,h,colour);
        if(j==n||!quality)continue;
        // A pair of opposed wrought C scrolls with a brass collar.
        for(int s:{-1,1}){
            float y=h*.52f+s*.19f;
            auto pt=[&](float t){
                float u=piS*(1.274f-2.211f*t);
                float q=1-.745f*t;
                return f.at(x+r+r*.931f*q*cosf(u)*s,y+.152f*q*sinf(u)*s,.009f);
            };
            stringer(quality==2?10:7,.0158f,pt,colour);
            line(pt(0),f.at(x+r,h*.529f,.009f),.013f,colour);
        }
        f.pane(x+r,h*.529f,.017f,.059f,.049f,brass);
    }
}
inline void veranda(Front f,float width,float depth,int quality,int seed){
    if(quality==2)sill(f.at(0,-.077f,depth*.464f),f.r,f.f,width+.16f,depth+.106f,.139f,.113f,calce,3);
    else f.block(0,-.077f,depth*.462f,width+.147f,.141f,depth+.073f,calce);
    f.block(0,-.175f,depth*.431f,width+.052f,.073f,depth-.037f,latte);
    for(int s:{-1,1}){
        float x=s*width*.37f;
        for(float w:{-.059f,.059f})tri(f.at(x+w,-.19f,0),f.at(x+w,-.534f,0),
                                        f.at(x+w,-.191f,depth*.771f),marmo);
        quad(f.at(x-.06f,-.534f,0),f.at(x+.06f,-.534f,0),
             f.at(x+.06f,-.19f,depth*.771f),f.at(x-.06f,-.19f,depth*.771f),marmo);
        V p=f.at(s*.499f*width,.84f);
        line(p,p+f.f*depth,.027f,iron);
        line(f.at(s*.499f*width,.119f),f.at(s*.499f*width,.119f,depth),.016f,iron);
        for(float d:{.333f,.667f}){
            V end=f.at(s*.499f*width,.064f,d*depth);
            line(end,end+Y*.785f,.014f,iron);
        }
    }
    ferro(f.shift(0,0,depth),width,.856f,iron,quality);
    if(quality&&seed%3==2){
        f.block(.17f,.652f,depth+.061f,width*.565f,.147f,.201f,russet);
        f.block(.17f,.736f,depth+.062f,width*.602f,.05f,.242f,crema);
        Tin r(seed*814);
        for(int i=0;i<7;i++){
            float x=.17f+width*(i-3)*.077f,y=r.r(.708f,.837f),k=r.r(.116f,.207f);
            V v=f.at(x,y,depth+.144f);
            M leaf=salvia*r.r(.676f,1.05f);
            // Leaves drape over the lip. Each geranium faces a slightly
            // different direction, including those seen along the return.
            for(int j=0;j<4;j++){
                V side=horizontal(i*.745f+j*2.397f);
                V tip=v+side*k+Y*(k*(j%2?.41f:-.283f));
                V ridge=mix(v,tip,.56f)+Y*(k*.432f);
                V edge=unit(cross(side,Y))*(k*.441f);
                tri(v,ridge+edge,tip,leaf*.873f);
                tri(v,tip,ridge-edge,leaf*1.051f);
            }
            V bud=v+Y*(k*.767f)+f.f*.048f;
            line(v,bud,.013f,bosco);
            M flower=i%3?corallo:rose;
            V axis=unit(f.f+Y*.596f+f.r*((i-3)*.219f));
            V R=unit(cross(axis,Y)),U=unit(cross(R,axis));
            for(int j=0;j<5;j++){
                float a=j*turnS/5+i;
                V d=R*sinf(a)+U*cosf(a),p=R*cosf(a)-U*sinf(a);
                V W=bud+d*.058f,G=W+axis*.034f;
                tri(bud,W-p*.032f,G+d*.025f,flower);
                tri(bud,G+d*.025f,W+p*.032f,flower*.912f);
            }
        }
    }
}
inline void persiana(Front f,int s,float h,float width,float angle,M colour,int quality){
    V horizontal=f.r*(s*cosf(angle))+f.f*sinf(angle);
    V centre=f.at(0,h*.5f,.129f)+horizontal*(.5f*width);
    Front p(centre,horizontal*float(s));
    if(quality)p.block(0,0,0,width,h,.065f,colour*.916f);
    else p.pane(0,0,0,width,h,colour);
    if(quality){
        float z=cosf(angle)<0?-.039f:.039f;
        p.pane(0,0,z,width-.084f,h-.154f,colour*.77f);
        int n=quality==2?11:5;
        for(int i=0;i<n;i++)p.pane(0,along(-.42f*h,.42f*h,i/float(n-1)),z*1.1f,width-.09f,.039f,colour*1.24f);
        p.pane(0,0,z*1.12f,width-.05f,.079f,colour);
    }
}
inline void portafinestra(Front f,float w,float h,M shutter,int seed,
                         bool bal,int quality,bool blind=false){
    Tin rng(seed);float u=rng.r();
    f.pane(0,h*.5f,.014f,w+.205f,h+.241f,calce);
    f.pane(0,h*.5f,.026f,w+.019f,h+.043f,ink);
    M blueGlass=M(mix(V{36,67,77},V{115,158,161},rng.r(.13f,.90f)),GLASS);
    f.pane(0,h*.5f,.036f,w-.094f,h-.128f,blueGlass);
    if(quality){
        // Inner muslin curtains part at different heights and are tied back
        // across the dark glazed reveals with a strip of golden braid.
        for(int s:{-1,1}){
            float split=w*rng.r(.035f,.206f),tie=h*rng.r(.19f,.47f);
            M muslin=glaze(fr,ice,rng.r(.1f,.66f))*.766f;
            if(seed%3){
                quad(f.at(s*w*.454f,h-.059f,.04f),f.at(s*split,h-.059f,.04f),
                 f.at(s*w*.347f,tie,.04f),f.at(s*w*.454f,tie,.04f),muslin);
                quad(f.at(s*w*.454f,tie,.04f),f.at(s*w*.347f,tie,.04f),
                 f.at(s*w*.226f,.066f,.04f),f.at(s*w*.453f,.066f,.04f),muslin);
            }
            f.pane(s*w*.468f,h*.5f,.054f,.052f,h-.045f,salt);
        }
        f.block(0,-.057f,.065f,w+.362f,.114f,.279f,calce);
        f.block(0,h+.139f,.075f,w+.335f,.135f,.191f,marmo);
        f.block(0,h+.199f,.085f,w+.462f,.058f,.279f,calce);
        if(quality>1&&seed%4==0)tri(f.at(-w*.616f,h+.222f,.175f),f.at(w*.616f,h+.222f,.175f),
                         f.at(0,h+.436f,.175f),calce);
    }else f.pane(0,h+.114f,.053f,w+.317f,.137f,marmo);
    f.pane(0,h*.5f,.061f,.048f,h,calce);
    f.pane(0,h*.64f,.062f,w,.044f,calce);
    if(quality)f.pane(0,h*.255f,.062f,w,.037f,calce);
    if(!blind){
        for(int s:{-1,1}){
            float angle=rng.r(.047f,.38f);
            if(u<.143f)angle=3.135f-rng.r(0,.03f);
            else if((s<0&&seed%8==3)||(s>0&&seed%9==6))angle=rng.r(.787f,2.191f);
            persiana(f.shift(s*(w*.5f+.018f),0,0),s,h,w*.491f,angle,shutter*rng.r(.942f,1.06f),quality);
        }
    }else {
        float y=rng.r(.508f,1.003f)*h;
        f.block(0,h-.5f*y,.136f,w*.967f,y,.044f,glaze(shutter,salt,.229f));
        for(int j=1;j<12;++j)f.pane(0,h-y*j/12,.162f,w*.945f,.022f,shutter);
        f.block(0,h-y,.123f,w+.007f,.06f,.124f,shutter*.765f);
    }
    if(bal)veranda(f,w+.722f,.671f,quality,seed);
}
// Each strip is a run of old Roman cover tiles, interrupted by the
// occasional paler replacement. The hip and ridge tiles are three-dimensional.
inline void tegole(Front f,float width,float depth,float rise,int seed,int quality,M colour){
    float e=width*.5f,v=depth*.5f,top=std::max(0.f,e-v*.863f);
    V ridge=f.at(0,rise,-v);
    for(float s:{-1.f,1.f}){
        V front=f.at(0,0,s<0?-depth:0);
        bool detailed=s>0&&quality;
        int strips=std::max(4,int(width*(detailed?3.74f:1.13f)));
        int courses=quality==2&&s>0?3:1;
        for(int i=0;i<strips;i++){
            float k=along(-1,1,i/float(strips)),l=along(-1,1,(i+1.f)/strips);
            V A=front+f.r*(e*k),B=front+f.r*(e*l),C=ridge+f.r*(top*l),D=ridge+f.r*(top*k);
            for(int j=0;j<courses;j++){
                float q=j/float(courses),w=(j+1.f)/courses;
                M m=colour*(.862f+grainS(i,j,seed)*.216f);
                quad(mix(A,D,q),mix(B,C,q),mix(B,C,w),mix(A,D,w),m);
            }
            if(detailed){
                V lip=f.f*.037f+Y*.023f;
                line(A+lip,D+Y*.014f,.035f,colour*(1.04f+.214f*grainS(i,28,seed)));
                if(quality==2){
                    V p=(A+B)*.5f+f.f*.019f;
                    ribbon(p,f.r*(.479f*len(A-B)),Y*.055f,0,piS,.53f,colour,4);
                }
            }
        }
        V topCorner=ridge+f.r*(top*s);
        tri(f.at(e*s,0,0),f.at(e*s,0,-depth),topCorner,colour*.893f);
        for(float d:{0.f,-depth}){
            V q=f.at(e*s,0,d);
            if(quality)rod(q,topCorner,.075f,colour*1.15f,6,false);
            else line(q,topCorner,.079f,colour*1.14f);
        }
    }
    if(top>.035f)rod(ridge-f.r*top,ridge+f.r*top,.089f,colour*.983f,7);
    f.block(0,-.075f,-depth*.5f,width+.053f,.152f,depth+.059f,calce);
}
inline void guglia(V p,float radius,float rise,int style){
    // Copper armour laid in meridional gores over the look-out room.
    int fac=24;
    constexpr V profile[]={{1.0f,0},{1.025f,.055f},{.927f,.112f},
        {.865f,.226f},{.774f,.373f},{.649f,.516f},{.492f,.625f},{.301f,.702f},
        {.158f,.729f},{.145f,.793f},{.222f,.872f},{.133f,.919f},{.044f,.988f}};
    M roof=style?M(105,150,129,PAINT):M(90,137,133,PAINT);
    for(int j=0;j<fac;j++){
        V d=horizontal(turnS*j/fac),w=horizontal(turnS*(j+1)/fac);
        auto point=[&](int i,V u){return p+u*(radius*profile[i].x)+Y*(rise*profile[i].y);};
        for(int k=1;k<int(std::size(profile));k++){
            M m=k==1||k==9||k==12?brass:roof*(.895f+.156f*grainS(k,j,466));
            quad(point(k-1,d),point(k-1,w),point(k,w),point(k,d),m);
            if(j%2==0&&k>1&&k<10)line(point(k-1,d)+d*.022f,point(k,d)+d*.022f,.037f,roof*1.21f);
        }
    }
    V z=p+Y*(rise*.977f);
    rod(z,z+Y*.786f,.045f,.028f,brass,7);
    egg(z+Y*.328f,{.144f,.16f,.144f},brass,X,Y,8,5);
    rod(z+Y*.639f-X*.376f,z+Y*.639f+X*.417f,.021f,aged,5);
    tri(z+Y*.639f-X*.682f,z+Y*.764f-X*.339f,z+Y*.515f-X*.339f,brass);
}
inline void belvedere(const Workshop& a,Front f,float r,int seed){
    constexpr int n=12;
    float depth=r*cosf(piS/n),side=2*r*sinf(piS/n);
    constexpr M blush{223,151,113,MATTE},oyster{245,224,193,MATTE};
    // Orient the twelve planes to the local frontage. Continue the
    // same joints through the balconies and the drum below the cupola.
    V corner=f.f*cosf(piS/n)+f.r*sinf(piS/n);
    auto storey=[&](float y,float h,float rad,M m){
        lathe(f.at(0,y),Y,corner,m,{{0,0},{rad,0},{rad,h},{0,h}},n);
    };
    storey(0,13.01f,r*.965f,blush);
    for(int j=0;j<4;j++){
        float y=j*3.23f;
        storey(y+.057f,.174f,r+.127f,marmo);
        storey(y+.239f,.091f,r+.064f,oyster);
        storey(y+.345f,.053f,r+.046f,blush*.903f);
        for(int i=-5;i<=0;i++){
            float angle=turnS*i/n;
            V face=f.f*cosf(angle)+f.r*sinf(angle),right=f.r*cosf(angle)-f.f*sinf(angle);
            Front b(f.at(0,y,0)+face*depth,right);
            b.block(0,1.709f,-.134f,side+.005f,3.382f,.293f,blush);
            if(dot(face,a.c.eye-b.o)<-3.f||!a.sees(b.at(0,1.53f),2.71f))continue;
            b.block(side*.465f,1.496f,.034f,.109f,2.794f,.146f,oyster);
            b.block(side*.446f,2.811f,.051f,.176f,.172f,.212f,latte);
            portafinestra(b.shift(0,.499f,.018f),side*.582f,2.051f,bosco,seed+83*j+2*i,false,1,(i+j+12)%5==2);
            if(j==2&&i%2==0)tele::canopy(a,b.shift(0,2.58f,.157f),side*.921f,.56f,.291f,7,fragola,seed+i,0,.129f,false);
        }
        if(j==1||j==3){
            storey(y+.247f,.131f,r+.552f,marmo);
            storey(y+.377f,.076f,r+.617f,calce);
            for(int i=-5;i<=0;i++){
                float a=turnS*i/n;V face=f.f*cosf(a)+f.r*sinf(a),right=f.r*cosf(a)-f.f*sinf(a);
                Front v=f.shift(0,y+.445f,0);
                Front p(v.o+face*(depth+.484f),right);
                ferro(p,side+.282f,.787f,iron,i>=-4?1:0);
                if(i==0){
                    V A=p.at(.5f*side+.141f,0),B=A-f.f*.535f;
                    for(float z:{.104f,.787f})line(A+Y*z,B+Y*z,.019f,iron);
                    line(mix(A,B,.5f),mix(A,B,.5f)+Y*.787f,.016f,iron);
                }
            }
        }
    }
    storey(12.979f,.19f,r+.104f,crema);storey(13.148f,.232f,r+.24f,marmo);
    storey(13.347f,.115f,r+.324f,calce);
    storey(13.462f,.767f,r*.937f,vaniglia);storey(14.226f,.126f,r+.089f,marmo);
    for(int i=-5;i<=1;i++){
        float a=turnS*i/n;V face=f.f*cosf(a)+f.r*sinf(a),right=f.r*cosf(a)-f.f*sinf(a);
        Front p(f.o+face*(depth*.937f),right);
        rod(p.at(0,13.836f,-.012f),p.at(0,13.836f,.052f),.2965f,calce,16);
        p.lip(0,13.836f,.056f,.429f,.429f,arsenale,16);
        p.pane(0,13.836f,.059f,.049f,.443f,latte);
        p.pane(0,13.836f,.061f,.443f,.029f,latte);
    }
    guglia(f.at(0,14.334f),r+.156f,3.279f,1);
}
inline void hotel(const Workshop& a,Front f,int seed,int bays,bool dome=true){
    float pitch=3.167f,w=pitch*bays,depth=8.04f;
    constexpr M coral{219,137,105,MATTE};
    M renderColour=dome?coral:vaniglia;
    if(!a.sees(f.at(0,6.01f,-depth*.5f),w*.5f+6.96f,.19f))return;
    f.block(0,6.371f,-depth*.5f,w,12.742f,depth,renderColour);
    f.block(0,1.654f,-depth*.499f,w+.145f,3.303f,depth+.186f,latte);
    for(int floor=0;floor<4;floor++){
        float y=floor*3.23f;
        f.block(0,y+.121f,-depth*.5f,w+.311f,.192f,depth+.328f,calce);
        f.block(0,y+.264f,-depth*.5f,w+.21f,.109f,depth+.236f,marmo);
        for(int j=0;j<bays;j++){
            // A narrower first bay clears the return of the iron balcony
            // where the straight building meets the twelve-sided turret.
            bool joined=dome&&j==0;
            float x=(j+.5f-.5f*bays)*pitch+(joined?.341f:0.f);
            Front p=f.shift(x,y+.447f,.011f);
            if(!a.sees(p.at(0,1.245f),2.485f))continue;
            int k=seed*61+j+floor*91;
            bool end=j==0||j==bays-1;
            bool hasRail=floor==1||floor==3||(floor==2&&j%3==0);
            M shutters=j==2||j==5?bosco:delft;
            if(!floor){
                p.block(0,1.182f,.106f,2.301f,2.417f,.143f,marmo);
                p.pane(0,1.138f,.181f,2.091f,2.274f,arsenale);
                for(int g=-1;g<=1;g++)p.pane(.535f*g,1.138f,.185f,.046f,2.287f,calce);
                tele::canopy(a,p.shift(0,2.373f,.153f),joined?2.152f:2.811f,1.086f,.491f,11,fragola,k,0,.149f);
            }else{
                portafinestra(p,joined?1.114f:1.341f,2.118f,shutters,k,hasRail,dome&&end?2:1,(k%7==2));
                if(floor==2&&k%3!=0)tele::canopy(a,p.shift(0,2.269f,.114f),joined?1.696f:1.891f,.692f,.425f,9,
                                                  dome?fragola:skyCloth,k,0,.134f,false);
                p.pane(0,2.592f,.018f,1.177f,.057f,marmo);
                if(end)p.block((joined?1.119f:1.447f)*(j==0?-1:1),1.127f,.04f,.264f,2.987f,.139f,calce);
            }
        }
    }
    // End bays wrap onto the returns towards the cliff path.
    for(float side:{-1.f,1.f}){
        Front end(f.at(w*.5f*side,0,-depth*.5f),-f.f*side);
        if(dot(a.c.eye-end.o,end.f)<-.1f)continue;
        for(int j=0;j<3;j++)for(int i=1;i<=3;i++){
            if(dome&&side<0&&j>0)continue;
            Front p=end.shift((j-1)*2.453f,3.23f*i+.51f,.007f);
            if(a.sees(p.at(0,1.28f),2.169f))portafinestra(p,1.192f,1.891f,veronese,seed+5*j+i,
                  i==1,1,j==2&&i==3);
        }
    }
    f.block(0,12.761f,-depth*.5f,w+.384f,.211f,depth+.317f,marmo);
    f.block(0,12.937f,-depth*.5f,w+.533f,.136f,depth+.553f,calce);
    for(int j=0;j<bays*5;j++)
        f.block(-w*.5f+(j+.5f)*pitch/5,12.676f,.109f,.168f,.251f,.229f,calce);
    tegole(f.shift(0,13.093f,.417f),w+.865f,depth+.83f,1.686f,seed,dome?2:1,rustico);
    for(int i=0;i<3;i++){
        float x=(i-1)*w*.276f;
        f.block(x,14.309f,-4.371f,.611f,1.903f,.766f,renderColour);
        f.block(x,15.111f,-4.371f,.787f,.161f,.877f,calce);
        f.block(x,15.276f,-4.371f,.666f,.148f,.792f,rustico);
    }
    if(dome&&a.sees(f.at(-w*.5f,8.05f,-2.51f),10.921f))
        belvedere(a,f.shift(-w*.5f,.0f,-2.526f),2.661f,seed);
}
} // namespace summer::borgo
