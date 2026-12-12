#pragma once
// Longer tears are laid in individually, followed by their much thinner
// branches. They split the surface under tension. At very close range the
// grain on either bank is independent of the direction of the fracture.
namespace baker::dough {
struct Fissures {
    static constexpr int N=3360;
    static constexpr float unit=100.f;
    struct Marking{uint8_t depth,occlusion;};
    std::vector<Marking> cuts;
    struct Split{float depth,shadow,dx,dy;};
    struct Point{
        float x,y;
        Point operator+(const Point&p)const{return {x+p.x,y+p.y};}
        Point operator-(const Point&p)const{return {x-p.x,y-p.y};}
        Point operator*(float c)const{return {x*c,y*c};}
    };
    Sequence rng{71275};
    void slash(Point a,Point b,float w,float xw){
        a=a*unit+Point{N*.5f,N*.5f};b=b*unit+Point{N*.5f,N*.5f};
        Point d=b-a;float g=1.f/(sq(d.x)+sq(d.y)+1.e-6f);
        float size=max(w,xw)*unit*1.33f+1.69f;
        int x0=max(0,int(min(a.x,b.x)-size)),x1=min(N-1,int(max(a.x,b.x)+size));
        int y0=max(0,int(min(a.y,b.y)-size)),y1=min(N-1,int(max(a.y,b.y)+size));
        float q=rng(.87f,1.09f);
        for(int j=y0;j<=y1;j++){
            auto* row=cuts.data()+j*N;
            for(int i=x0;i<=x1;i++){
                float x=i-a.x,y=j-a.y,t=clamp((d.x*x+d.y*y)*g);
                float r=mix(w,xw,t)*unit*q,dist=len(x-t*d.x,y-t*d.y);
                if(dist>=r*1.31f+1.08f)continue;
                float u=dist/(r+.62f);
                float shape=smooth(1.227f,-.168f,u);
                float k=(.62f+.38f*shape)*shape;
                float h=k*min(1.f,r*.059f+.033f);
                float occl=smooth(1.16f,.042f,u)*min(1.f,.276f+.461f*r);
                auto&p=row[i];
                p.depth=max(p.depth,uint8_t(h*255+.5f));
                p.occlusion=max(p.occlusion,uint8_t(occl*255+.5f));
            }
        }
    }
    void tear(Point a,Point b,float w,float xw,int detail=4){
        Point d=b-a;
        if(detail<=0||sq(d.x)+sq(d.y)<.00123f){slash(a,b,w,xw);return;}
        float t=rng(.313f,.692f);
        Point m=a+d*t+Point{d.y,-d.x}*rng(-.174f,.191f);
        float r=mix(w,xw,t)*rng(.708f,1.197f);
        tear(a,m,w,r,detail-1);
        tear(m,b,r,xw,detail-1);
        if(detail>=2&&rng.q()<.213f&&r>.022f){
            Point p=m+d*rng(.067f,.26f)+Point{d.y,-d.x}*rng(-.411f,.411f);
            tear(m,p,r*.53f,.003f,detail-1);
        }
    }
    // The coordinates here measure from the centre of the original bronze die.
    void walk(std::initializer_list<Point> points,float width,float grow=0){
        int n=0,count=int(points.size());
        Point prev{};float r=0;
        for(auto p:points){
            p={p.x/.899f-.083f,7.39f+p.y*(.980f/.899f)};
            float t=float(n)/(count-1);
            float next=width*(.071f+.929f*powf(max(.001f,sinf(pi*t)),.629f))+
                    grow*(1-t);
            if(n)tear(prev,p,r,next,5);
            prev=p;r=next;n++;
        }
    }
    void spread(Point start,float dir,float span,float w,int order){
        int count=max(3,int(span*3.1f));float step=span/count;
        float width=w*rng(.43f,.89f);
        Point p=start;
        for(int i=0;i<count;i++){
            float t=float(i+1)/count,dist=step*rng(.68f,1.29f);
            dir+=rng(-.52f,.6f);
            Point u={cosf(dir),sinf(dir)};
            Point next=p+u*dist;
            float r=w*(.026f+.974f*sqrtf(1-t))*rng(.62f,1.36f);
            tear(p,next,width,r,4);
            if(i<count-1&&order>0&&rng.q()<.39f)
                spread(next,dir+rng(.439f,1.39f)*(rng.q()<.5f?-1:1),span*rng(.189f,.493f),r*.557f,order-1);
            p=next;width=r;
        }
    }
    Fissures():cuts(N*N){
        // The old scar enters the broken first letter and thins below ELERIS.
        walk({{-3.82f,-1.89f},{-3.27f,-1.39f},{-2.96f,-.947f},{-2.48f,-.318f},
              {-2.167f,-.169f},{-1.936f,-.216f},{-1.457f,-.063f},{-.965f,-.101f},
              {-.818f,-.061f},{-.524f,-.083f},{-.177f,-.001f},{.102f,.127f}},.066f);
        walk({{-2.42f,-.348f},{-2.336f,.069f},{-2.52f,.482f},{-2.426f,.836f},
              {-2.718f,1.41f},{-2.69f,1.947f},{-3.23f,2.531f}},.063f,.061f);
        walk({{-1.487f,-.053f},{-1.383f,.21f},{-1.543f,.701f},{-1.833f,.982f},
              {-1.979f,1.438f}},.023f,.021f);
        walk({{-.768f,-.106f},{-.97f,-.402f},{-.832f,-.765f},{-1.025f,-1.22f},
              {-.859f,-1.65f}},.018f,.017f);
        walk({{.394f,-2.415f},{.323f,-1.557f},{.62f,-.997f},{.585f,-.597f},
              {.369f,-.354f},{.48f,.029f},{.863f,.345f}},.039f);
        walk({{-.066f,2.929f},{.379f,2.212f},{.267f,1.38f},{.369f,1.073f},
              {.215f,.809f},{-.152f,.683f},{-.476f,.281f}},.077f);
        walk({{3.664f,-1.2f},{2.847f,-1.301f},{2.568f,-.871f},{2.036f,-.488f},
              {1.782f,-.421f},{1.467f,-.188f},{1.286f,.073f}},.042f);
        walk({{1.996f,-.495f},{2.183f,.064f},{1.988f,.571f},{2.114f,1.193f},
              {2.639f,1.764f}},.032f,.024f);
        // A few deep shrinkage cracks across the crust and broken shoulder.
        spread({-.247f,2.46f},.645f,4.12f,.074f,3);
        spread({-.254f,2.456f},-2.206f,4.26f,.063f,2);
        spread({-5.173f,5.81f},-2.488f,4.882f,.09f,3);
        spread({4.76f,-8.671f},2.136f,5.451f,.112f,2);
        spread({-5.79f,-1.761f},-1.114f,6.617f,.079f,3);
        spread({-3.19f,9.681f},1.04f,3.631f,.129f,3);
        spread({2.42f,10.18f},1.746f,3.093f,.107f,3);
        for(int i=0;i<217;i++){
            float a=rng(-pi,pi),r=sqrtf(rng(.003f,1))*16.14f;
            Point start={sinf(a)*r,cosf(a)*r};
            if(fabsf(start.x)<3.97f&&fabsf(start.y-7.39f)<2.65f)continue;
            float size=rng(.18f,.98f)+sq(rng.q())*2.7f;
            spread(start,rng(-pi,pi),size,rng(.018f,.06f)*(.517f+.327f*size),2);
        }
        for(int i=0;i<2109;i++){
            Point start={rng(-15,15),rng(-15,15)};
            float a=rng(-pi,pi),d=rng(.079f,.61f);
            Point mid=start+Point{cosf(a),sinf(a)}*d;
            float width=rng(.004f,.016f);
            tear(start,mid,.002f,width,4);
            tear(mid,mid+Point{cosf(a+.58f),sinf(a+.58f)}*(.63f*d),width,.001f,3);
        }
    }
    Split read(float u,float v)const{
        float x=u*unit+N*.5f,y=v*unit+N*.5f;
        if(x<0||y<0||x>=N-1||y>=N-1)return {};
        int i=int(x),j=int(y);
        auto*m=cuts.data()+i+j*N;
        auto a=m[0],b=m[1],c=m[N],d=m[N+1];
        float l=x-i,k=y-j;
        constexpr float q=.32f/255;
        float z0=mix(float(a.depth),float(b.depth),l),z1=mix(float(c.depth),float(d.depth),l);
        float h=mix(mix(float(a.occlusion),float(b.occlusion),l),mix(float(c.occlusion),float(d.occlusion),l),k);
        return {mix(z0,z1,k)*q,h*(1.f/255),mix(float(b.depth-a.depth),float(d.depth-c.depth),k)*(q*unit),(z1-z0)*(q*unit)};
    }
};
inline const Fissures& lines(){static const Fissures f;return f;}
}
