#pragma once
#include <cmath>
#include <cstdint>
#include <array>
#include <vector>
#include <initializer_list>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <chrono>
#include <string_view>
#include <utility>
#include <limits>

namespace ford {
using std::vector;
using std::min;
using std::max;
using std::abs;
struct P {
    double x=0,y=0;
    constexpr P operator+(P q)const{return {x+q.x,y+q.y};}
    constexpr P operator-(P q)const{return {x-q.x,y-q.y};}
    constexpr P operator-()const{return {-x,-y};}
    constexpr P operator*(double a)const{return {x*a,y*a};}
    constexpr P operator/(double a)const{return {x/a,y/a};}
    constexpr P& operator+=(P q){x+=q.x;y+=q.y;return *this;}
    constexpr P& operator-=(P q){x-=q.x;y-=q.y;return *this;}
    constexpr P& operator*=(double a){x*=a;y*=a;return *this;}
    constexpr P& operator/=(double a){x/=a;y/=a;return *this;}
    constexpr P perp()const{return {-y,x};}
    double len()const{return std::sqrt(x*x+y*y);}
    P unit()const{return *this/std::max(1.e-12,len());}
};
inline constexpr P operator*(double a,P q){return q*a;}
using C=uint32_t;
constexpr double pi=3.141592653589793,tau=pi*2;
inline double sq(double x){return x*x;}
inline double sat(double x){return std::clamp(x,0.,1.);}
inline double sm(double x){x=sat(x);return x*x*(3-2*x);}
inline double step(double a,double b,double x){return sm((x-a)/(b-a));}
inline double mix(double a,double b,double u){return a+(b-a)*u;}
inline P mix(P a,P b,double u){return a+(b-a)*u;}
inline P bez(P a,P b,P c,P d,double u){double v=1-u;return a*(v*v*v)+b*(3*v*v*u)+c*(3*v*u*u)+d*(u*u*u);}
inline P quad(P a,P b,P c,double u){return mix(mix(a,b,u),mix(b,c,u),u);}
inline double fract(double p){return p-floor(p);}
inline P vec(double t){return {cos(t),sin(t)};}
inline P spin(P p,double t){double c=cos(t),s=sin(t);return {c*p.x-s*p.y,s*p.x+c*p.y};}
inline double dot(P a,P b){return a.x*b.x+a.y*b.y;}
inline double cross(P a,P b){return a.x*b.y-a.y*b.x;}
inline double length(P x){return sqrt(dot(x,x));}
inline P norm(P x){return x/max(.0000001,length(x));}
inline uint32_t hash(uint32_t i){i^=i>>16;i*=0x7feb352du;i^=i>>15;i*=0x846ca68bu;return i^(i>>16);}
inline double rnd(int i,int j=0,int k=0){return (hash(0x947e3a1u+uint32_t(i)*1290719u+uint32_t(j)*39597u+uint32_t(k)*2197223u)>>8)*0x1p-24;}
struct Dice{
    uint32_t i;
    Dice(uint32_t seed=221):i(seed*0x51d7348du){}
    double f(double a=0,double b=1){i+=0x9e3779b9u;return mix(a,b,(hash(i)>>8)*0x1p-24);}
    bool p(double s){return f()<s;}
    int pick(int m){return int(f()*m);}
};
// Two courts meet under the same hot sun. The fourth byte is the amount
// of reflecting metal left on the paper. Ordinary paint is 0xRRGGBB.
constexpr C madder=0xab2428, sindur=0xe44a22, lac=0x751c32, cardinal=0xc52b24,
  sapphire=0x163a69, peacock=0x106078, nil=0x203e80, lapisblue=0x295496,
  sugar=0xfff1cf, smoke=0x907e78, brass=0xb6b98939, pearl=0x38fff7e4,
  malachite=0x21674c, willow=0x819c5b, salt=0xd5dfc1, lotusPink=0xe9a3a1,
  carbon=0x211719, bark=0x56302a, basalt=0x47413d, terracotta=0xb15b38,
  ink=0x30201e, umber=0x694027, brown=0x98512f, goldink=0x754426,
  azur=0x24609e, lapis=0x16478e, night=0x14295a, deep=0x13213c, indigo=0x162c71,
  cobalt=0x1748a2, lake=0x296b98, turquoise=0x29b1b1, jadite=0x83ceba, jade=0x176f68,
  hunter=0x164f4a, pine=0x194843, pistachio=0xa4bf84, grass=0x768e48, sage=0x69885c,
  olive=0x626531, tulip=0xb94742, coral=0xd8644c, carmine=0xac3341, claret=0x79223b,
  rose=0xd27487, pink=0xe5a89a, peach=0xeec78f, shell=0xf2ddb2, ivory=0xf6eacd, white=0xfff4cf,
  ochre=0xcc9140, sienna=0xb97849, brick=0xb85b38, plum=0x794767, lilac=0xb5a2bc, lavender=0x827ca4,
  pale=0xb6d1c5, palest=0xd9e4c9, skyblue=0x78b9cf,
  gold=0xf5dba647,leaf=0xffebc55e,old=0xb2ae7531,glint=0xfffae7a0,gilt=0xf3ce963c;
inline int red(C a){return (a>>16)&255;}inline int green(C a){return (a>>8)&255;}inline int blue(C a){return a&255;}
inline int mask(C a){return a>>24;}
inline C rgb(int r,int g,int b,int m=0){return (uint32_t(m)<<24)|(r<<16)|(g<<8)|b;}
inline C tint(C a,C b,double k){return rgb(int(mix(red(a),red(b),k)+.5),int(mix(green(a),green(b),k)+.5),int(mix(blue(a),blue(b),k)+.5),int(mix(mask(a),mask(b),k)+.5));}
inline C shade(C a,double k){return k>=1?tint(a,(a&0xff000000)|0xfff5d2,min(.95,k-1)):tint(a,(a&0xff000000)|0x281621,min(.95,1-k));}
inline C over(C a,C b,int v){
    uint32_t q=256-v;
    uint32_t low=(((a&0xff00ff)*q+(b&0xff00ff)*v)>>8)&0xff00ff;
    uint32_t high=((((a>>8)&0xff00ff)*q+((b>>8)&0xff00ff)*v))&0xff00ff00;
    return low|high;
}
struct Brush{
    P o,r={1,0},d={0,1};
    double scale=1;
    P operator()(P p)const{return o+r*p.x+d*p.y;}
    P inv(P p)const{
       p=p-o;double det=cross(r,d);return {cross(p,d)/det,cross(r,p)/det};
    }
    Brush beneath(P origin,P right,P down)const{
       Brush b{(*this)(origin),r*right.x+d*right.y,r*down.x+d*down.y};b.scale=sqrt(abs(cross(b.r,b.d)));return b;
    }
};
struct Stroke{
    vector<P> p;
    Stroke()=default;
    Stroke(P a){p.push_back(a);}
    Stroke(std::initializer_list<P> list):p(list){}
    Stroke& L(P a){p.push_back(a);return *this;}
    Stroke& Q(P b,P c,int n=8){P a=p.back();for(int i=1;i<=n;++i){double t=i/double(n),s=1-t;L(a*(s*s)+b*(2*s*t)+c*(t*t));}return *this;}
    Stroke& B(P b,P c,P d,int n=11){
        P a=p.back();for(int i=1;i<=n;i++){double t=i/double(n),s=1-t;L(a*(s*s*s)+b*(3*t*s*s)+c*(3*s*t*t)+d*(t*t*t));}return *this;
    }
    Stroke& A(P o,P r,P d,double lo,double hi,int n=15){for(int i=0;i<=n;i++){double a=mix(lo,hi,i/double(n));L(o+r*cos(a)+d*sin(a));}return *this;}
};
struct Ground{
    int w,h,ss,W,H;
    double px;
    vector<C> raster;
    vector<int> left,right;
    using Span=std::pair<int,int>;
    struct Row{ int x=0, limit=0;vector<Span> paths; };
    vector<vector<Span>> extra;
    vector<P> verts;
    vector<double> hits;
    int top=0,bot=0,alpha=256;
    void write(C* row,int a,int b,C c){
        if(alpha==256)std::fill(row+a,row+b,c);
        else if(alpha)for(int i=a;i<b;i++)row[i]=over(row[i],c,alpha);
    }
    void create(int width,int height,int factor){
        W=width;H=height;ss=factor;w=W*ss;h=H*ss;px=w/2048.;
        raster.resize(w*h);left.assign(h,0);right.assign(h,w);extra.resize(h);top=0;bot=h;
    }
    void flood(C m){std::fill(raster.begin(),raster.end(),m);}
    void stripe(int j,int a,int b,C c){
        if(j<top||j>=bot)return;
        a=max(a,left[j]);b=min(b,right[j]);if(a>=b)return;
        auto row=raster.data()+j*w;
        if(extra[j].empty()){write(row,a,b,c);return;}
        for(auto [x,y]:extra[j]){
            if(y<=a)continue;if(x>=b)break;
            write(row,max(x,a),min(y,b),c);
        }
    }
    void rawDot(P a,double rx,double ry,C c){
        if(rx<.001||ry<.001||a.x+rx<0||a.x-rx>=w||a.y+ry<top||a.y-ry>=bot)return;
        int y0=max(int(ceil(a.y-ry-.5)),top),y1=min(int(ceil(a.y+ry-.5)),bot);
        for(int y=y0;y<y1;y++){
           double k=(y+.5-a.y)/ry,dx=rx*sqrt(max(0.,1.-k*k));
           stripe(y,int(ceil(a.x-dx-.5)),int(ceil(a.x+dx-.5)),c);
        }
    }
    void strand(P a,P b,double r,C c,bool endcap=true){
        if(min(a.x,b.x)-r>=w||max(a.x,b.x)+r<0||min(a.y,b.y)-r>=bot||max(a.y,b.y)+r<top)return;
        P v=b-a;double L=sqrt(v.x*v.x+v.y*v.y);if(L<.01){rawDot(a,r,r,c);return;}
        if(endcap){rawDot(a,r,r,c);rawDot(b,r,r,c);}
        if(abs(v.y)<.0001){
           int y0=max(top,int(ceil(a.y-r-.5))),y1=min(bot,int(ceil(a.y+r-.5)));
           int l=int(ceil(min(a.x,b.x)-.5)),u=int(ceil(max(a.x,b.x)-.5));
           for(int y=y0;y<y1;y++)stripe(y,l,u,c);return;
        }
        if(a.y>b.y){std::swap(a,b);v=b-a;}
        double m=v.x/v.y,e=r*L/v.y,off=abs(v.x)*r/L;
        int y0=max(top,int(ceil(a.y-off-.5))),y1=min(bot,int(ceil(b.y+off-.5)));
        double p=abs(v.x)<1e-7?0:-v.y/v.x;
        for(int y=y0;y<y1;y++){
           double z=y+.5-a.y,mid=a.x+z*m,lo=mid-e,hi=mid+e;
           if(p!=0){
              double u=a.x+z*p,t=b.x+(z-v.y)*p;
              if(v.x>0){lo=max(lo,u);hi=min(hi,t);}
              else {lo=max(lo,t);hi=min(hi,u);}
           }
           stripe(y,int(ceil(lo-.5)),int(ceil(hi-.5)),c);
        }
    }
    template<class Row>
    void scan(const vector<P>& p,Row apply){
        if(p.size()<3)return;
        double y0=p[0].y,y1=y0,x0=p[0].x,x1=x0;
        for(P a:p){y0=min(y0,a.y);y1=max(y1,a.y);x0=min(x0,a.x);x1=max(x1,a.x);}
        if(x0>=w||x1<0||y0>=bot||y1<top)return;
        int j0=max(top,int(ceil(y0-.5))),j1=min(bot,int(ceil(y1-.5)));
        int n=int(p.size());
        if(n<14){
            for(int y=j0;y<j1;y++){
              double v=y+.5;double hit[14];int k=0;P a=p.back();
              for(P b:p){
                 if((a.y>v)!=(b.y>v))hit[k++]=a.x+(b.x-a.x)*((v-a.y)/(b.y-a.y));a=b;
              }
              if(k==2)apply(y,min(hit[0],hit[1]),max(hit[0],hit[1]));
              else if(k>2){std::sort(hit,hit+k);for(int i=1;i<k;i+=2)apply(y,hit[i-1],hit[i]);}
            }
            return;
        }
        struct Edge{int lo,hi;double x,slope;};
        vector<Edge> edges;edges.reserve(n);
        P prev=p.back();
        for(P b:p){P a=prev;prev=b;if(a.y>b.y)std::swap(a,b);
           int l=max(j0,int(ceil(a.y-.5))),h=min(j1,int(ceil(b.y-.5)));if(l>=h)continue;
           double slope=(b.x-a.x)/(b.y-a.y);
           edges.push_back({l,h,a.x+(l+.5-a.y)*slope,slope});
        }
        std::sort(edges.begin(),edges.end(),[](const Edge&a,const Edge&b){return a.lo<b.lo;});
        size_t id=0;vector<Edge> act;act.reserve(8);
        for(int j=j0;j<j1;j++){
           while(id<edges.size()&&edges[id].lo<=j)act.push_back(edges[id++]);
           hits.clear();
           for(int k=0;k<int(act.size());){
              auto&e=act[k];if(e.hi<=j){e=act.back();act.pop_back();continue;}
              hits.push_back(e.x);e.x+=e.slope;k++;
           }
           if(hits.size()==2)apply(j,min(hits[0],hits[1]),max(hits[0],hits[1]));
           else if(hits.size()>2){
              std::sort(hits.begin(),hits.end());
              for(int k=1;k<int(hits.size());k+=2)apply(j,hits[k-1],hits[k]);
           }
        }
    }
};
inline Ground page;
inline Brush br;
inline double timeL=0;
struct Opacity{
    int before;
    explicit Opacity(double f):before(page.alpha){page.alpha=int(.5+before*sat(f));}
    ~Opacity(){page.alpha=before;}
    Opacity(const Opacity&)=delete;
};
struct Place{
    Brush prev;
    Place(P a,P r,P d):prev(br){br=br.beneath(a,r,d);}
    Place(P a,double s=1,double angle=0,bool reverse=false):prev(br){
       P q=vec(angle)*s;br=br.beneath(a,q*(reverse?-1.:1.),q.perp());
    }
    Place(Brush b):prev(br){br=b;}
    ~Place(){br=prev;}
    Place(const Place&)=delete;
};
inline bool visible(P center,double r){
    auto p=br(center);r*=max(length(br.r),length(br.d));
    return p.x+r>=0&&p.x-r<page.w&&p.y+r>=page.top&&p.y-r<page.bot;
}
inline bool bounds(double a,double y,double b,double z){
    P l=br({a,y}),r=br({b,z}),c=br({a,z}),d=br({b,y});
    return min({l.x,r.x,c.x,d.x})<page.w&&max({l.x,r.x,c.x,d.x})>=0&&min({l.y,r.y,c.y,d.y})<page.bot&&max({l.y,r.y,c.y,d.y})>=page.top;
}
inline double screen(double units){return units*br.scale/page.px;}
inline double radius(double width){return .5*max(.46*page.px,width*br.scale);}
inline void normalize(const vector<P>& v){page.verts.clear();for(auto p:v)page.verts.push_back(br(p));}
inline void flat(const vector<P>& v,C fill,C outline=0,double thick=.78,bool close=true){
    if(v.size()<2)return;
    normalize(v);
    if(fill)page.scan(page.verts,[&](int y,double l,double u){page.stripe(y,int(ceil(l-.5)),int(ceil(u-.5)),fill);});
    if(!outline)return;P a=page.verts.back();double rad=radius(thick);
    if(!close)a=page.verts.front();
    for(P b:page.verts){page.strand(a,b,rad,outline);a=b;}
}
inline void paint(const Stroke& h,C fill,C line=0,double w=.78){flat(h.p,fill,line,w);}
inline void pen(const Stroke& h,C m,double w=.78){flat(h.p,0,m,w,false);}
inline void line(P a,P b,C m,double w=.78){page.strand(br(a),br(b),radius(w),m);}
inline void ellipse(P p,double a,double b,C m,C out=0,double w=.73,double tilt=0){
    if(!visible(p,max(a,b)+w))return;
    if(m&&!tilt&&abs(br.r.y)<1e-8&&abs(br.d.x)<1e-8){
       P q=br(p);
       double rx=abs(br.r.x*a),ry=abs(br.d.y*b);
       if(out){double h=radius(w);page.rawDot(q,rx+h,ry+h,out);rx-=h;ry-=h;}
       if(m&&rx>0&&ry>0)page.rawDot(q,rx,ry,m);
       return;
    }
    P r=vec(tilt);int n=std::clamp(int(sqrt(max(.1,max(a,b)*br.scale))*4.5),10,64);
    Stroke c;c.A(p,r*a,r.perp()*b,0,tau,n);paint(c,m,out,w);
}
inline void disk(P p,double r,C m,C out=0,double w=.73){ellipse(p,r,r,m,out,w);}
inline void rect(double x,double y,double w,double h,C m,C out=0,double thick=.79){
    if(!out&&abs(br.r.y)<1e-8&&abs(br.d.x)<1e-8){
       P a=br({x,y}),b=br({x+w,y+h});
       int l=int(ceil(min(a.x,b.x)-.5)),u=int(ceil(max(a.x,b.x)-.5));if(l>=page.w||u<0)return;
       int y0=max(page.top,int(ceil(min(a.y,b.y)-.5))),y1=min(page.bot,int(ceil(max(a.y,b.y)-.5)));
       for(int j=y0;j<y1;j++)page.stripe(j,l,u,m);return;
    }
    paint({{x,y},{x+w,y},{x+w,y+h},{x,y+h}},m,out,thick);
}
inline void ribbon(P a,P b,P c,P d,C m,double w=.85,int n=12){Stroke s(a);s.B(b,c,d,n);pen(s,m,w);}
inline void arc(P p,P u,P v,double a,double b,C m,double width=.76,int n=12){Stroke s;s.A(p,u,v,a,b,n);pen(s,m,width);}
inline void blade(P a,P c,P b,double w,C fill,C edge=0,double nib=.55){
   P s=norm(b-a).perp()*w;
   Stroke p(a);p.Q(c+s,b,6).Q(c-s,a,6);paint(p,fill,edge,nib);
}
inline void taper(const Stroke& path,C c,double start,double finish){
   size_t n=path.p.size();if(n<2)return;
   P a=br(path.p[0]);for(size_t i=1;i<n;i++){
      P b=br(path.p[i]);page.strand(a,b,radius(mix(start,finish,(i-.5)/(n-1))),c);a=b;
   }
}
struct Clip{
   using Span=Ground::Span;
   using Row=Ground::Row;
   int t,b,st,ed;
   vector<Row> restore;
   Clip(const Stroke& h):t(page.top),b(page.bot){
      normalize(h.p);st=b;ed=t;
      for(P q:page.verts){st=min(st,int(ceil(q.y-.5)));ed=max(ed,int(ceil(q.y-.5)));}
      st=std::clamp(st,t,b);ed=std::clamp(ed,st,b);
      restore.resize(ed-st);
      for(int y=st;y<ed;y++){
         auto& z=restore[y-st];z.x=page.left[y];z.limit=page.right[y];z.paths.swap(page.extra[y]);
         page.left[y]=page.w;page.right[y]=0;
      }
      auto add=[&](int y,int l,int r){
         if(l>=r)return;
         auto& x=page.left[y];auto& u=page.right[y];auto& runs=page.extra[y];
         if(x>=u){x=l;u=r;return;}
         if(l<=u){u=max(u,r);if(!runs.empty())runs.back().second=u;return;}
         if(runs.empty())runs.emplace_back(x,u);
         u=r;runs.emplace_back(l,r);
      };
      page.scan(page.verts,[&](int y,double l,double r){
          auto& z=restore[y-st];
          int x=max(z.x,int(ceil(l-.5))),u=min(z.limit,int(ceil(r-.5)));if(x>=u)return;
          if(z.paths.empty())add(y,x,u);
          else for(auto [a,c]:z.paths)add(y,max(x,a),min(u,c));
      });
      page.top=st;page.bot=ed;
   }
   ~Clip(){
      page.top=t;page.bot=b;
      for(int y=st;y<ed;y++){
          auto& z=restore[y-st];page.left[y]=z.x;page.right[y]=z.limit;page.extra[y].swap(z.paths);
      }
   }
};
#ifdef FORD_BENCH_VIEW
P checkOrigin;
inline Brush filmPlane(){return {checkOrigin,{page.px,0},{0,page.px},page.px};}
#else
inline Brush filmPlane(){return {{0,0},{page.px,0},{0,page.px},page.px};}
#endif
}
