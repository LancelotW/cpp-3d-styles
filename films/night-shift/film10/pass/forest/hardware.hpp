#pragma once
namespace forest {
inline bool between(float x,float a,float b){return a<=x && x<b;}
inline float interval(float x,float a,float b,float blend){
    return smooth(a-blend,a,x)*smooth(b+blend,b,x);
}
inline bool viaduct(float s){return between(s,-1448,-1232);}
inline bool hasRail(float chain,int side){
    if(side>0)return !between(chain,-1196,-1100);
    return !(between(chain,-360,-148)||between(chain,-1776,-1652)||between(chain,-1588,-1532)||
             between(chain,-1192,-1128)||between(chain,-1060,-1008)||
             between(chain,-936,-876)||between(chain,-812,-764)||
             between(chain,-576,-500)||between(chain,-456,-388)||
             between(chain,-140,-64)||between(chain,-36,20)||between(chain,60,156));
}
inline void disc(Scene&s,V p,V r,V u,Mat m,int n=16){
    V a=p+r;
    for(int i=1;i<=n;i++){
        float t=(TAU/n)*i; V b=p+r*cosf(t)+u*sinf(t);
        s.tri(p,a,b,m);a=b;
    }
}
inline void ring(Scene&s,V p,V r,V u,float inside,Mat m,int n=16){
    V a=r;
    for(int i=1;i<=n;i++){
        float t=(TAU/n)*i; V b=r*cosf(t)+u*sinf(t);
        s.quad(p+a,p+b,p+b*inside,p+a*inside,m);a=b;
    }
}
inline void guardSpan(Scene&s,int sta,int side,bool near){
    // Rolled, hemmed W-section viewed from the road. The profile continues
    // through four-metre laps. The long crests catch the narrow headlight rim.
    constexpr float Y[]={.443f,.451f,.473f,.511f,.529f,.547f,.592f,.618f,.641f,.687f,.708f,.73f,.772f,.796f,.805f};
    constexpr float X[]={4.562f,4.581f,4.574f,4.487f,4.477f,4.482f,4.552f,4.565f,4.552f,4.482f,4.477f,4.487f,4.574f,4.581f,4.562f};
    const int step=near?4:2;
    float mass=hash(sta/4,side,883);
    Mat paint=painted(rgb(0xcaccc2)*(.91f+.084f*mass),BEAM,.34f,.16f,.49f);
    Mat edge=painted(rgb(0xc1c5c7),BEAM,.237f,.49f,.43f);
    Mat bolt=painted(rgb(0xadadb0),FERRO,.28f,.63f,.32f);
    Mat steel=painted(rgb(0x969997),PIER,.418f,.29f,.32f);
    Mat iron=painted(rgb(0x666869),FERRO,.386f,.56f,.32f);
    // Normals at the bends come from both adjoining folds. Even a single
    // passing crest carries a curved strip of wet, reflected sky.
    V bends[15];
    for(int k=0;k<=14;k++){
        int low=std::max(0,k-1),high=std::min(14,k+1);
        V l=norm(V(Y[k]-Y[low],side*(X[low]-X[k]),0));
        V h=norm(V(Y[high]-Y[k],side*(X[k]-X[high]),0));
        bends[k]=norm(l+h);
    }
    Road a=road(sta);
    bool mid=dist2(s.cam.p,a.p)<sq(85);
    for(int i=1;i<=step;i++){
        Road b=road(sta+(4.f/step)*i);
        constexpr int lo[]={0,2,4,7,10,12,14};
        int count=mid?14:6;
        for(int j=0;j<count;j++){
            int k=mid?j:lo[j],l=mid?j+1:lo[j+1];
            V A=a.point(side*X[k],Y[k]),B=b.point(side*X[k],Y[k]);
            V C=b.point(side*X[l],Y[l]),D=a.point(side*X[l],Y[l]);
            V face=norm(V(Y[l]-Y[k],side*(X[k]-X[l]),0));
            V low=mix(face,bends[k],mid?.78f:.49f),high=mix(face,bends[l],mid?.78f:.49f);
            s.quad(A,B,C,D,a.dir(low),b.dir(low),b.dir(high),a.dir(high),(k==0||l==14)?edge:paint);
        }
        a=b;
    }
    Road pole=road(sta);
    V R=pole.r*side,F=pole.f,U=UP;
    V base=pole.point(side*4.673f,-.054f);
    V top=base+U*.872f;
    s.line(base,top,.064f,steel,near?9:5);
    if(near){
        s.box(base+U*.109f,R*.092f,U*.023f,F*.105f,iron);
        s.box(base+U*.66f-R*.026f,R*.047f,U*.104f,F*.09f,iron);
        V fastener=pole.point(side*4.551f,.618f);
        s.line(fastener+R*.036f,fastener,.017f,iron,8);
        disc(s,fastener-R*.002f,F*.018f,U*.018f,steel,8);
        disc(s,fastener-R*.004f,F*.012f,U*.012f,bolt,6);
        s.line(top-U*.039f,top,.066f,bolt,9);
        disc(s,top,pole.r*.064f,pole.f*.064f,steel,9);
        // A raised overlap with the double row of mushroom-head rivets.
        for(int i=0;i<14;i++){
            V a1=pole.point(side*(X[i]-.004f),Y[i],.039f),b1=pole.point(side*(X[i+1]-.004f),Y[i+1],.039f);
            s.quad(a1,b1,b1+F*.011f-R*.002f,a1+F*.011f-R*.002f,iron);
        }
        if(dist2(s.cam.p,base)<sq(24.f)){
            for(float h:{.526f,.714f})for(float f:{-.147f,-.025f}){
                V p=pole.point(side*4.467f,h,f);
                disc(s,p+R*.007f,F*.019f,U*.019f,iron,10);
                disc(s,p+R*.005f,F*.016f,U*.016f,steel,10);
                for(int j=0;j<6;j++){
                    float a=TAU*j/6,b=TAU*(j+1)/6;
                    V n=F*cosf(a)+U*sinf(a),t=F*cosf(b)+U*sinf(b);
                    V a1=p+n*.0125f,b1=p+t*.0125f;
                    s.quad(a1+R*.0055f,b1+R*.0055f,b1-R*.003f,a1-R*.003f,bolt);
                    s.tri(a1-R*.003f,b1-R*.003f,p-R*.0042f,bolt);
                }
            }
        }
    }
    // A regularly spaced pair of cat's-eyes on a low zinc outrigger.
    int period=between(sta,-740,-604)||between(sta,-354,-174)||viaduct(sta)?8:12;
    if(sta%period==0){
        V p=base+U*1.003f-R*.079f;
        s.line(top-U*.045f,p,.021f,iron,5);
        s.line(p-F*.032f,p+F*.032f,.067f,steel,near?14:8);
        for(int d:{-1,1}){
            bool amber=side*d<0;
            V col=amber?V(1.f,.293f,.022f):V(.73f,.887f,.91f);
            V face=p+F*(.033f*d);
            disc(s,face,R*.063f,U*.063f,Mat(V(.011f),.41f),near?14:8);
            disc(s,face+F*(.003f*d),R*.054f,U*.054f,marker(col*1.34f),near?14:8);
            if(d*dot(F,s.cam.p-p)>0)s.glow(face+F*(.017f*d),col*.138f,.031f);
        }
    }
    if(!hasRail(sta-2,side)||!hasRail(sta+5,side)){
        int d=!hasRail(sta-2,side)?1:-1;
        Road q=road(d==1?sta:sta+4);
        V a1=q.point(side*4.49f,.623f);
        for(int j=0;j<8;j++){
            float angle=PI*(j+1)/8;
            V b=a1+q.r*(side*.12f*(1-cosf(angle)))-q.f*(d*.085f*sinf(angle));
            float prev=PI*j/8;
            V a=a1+q.r*(side*.12f*(1-cosf(prev)))-q.f*(d*.085f*sinf(prev));
            s.quad(a-U*.16f,b-U*.16f,b+U*.16f,a+U*.16f,paint);
        }
    }
}
struct Pole {
    float station;int side;int style=0;float power=1;
};
inline constexpr Pole bulbs[]={
    {-1812,-1},{-1758,-1},{-1703,1,1},{-1659,1},{-1623,-1,0,1.23f},{-1589,-1,1,.92f},
    {-1546,1,0,1.22f},{-1503,1},{-1468,-1,0,1.14f},{-1432,-1},{-1396,-1,0,.76f},
    {-1353,-1,1,.76f},{-1308,-1},{-1268,-1},{-1226,-1,1},{-1174,-1},
    {-1139,-1,0,.88f},{-1092,1,1,1.03f},{-1067,-1,0,1.08f},{-1028,-1},{-991,1,0,.82f},
    {-957,1},{-915,-1,1},{-876,-1,0,1.19f},{-822,1},{-773,1,1},{-729,-1},
    {-693,-1,0,1.06f},{-656,-1,1,1.14f},{-621,-1,0,1.06f},{-584,-1},{-543,1,1,1.08f},
    {-501,-1},{-468,-1,0,1.11f},{-433,1,1},{-397,-1,0,1.13f},{-359,-1},
    {-316,1,1,1.04f},{-271,1},{-235,1,0,1.15f},{-196,1,1},{-153,-1},
    {-111,-1,0,1.17f},{-69,-1,0,.77f},{-29,-1,1},{3.25f,-1,2},{46,-1,1,.71f},
    {94,-1},{146,1},{203,-1},{259,-1,1},{319,-1},{376,1}
};
inline void streetlight(Scene&s,const Pole&lamp,float activeStation){
    float station=lamp.station; int side=lamp.side;
    Road L=road(station);
    V inward=L.r*(-side),f=norm(cross(UP,inward)),up=UP;
    V base=L.point(side*4.865f,-.04f);
    V lampCenter=base+up*6.64f+inward*2.085f;
    bool mercury=lamp.style==1;
    V tint=mercury?V(.392f,.76f,1.f):lamp.style==2?V(1,.553f,.226f):V(1,.414f,.13f);
    V power=lamp.style==2?V(51,27,11):mercury?V(23,43,60):V(54,22,7);
    if(fabsf(station-activeStation)<306.f)s.lamp(lampCenter,power*lamp.power,18.75f);
    if(!s.visible(base+up*3.44f,4.7f))return;
    float dd=dist2(base,s.cam.p);
    bool near=dd<sq(88);
    auto p=[&](float x,float y,float z=0){return base+inward*x+up*y+f*z;};
    const Mat pole=painted(rgb(0x8c9490),POLE,.39f,.41f,.41f);
    const Mat ring=painted(rgb(0x6a7277),FERRO,.31f,.59f,.46f);
    const Mat shell=painted(rgb(0xb6bcb1),ENAMEL,.3f,.4f,.24f);
    const Mat dark=painted(rgb(0x303638),FERRO,.4f,.64f,.21f);
    const Mat ceramic=painted(rgb(0xd0cfbb),ENAMEL,.27f,.04f,.45f);
    // The swan neck is a bent tube of decreasing section. Junction box,
    // footing studs, inspection panel and weatherproof lip catch low beams.
    s.line(p(0,.0f),p(0,2.11f),.088f,pole,near?10:6);
    s.line(p(0,2.08f),p(0,5.37f),.066f,pole,near?9:5);
    int arc=near?9:5;
    V a=p(0,5.36f);
    for(int i=1;i<=arc;i++){
        float q=PI*.5f*i/arc;
        V b=p(1.51f*(1-cosf(q)),5.36f+1.486f*sinf(q));
        s.line(a,b,std::max(.061f-.023f*i/arc,.421f*sqrtf(dd)/s.cam.focal),pole,near?8:5);a=b;
    }
    s.line(a,p(1.894f,6.846f),.039f,ring,near?8:5);
    s.box(p(0,.116f),inward*.175f,UP*.134f,f*.181f,mineral(rgb(0x747571),CURB));
    if(near){
        for(float h:{.293f,2.084f,5.35f})s.line(p(0,h-.041f),p(0,h+.041f),h<2.1f?.094f:.072f,ring,10);
        s.box(p(0,.267f),inward*.144f,UP*.016f,f*.144f,dark);
        s.box(p(.078f,1.1f),inward*.023f,UP*.239f,f*.071f,ring);
        s.box(p(.102f,1.1f),inward*.004f,UP*.215f,f*.058f,pole);
        s.box(p(.084f,1.76f),inward*.006f,UP*.08f,f*.041f,ceramic);
        for(int a:{-1,1})for(int b:{-1,1})
            s.line(p(.106f*a,.277f,.105f*b),p(.106f*a,.312f,.105f*b),.014f,pole,6);
    }
    // Wide cast aluminium hood with a ribbed, pressed glass refractor.
    V core=p(2.085f,6.64f);
    int count=near?18:9;
    V ex=inward*.437f,ey=f*.173f;
    Mat bulb=Mat(V(.68f),.23f,.02f,.36f,tint*(lamp.power*29.f),K_LAMP);
    Mat prism=Mat(V(.46f),.27f,.02f,.76f,tint*(lamp.power*6.1f),K_LAMP);
    for(int i=0;i<count;i++){
        float a=TAU*i/count,b=TAU*(i+1)/count;
        V l=ex*cosf(a)+ey*sinf(a),r=ex*cosf(b)+ey*sinf(b);
        auto q=[&](V d,float t,float h){return core+d*t+up*h;};
        s.quad(q(l,.36f,.277f),q(r,.36f,.277f),q(r,1,.115f),q(l,1,.115f),shell);
        s.quad(q(l,1,.115f),q(r,1,.115f),q(r,1,.083f),q(l,1,.083f),dark);
        s.quad(q(l,.916f,.082f),q(r,.916f,.082f),q(r,.726f,.012f),q(l,.726f,.012f),prism);
        s.tri(q(l,.726f,.012f),q(r,.726f,.012f),q(V(),0,-.009f),bulb);
    }
    disc(s,core+up*.277f,ex*.36f,ey*.36f,pole,count);
    s.glow(core-UP*.029f,tint*(lamp.power*18.f),.126f);
    if(near){
        s.glow(core+inward*.194f-UP*.014f,tint*(lamp.power*4.37f),.073f);
        s.glow(core-inward*.194f-UP*.014f,tint*(lamp.power*4.37f),.073f);
    }
}
}
