#pragma once
#include "inklight.hx"
struct Dot {
 float r=0,g=0,b=0,a=0;
 Dot operator+(const Dot&o)const{return {r+o.r,g+o.g,b+o.b,a+o.a};}
 Dot operator-(const Dot&o)const{return {r-o.r,g-o.g,b-o.b,a-o.a};}
 Dot& operator+=(const Dot&o){r+=o.r;g+=o.g;b+=o.b;a+=o.a;return *this;}
 Dot& operator-=(const Dot&o){r-=o.r;g-=o.g;b-=o.b;a-=o.a;return *this;}
 Dot operator*(float x)const{return {r*x,g*x,b*x,a*x};}
 V color()const{return {r,g,b};}
};
struct Iris{
 static constexpr int S=8,M=118;
 struct Cut{int n;float w,edge;};
 vector<Cut> strip;
 int rise=0;float area=1;
 Iris()=default;
 Iris(float radius){
  if(radius<.51f){strip.push_back({0,1,0});return;}
  rise=int(radius+.49f);
  float sum=0;
  for(int i=0;i<=rise;i++){
   float edgeWeight=min(1.f,radius+.5f-i);
   float x=sqrtf(max(0.f,sq(radius)-sq(min(i+0.f,radius*.966f))));
   int n=max(0,int(x-.5f));float edge=sat(x-.5f-n);
   sum+=(i?2.f:1.f)*edgeWeight*(2*n+1+2*edge);strip.push_back({n,edgeWeight,edge});
  }
  area=1.f/max(.0001f,sum);
 }
};
struct Lens {
 int W,H;float scale;
 const Camera&c;const Moment&m;
 vector<V> film;vector<float> depth;
 vector<Dot> f;
 vector<Iris> blade;
 Lens(const Camera&c,const Moment&m):W(c.w),H(c.h),scale(W/1920.f),c(c),m(m),film(W*H),depth(W*H,40),f(W*H){
  blade.reserve(Iris::M*Iris::S+1);
  for(int i=0;i<=Iris::M*Iris::S;i++)blade.emplace_back(i/float(Iris::S));
 }
 inline float defocus(float d)const{return abs(1/c.focus-1.f/d)*c.fl*c.blur*.5f;}
 inline void sendIndex(int x,int y,V color,int index,float weight){
  auto &b=blade[index];
  float w=b.area*weight;Dot c0{color.x*w,color.y*w,color.z*w,w};
  int lo=max(-y,-b.rise),hi=min(H-y-1,b.rise);
  for(int r=lo;r<=hi;r++){
   const auto &k=b.strip[abs(r)];
   Dot big=c0*k.w,o=big*k.edge;
   int a=x-k.n,d=x+k.n+1;
   Dot* ptr=f.data()+(y+r)*W;
   if(a>0){ptr[a-1]+=o;ptr[a]+=big-o;}
   else ptr[0]+=big;
   if(d<W){ptr[d]-=big-o;if(d<W-1)ptr[d+1]-=o;}
  }
 }
 inline void send(int x,int y,V color,float radius,float weight=1.f){
  float f=min(float(Iris::M*Iris::S),radius*Iris::S);int a=int(f);
  if(f<31.5f){
   float b=f-a;sendIndex(x,y,color,a,weight*(1-b));
   if(b>.0001f)sendIndex(x,y,color,a+1,weight*b);
  }else sendIndex(x,y,color,int(f+.5f),weight);
 }
 void resolve(bool base){
  for(int y=0,i=0;y<H;y++){
   Dot sum{};
   for(int x=0;x<W;x++,i++){
    sum+=f[i];
    if(sum.a<.00007f)continue;
    float u=base?1.f:mix(sat(sum.a),1,ss(.721f,.947f,sum.a));
    film[i]=mix(film[i],sum.color()/sum.a,u);
   }
  }
 }
 void closeUp(const Geometry&world,const Radiance&paint){
  // Four coverage samples before defocus. Preserve partial coverage of sub-millimetre paper hairs.
  Camera fine=c;fine.w*=2;fine.h*=2;fine.fl*=2;
  Visible vis(fine);vis.draw(world,m.t);
  std::fill(f.begin(),f.end(),Dot{});
  for(int y=0,i=0;y<H;y++)for(int x=0;x<W;x++,i++){
   int s=4*y*W+x*2;auto p=vis.hits.data()+s;
   int k=p[0].k;
   if(k<0&&p[1].k<0&&p[2*W].k<0&&p[2*W+1].k<0)continue;
   auto sample=[&](const FaceRef&r,float u,float v,V loc,float weight){
    auto &t=world.faces[r.k];float d=1/r.inv;
    V normal=unit(t.a.n*(1-u-v)+t.b.n*u+t.c.n*v);
    P uv=t.a.uv*(1-u-v)+t.b.uv*u+t.c.uv*v;
    V col=paint.shade(t,c.e+loc*d,normal,uv,unit(loc),d);
    send(x,y,col,defocus(d),weight);
    depth[i]=min(d,depth[i]);
   };
   float behind=depth[i];int row=2*W;
   if(k>=0&&k==p[1].k&&k==p[row].k&&k==p[row+1].k){
    auto& a=p[0];auto& b=p[row+1];
    FaceRef ref{.5f*(a.inv+b.inv),.5f*(a.u+b.u),.5f*(a.v+b.v),k};
    float d=1/ref.inv;if(d>behind)continue;
    sample(ref,ref.u*d,ref.v*d,c.ray(x+.5f,y+.5f),1.f);
   }else{
    for(int j=0;j<4;j++){
     auto&r=p[(j>>1)*row+(j&1)];if(r.k<0)continue;
     float d=1/r.inv;if(d>behind)continue;
     sample(r,r.u*d,r.v*d,c.ray(x+.25f+.5f*(j&1),y+.25f+.5f*(j>>1)),.25f);
    }
   }
  }
  resolve(false);
 }
 void render(const Geometry&world,const Radiance&paint,bool base){
  Visible vis(c);
  vis.draw(world,m.t);
  std::fill(f.begin(),f.end(),Dot{});
  for(int y=0,i=0;y<H;y++)for(int x=0;x<W;x++,i++){
   auto&r=vis.hits[i];
   if(r.k<0&&!base)continue;
   V ray=c.ray(x+.5f,y+.5f);
   V dir=unit(ray);
   float d;V col;
   if(r.k>=0){
    auto& tri=world.faces[r.k];d=1/r.inv;
    if(d>depth[i])continue;
    V wp=c.e+ray*d;
    float u=r.u*d,v=r.v*d,t=1-u-v;
    V n=unit(tri.a.n*t+tri.b.n*u+tri.c.n*v);
    P uv=tri.a.uv*t+tri.b.uv*u+tri.c.uv*v;
    col=paint.shade(tri,wp,n,uv,dir,d);
   }else {col=paint.outside(dir);d=25;}
   depth[i]=d;
   float rad=defocus(d);
   send(x,y,col,rad);
  }
  resolve(base);
 }
 void fleck(V p,float radius,V colour,float op){
  V q=c.project(p);if(q.z<.026f)return;
  float r=max(.48f,c.fl*radius/q.z),blur=defocus(q.z);
  float R=sqrtf(sq(r)+sq(blur));
  if(q.y< -R||q.y>H+R||q.x< -R||q.x>W+R)return;
  float alpha=op*sq(r/R);
  if(alpha<.0013f)return;
  float feather=max(.45f,R*.17f);
  int y0=max(0,int(q.y-R-.5f)),y1=min(H-1,int(q.y+R+.5f));
  int x0=max(0,int(q.x-R-.5f)),x1=min(W-1,int(q.x+R+.5f));
  for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
   int i=y*W+x;
   float r0=sqrtf(sq(x+.5f-q.x)+sq(y+.5f-q.y));
   if(depth[i]<q.z||r0>R+.5f)continue;
   float amt=ss(R+.5f,R-feather,r0)*alpha;
   film[i]+=colour*amt;
  }
 }
 void dust(const Radiance& light){
  Rnd r(721984);
  for(int i=0;i<3510;i++){
   float speed=r.r(.0034f,.018f);
   float t=m.t+r.r(0,18.f),k=r.r(.7f,1.47f);
   V p{r.r(-1.9f,2.f),r.r(.96f,2.29f),r.r(-.91f,1.73f)};
   p+=V{.067f*sinf(t*.78f*k)+.014f*t,-speed*t+.011f*sinf(t*.91f),.043f*cosf(t*.61f*k)};
   float beam=light.panes(p);
   float alpha=(.048f+2.866f*sq(beam))*r.f()*(.51f+.49f*sinf(k*t*2.71f));
   fleck(p,r.r(.00004f,.000354f),V{1.5f,1.016f,.521f},alpha);
  }
  for(int i=0;i<2685;i++){
   float rate=r.r(.099f,.357f),seed=r.f();
   V p={r.r(-2.35f,.26f),.621f+2.26f*frac(seed-rate*m.t),r.r(1.863f,4.67f)};
   p.x+=sinf(p.y*1.43f+m.t*1.55f+i*33)*.097f+rate*.065f*m.t;
   float a=.00088f+sq(r.f())*.00463f;
   float v=r.r(.315f,1.85f)*(1+.16f*cosf(i*32.51f+m.t*3.1f));
   fleck(p,a,V{1.43f,1.63f,1.83f},v);
   if(a>.0039f)fleck(p+V{.0006f,.0034f,0},a*.581f,V{1.27f,1.415f,1.69f},v*.734f);

  }
 }
 void scatter(){
  int w=(W+3)/4,h=(H+3)/4;
  vector<V> mini(w*h),temp(w*h);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   auto col=film[y*W+x];
   mini[(y/4)*w+x/4]+=pmax(col-V{.39f,.42f,.46f},{})*.0625f;
  }
  auto box=[&](int r){
   for(int y=0;y<h;y++){
    auto q=mini.data()+y*w;
    V sum=q[0]*r;
    for(int i=0;i<r;i++)sum+=q[min(i,w-1)];
    for(int x=0;x<w;x++){
     sum+=q[min(w-1,x+r)];temp[x*h+y]=sum/float(r*2+1);sum=sum-q[max(x-r,0)];
    }
   }
   for(int x=0;x<w;x++){
    auto q=temp.data()+x*h;V sum=q[0]*r;
    for(int i=0;i<r;i++)sum+=q[min(i,h-1)];
    for(int y=0;y<h;y++){
     sum+=q[min(h-1,y+r)];mini[y*w+x]=sum/float(r*2+1);sum=sum-q[max(y-r,0)];
    }
   }
  };
  auto add=[&](float weight){
   for(int y=0;y<H;y++)for(int x=0;x<W;x++){
    float u=max(0.f,(x-1.5f)*.25f),v=max(0.f,(y-1.5f)*.25f);
    int a=int(u),b=int(v),i=min(a+1,w-1),j=min(b+1,h-1);
    V t=mix(mix(mini[a+b*w],mini[i+b*w],u-a),mix(mini[a+j*w],mini[i+j*w],u-a),v-b);
    film[y*W+x]+=t*weight;
   }
  };
  int q=max(1,int(scale*3.2f));
  box(q);box(q);add(.048f);
  q=max(2,int(scale*16.3f));box(q);box(q);add(.067f);
 }
 V bilinear(float a,float b)const{
  int x=int(a),y=int(b),i=min(x+1,W-1),j=min(y+1,H-1);
  return mix(mix(film[x+y*W],film[i+y*W],a-x),mix(film[x+j*W],film[i+j*W],a-x),b-y);
 }
 void output(int w,int h)const{
  vector<unsigned char> raw(w*h*3);
  for(int j=0,i=0;j<h;j++)for(int k=0;k<w;k++,i++){
   float u=(k+.5f)/w,v=(j+.5f)/h;
   V col=bilinear(max(0.f,u*W-.5f),max(0.f,v*H-.5f));
   float edge=sq(u-.5f)+.74f*sq(v-.5f);
   col*=1-.36f*edge;
   float lum=col.lum();
   col=mix(col,white*lum,.018f+.039f*ss(.44f,1.07f,lum));
   auto curve=[](float v)->unsigned char{
    v=max(.0017f,v-.00175f);if(v>.48f)v=1-.52f*expf((.48f-v)/.52f);
    return (unsigned char)(sqrtf(v)*255+.5f);
   };
   raw[3*i]=curve(col.x);raw[3*i+1]=curve(col.y);raw[3*i+2]=curve(col.z);
  }
  if(fwrite(raw.data(),1,raw.size(),stdout)!=raw.size())exit(5);
 }
};
