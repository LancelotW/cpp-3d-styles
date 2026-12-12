// A second image of the key, projected through the little amber sweet.
// Light is sampled on the moulded first face. At the second face Snell's
// law either transmits the ray or loses it to the inside of the mould.
// The illuminance map is in glove space and is recomputed for every pose.
struct SugarLight{
 static constexpr int S=108;
 static constexpr float res=2.15f,centre=.45f*S;
 V O,U,W,N,source,glassX,glassY,glassZ;
 float amount=0;
 array<float,S*S> map;
 static V refract(V d,V n,float ratio){
   float c=-n.dot(d);
   float k=1-ratio*ratio*(1-c*c);
   if(k<=0)return {};
   return d*ratio+n*(ratio*c-sqrtf(k));
 }
 void cast(const Surface&m,V light,V pose,V angle,V up,V contact){
  source=pose;O=contact;N=up.unit();
  U=V(0,1).cross(N).unit();W=N.cross(U);
  map.fill(0.f);
  Pose shape;shape.x=angle.x*deg;shape.y=angle.y*deg;shape.z=angle.z*deg;
  V ax=shape.dir(V(1,0)),ay=shape.dir(V(0,1)),az=shape.dir(V(0,0,1));
  glassX=ax*(1.f/9.f);glassY=ay*(1.f/6.5f);glassZ=az*(1.f/5.42f);
  V R(1.f/9.f,1.f/6.5f,1.f/5.42f);
  auto inv=[&](V q){return V(q.dot(ax),q.dot(ay),q.dot(az))*R;};
  float weight=0.f;
  for(int j=1;j<m.ny;j++)for(int i=0;i<m.nx;i++){
   int k=j*(m.nx+1)+i;
   auto &v=m.v[k];
   V n=v.n;
   if(n.dot(v.p-pose)<0)n=-n;
   float mu=n.dot(light);
   if(mu<=.04f)continue;
   V d=refract(-light,n,.658f);
   V q=inv(v.p-pose);
   V b=inv(d);
   float a=b.dot(b),h=q.dot(b),c=q.dot(q)-1;
   float k0=h*h-a*c;
   if(k0<=0)continue;
   float len=(sqrtf(k0)-h)/a;
   if(len<1.4f)continue;
   V p=v.p+d*len;
   V r=inv(p-pose)*R;
   V normal=(ax*r.x+ay*r.y+az*r.z).unit();
   V out=refract(d,-normal,1.f/.658f);
   float z=out.dot(N);
   if(z>-.11f)continue;
   float travel=(O-p).dot(N)/z;
   if(travel<-.89f||travel>42.f)continue;
   V at=p+out*travel-O;
   float x=centre+res*at.dot(U),y=centre+res*at.dot(W);
   if(x<3||y<3||x>S-4||y>S-4)continue;
   V du=m.v[k+1].p-v.p,dv=(m.v[k+m.nx+1].p-m.v[k-m.nx-1].p)*.5f;
   float area=du.cross(dv).len();
   float watts=area*mu*expf(-.065f*len)*.74f;
   weight+=watts;
   float scale=res*res/(pi*sq(1.48f));
   for(int j=int(y)-2;j<=int(y)+3;j++)for(int i=int(x)-2;i<=int(x)+3;i++){
    float rr=sq(i-x)+sq(j-y);
    map[i+S*j]+=watts*scale*expf(-rr/sq(1.48f));
   }
  }
 }
 // Short-range occlusion immediately below the glass. The footprint
 // follows its roll. Longer rays have already gone through the shadow pass.
 inline float gapLight(V p)const{
    V q=p-source;
    if(amount<=0.f||q.dot(q)>256.f||q.dot(N)>2.f)return 0.f;
    V v(q.dot(glassX),q.dot(glassY),q.dot(glassZ));
    float r2=v.dot(v);
    float length=sqrtf(.72f*r2+.28f*(v*v).dot(v*v));
    return amount*expf(-max(0.f,length-.975f)*4.7f);
 }
 inline V glint(V p,V n,V light)const{
   V q=p-source;
   if(q.dot(q)>1024.f||q.dot(N)>-.6f)return {};
   V off=p-O;
   float x=centre+res*off.dot(U),y=centre+res*off.dot(W);
   if(x<1||y<1||x>=S-1||y>=S-1)return {};
   int i=x,j=y,k=i+j*S;
   float u=x-i,v=y-j;
   float f=mix(mix(map[k],map[k+1],u),mix(map[k+S],map[k+S+1],u),v);
   float width=ss(5.f,1.4f,abs(off.dot(N)));
   float ring=(q-light*light.dot(q)).len();
   float amber=.132f*sat(-q.dot(light)/5.f)*ss(9.3f,4.3f,ring);
   float scatter=.065f*ss(12.f,4.f,q.len());
   float fall=ss(21.5f,9.3f,off.len());
   float level=amount*width*ss(-.2f,.76f,n.dot(N))*fall;
   return level*(V(1.f,.49f,.057f)*(amber+scatter)+V(1.f,.57f,.13f)*(.913f*f/(.817f+f)));
 }
};
