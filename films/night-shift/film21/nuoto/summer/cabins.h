#pragma once
#include "bagno.h"

namespace summer {
namespace cabine {
inline void stripes(Front f,float width,float height,int n,M base,int detail){
    for(int j=0;j<n;j++){
        float x=-width*.5f+width*(j+.5f)/n;M m=(j%2?salt:base)*(.962f+.064f*grainS(j,n,int(f.o.x*100)));
        f.pane(x,0,.001f,width/n,height,m);
        if(detail)f.pane(x+width/(2*n)-.003f,0,.002f,.006f,height,m*.743f);
    }
}
inline void door(Front f,int number,M colour,bool open,int detail,float when){
    const bool hero=number==4 && when>=71.25f && when<73.25f;
    float rot=open?.64f:0;
    V axis=f.r*cosf(rot)+f.f*sinf(rot);
    Front leaf(f.at(-.494f,0,.093f)+axis*.494f,axis);
    f.block(0,1.139f,.028f,1.097f,2.051f,.075f,ink);
    f.block(0,2.175f,.104f,1.186f,.099f,.132f,salt);
    for(float s:{-1.f,1.f}){
        f.block(.552f*s,1.092f,.101f,.083f,2.111f,.110f,salt);
        f.block(.542f*s,.247f,.164f,.115f,.384f,.028f,crema);
        for(int j=0;j<2;j++){
            if(s>0)continue;
            rod(f.at(-.5f,.394f+j*1.342f,.148f),f.at(-.5f,.498f+j*1.342f,.148f),.021f,brass,7);
        }
    }
    if(hero)leaf.block(0,1.067f,.011f,.965f,1.852f,.07f,glaze(colour,fr,.11f));
    else leaf.block(0,1.118f,.011f,.965f,1.954f,.07f,glaze(colour,fr,.11f));
    leaf.pane(0,1.148f,.049f,.852f,1.692f,colour*.743f);
    leaf.pane(0,.876f,.054f,.784f,1.063f,colour);
    for(int j=0;j<5;j++){
        float y=1.52f+j*.092f;
        float th=0.f;
        if(hero){float q=std::max(0.f,when-71.414f-.013f*(4-j));th=.96f*sinf(q*43)*expf(-9.8f*q);}
        V across=Y*cosf(th)+leaf.f*sinf(th),out=leaf.f*cosf(th)-Y*sinf(th);
        box(leaf.at(0,y,.065f),leaf.r*.391f,across*.029f-out*.009f,out*.018f,salt*.917f);
    }
    leaf.block(0,1.441f,.062f,.815f,.083f,.056f,glaze(salt,colour,.25f));
    if(detail){
        for(int i=-3;i<=3;i++)leaf.pane(i*.101f,.874f,.055f,.005f,1.01f,colour*.655f);
        leaf.block(0,.293f,.056f,.865f,.040f,.032f,brass);
    }
    // Oval enamel changing-room token with its turn-button and keyhole.
    if(!hero){
    leaf.lip(0,1.156f,.063f,.438f,.277f,brass,18);
    leaf.lip(0,1.156f,.066f,.410f,.245f,china,18);
    char serial[3]={char('0'+number/10),char('0'+number%10),0};
    capitals(leaf.at(0,1.159f,.069f),leaf.r,Y,serial,.132f,navy,.175f,.155f,11);
    }
    leaf.block(.376f,.896f,.078f,.062f,.168f,.041f,brass);
    rod(leaf.at(.376f,.925f,.094f),leaf.at(.376f,.925f,.168f),.026f,aged,8);
    rod(leaf.at(.361f,.925f,.168f),leaf.at(.258f,.925f,.168f),.019f,brass,7);
    if(detail)leaf.lip(.376f,.843f,.099f,.016f,.025f,ink,6);
}
// Loose beach wrap on a peg. The two short, doubled ends span the louvres.
inline void wrap(const Workshop& a,Front f,M c,float phase){
    auto at=[&](float x,float u){
        float k=tele::flutter(u,.7f*x,phase,a.t*.61f);
        float z=.095f+.026f*cosf(19*x+u*.77f)+.034f*ease(u)*k;
        float y=-u*(.559f+.069f*x+.091f*sinf(piS*x))+.024f*cosf(14*x)*u;
        return f.at((x-.5f)*(.039f+.297f*sqrtf(u))+.037f*sinf(3.2f*u)+u*u*.022f*k,y,z);
    };
    for(int j=0;j<12;j++)for(int k=0;k<8;k++){
        float x=k*.125f,y=x+.125f,u=j/12.f,v=(j+1)/12.f;
        quad(at(x,u),at(y,u),at(y,v),at(x,v),j==8||j==10?fr:c*(.955f+.064f*grainS(j,k)));
    }
    rod(f.at(),f.at(0,0,.126f),.017f,aged,6);
}
inline void booth(const Workshop& a,Front f,int number,M shade,bool open,int detail,bool side){
    float half=.837f;
    // White-painted end grain, pitched corrugated zinc cap, mitred trim.
    f.block(0,1.244f,-.802f,half*2,2.342f,1.576f,shade*.77f);
    f.block(0,.089f,-.741f,1.713f,.178f,1.76f,lime);
    stripes(f.shift(0,1.275f,0),1.658f,2.258f,9,shade,detail);
    if(side)for(float s:{-1.f,1.f}){
        Front sidePanel(f.at((half+.001f)*s,1.275f,-.788f),-f.f*s);
        stripes(sidePanel,1.548f,2.275f,9,shade,detail);
    }
    door(f,number,shade,open,detail,a.t);
    for(float s:{-1.f,1.f}){
        f.block(s*.803f,1.268f,.039f,.064f,2.319f,.095f,edge);
        f.block(s*.794f,.184f,.049f,.093f,.18f,.108f,crema);
    }
    f.block(0,2.382f,-.77f,1.72f,.118f,1.807f,edge);
    V crown=f.at(0,2.819f,.111f),e=f.at(.864f,2.423f,.111f),g=f.at(-.864f,2.423f,.111f);
    tri(crown,e,g,fr);tri(crown-f.f*1.787f,e-f.f*1.787f,g-f.f*1.787f,salt);
    for(int s:{-1,1}){
        V a0=f.at(0,2.842f,.213f),a1=f.at(.881f*s,2.417f,.213f);
        V axis=unit(a1-a0),up=unit(cross(axis,f.f))*s;
        M colour=glaze(shade,navy,.254f);
        box((a0+a1)*.5f-f.f*.956f,(a1-a0)*.50f,up*.034f,f.f*.957f,colour);
        if(detail||side)for(int j=1;j<7;j++){
            V q=mix(a0,a1,j/7.f)+up*.042f;
            rod(q,q-f.f*1.905f,.014f,colour*1.14f,5,false);
        }
        box((a0+a1)*.5f+f.f*.003f,(a1-a0)*.506f,up*.043f,f.f*.019f,salt);
    }
    rod(f.at(0,2.856f,.246f),f.at(0,2.856f,-1.701f),.032f,shine,7);
    f.lip(0,2.592f,.119f,.267f,.267f,brass,16);
    f.lip(0,2.592f,.122f,.229f,.229f,ottanio,16);
    for(int j=-1;j<=1;j++)f.pane(0,2.592f+j*.053f,.129f,j?.175f:.212f,.022f,ice);
    if(number==14||number==5||number==21)wrap(a,f.shift(.657f,1.728f,.021f),number==14?fragola:limone,number*.391f);
}
inline void affiche(Front f,bool liquor){
    M sheet(238,219,173,PAPER),red(205,76,49,PAPER),blueInk(36,88,112,PAPER);
    f.block(0,1.343f,0,1.196f,1.862f,.147f,bottle);
    f.block(0,1.351f,.086f,1.108f,1.768f,.049f,brass);
    f.pane(0,1.35f,.115f,1.046f,1.701f,sheet);
    f.block(0,.458f,.047f,1.274f,.095f,.231f,brass);
    f.block(0,2.284f,.049f,1.313f,.083f,.225f,bottle);
    f.block(0,2.346f,.018f,1.223f,.052f,.163f,brass);
    for(float x:{-.461f,.461f}){
        f.block(x,.205f,-.013f,.081f,.41f,.114f,bottle);
        f.block(x,.042f,0,.203f,.084f,.331f,brass);
        f.block(x,1.343f,.122f,.018f,1.59f,.022f,aged);
    }
    Front q=f.shift(0,1.337f,.123f);
    if(liquor){
        q.pane(0,.018f,.001f,.906f,1.547f,red);
        q.lip(.041f,.067f,.004f,.698f,.698f,sheet,32);
        // The quartered blood orange on a starched white bar towel.
        q.lip(.041f,.067f,.007f,.656f,.656f,miele,32);
        for(int i=0;i<9;++i){
            float x=i*turnS/9+.327f;
            disc(q.at(.041f,.067f,.010f),q.r*.296f,Y*.296f,i%2?aprica:corallo,6,x,x+.64f);
        }
        V axis=unit(Y+q.r*.201f),r=unit(q.r-Y*.201f),p=q.at(-.069f,.034f,.023f);
        rect(p-axis*.135f,r*.116f,axis*.266f,bottle);
        rect(p+axis*.223f,r*.042f,axis*.233f,bottle);
        quad(p-r*.116f+axis*.127f,p+r*.116f+axis*.127f,p+r*.042f+axis*.225f,p-r*.042f+axis*.225f,bottle);
        rect(p+axis*.461f,r*.051f,axis*.021f,brass);
        rect(p-axis*.112f+q.f*.002f,r*.107f,axis*.147f,sheet);
        disc(p-axis*.112f+q.f*.004f,r*.074f,axis*.074f,red,12);
        capitals(p-axis*.113f+q.f*.006f,r,axis,"A",.094f,edge);
        capitals(q.at(0,.598f,.004f),q.r,Y,"AMARO",.146f,edge,.15f,.157f);
        capitals(q.at(0,-.566f,.004f),q.r,Y,"ARANCIO",.098f,sheet,.16f,.166f);
        q.pane(0,-.674f,.005f,.63f,.012f,sheet);
    }else{
        q.pane(0,.026f,.001f,.907f,1.548f,skyCloth);
        q.lip(.145f,.297f,.003f,.427f,.427f,crema,30);
        for(int j=0;j<10;j++){
            float h=-.744f+.057f*j;
            q.pane(0,h+.0285f,.005f,.907f,.059f,j%2?blueInk:ottanio);
        }
        q.joint(-.056f,-.306f,-.045f,.515f,.010f,.015f,navy);
        tri(q.at(-.065f,.487f,.013f),q.at(-.361f,-.095f,.013f),q.at(-.066f,-.173f,.013f),sheet);
        tri(q.at(-.017f,.41f,.015f),q.at(-.022f,-.176f,.015f),q.at(.369f,-.127f,.015f),red);
        quad(q.at(-.359f,-.194f,.019f),q.at(.38f,-.194f,.019f),q.at(.227f,-.299f,.019f),q.at(-.291f,-.299f,.019f),navy);
        q.pane(.01f,-.212f,.022f,.631f,.019f,sheet);
        capitals(q.at(0,.647f,.011f),q.r,Y,"AURORA",.131f,edge,.169f,.141f);
        capitals(q.at(0,-.535f,.027f),q.r,Y,"REGATA",.123f,fr,.158f,.156f);
        capitals(q.at(0,-.669f,.028f),q.r,Y,"1962",.062f,fr);
    }
}
} // namespace cabine
inline void Workshop::bath()const{
    // Changing cubicles. The two blues in the lee of the loggia are
    // positioned behind the dining side of the red and yellow towel shots.
    auto rank=[&](V p,V r,int first,int count,int colorSet){
        for(int i=0;i<count;i++){
            Front f(p+r*(1.716f*i),r);if(!casting(f.at(0,1.53f,-.73f),2.052f))continue;
            static constexpr M shades[]={riviera,blue,riviera,aprica,corallo,aprica,ice,blue};
            M shade=shades[(i+colorSet)%8];
            if(first==1&&i==2)shade=glaze(aprica,lime,.269f);
            int detail=px(f.o)>78.f;
            cabine::booth(*this,f,i+first,shade,(i+first)%7==5,detail,i==0||i==count-1);
        }
    };
    rank({-19.21f,.16f,13.936f},X,1,4,2);
    rank({6.196f,.16f,14.183f},X,11,6,0);
    rank({-13.70f,.16f,-13.713f},-X,21,5,3);
    rank({15.20f,.16f,-13.396f},-X,31,4,0);
    Front P({-12.391f,.16f,12.657f},horizontal(-.226f)),Q({16.998f,.16f,12.203f},horizontal(.174f));
    if(casting(P.at(0,1.38f),1.717f))cabine::affiche(P,false);
    if(casting(Q.at(0,1.38f),1.717f))cabine::affiche(Q,true);
}
} // namespace summer
