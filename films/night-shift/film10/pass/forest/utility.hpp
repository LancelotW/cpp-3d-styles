#pragma once
namespace forest {
// A small distribution line survives on the uphill shelf. The swan-neck
// highway lights and the service poles are independent runs.
struct ServicePole {
    V foot,r,f;
    float height;
    ServicePole(float station,float h):height(h){
        Road q=road(station);foot=q.point(-5.167f,.02f);r=q.r;f=norm(cross(r,UP));
    }
    V point(float x,float y,float z=0)const{return foot+r*x+UP*y+f*z;}
    V insulator(int n)const{
        if(n==3)return point(.371f,height-2.84f);
        if(n==4)return point(.206f,height-3.12f);
        return point((n-1)*.682f,height+.192f);
    }
    void build(Scene&s,int k)const{
        if(!s.visible(foot+UP*(height*.51f),height*.626f))return;
        Mat concrete=mineral(rgb(0x696b64),CURB,.39f);
        Mat dark=painted(rgb(0x40403d),FERRO,.51f,.37f,.21f);
        Mat iron=painted(rgb(0x727879),FERRO,.38f,.61f,.32f);
        Mat old=painted(rgb(0x222725),POLE,.58f,.27f,.34f);
        Mat stripe=painted(rgb(0xba822e),ENAMEL,.45f,.03f,.33f);
        Mat porcelain=painted(rgb(0xb5b7a6),ENAMEL,.25f,.06f,.78f);
        bool close=dist2(s.cam.p,foot)<sq(54.f);
        float h=height;
        s.line(foot,point(0,h*.544f),.127f,concrete,8);
        s.line(point(0,h*.54f),point(0,h+.41f),.092f,concrete,8);
        s.line(point(0,.43f),point(0,1.51f),.134f,old,9);
        for(float y:{.467f,.797f,1.122f})s.line(point(0,y),point(0,y+.159f),.135f,stripe,9);
        s.box(point(0,h),r*.91f,UP*.043f,f*.061f,dark);
        s.box(point(.183f,h-2.901f),r*.26f,UP*.033f,f*.046f,dark);
        for(int m=0;m<3;m++){
            V p=insulator(m);
            s.line(p,p-UP*.16f,.035f,porcelain,5);
            for(int i=0;i<(close?3:1);i++){
                V v=p-UP*(.024f+.044f*i);
                s.line(v,v-UP*.018f,.074f,porcelain,6);
            }
        }
        for(int j:{-1,1}){
            s.line(point(.71f*j,h-.03f),point(0,h-.682f),.014f,iron,4);
            if(close)for(int i=0;i<8;i++){
                float a=1.97f+i*.54f+(j>0?.27f:0);
                s.line(point(0,a),point(.23f*j,a),.011f,iron,4);
                s.line(point(.229f*j,a-.01f),point(.229f*j,a+.033f),.013f,iron,4);
            }
        }
        for(float y:{h-.03f,h-2.91f,h-.694f})s.line(point(0,y-.042f),point(0,y+.042f),.132f,iron,8);
        if(k%4==1){
            V hub=point(.37f,h-1.95f);
            s.box(hub-UP*.43f,r*.356f,UP*.046f,f*.315f,dark);
            s.line(hub-UP*.426f,hub+UP*.37f,.232f,iron,10);
            s.line(hub+UP*.37f,hub+UP*.418f,.256f,dark,10);
            disc(s,hub+UP*.418f,r*.256f,f*.256f,iron,10);
            for(int i:{-1,1}){
                V p=hub+f*(i*.108f)+UP*.41f;
                s.line(p,p+UP*.143f,.041f,porcelain,6);
                V a=point(.14f,h-.34f,.13f*i);
                s.line(p+UP*.143f,a,.012f,old,4);
                s.line(a,insulator(i+1),.012f,old,4);
            }
        }
    }
    void span(Scene&s,const ServicePole&other,int seed)const{
        V mid=(foot+other.foot)*.5f+UP*height;
        if(!s.visible(mid,len(foot-other.foot)*.56f+5))return;
        Mat cable=Mat(rgb(0x222423),.67f,.18f,.11f);
        for(int i=0;i<5;i++){
            V a=insulator(i),b=other.insulator(i);
            float drop=(i<3?.782f:1.107f)+.194f*hash(seed,i,60);
            V prev=a;
            for(int j=1;j<=14;j++){
                float t=j/14.f;V to=mix(a,b,t)-UP*(drop*4.f*t*(1-t));
                float width=std::max(i==3?.015f:.007f,.245f*len(mid-s.cam.p)/s.cam.focal);
                V n=norm(cross(to-prev,s.cam.p-prev))*width;
                s.quad(prev-n,to-n,to+n,prev+n,cable);
                prev=to;
            }
        }
    }
};
inline void utilities(Scene&s){
    static constexpr float line1[]={-1212,-1178,-1144,-1107,-1071,-1034,-997,-959,-927,-891,-857,-827};
    static constexpr float line2[]={-590,-555,-520,-479,-445,-407,-366};
    auto run=[&](const auto&stations){
        for(int i=0;i<int(std::size(stations));i++){
            float a=stations[i];if(fabsf(a-s.car[0].station)>222.f)continue;
            ServicePole p(a,8.58f+.23f*hash(i,17,443));
            p.build(s,i);
            if(i>0){
                ServicePole prev(stations[i-1],8.58f+.23f*hash(i-1,17,443));
                prev.span(s,p,i);
            }
        }
    };
    run(line1);run(line2);
}
} // namespace forest
