#pragma once
// The bodywork and glass carry their own travelling environment maps.
// Six rectilinear negatives per car, parallax corrected over the road.
struct Probe {
 Film side[6];
 Layer soft[6][4];
 V center;
 static constexpr float focalRatio=.464f;
 std::vector<float> rival[6];
 static inline int adjacent(V v,int faceId){
  int id=faceId/2; float q=.925f*std::abs(v[id]);int other=0;
  for(int i=0;i<3;i++)if(i!=id&&std::abs(v[i])>q)other|=1<<((i<<1)+(v[i]<0));
  return other;
 }
 int span=0;
 static inline int face(V v){
  float x=fabsf(v.x),y=fabsf(v.y),z=fabsf(v.z);return x>=y&&x>=z?(v.x<0):
     y>=z?2+(v.y<0):4+(v.z<0);
 }
 void prepare(const Scene& s,int id,int size){
  center=s.car[id].point(0,.895f,-.15f);span=size;
  for(int i=0;i<6;i++){
   Camera c;c.w=c.h=span;c.focal=span*focalRatio;c.nearZ=.071f;c.p=center;
   c.f=V();c.f[i/2]=i%2?-1.f:1.f;
   c.r=norm(cross(i/2==1?V(0,0,1):V(0,1,0),c.f));c.u=cross(c.f,c.r);
   side[i].init(c,span,span,false,{},{});soft[i][0].size(span,span);
  }
 }
 void submit(const Tri& q,int obj){
  V a=q.a-center,b=q.b-center,c=q.c-center;
  if(dot(a,a)>sq(34)&&dot(b,b)>sq(34)&&dot(c,c)>sq(34))return;
  int x=face(a),y=face(b),z=face(c);
  if(x==y&&x==z){
   side[x].raster(q,obj);
   int extras=adjacent(a,x)|adjacent(b,x)|adjacent(c,x);
   while(extras){int j=__builtin_ctz(unsigned(extras));side[j].raster(q,obj);extras&=extras-1;}
  }
  else for(auto& s:side)s.raster(q,obj);
 }
 void develop(const Scene& s,int owner){
  for(int j=0;j<6;j++){
   const Film& film=side[j];const auto& cam=film.cam;
   Layer& level=soft[j][0];int W=span;rival[j].resize(W*W);
   for(int y=0,k=0;y<W;y++)for(int x=0;x<W;x++,k++){
    V dir=cam.f+cam.r*((x+.5f-W*.5f)/cam.focal)+cam.u*((W*.5f-y-.5f)/cam.focal);
    float iz=film.inv[k];
    V ink;
    if(iz<=0){
     V d=norm(dir);
     V sky=forest::sky(s,d);
     float high=smooth(-.051f,.56f,d.y);
     float window=.2f+.8f*bell((d.y-.527f-.23f*d.x)/.267f);
     ink=sky*(1.76f+3.02f*high)+V(.126f,.252f,.486f)*(high*window);
    }else{
     auto& a=film.g[k];Mat mat=a.m;V p=center+dir/iz;
     V n=norm(a.n);if(dot(dir,n)>0)n=-n;
     V base=mat.base,ambient=V(.011f,.026f,.037f)+V(.13f,.234f,.346f)*(.5f+.5f*n.y);
     if(mat.kind==K_ROAD){
      float stripe=smooth(.141f,.036f,fabsf(a.x));base=mix(V(.044f,.053f,.061f),V(.81f,.26f,.027f),stripe);
      if(fabsf(fabsf(a.x)-3.8f)<.086f)base=V(.52f,.58f,.67f);
     }
     for(auto& l:s.lamps){
      V v=l.p-p;float d=dot(v,v);if(d>=l.radius*l.radius)continue;
      float t=std::max(0.f,dot(v,n))/sqrtf(d+.001f);
      ambient+=l.power*(t*sq(1-d/(l.radius*l.radius))/(d+.14f));
     }
     if(a.object==1||a.object==2){
      rival[j][k]=1;
      ambient+=V(.092f,.11f,.13f);
      if(mat.kind==K_GLASS)base=V(.036f,.061f,.094f);
     }
     V accent;
     if(mat.kind==K_RAIL)accent=V(.072f,.13f,.20f)*sq(n.y);
     if(mat.kind==K_FOLIAGE)ambient*=.39f;
     ink=base*ambient+mat.emit+accent;
    }
    level.pixel[k]=ink;
   }
   for(int l=1;l<4;l++)soft[j][l].shrink(soft[j][l-1]);
   std::vector<Fragment>().swap(side[j].g);
   std::vector<float>().swap(side[j].inv);
  }
 }
 V sampleFace(int j,V dir,float width)const{
  const Camera& cam=side[j].cam;
  float iz=focalRatio/std::max(.001f,dot(dir,cam.f));
  float u=.5f+dot(dir,cam.r)*iz,v=.5f-dot(dir,cam.u)*iz;
  float q=width*span;
  int m=0;if(q>1.56f){q*=.5f;m=1;if(q>1.56f){q*=.5f;m=2;}}
  auto& a=soft[j][m];auto& b=soft[j][m+1];
  V x=a.sample(u*a.w-.5f,v*a.h-.5f);
  float amt=sat((q-.71f)*1.16f);
  if(amt>0)x=mix(x,b.sample(u*b.w-.5f,v*b.h-.5f),amt);
  return x;
 }
 V sample(V dir,float width)const{
  // Both negatives include a guard band. Blend through the overlap so
  // moving glints keep their energy at the six changes of projection.
  int j=face(dir);V out=sampleFace(j,dir,width);
  float longest=std::abs(dir[j>>1]),w=1.f;
  for(int i=0;i<3;i++)if(i!=(j>>1)&&std::abs(dir[i])>longest*.963f){
   float weight=smooth(.963f,1.f,std::abs(dir[i])/std::max(.001f,longest));
   out+=sampleFace((i<<1)+(dir[i]<0),dir,width)*weight;w+=weight;
  }
  return w==1?out:out/w;
 }
 float coverage(V dir)const{
  int j=face(dir);const auto& cam=side[j].cam;
  float iz=span*focalRatio/std::max(.001f,dot(dir,cam.f));
  float u=(span-1)*.5f+dot(dir,cam.r)*iz,v=(span-1)*.5f-dot(dir,cam.u)*iz;
  int x=std::clamp(int(u),0,span-2),y=std::clamp(int(v),0,span-2),k=y*span+x;
  float fx=u-x,fy=v-y;const auto& a=rival[j];
  return mix(mix(a[k],a[k+1],fx),mix(a[k+span],a[k+span+1],fx),fy);
 }
 V reflected(const Scene& s,const Hit& h,V ray,V local,float height,const Mat& m)const{
  float sideDist=(4.42f-(local.x>=0?h.x:-h.x))/std::max(.001f,fabsf(local.x));
  float vertical=(local.y>0?9.3f-height:height)/std::max(.001f,fabsf(local.y));
  float dist=std::clamp(std::min(sideDist,vertical),.12f,27.f);
  const Car& rival=s.car[2-h.object];
  V diff=rival.local(h.p),aim=rival.localDir(ray);
  float carDist=0,blend=0;
  if(dot(diff,aim)<0&&dot(diff,diff)<196.f){
   V inv=V(1)/V(fabsf(aim.x)<.00001f?.00001f:aim.x,fabsf(aim.y)<.00001f?.00001f:aim.y,fabsf(aim.z)<.00001f?.00001f:aim.z);
   V a=(V(-.878f,.141f,-2.1f)-diff)*inv,b=(V(.878f,1.231f,2.1f)-diff)*inv;
   V lo=minV(a,b),hi=maxV(a,b);
   float t=std::max({lo.x,lo.y,lo.z}),end=std::min({hi.x,hi.y,hi.z});
   if(t>0&&t<end&&t<dist){
    carDist=t;blend=smooth(0,.142f,end-t)*smooth(0,.23f,dist-t);
   }
  }
  V v=h.p-center+ray*dist;
  float rough=std::clamp(m.rough,.056f,.7f);
  float spread=.56f*rough*rough+.0019f;
  if(blend>0){
   V v2=h.p-center+ray*carDist;
   blend*=coverage(v2);
   if(blend>.999f)return sample(v2,spread)*1.54f;
   if(blend>.001f)return mix(sample(v,spread)*1.17f,sample(v2,spread)*1.54f,blend);
  }
  return sample(v,spread)*1.17f;
 }
};
