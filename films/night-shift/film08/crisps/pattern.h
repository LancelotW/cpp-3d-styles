#include "embroidery.h"
// Local-coordinate implicit glove pattern. Join four finger stalls,
// metacarpals and saddle of the thumb before sewing on the cuff.
// Adapted from our earlier film03 hand modeller.
struct Vol {
 V low;float step,inv;
 int nx,ny,nz,xy;
 vector<float> iso;
 struct Segment {V a,b;float r1,r2;int finger;int joint;};
 vector<Segment> phalanx;
 Vol(V lo,V high,float res):low(lo),step(res),inv(1/res){
  V ext=(high-lo)*inv;
  nx=int(ext.x+1);ny=int(ext.y+1);nz=int(ext.z+1);
  xy=nx*ny;iso.assign(size_t(xy)*nz,11.f);
 }
 int key(int i,int j,int k)const{return i+j*nx+k*xy;}
 V point(int i,int j,int k)const{return low+V(i,j,k)*step;}
 inline float at(V p)const{
  V a=(p-low)*inv;int x=int(a.x),y=int(a.y),z=int(a.z);
  if(unsigned(x)>=nx-1||unsigned(y)>=ny-1||unsigned(z)>=nz-1)return 11.f;
  int q=key(x,y,z);
  float r=a.x-x,s=a.y-y,t=a.z-z;
  auto read=[&](int i){return mix(mix(iso[i],iso[i+1],r),mix(iso[i+nx],iso[i+nx+1],r),s);};
  return mix(read(q),read(q+xy),t);
 }
 inline V gradient(V p,float e)const{
  V x(e,0),y(0,e),z(0,0,e);
  return V(at(p+x)-at(p-x),at(p+y)-at(p-y),at(p+z)-at(p-z)).unit();
 }
 template<class F>void cut(V p,V q,float padding,float k,F fun){
  V a=(p-low-V(padding))*inv,b=(q-low+V(padding))*inv;
  int x0=max(0,int(a.x)),x1=min(nx-1,int(b.x)+1);
  int y0=max(0,int(a.y)),y1=min(ny-1,int(b.y)+1);
  int z0=max(0,int(a.z)),z1=min(nz-1,int(b.z)+1);
  for(int z=z0;z<=z1;z++)for(int y=y0;y<=y1;y++){
   int i=key(x0,y,z);
   for(int x=x0;x<=x1;x++,i++){
    float d=fun(point(x,y,z)),a=iso[i];
    float h=max(0.f,k-abs(a-d));
    iso[i]=min(d,a)-(.25f/k)*h*h;
   }
  }
 }
 void link(V a,V b,float r1,float r2,float smoothing,int num=-1,int bone=0){
  V ab=b-a;float il=1.f/max(1e-7f,ab.dot(ab));
  V lo(min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)),hi(max(a.x,b.x),max(a.y,b.y),max(a.z,b.z));
  cut(lo,hi,max(r1,r2)+smoothing+3.4f,smoothing,[=](V p){
   float u=sat((p-a).dot(ab)*il);
   return (p-a-ab*u).len()-mix(r1,r2,u);
  });
  if(num>=0)phalanx.push_back({a,b,r1,r2,num,bone});
 }
 void pad(V p,V r,float roll,float angle,float smoothing){
  V extent(r.x+.35f*r.y,r.y+.42f*r.x,r.z+.42f*r.y);
  cut(p-extent,p+extent,smoothing+3.2f,smoothing,[=](V o){
   V l=(o-p).rot(-angle).rotx(-roll);
   return (V(l.x/r.x,l.y/r.y,l.z/r.z).len()-1)*r.z;
  });
 }
 float visibility(V p,V n)const{
  V t=V(.182f,.713f,.536f).cross(n).unit(),a=n.cross(t);
  float ao=0;
  for(int i=0;i<6;i++){
   float angle=i*pi/3.f;
   V d=(t*cosf(angle)+a*sinf(angle))*.93f+n*.41f;
   float loss=.59f*ss(1.08f,-1.59f,at(p+d*3.57f))+.41f*ss(2.64f,-3.17f,at(p+d*10.3f));
   ao+=loss;
  }
  return 1.f-.85f*sat(ao*(1.f/6.f));
 }

 V color;float cup=0,pointed=0;bool ivory=false;
 Vertex satin(V p,V n){
   float x=p.x,y=p.y,z=p.z;
   float skin=fb(x*.165f+y*.03f,y*.19f+z*.12f);
   float wrinkle=.19f*skin+.041f*noise(x*.77f,y*.84f+z*.57f);
   float body=ss(27.f,53.f,x)*ss(105.f,86.f,x);
   float across=y+17.f-cup*10.4f+.17f*x;
   float gusset=abs(sqrtf(sq((x-59.f+6.f*cup)*.78f)+sq((y-11.f-cup*4.8f)*1.03f))-19.2f);
   float seam=ss(.67f,.1f,gusset)*body*ss(.04f,-.42f,n.z);
   float lines=0;
   for(int k=-1;k<2;k++){
    float center=(y+23.2f-cup*11.03f-1.4f*pointed)-k*(13.21f-.107f*(x-62.f))-.036f*(x-68.f);
    float phase=.11f*sinf(.46f*x+y*.15f+k*2.32f);
    float rise=gauss((abs(center+phase)-.93f)/.54f);
    float start=58.f-6*k,end=99.f-2.f*k;
    lines+=rise*ss(start,start+3.6f,x)*ss(end,end-2.f,x)*ss(.37f,.86f,n.z);
   }
   if(ivory){
     Saddle thumb(x,y,n.z,cup);
     seam=.79f*thumb.line-.69f*thumb.hem;
     Pointing emblem(x,y,cup);
     lines=(1.12f*emblem.twins-.37f*emblem.groove+.78f*emblem.ends)*ss(.39f,.81f,n.z);
   }
   float tuck=n.z<0?1:0;
   float hem=abs((x-57.f)+.002f*sq(across)+3.5f*sin(.136f*y+.12f*z));
   float tension=gauss(hem/1.97f)*tuck*gauss((x-55.f)/21.f);
   float folds=0;
   for(int i=0;i<3;i++){
    float v=x-89.31f-6.91f*i+.17f*(y+11.2f)+3.3f*sinf(y*.087f+z*.12f+i*1.89f);
    folds+=(.51f*gauss(v/1.47f)-.21f*gauss((v+1.72f)/.81f))*(.54f+.41f*cosf(i*.57f+y*.3f));
   }
   float dis=wrinkle+.41f*lines+(ivory?-.23f:.12f)*seam-.31f*tension+folds;
   V c=color*(1.01f-.19f*seam+.076f*skin+.027f*lines-.063f*tension);
   Vertex v(p+n*dis,c,.47f,visibility(p,n));
   v.rest=V(x,y+.31f*z,1.f);v.n=n;v.warp=V(1,.073f,.016f);
   if(ivory){v.rest=V(x,y,-32.f+n.z);v.luster=.336f+.5f*cup;}
   return v;
 }
 void form(Surface&m){
  m.v.clear();m.index.clear();m.nx=m.ny=0;
  vector<int> ids(iso.size(),-1);
  int offset[8]={0,1,nx,nx+1,xy,xy+1,xy+nx,xy+nx+1};
  int increment[3]={1,nx,xy};
  V axis[3]={V(step,0),V(0,step),V(0,0,step)};
  for(int k=1;k<nz-1;k++)for(int j=1;j<ny-1;j++)for(int i=1;i<nx-1;i++){
   int start=key(i,j,k);const auto*a=iso.data()+start;
   if(abs(a[0])>step*3.7f)continue;
   uint8_t mask=0;
   for(int v=0;v<8;v++)mask|=(a[offset[v]]<0)<<v;
   if(mask==0||mask==255)continue;
   V centroid;int cnt=0;
   for(int h=0;h<8;h++)for(int t=0;t<3;t++)if(!(h&(1<<t))){
    int x=offset[h],y=x+increment[t];
    if((a[x]<0)==(a[y]<0))continue;
    centroid+=V((h&1)?step:0.f,(h&2)?step:0.f,(h&4)?step:0.f)+axis[t]*(a[x]/(a[x]-a[y]));cnt++;
   }
   V q=point(i,j,k)+centroid/max(1,cnt);
   V normal=gradient(q,step*.97f);
   int id=ids[start]=m.v.size();
   m.v.push_back(satin(q,normal));
   for(int s=0;s<3;s++){
    if((a[0]<0)==(a[increment[s]]<0))continue;
    int dx=increment[(s+1)%3],dy=increment[(s+2)%3];
    int b=ids[start-dx],c=ids[start-dx-dy],d=ids[start-dy];
    if(b<0||c<0||d<0)continue;
    if(a[0]>0)swap(b,d);
    m.index.push_back({id,b,c});m.index.push_back({id,c,d});
   }
  }
  vector<V> normals(m.v.size());
  for(auto&tri:m.index){
   V p=m.v[tri[0]].p,b=m.v[tri[1]].p,c=m.v[tri[2]].p;
   V n=(b-p).cross(c-p).unit();if(n.dot(m.v[tri[0]].n)<0)n=-n;
   for(int i:tri)normals[i]+=n;
  }
  for(int i=0;i<(int)m.v.size();i++)m.v[i].n=mix(m.v[i].n,normals[i].unit(),.75f).unit();
 }
};
