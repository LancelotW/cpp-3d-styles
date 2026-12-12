#pragma once
// All dimensions in these masks are fractions of a single bough, bush, or crown.
// Only the silhouette, needle salience and micro-normal vary across a card.
// The main limbs, leaders and individual boughs occupy separate positions in 3D.
namespace forest {
struct Brush {
    static constexpr int N=512;
    struct Ink { unsigned char a=0,l=0,w=0,d=0; };
    std::vector<Ink> data;
    unsigned seed;
    struct P {
        float x,y;
        P operator+(P p)const{return {x+p.x,y+p.y};}
        P operator-(P p)const{return {x-p.x,y-p.y};}
        P operator*(float q)const{return {x*q,y*q};}
    };
    float r(float a=0,float b=1){seed+=0x9e3779b9u;return a+rnd(seed)*(b-a);}
    P vec(float a,float v){return {cosf(a)*v,sinf(a)*v};}
    // Tapered stem/needle, plus a separate lanceolate leaf profile.
    void pen(P a,P b,float width,float value,int wood=0,bool leaf=false){
        P d=b-a;
        float inv=1.f/std::max(1.e-7f,d.x*d.x+d.y*d.y);
        int minx=std::max(0,int(std::min(a.x,b.x)-width-1));
        int maxx=std::min(N-1,int(std::max(a.x,b.x)+width+1));
        int miny=std::max(0,int(std::min(a.y,b.y)-width-1));
        int maxy=std::min(N-1,int(std::max(a.y,b.y)+width+1));
        float depth=r(.05f,.95f);
        for(int y=miny;y<=maxy;y++)for(int x=minx;x<=maxx;x++){
            P q={x+.5f-a.x,y+.5f-a.y};
            float t=sat((q.x*d.x+q.y*d.y)*inv);
            float w=width*(leaf?.05f+3.8f*t*(1-t):1.f-.72f*t);
            q=q-d*t; float l2=q.x*q.x+q.y*q.y;
            if(l2>(w+.51f)*(w+.51f))continue;
            float coverage=sat(w+.5f-sqrtf(l2));
            Ink&out=data[y*N+x];
            if(coverage*255.f<out.a*.79f)continue;
            float tint=value;
            if(leaf)tint*=.72f+.43f*float((q.y*d.x-q.x*d.y)>0)+.17f*t;
            out.a=std::max(out.a,(unsigned char)(255.f*coverage));
            out.w=wood;
            out.l=(unsigned char)std::min(255.f,118.f*tint);
            out.d=(unsigned char)(255.f*depth);
        }
    }
    // Side shoots hang from a tapered branch and split into alternating sprays.
    void branch(P a,P b,float bend,float w,float green,int order){
        P d=b-a;float l=sqrtf(d.x*d.x+d.y*d.y);
        if((order==0&&l<5.5f)||(order==1&&l<3.9f)){
            pen(a,b,r(1.25f,2.92f),green*r(.71f,1.42f));
            return;
        }
        float root=atan2f(d.y,d.x);
        int n=order==0?8:order==1?6:order==2?9:17;
        float slope=cosf(root)>=0?1:-1;
        P prev=a;
        for(int i=1;i<=n;i++){
            float t=float(i)/n;
            P at=a+d*t;
            at.y+=bend*(4*t*(1-t));
            float rotation=atan2f(at.y-prev.y,at.x-prev.x);
            pen(prev,at,w*(1-.7f*t),green*.69f,order>=2?210:52);
            for(int side=-1;side<=1;side+=2){
                if(order>0&&r()<.11f)continue;
                float q=r(.15f,.98f);P from=prev+(at-prev)*q;
                float ang=rotation+slope*side*r(.43f,1.34f);
                if(order==0){
                    float len=r(1.8f,5.8f)+l*.061f;
                    pen(from,from+vec(ang,len),r(.38f,1.52f),green*r(.63f,1.58f));
                }else{
                    float size=l*r(.18f,.47f)*(.95f-.68f*t);
                    if(order==3)size*=1.12f;
                    P end=from+vec(ang,size); end.y-=size*(side>0?.09f:r(.05f,.34f));
                    branch(from,end,-size*r(.0f,.19f),std::max(.47f,w*.52f),green*r(.73f,1.17f),order-1);
                }
            }
            prev=at;
        }
    }
    void bough(int variant){
        P a={5,255},b={483,r(159,348)};
        branch(a,b,variant?-26:41,5.15f,.94f,3);
    }
    void cedar(int variant){
        float width=variant==0?1.f:variant==1?.82f:1.15f;
        P base={256,0},tip={r(229,282),488};pen(base,tip,6.6f,.66f,255);
        // A cedar crown is a loose sequence of asymmetrical whorls. The
        // lower skirts break apart. The top always has a single leader.
        for(int i=0;i<89;i++){
            float q=(float(i)+r())/89.f;
            float t=.035f+.94f*q,side=i%2?-1:1;
            float spread=(1-t*t)*(.76f+.25f*smooth(.03f,.25f,q));
            P org=base+(tip-base)*t;
            float len=width*r(83,198)*spread;
            P end=org+P{len*side,len*(r(-.34f,.16f)+.52f*q)};
            branch(org,end,-len*r(.025f,.146f),r(.74f,1.9f),r(.4f,1.22f)*(.58f+.47f*q),len>31?2:1);
        }
        for(int i=0;i<34;i++){
            float q=r(.45f,1); P org=base+(tip-base)*q;
            branch(org,org+P{r(-41,41)*(1.2f-q),r(11,67)*(1.32f-q)},-4,.92f,r(.5f,1.06f),1);
        }
    }
    void canopy(P a,float ang,float h,float size,float value,int order){
        P b=a+vec(ang,h);P mid=a+vec(ang+r(-.23f,.23f),h*.55f);
        pen(a,mid,size,.47f,255);pen(mid,b,size*.85f,.68f,255);
        if(order>0){
            for(int i=0;i<4;i++){
                int side=(i%2)*2-1;
                float q=r(.51f,1);
                P org=mid+(b-mid)*r(-.48f,1);
                canopy(org,ang+side*r(.17f,.79f),h*q*.79f,std::max(.48f,size*.57f),value*r(.84f,1.12f),order-1);
            }
        }else{
            for(int i=0;i<13;i++){
                P org=mid+(b-mid)*r(-.53f,1.2f);float rot=ang+r(-1.9f,1.9f);
                pen(org,org+vec(rot,r(9,24)),r(1.3f,4.7f),value*r(.58f,1.53f),0,true);
            }
        }
    }
    void shrub(){
        for(int i=0;i<14;i++){
            P root={r(194,316),-14};
            canopy(root,r(.64f,2.58f),r(92,172),r(2.1f,4.5f),r(.53f,1.15f),3);
        }
    }
    void grass(int variant){
        for(int i=0;i<160;i++){
            float x=r(64,442),y=-17,lean=r(-117,117),height=r(104,497);
            if(variant==1)height*=r(.66f,1);
            P a={x,y}; float tone=r(.28f,1.4f),w=r(1.3f,4.2f);
            for(int j=1;j<=6;j++){
                float q=float(j)/6;
                P b={x+lean*q*q,y+height*(q-q*q*(fabsf(lean)*.0043f))};
                pen(a,b,w*(1-q*.89f),tone*(.6f+.54f*q));a=b;
            }
            if(variant==1&&r()<.35f){
                for(int j=0;j<8;j++)pen(a+P{j*lean*.017f,j*3.f},a+P{j*lean*.017f+r(-9,9),j*3.f+r(5,11)},r(1.6f,4.6f),r(.9f,1.67f),142,true);
            }
        }
    }
    explicit Brush(int variant):data((N*N*4)/3+8),seed(2138117u+variant*77213u){
        if(variant<2)bough(variant);
        else if(variant<5)cedar(variant-2);
        else if(variant<7)shrub();
        else grass(variant-7);
        // Area-integrated coverage across distance. Values are premultiplied
        // while downsampling so the edge of a needle cannot turn grey.
        int offset=0;
        for(int n=N;n>2;n/=2){
            int dest=offset+n*n;
            for(int y=0;y<n;y+=2)for(int x=0;x<n;x+=2){
                int a=0,l=0,d=0,w=0;
                for(int j:{0,1,n,n+1}){
                    Ink q=data[offset+y*n+x+j];a+=q.a;l+=q.a*q.l;d+=q.a*q.d;w+=q.a*q.w;
                }
                if(!a)continue;
                data[dest+(y/2)*(n/2)+x/2]={(unsigned char)(a/4),(unsigned char)(l/a),(unsigned char)(w/a),(unsigned char)(d/a)};
            }
            offset=dest;
        }
    }
    const Ink&sample(float u,float v,float pixelUv) const {
        int n=N,offset=0;
        while(n>16&&n*pixelUv>2.2f){offset+=n*n;n/=2;}
        return data[offset+std::clamp(int(v*n),0,n-1)*n+std::clamp(int(u*n),0,n-1)];
    }
};
inline bool cutout(int variant,float u,float v,float pixelUv,Mat&m,V&normal){
    static const Brush atlas[]={Brush(0),Brush(1),Brush(2),Brush(3),Brush(4),Brush(5),Brush(6),Brush(7),Brush(8)};
    const auto&ink=atlas[std::clamp(variant,0,8)].sample(u,v,pixelUv);
    if(ink.a<(variant<2?74:variant<5?79:69))return false;
    float t=ink.l*(1.f/118),d=ink.d*(1.f/255)-.5f;
    m.base=mix(m.base,V(.089f,.061f,.038f),ink.w*(1.f/255))*t;
    m.rough=std::clamp(m.rough+d*.31f,.18f,.73f);
    // Shading belongs to the cupped flake of leaves, not the card plane.
    V lift=variant<2?V(0,.41f,0):V(0,.26f,0);
    normal=norm(normal*.65f+lift+V(d*.8f,d*.46f+v*.16f,d*.95f)+V((u-.5f)*.32f,0,0));
    return true;
}
} // namespace forest
