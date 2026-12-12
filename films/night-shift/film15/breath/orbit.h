#pragma once
#include "tide.h"
namespace vigil {

// The anatomical landmarks follow the near eye in the existing 14 m
// humpback. Its 148 mm fissure continues into the corners well beyond
// the mobile aperture. The two lids have different travel and inertia.
struct State {
    float t,open,lower,effort,release,lookX,lookY,seat,hoop,slack;
    explicit State(float time):t(time){
        auto travel=[](float t){
            float breathe=.024f+.025f*bell((t-.514f)/.142f);
            float first=.181f*step(.565f,.965f,t)+.783f*step(.837f,2.035f,t);
            float settle=.077f*step(2.16f,3.79f,t);
            float reflex=.678f*step(4.105f,4.312f,t)-.489f*step(4.36f,4.775f,t);
            float falter=.112f*bell((t-5.014f)/.159f)-.097f*step(5.065f,5.536f,t);
            float slack=.143f*step(5.56f,6.485f,t);
            float fall=1.f-step(6.296f,7.415f,t);
            float tremor=(.013f*sinf(t*24.2f)+.007f*sinf(t*33.7f-.51f))*bell((t-5.82f)/1.24f);
            return cap((breathe+first-settle-reflex-falter-slack+tremor)*fall);
        };
        open=travel(t);
        lower=.79f*travel(t-.058f)+.21f*travel(t-.142f);
        effort=.78f*bell((t-4.309f)/.176f)+.28f*bell((t-5.063f)/.163f)
              +.44f*bell((t-7.361f)/.247f)+.34f*bell((t-7.824f)/.094f);
        release=step(7.826f,8.592f,t);
        slack=step(5.61f,7.572f,t)*.54f+.46f*release;
        hoop=.38f*step(.396f,1.859f,t)+.44f*open+effort-.384f*slack;
        // A single small rotation, an under-correction, then no response.
        float seek=step(2.736f,2.961f,t);
        float turn=step(4.26f,4.91f,t), sink=step(5.81f,7.57f,t);
        lookX=-2.61f-2.46f*step(.778f,2.58f,t)-3.12f*seek+.37f*step(2.991f,3.362f,t)
            +1.33f*turn+.56f*sink+.074f*sinf(t*4.03f);
        lookY=1.79f-.794f*step(1.07f,2.56f,t)+1.442f*seek-.32f*step(3.14f,3.81f,t)
            -.88f*turn-2.41f*sink+.083f*sinf(t*3.074f);
        seat=30.19f+3.46f*(.63f*open+.37f*lower)-.81f*effort-1.13f*release;
    }
};
inline float shell(float x,float y){
    return .073f*x-.073f*y-.000411f*y*y-.000095f*x*x;
}
inline float furrow(float x){
    return .059f*x+5.72f*(1-bell(x/86.f))+1.69f*sinf(.0357f*x-.155f)
        +.453f*n(.0897f*x,82.24f)+.172f*n(x*.236f,56.74f);
}
inline float glass(float x,float y,const State& p){
    float a=(x-p.lookX)/22.9f,b=(y-p.lookY)/17.86f;
    float r=a*a+b*b;
    float bowl=sq(x/55.42f)+sq((y-.725f)/52.86f);
    float oblate=31.1f*(sqrtf(max(.045f,1-bowl))-1.f)-23.f*max(0.f,bowl-.955f);
    float cap=4.177f*sq(max(0.f,1.f-.69f*r));
    return shell(x,y)+p.seat+oblate+cap;
}
struct Along {
    float x,mid,gapU,gapL,corner,furrows,spread;
    explicit Along(float x):x(x){
        mid=furrow(x);
        auto cut=[](float x){
            float d=1.f-x*x;
            float q=.5f*(d+sqrtf(d*d+.0124f))*step(-.393f,.11f,d);
            return q*1.31f/(.742f+.568f*sqrtf(q+.0001f));
        };
        float a=cut((x+3.26f)/39.94f),b=cut((x+2.43f)/39.12f);
        gapU=a*(12.92f-.0823f*x+.72f*n(.067f*x,72.1f)+.163f*n(.258f*x,17.54f));
        gapL=b*(12.82f+.0191f*x+.63f*n(.055f*x,59.38f)+.194f*n(.216f*x,7.88f));
        corner=step(86.4f,41.7f,abs(x-1.85f));
        furrows=step(119.3f,64.6f,abs(x-7.f));
        spread=step(111.f,64.f,abs(x));
    }
};
struct Motion {
    float x,edge,dilation,drag,tension,squeeze;
    Motion(const Along&a,const State&p,int side){
        x=a.x;
        edge=(side>0?a.gapU*p.open:a.gapL*p.lower)*step(43.2f,35.73f,abs(x+2.37f));
        edge+=.341f*step(39.f,28.f,abs(x))*(1-step(6.39f,7.44f,p.t));
        float asym=bell((a.x-16)/42);
        dilation=a.corner*step(95.f,9.f,abs(a.x));
        drag=.54f*p.hoop*asym+.19f*p.effort*bell((x+19)/21);
        tension=a.corner*(.63f*p.effort+.29f*p.hoop);
        squeeze=(x+.35f)*.021f*p.hoop*a.corner;
    }
};
struct Fold {
    float x,v,dist,sc,at,sign,oldLine,bias,detail;
    Fold(const Along& a,float v,int side):x(a.x),v(v),dist(abs(v)),sign(side){
        float m=a.mid*step(180.f,72.f,dist);
        at=m+v;
        float j=.91f*fb(.056f*x+69.9f,.092f*v+77.2f)+.32f*n(x*.172f-.059f*v,.21f*v+5.12f);
        float r=(x+(side>0?2.7f:-5.5f))*(side>0?.472f:.459f);
        float sw=sign>0?(.149f*x+1.73f*sinf(.051f*x+.18f)):(-.069f*x+.97f*sinf(.042f*x-.83f));
        float b=dist+20.2f+.148f*sw;
        sc=sqrtf(r*r+b*b)-20.2f + sw*.386f + j;
        float g=step(1.6f,16.8f,dist);
        float h=step(1.f,19.7f,dist);
        float groove=0;
        if(side>0){
            float upper=sc-34.52f+1.21f*sinf(.044f*x)+2.7f*bell((x+7.f)/30);
            groove-=3.92f*bell(upper/3.85f)+2.06f*bell(upper/1.411f);
            groove+=2.08f*bell((upper-7.36f)/6.92f);
            float bar=sc-50.6f-3.71f*sinf(.032f*x-.117f);
            groove-=(1.69f+.92f*bell((x+26.f)/39.f))*bell(bar/2.86f);
            groove+=1.24f*bell((bar-7.5f)/8.16f);
            groove-=1.6f*bell((sc-67.4f+.045f*x-j)/4.17f)*step(-107.f,17.f,x);
            groove-=.82f*bell((sc-20.1f-.072f*x-j)/2.14f)*step(79.f,-18.f,x);
        }else{
            float lower=sc-24.1f-.012f*x-1.41f*sinf(.055f*x+.9f);
            groove-=3.22f*bell(lower/3.96f)+1.51f*bell(lower/1.62f);
            groove+=1.47f*bell((lower-5.74f)/5.73f);
            float fold=sc-39.51f-2.27f*sinf(.052f*x+.51f);
            groove-=1.89f*bell(fold/2.87f);
            groove+=.941f*bell((fold-5.13f)/4.96f);
            groove-=1.47f*bell((sc-55.81f-1.68f*sinf(.044f*x))/3.74f)*step(-80,26,x);
        }
        oldLine=g*groove*a.furrows;
        // Tug lines run out from the outer corner. Only the heavy folds
        // are here. Fine lines and the old depigmented nicks live on the skin.
        float turn=dist-.068f*(x-41.3f)+j;
        float tail=step(27.f,58.f,x)*step(155.f,74.f,x);
        float front=step(-22.f,-57.f,x)*step(-131.f,-73.f,x);
        oldLine-=.97f*h*tail*bell((turn-.176f*(x-41.f)-6.f)/1.31f);
        oldLine-=1.44f*h*front*bell((dist+.214f*(x+37.f)-4.f+j)/1.91f);
        oldLine-=.89f*bell((turn-1.48f)/2.18f)*tail*h;
        float corrosion=fb(.0174f*x-.0093f*at,.027f*at+87.35f);
        bias=1.42f*corrosion+.42f*j+.068f*n(.643f*x,.57f*at);
        bias*=step(0.f,4.21f,dist);
        detail=j;
    }
    V point(const Along&a,const Motion&m,const State& p)const{
        float slip=bell(dist/34.15f),g=step(.0f,5.3f,dist);
        float xx=x+m.squeeze*slip-.73f*m.drag*g*slip;
        float shift=m.edge*slip;
        float at0=at+(m.drag-1.29f*p.slack*m.dilation)*slip;
        float y=at0+sign*(shift+m.tension*1.21f*bell((dist-10.4f)/8.2f)*g);
        float q=xx-6.5f;
        float base=shell(xx,y);
        float pad=12.33f*lump(q/187.f,(y-2.8f)/107.f)+16.21f*lump((xx-3.4f)/107.f,(y+4.52f)/58.13f)
            +3.72f*lump((xx+26.f)/86.3f,(y-43.2f)/37.5f)
            +2.72f*lump((xx-7.7f)/106.f,(y+30.1f)/24.6f);
        float outside=base+pad;
        // The rear of the gape is below and forward of the eye.
        if(xx<-18.3f&&y<-31.f){
            float line=y+94.f+.23f*(-xx-56.f)+.00081f*sq(xx+43.f);
            outside+=step(-18.3f,-214.f,xx)*(-27.4f*bell(line/14.3f)
                   +7.1f*bell((line-26.1f)/25.7f)+17.2f*bell((line+52.4f)/44.1f));
        }
        float local=step(64.f,22.5f,abs(xx))*step(41.f,14.f,abs(y));
        float eye=glass(xx,y,p);
        float junction=step(51.f,23.6f,abs(xx));
        float seat=lerp(outside-5.46f*a.corner,eye+.93f,junction);
        float easeOut=step(.02f,18.21f,dist);
        float shape=lerp(seat,outside,easeOut);
        float lift=(sign>0?5.43f:4.66f)*a.corner;
        float brim=(1.f-bell(dist/2.64f))*bell(dist/14.88f);
        shape+=lift*brim;
        float cushion=eye-.21f+step(0.f,4.62f,dist)*(sign>0?4.83f:3.71f);
        float dif=cushion-shape;
        shape+=.5f*(dif+sqrtf(dif*dif+1.9f))*local*g;
        shape-=a.corner*(1-g)*(.42f+.124f*(1-p.open));
        float crest=dist-.564f*detail;
        float tracks=crest+.068f*x*sign+.413f*sinf(.164f*x+.59f*sign);
        float old=step(5.f,21.f,dist)*step(37.f,17.f,dist);
        shape-=.48f*a.corner*old*bell((tracks-14.24f)/.882f)*(.734f+.347f*detail);
        shape-=.38f*a.corner*old*bell((tracks-21.11f-.086f*x)/1.29f)*step(-74.f,10.f,x);
        shape+=.137f*old*a.corner*sinf(1.63f*tracks+.82f*detail);
        shape+=.181f*detail*a.corner*step(.051f,2.54f,dist)*step(11.f,5.f,dist);
        shape+=a.corner*g*(.73f*bell((crest-5.742f)/1.741f)-.75f*bell((crest-8.46f)/1.43f))*(.58f+.42f*bell(x/32));
        shape+=oldLine*(.966f+.22f*m.tension+.107f*p.open);
        shape+=bias*(.714f+.286f*step(6.41f,32.74f,dist));
        shape+=(1.35f*p.hoop-1.52f*p.slack)*lump((x+4.f)/63.f,(dist-16.7f)/18.53f)*g;
        return {xx,y,shape};
    }
};

struct FilmPoint {
    V n;
    float u=0,v=0,mx=0,my=0,z=1.e7f;
};
struct Node {
    V p,q,n;
    float u=0,v=0,sx=0,sy=0;
    Node()=default;
    Node(const Exposure&e,V point,V old,float u,float v):p(point),q(e.cam.project(point)),u(u),v(v){
        V r=e.early.project(old);sx=q.x-r.x;sy=q.y-r.y;
    }
};
struct Casting {
    const Exposure& e;
    State state,earlier;
    Grid<FilmPoint> image;
    const int w,h;
    explicit Casting(const Exposure&e):e(e),state(e.t),earlier(e.t-1.f/48),
                        image(e.cam.w,e.cam.h),w(e.cam.w),h(e.cam.h){}
    void triangle(const Node& A,const Node& B,const Node& C){
        V a=A.q,b=B.q,c=C.q;
        int i0=max(0,int(ceilf(min(a.x,min(b.x,c.x))-.5002f)));
        int i1=min(w-1,int(floorf(max(a.x,max(b.x,c.x))-.4998f)));
        if(i1<i0)return;
        int j0=max(0,int(ceilf(min(a.y,min(b.y,c.y))-.5002f)));
        int j1=min(h-1,int(floorf(max(a.y,max(b.y,c.y))-.4998f)));
        if(j1<j0)return;
        float bx=b.x-a.x,by=b.y-a.y,cx=c.x-a.x,cy=c.y-a.y;
        float det=bx*cy-cx*by;
        if(abs(det)<.0000008f)return;
        float inv=1.f/det;
        bx*=inv;by*=inv;cx*=inv;cy*=inv;
        float dx=i0+.5f-a.x;
        for(int j=j0;j<=j1;j++){
            float dy=j+.5f-a.y;
            float r=dx*cy-dy*cx,s=dy*bx-dx*by;
            auto* line=image.a.data()+j*w;
            for(int i=i0;i<=i1;i++,r+=cy,s-=by){
                float m=1-r-s;
                if(min(m,min(r,s))<-.00014f)continue;
                FilmPoint& k=line[i];
                float d=a.z*m+b.z*r+c.z*s;
                if(d>=k.z)continue;
                k.z=d;k.n=A.n*m+B.n*r+C.n*s;k.u=A.u*m+B.u*r+C.u*s;k.v=A.v*m+B.v*r+C.v*s;
                k.mx=A.sx*m+B.sx*r+C.sx*s;k.my=A.sy*m+B.sy*r+C.sy*s;
            }
        }
    }
    template<class F> void net(int width,int rows,int side,F vertex){
        // Four strips suffice for centred tangent estimates and the
        // exposed pair of rows. Edge vertices are repeated only in memory.
        std::array<vector<Node>,4> strips;
        for(auto& z:strips)z.resize(width+1);
        auto row=[&](int j)->vector<Node>&{return strips[unsigned(j)&3];};
        for(int j=0;j<=rows+1;j++){
            if(j<=rows)for(int i=0;i<=width;i++)row(j)[i]=vertex(i,j);
            if(!j)continue;
            auto& here=row(j-1);auto& next=row(min(j,rows));auto& prev=row(max(0,j-2));
            for(int i=0;i<=width;i++){
                V du=here[min(i+1,width)].p-here[max(i-1,0)].p,dv=next[i].p-prev[i].p;
                here[i].n=norm(cross(du,dv))*float(side);
            }
            if(j<2)continue;
            for(int i=0;i<width;i++){
                triangle(prev[i],prev[i+1],here[i]);
                triangle(here[i],prev[i+1],here[i+1]);
            }
        }
    }
    void expose(){
        int res=w<760?144:w<1280?201:254;
        net(2*res,res,1,[&](int i,int j){
            float x=(i/float(res)-1)*54.f;
            Along a(x);Motion upper(a,state,1),lower(a,state,-1);
            float base=a.mid+upper.drag-1.29f*state.slack*upper.dilation;
            float y=base+lerp(-lower.edge-3.62f,upper.edge+3.62f,j/float(res));
            return Node(e,V(x,y,glass(x,y,state)),V(x,y,glass(x,y,earlier)),x,y+1000.f);
        });
        int nx=w<760?516:w<1280?682:926,ny=w<760?209:w<1280?276:358;
        vector<Along> u;u.reserve(nx+1);
        for(int i=0;i<=nx;i++){
            float a=2*i/float(nx)-1;
            u.emplace_back(a*(77.9f+86.4f*a*a+181.f*fourth(a)));
        }
        for(int side:{-1,1}){
            vector<Motion> now,was;
            now.reserve(nx+1);was.reserve(nx+1);
            for(const auto&a:u){now.emplace_back(a,state,side);was.emplace_back(a,earlier,side);}
            net(nx,ny,side,[&](int i,int j){
                float k=j/float(ny),v=side*k*(32.94f+78.6f*k+188.2f*fourth(k));
                Fold skin(u[i],v,side);
                return Node(e,skin.point(u[i],now[i],state),skin.point(u[i],was[i],earlier),u[i].x,v);
            });
        }
    }
};
} // namespace vigil
