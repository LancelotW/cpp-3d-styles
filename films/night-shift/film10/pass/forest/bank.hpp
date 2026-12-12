#pragma once
namespace forest {
// Sword ferns, sasa and trailing vines occupy different layers above the
// stone ditch. Fan centres and the rain-bent leaf tips are all independent.
inline void sasa(Scene&s,V p,float h,int seed){
    if(!s.visible(p+UP*(h*.51f),h*1.14f))return;
    Random q(seed);
    V tone=mix(rgb(0x4b6539),rgb(0x91864e),q())*q(.59f,1.16f);
    float angle=q(0,TAU);
    for(int i=0;i<11;i++){
        V d=radial(angle+2.399963f*i+q(-.37f,.37f)),across=cross(d,UP);
        float w=h*q(.023f,.073f),len=h*q(.4f,1.15f);
        float fold=q(.09f,.38f);
        V root=p+d*q(0.f,.064f);
        V end=root+d*(len*q(.21f,.78f))+UP*(len*q(.55f,1.f));
        V mid=(root+end)*.5f+UP*(fold*len);
        V ridge=mid+UP*(w*.21f),left=mid+across*w,right=mid-across*w;
        Mat shade=cryptomeria(tone*q(.57f,1.18f)),sheen=shade;
        sheen.base*=1.24f;sheen.rough=.32f;
        s.tri(root,left,ridge,shade);s.tri(ridge,left,end,shade);
        s.tri(root,ridge,right,sheen);s.tri(right,ridge,end,sheen);
    }
}
inline void tuft(Scene&s,V p,float height,float width,int seed){
    if(!s.visible(p+UP*(height*.36f),std::max(height,width)*1.27f))return;
    Random q(seed);
    float angle=q(.0f,TAU);
    V body=mix(rgb(0x255042),rgb(0x666e38),q())*q(.53f,1.07f);
    Mat mat=cryptomeria(body);
    for(int j=0;j<5;j++){
        V d=radial(angle+j*2.39996f);
        V sideways=cross(d,UP)*width*q(.33f,.8f)+UP*(height*q(-.19f,.19f));
        V tip=p+UP*(height*q(.42f,1.11f))+d*(width*q(.38f,1.07f));
        s.sprig(p-sideways,p+sideways,tip+sideways,tip-sideways,mat,5+q.index(2));
    }
}
inline void creeper(Scene&s,const RidgeForm&g,int seed){
    if(g.wall<.83f)return;
    Random r(seed);
    V p=g.wallAt(g.wall+.1f,.107f),f=g.roadbase.f;
    if(!s.visible(p,2.68f))return;
    Mat wood=mineral(rgb(0x433b21),BARK,.24f);
    int count=3+r.index(8);
    bool close=dist2(s.cam.p,p)<sq(28);
    for(int k=0;k<count;k++){
        Random r(hash32(uint32_t(seed)+0xae371f3u*k));
        float l=std::min(g.wall*.81f,r(.22f,1.41f));
        V down=norm(g.roadbase.r*(-g.side*.27f)-UP);
        V root=p+f*r(-.45f,.45f);
        V tip=root+down*l+f*r(-.21f,.21f);
        V side=f*(.36f*l);
        Mat m=cryptomeria(mix(rgb(0x28482e),rgb(0x7c8038),r())*r(.48f,1.02f));
        s.sprig(tip-side,tip+side,root+side,root-side,m,5+r.index(2));
        if(!close)continue;
        V prev=root;
        for(int j=1;j<=7;j++){
            float t=j/7.f;
            V p=mix(root,tip,t)+f*(sinf(t*12.3f+k)*.036f);
            s.line(prev,p,.0034f,wood,3);
            V A=f*(j%2?.065f:-.064f);
            V end=p+A+down*.067f;
            V mid=mix(p,end,.5f);
            V x=down*r(.027f,.046f);
            s.quad(p,mid-x,end,mid+x,m);
            prev=p;
        }
    }
}
inline void undergrowth(Scene&s,int sta,int side){
    RidgeForm b(sta,side);
    if(b.deck>.84f)return;
    float range=dist2(s.cam.p,b.at(8,1));
    bool bend=between(sta,-762,-553),tight=side>0&&bend;
    bool limited=(side<0&&overtake(sta)>.15f)||(side>0&&lastGlade(sta)>.01f);
    if(range>sq(bend?128:86))return;
    bool near=range<sq(39),detail=range<sq(18);
    float patch=fb(sta*.067f,side*2.3f,17);
    int id=int(hash32(uint32_t(sta)*0x1014921u+side*0x5a79314bu));
    if(b.wall>.65f&&hash(sta,side,71)<.19f)creeper(s,b,id);
    if(!s.visible(b.at(8,1.72f),7.3f))return;
    // A staggered verge creates gaps in the wet highlights. The lower
    // boulder shelf is thick with new growth but never enters the lane.
    int count=tight?13:bend?9:near?7:4;
    for(int j=0;j<count;j++){
        Random q(uint32_t(id)+j*0x292e311u);
        float d=j%4==0?q(5.65f,6.82f):q(6.81f,11.79f);
        float a=sta+q(.04f,2.93f);
        if(side>0&&between(a,-22.f,31.f))continue;
        RidgeForm g(a,side);
        d=std::max(d,g.ledge()+.056f);
        float drop=q(.06f,.25f);
        V p=g.ground(d,-drop);
        float h=q(.61f,2.14f)*(.67f+.76f*patch);
        if(limited)h*=.43f;
        if(!s.visible(p,h*1.87f))continue;
        if(j%3==1)shingle(s,p,q(.38f,1.35f),id+j,near);
        if(j%3||patch>.43f)tuft(s,p,h,h*q(.59f,1.12f),id+372+j);
        if(j%4==0&&near)sasa(s,p,h*.78f,id+514+j);
        if(j%4==0&&bend&&!limited&&d>6.43f&&q()<.49f){
            float f=q(2.4f,4.91f)*mix(.77f,1.f,patch);
            if(tight)f=std::min(f,std::max(.84f,g.roadbase.p.y-p.y+.09f));
            cedar(s,p,f,q(.043f,.11f),id+164+j,-.1f,true);
            hollow::fans(s,p,f,id+515+j);
        }
    }
    if(!near)return;
    for(int j=0;j<(detail?12:6);j++){
        Random r(uint32_t(id)+j*4559u);
        RidgeForm a(sta+r(0.f,2.96f),side);
        if(side<0&&fabsf(a.chain-7.12f)<.79f)continue;
        float d=r(4.863f,5.28f);
        float h=r(.15f,.59f)*(.26f+.83f*patch);
        V p=a.at(d,.036f);
        if(!s.visible(p,h*1.71f))continue;
        if(j%2==0)sasa(s,p,h,id+912+j);
        else if(patch>.4f)tuft(s,p,h,h*.83f,id+714+j);
    }
}
inline void cutBanks(Scene&s){
    float station=s.car[0].station;
    int center=int(floorf(station/3));
    for(int i=0;i<=104;i++){
        int a=3*(center+(i%2?-(i+1)/2:i/2));
        if(viaduct(a))continue;
        for(int side:{-1,1})undergrowth(s,a,side);
    }
}
inline void crag(Scene&s){
    if(!between(s.car[0].station,-1700,-998))return;
    // Twin shoulders above the gorge. These are the steep timbered spurs
    // on the camera side and the opposite side of the steel bridge.
    for(int i=0;i<2;i++)for(int side:{-1,1}){
        int start=i?-1233:-1549,end=i?-1153:-1442;
        for(int a=start;a<end;a+=3)for(int j=0;j<23;j++){
            unsigned id=uint32_t(a)*0x377d6bf1u+uint32_t(side)*0x911bdf43u+uint32_t(j)*0x1ef79035u;
            Random r(hash32(id));
            float station=a+r(0,2.99f);
            float d=7.8f+3.03f*j+r(-1.02f,1.37f);
            RidgeForm f(station,side);
            if(f.width(d)<d-.12f)continue;
            float height=r(12.4f,23.1f),rad=r(.11f,.27f);
            V p=f.ground(d,-r(.3f,1.8f));
            if(f.deck>.84f&&d<26.f)continue;
            if(!s.visible(p+UP*height*.5f,height*.69f))continue;
            if(dist2(p,s.cam.p)>sq(307))continue;
            if(side>0&&d<13.f&&between(station,-1514,-1425))continue;
            if(side>0&&d<32.f&&between(station,-1242,-1153))continue;
            if(side>0&&d>14&&s.shot=="bridges"){
                float y=f.roadbase.p.y-p.y;
                height=std::min(height,y+std::max(2.1f,d*.39f-3.f));
            }
            if(height<1.59f)continue;
            cedar(s,p,height,rad,int(id),-.041f,true);
        }
    }
}
} // namespace forest
