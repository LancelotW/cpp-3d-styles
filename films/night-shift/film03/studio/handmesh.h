// A joined dorsal skin surface for the right hand. Elliptical bone envelopes
// follow a flexed five-ray hand around the turned grip. A sparse implicit
// surface net blends the webs into the wrist without a visible ball joint.
struct Vol {
 V low;float step,inv;
 bool extended=false; // blotting hand, with the backs of the nails facing up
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
 Vertex flesh(V p,V normal){
  V n=normal;
  float x=p.x,y=p.y,z=p.z;
  float fine=noise(1.82f*x+.43f*y,1.96f*y+1.23f*z);
  float pores=noise(.72f*x+1.2f*z,.94f*y+.59f*x);
  float age=fb(.139f*x+.091f*z,.118f*y+.081f*z);
  float freckles=ss(.21f,.49f,fb(x*.31f-z*.083f,.41f*y+.23f*z)+.33f*pores+.17f*fine);
  float fold=0,red=0,ink=0,ridge=0,plate=0,tip=0,edge=0,whitish=0;
  float nearest=1000;
  int index=-1;V near;
  for(int i=0;i<(int)phalanx.size();i++){
   const auto&s=phalanx[i];V path=s.b-s.a;float u=sat((p-s.a).dot(path)/max(.0001f,path.dot(path)));
   float distance=(p-(s.a+path*u)).len()-mix(s.r1,s.r2,u);
   if(distance<nearest){nearest=distance;index=i;}
   float dist=(p-s.a).len();
   if(dist<15.8f&&s.joint>0){
    V e=path.unit(),v=p-s.a;
    float r=v.dot(e)-.079f*v.y;
    float across=v.dot(V(-e.y,e.x,.12f));
    float crease=.42f+.34f*noise(.61f*across,s.finger);
    float dorsal=ss(-.44f,.66f,n.z);
    red+=.45f*gauss(dist/11.31f)*(.53f+.91f*dorsal);
    float weight=ss(15.8f,11.8f,dist)*(.18f+.83f*dorsal)*ss(-2.f,0.f,v.z);
    for(int j=-3;j<=3;j++){
     float h=r-(j*1.37f+.43f*sinf(2.36f*j+across*.42f)+.23f*pores-.021f*sq(across)+.23f*age);
     float w=.13f+.17f*crease;
     fold+=weight*(.87f+.21f*cosf(2*j))*gauss(h/w)*gauss(j/3.5f);
     ridge+=weight*.31f*gauss((h-.43f)/.42f);
    }
   }
  }
  if(index>=0){
   const auto&s=phalanx[index];
   if(s.finger>=0&&s.joint==0){
    bool thumb=s.finger==0;
    V axial=(s.b-s.a).unit(),dorsum=thumb?V(-.23f,.89f,.58f):V(-.99f,-.05f,-.071f);
    if(extended)dorsum=thumb?V(-.11f,.64f,.85f):V(-.2f,-.24f,1.f);
    V lateral=dorsum.cross(axial).unit();dorsum=axial.cross(lateral);
    V v=p-s.a;
    float rad=s.r1;
    float a=v.dot(axial),b=v.dot(lateral),c=v.dot(dorsum);
    float arc=atan2f(b,c)*rad;
    float free=.053f*sq(arc)*ss(3.f,-2.6f,a);
    float taper=extended&&!thumb&&s.finger==4?.84f:1.f;
    float sd=sdrect(a-.17f+free+.13f*arc,arc+.21f+.04f*a,(thumb?6.53f:5.74f)*taper,(thumb?6.24f:5.14f)*taper,3.79f*taper)+.16f*pores+.13f*fine;
    plate=ss(.41f,-.58f,sd);
    edge=gauss((sd-.06f)/.39f);
    ridge+=.76f*gauss((sd-.83f)/.51f);
    whitish=ss(-4.92f,-5.76f,a+.061f*arc*arc)+.54f*ss(5.f,6.4f,a+.061f*arc*arc);
    tip=ss(10,4,a);
    ink=sat((ss(.036f,.35f,age+.44f*pores+.18f*fine-.08f)+.39f*ss(-1.6f,-6.1f,a))*(1-.76f*plate)+.26f*edge+.34f*ss(5.7f,8.f,abs(arc)))*ss(9.f,-.5f,a);
    // Blue sumi accumulates under one edge of the thumbnail and the dry
    // corners of the opposing index. The stain continues across the pulp.
    float hook=gauss((a+6.35f+.038f*sq(arc))/.99f);
    float dirty=ss(-2.9f,-6.6f,a+1.1f*pores+.65f*age+.64f*fine);
    ink=sat(ink+.47f*hook*ss(-2.13f,4.1f,-arc)+.66f*dirty*(1-.41f*plate));
    float flat=min(0.f,rad-.21f-.029f*arc*arc-.018f*a*a-c);
    p+=dorsum*(flat*plate);
   }
  }
  // A ropy vein crosses the first dorsal interosseous muscle, disappearing
  // into the shadows of the cotton sleeve. Papillary detail follows the skin.
  float vein=gauss((y-4.6f+11.7f*sinf(.043f*x+1.7f)+1.34f*sinf(.271f*x)+1.45f*age)/1.63f)
    +.61f*gauss((y+11.f-.017f*sq(x-37.f)+.93f*noise(x*.13f,2))/1.3f);
  vein*=ss(11.f,27.f,x)*ss(82.f,61.f,x)*sat(n.z);
  float furrow=gauss((noise(.47f*x+.38f*y,.13f*y+.13f*z)+.29f*pores)/.082f)*ss(-.15f,.37f,age+.51f*pores);
  float elev=.21f*ridge-.39f*fold+.69f*vein+.23f*age+.124f*pores+.059f*fine-.15f*furrow;
  p+=n*(elev*(1-plate)-.13f*edge+.17f*plate);
  V skin=mix(hex(0xbd8764),hex(0xae6047),sat(.16f+.54f*red+.39f*age+.24f*tip));
  skin=mix(skin,hex(0x744535),sat(.48f*freckles+.31f*furrow+.73f*fold+.21f*edge));
  skin=mix(skin,hex(0x4c5846),sat(.33f*vein));
  V nail=mix(hex(0xbc7f65),hex(0xe6c7a5),sat(whitish));
  skin=mix(skin,nail,plate);
  skin=mix(skin,hex(0x1f1818),.87f*ink);
  skin*=1.f+.24f*age+.19f*pores+.123f*fine+.09f*ridge-.24f*fold;
  Vertex v(p,skin,.069f+.22f*plate+.019f*pores,visibility(p,n));
  v.n=n;v.rest=p;return v;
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
   m.v.push_back(flesh(q,normal));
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
void World::formHand(){
 Vol v({-44,-60,sign?-4.f:11.f},{137,57,103},sign?.47f:.57f);
 auto finger=[&](int j,V a,V b,V c,V d,V end,float r){
  v.link(a,b,r*.93f,r*.947f,.71f,j,0);
  v.link(b,c,r*.972f,r,1.17f,j,1);
  v.link(c,d,r*.949f,r*1.116f,1.71f,j,2);
  v.link(d,end,r*1.116f,r*1.18f,4.17f,j,3);
 };
 if(sign){
  finger(0,{-4.77f,16.94f,29.26f},{12.86f,18.14f,31.23f},{29.13f,19.8f,34.84f},{46.83f,15.4f,36.51f},{64.2f,8.7f,43.1f},9.56f);
  finger(1,{-10.82f,-15.17f,22.27f},{-14.73f,-15.69f,35.66f},{-2.33f,-16.37f,47.34f},{20.37f,-6.71f,54.75f},{48.96f,1.1f,51.42f},8.14f);
  finger(2,{4.71f,-16.21f,13.14f},{-1.24f,-28.34f,25.3f},{9.16f,-30.71f,40.76f},{27.8f,-22.f,48.3f},{51.73f,-14.3f,49.41f},8.42f);
  finger(3,{20.34f,-11.21f,11.24f},{17.22f,-29.27f,18.22f},{21.98f,-40.56f,33.81f},{36.1f,-34.5f,43.71f},{57.1f,-26.11f,44.17f},7.9f);
  finger(4,{34.17f,-11.81f,12.24f},{34.83f,-25.72f,12.8f},{37.37f,-45.21f,24.1f},{47.8f,-43.f,34.61f},{62.52f,-34.f,39.5f},7.04f);
  v.pad({51.3f,-10.61f,38.79f},{33.4f,31.34f,16.52f},.23f,.31f,5.61f);
  v.pad({46.32f,9.37f,35.66f},{24.77f,12.1f,13.77f},.16f,-.36f,5.3f);
  v.pad({74.3f,-.81f,42.45f},{36.f,26.18f,15.1f},.16f,.34f,4.87f);
  v.pad({96.1f,7.4f,44.f},{25.5f,26.26f,16.67f},.17f,.37f,4.8f);
  v.form(carvedHand);return;
 }
 finger(0,{-12.45f,25.2f,43.61f},{4.7f,29.f,47.2f},{21.f,25.4f,51.3f},{36.1f,19.84f,57.1f},{57.2f,10.1f,60.33f},9.54f);
 finger(1,{-27.3f,-.1f,41.1f},{-29.6f,-1.48f,56.61f},{-17.54f,-1.11f,69.44f},{6.64f,3.6f,74.35f},{38.41f,9.6f,66.52f},8.39f);
 finger(2,{-21.71f,-16.f,36.17f},{-29.42f,-16.42f,53.f},{-16.71f,-16.52f,68.85f},{8.29f,-11.92f,72.11f},{44.12f,-5.11f,65.27f},8.56f);
 finger(3,{-7.4f,-27.91f,31.83f},{-17.f,-31.21f,45.3f},{-7.4f,-30.73f,61.72f},{14.62f,-26.27f,66.73f},{48.7f,-20.32f,60.17f},8.032f);
 finger(4,{7.28f,-29.3f,32.14f},{.73f,-42.75f,40.8f},{7.36f,-43.5f,54.3f},{24.61f,-38.34f,57.51f},{50.f,-30.f,54.13f},6.94f);
 v.pad({42.f,-8.26f,60.31f},{38.72f,31.69f,15.28f},.34f,.29f,5.76f);
 v.pad({38.38f,14.85f,55.81f},{24.3f,11.6f,12.58f},.06f,-.41f,4.63f);
 v.pad({70.f,4.42f,61.52f},{37.f,26.29f,16.27f},.22f,.41f,4.63f);
 v.pad({93.f,15.73f,63.76f},{30.11f,26.83f,17.58f},.17f,.33f,4.78f);
 v.form(carvedHand);
}
