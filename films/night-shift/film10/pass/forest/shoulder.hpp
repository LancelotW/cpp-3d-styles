#pragma once
namespace forest {
inline float lookout(float a,float d){
    return interval(a,-1627.2f-.34f*(d-5.f),-1607.f+.82f*(d-5.f),4.1f+.147f*d);
}
inline float openDeck(float a){return interval(a,-1448,-1232,41);}
inline float closeBend(float a){return interval(a,-752,-565,26);}
inline float overtake(float a){return interval(a,-379,-144,33);}
inline float lastGlade(float a){return interval(a,-278,23,34);}
inline float hillSide(float a,int side){
    if(side<0)return (1-overtake(a))*(1-openDeck(a));
    float ridge=.12f+.85f*smooth(.34f,.76f,n2(a*.0124f,2.1f,711));
    ridge=mix(ridge,.84f,overtake(a));
    ridge*=1-interval(a,-1199,-994,35)*.88f;
    return ridge*(1-closeBend(a))*(1-openDeck(a))*(1-lastGlade(a));
}
inline float wallHeight(float a,int side){
    if(side>0)return 0;
    float exposed=.86f*interval(a,-1777,-1653,15)+interval(a,-1588,-1532,16)+
        interval(a,-1192,-1128,13)+.78f*interval(a,-1060,-1008,13)+
        interval(a,-936,-876,16)+.84f*interval(a,-812,-765,18)+
        .97f*interval(a,-720,-603,19)+interval(a,-577,-500,16)+
        interval(a,-456,-389,17)+interval(a,-140,-65,12)+
        .73f*interval(a,-36,20,12)+interval(a,61,155,17);
    return exposed*(1.53f+2.45f*n2(a*.039f,.93f,77));
}
struct RidgeForm {
    Road roadbase;
    float chain;
    int side;
    float ridge,wall,deck,slip;
    RidgeForm(float a,int d):roadbase(road(a)),chain(a),side(d),ridge(hillSide(a,d)),wall(wallHeight(a,d)),deck(openDeck(a)){
        slip=.26f+.32f*n2(chain*.027f,side+4,1257);
    }
    V at(float x,float y)const{return roadbase.point(side*x,y);}
    float ledge()const{return 5.384f+wall*.274f;}
    // Keep the inner slope inside the local radius of curvature. The steep
    // western cuts meet a narrow crown of planted sugi and granite shoulder.
    float width(float d)const{
        float k=roadbase.curve*side;
        float lim=k>.01f?.77f/k:80.f;
        if(d<=14)return d;
        return std::min(d,std::max(16.f,lim));
    }
    float level(float d)const{
        float q=d-ledge();
        if(q<=0)return .147f;
        float lo=n2(chain*.038f,d*.072f,side+43);
        float gravel=fb(.341f*chain,.45f*d,73);
        float roughness=.22f+std::min(5.1f,q*.169f);
        float rise=.084f+wall+q*(.32f+.52f*lo);
        rise+=roughness*(gravel-.5f)*2.25f;
        float fall=.108f-q*(slip+.53f*lo);
        fall-=smooth(0,5.f,q)*(1.79f+lo*3.14f);
        fall+=(gravel-.5f)*roughness*2.83f;
        float y=mix(fall,rise,ridge)-deck*std::min(20.f,q*1.36f);
        if(side<0&&chain<-1511.f)y=mix(y,fall-.22f*q,lookout(chain,d));
        if(side>0&&between(chain,-773,-532))y=mix(y,.098f-.55f*q+.18f*(gravel-.52f),interval(chain,-763,-545,10));
        return y;
    }
    V ground(float d,float lift=0)const{
        d=width(d);return at(d,level(d)+lift);
    }
    V wallAt(float y,float outward=0)const{return at(5.384f+y*.274f-outward,y+.127f);}
};
inline void deckSpan(Scene&s,float at){
    Road a=road(at),b=road(at+2);
    if(!s.visible(a.point(0,-1.3f),7.2f))return;
    Mat deck=mineral(rgb(0x888981),DECK,.28f);
    Mat steel=painted(rgb(0x415650),FERRO,.45f,.5f,.34f);
    Mat dark=painted(rgb(0x253e3f),FERRO,.48f,.33f,.19f);
    for(int side:{-1,1}){
        auto sweep=[&](float l,float h,float ll,float hh,Mat m){
            s.quad(a.point(side*l,h),b.point(side*l,h),b.point(side*ll,hh),a.point(side*ll,hh),m);
        };
        sweep(4.325f,-.016f,4.479f,.029f,deck);
        sweep(4.479f,.029f,4.494f,.16f,deck);
        sweep(4.494f,.16f,5.104f,.16f,deck);
        sweep(5.104f,.16f,5.135f,-.51f,deck);
        sweep(5.135f,-.51f,3.984f,-.72f,deck);
        sweep(4.092f,-.646f,4.092f,-1.919f,steel);
        sweep(4.214f,-1.857f,4.214f,-2.014f,dark);
        sweep(4.214f,-2.014f,3.775f,-2.014f,steel);
        s.line(a.point(side*5.161f,-.282f),b.point(side*5.161f,-.282f),.067f,dark,5);
        if(int(at)%4==0)
            s.box(a.point(side*4.118f,-1.253f),a.r*.091f,UP*.654f,a.f*.043f,steel);
    }
    s.quad(a.point(-4.12f,-.71f),a.point(4.12f,-.71f),b.point(4.12f,-.71f),b.point(-4.12f,-.71f),dark);
}
inline void abutments(Scene&s){
    Mat concrete=mineral(rgb(0x868981),DECK,.32f),shade=mineral(rgb(0x5f645e),DECK,.28f);
    for(int i=0;i<=8;i++){
        Road a=road(-1448.f+27.f*i);
        V X=a.r,Y=UP,Z=norm(cross(X,Y));
        if(!s.visible(a.point(0,-24),30))continue;
        V p=a.p-Y*2.15f;
        s.box(p-Y*.34f,X*4.48f,Y*.478f,Z*1.19f,concrete);
        for(int j:{-1,1}){
            V side=X*j;
            V t=p+side*4.46f-Y*.781f,b=p+side*1.44f-Y*3.3f;
            s.quad(t+Z*.947f,t-Z*.947f,b-Z*.947f,b+Z*.947f,shade);
            for(int k:{-1,1})s.tri(t+Z*(k*.947f),b+Z*(k*.947f),p+side*1.44f-Y*.781f+Z*(k*.947f),concrete);
        }
        s.box(p-Y*43,X*1.47f,Y*42.37f,Z*1.23f,concrete);
        s.box(p-Y*4.41f,X*1.51f,Y*.13f,Z*1.267f,shade);
        s.line(p+X*1.64f,p+X*1.64f-Y*19,.091f,painted(rgb(0x283738),FERRO),7);
    }
}
inline void shoulderSpan(Scene&s,int sta,int side){
    RidgeForm a(sta,side),b(sta+2,side);
    bool near=s.visible(a.at(5.3f,.95f),5.5f);
    Mat gutter=mineral(rgb(0x8e8b7f),CURB,.62f);
    Mat bitumen=Mat(rgb(0x3b3a35),.54f,.06f,.61f,V(),K_TERRAIN,GRAVEL);
    Mat clay=Mat(rgb(0x493a28),.69f,.02f,.24f,V(),K_TERRAIN,SOIL);
    Mat rock=mineral(rgb(0x554f40),BASALT,.34f);
    Mat lining=mineral(rgb(0x797769),CONCRETE,.45f);
    if(near){
        auto span=[&](float x,float y,float xx,float yy,Mat m){
            s.quad(a.at(x,y),b.at(x,y),b.at(xx,yy),a.at(xx,yy),m);
        };
        span(4.33f,-.016f,4.502f,-.008f,bitumen);
        span(4.502f,-.008f,4.534f,.083f,gutter);
        span(4.534f,.083f,4.746f,.096f,gutter);
        span(4.746f,.096f,4.802f,.023f,bitumen);
        span(4.802f,.023f,5.114f,.061f,clay);
        span(5.114f,.061f,5.384f,.127f,clay);
        if(sta%6==0&&dist2(a.at(4.65f,0),s.cam.p)<sq(31)){
            Mat iron=painted(rgb(0x373936),FERRO,.45f,.49f,.41f);
            Road q=a.roadbase;
            V p=q.point(side*4.87f,.086f,.4f);
            for(int i=0;i<14;i++)s.box(p+q.f*((i-7)*.048f),q.r*.13f,UP*.017f,q.f*.011f,iron);
            for(int i:{-1,1})s.box(p+q.r*(.12f*i),q.r*.015f,UP*.018f,q.f*.366f,iron);
        }
        if(a.wall+b.wall>.004f){
            if(sta==6&&side<0){
                // The spring runs out of a box culvert below the hill.
                // Leave the full bore clear through the masonry facing.
                auto part=[&](float left,float right){
                    V p0=mix(a.wallAt(0),b.wallAt(0),left),p1=mix(a.wallAt(0),b.wallAt(0),right);
                    V p2=mix(a.wallAt(.67f),b.wallAt(.67f),right),p3=mix(a.wallAt(.67f),b.wallAt(.67f),left);
                    s.quad(p0,p1,p2,p3,lining);
                };
                part(0,.27f);part(.85f,1);
                s.quad(a.wallAt(.67f),b.wallAt(.67f),b.wallAt(b.wall),a.wallAt(a.wall),lining);
            }else s.quad(a.wallAt(0),b.wallAt(0),b.wallAt(b.wall),a.wallAt(a.wall),lining);
            s.quad(a.wallAt(a.wall,.069f),b.wallAt(b.wall,.069f),b.wallAt(b.wall+.103f,.069f),a.wallAt(a.wall+.103f,.069f),gutter);
            s.quad(a.wallAt(a.wall+.103f,.069f),b.wallAt(b.wall+.103f,.069f),b.wallAt(b.wall+.103f,-.257f),a.wallAt(a.wall+.103f,-.257f),gutter);
            if(a.wall>1.f&&b.wall>1.f){
                Mat drain=painted(rgb(0x393d39),FERRO,.39f,.48f,.43f);
                if(sta%8==0){
                    V axis=a.roadbase.f*.091f;
                    V p=a.wallAt(.472f,.027f);
                    disc(s,p,axis,UP*.088f,Mat(.003f,.98f),11);
                    ring(s,p-a.roadbase.r*(.005f*side),axis,UP*.088f,.742f,drain,11);
                    s.line(a.wallAt(.11f,.063f),a.wallAt(a.wall+.094f,.063f),.046f,drain,8);
                    if(dist2(p,s.cam.p)<sq(32.f)){
                        Mat brace=painted(rgb(0x82817b),FERRO,.29f,.69f,.32f);
                        for(float k=.27f;k<a.wall-.06f;k+=.847f){
                            s.line(a.wallAt(k-.024f,.063f),a.wallAt(k+.024f,.063f),.053f,brace,9);
                            s.box(a.wallAt(k,.029f),a.roadbase.f*.086f,UP*.021f,a.roadbase.r*.02f,brace);
                        }
                    }
                }
                if(sta%4==0){
                    for(float y=.83f;y<a.wall-.09f;y+=1.06f){
                        V p=a.wallAt(y,.028f);Road q=a.roadbase;
                        s.box(p,q.r*.04f,q.f*.107f,UP*.1f,lining);
                        s.line(p,p-q.r*(.074f*side),.036f,drain,7);
                    }
                }
            }
        }
    }
    // Natural cut. A fairly fine profile near the eye opens into softer
    // undulations between far overlapping crowns.
    constexpr float ring[]={0,6.95f,8.1f,9.9f,12.5f,15.5f,19.f,24.f,30.f,39.f,51.f,67.f};
    constexpr int size=std::size(ring);
    const int n=side>0&&between(sta,-752,-565)?5:size;
    V A[size],B[size],na[size],nb[size];
    A[0]=a.wallAt(a.wall);B[0]=b.wallAt(b.wall);
    bool seen=false,show[size]={};
    for(int i=1;i<n;i++){
        A[i]=a.ground(ring[i]);B[i]=b.ground(ring[i]);
        V c=(A[i]+B[i]+A[i-1]+B[i-1])*.25f;
        show[i]=s.visible(c,std::max(3.5f,ring[i]*.38f));
        seen|=show[i];
    }
    if(!seen)return;
    RidgeForm p(sta-2,side),q(sta+4,side);
    // Shared normals follow the slope and the long waves along the road.
    // The line of the masonry cap remains crisp below the first bank.
    for(int i=0;i<n;i++){
        if(!show[i]&&(i==n-1||!show[i+1]))continue;
        int prev=std::max(0,i-1),next=std::min(i+1,n-1);
        V left=i?p.ground(ring[i]):p.wallAt(p.wall);
        V right=i?q.ground(ring[i]):q.wallAt(q.wall);
        na[i]=norm(cross(B[i]-left,A[next]-A[prev]))*float(side);
        nb[i]=norm(cross(right-A[i],B[next]-B[prev]))*float(side);
        if(dot(na[i],na[i])<.1f)na[i]=UP;
        if(dot(nb[i],nb[i])<.1f)nb[i]=UP;
    }
    for(int i=1;i<n;i++)if(show[i]){
        float variation=n2(sta*.063f,ring[i]*.124f,1745);
        float bed=smooth(.31f,.77f,variation+.18f*(1-a.ridge));
        Mat material=bed>.52f?rock:clay;
        material.base=mix(clay.base,rock.base,bed);
        s.quad(A[i-1],B[i-1],B[i],A[i],na[i-1],nb[i-1],nb[i],na[i],material);
    }
}
} // namespace forest
