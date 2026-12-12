// A pressure constraint on the final few millimetres of wrapper. The
// cut corners of each pleat ride up the two fingertip caps even when
// the hand is rolling end over end. A free flap can leave its nip.
inline void foldAgainst(Surface&m, const Glove&g, const Rail*finger){
  if(m.mat!=FOIL||g.packet||g.cup>.11f||g.point>.11f)return;
  float weight=ss(.02f,.27f,g.force);
  if(!weight)return;
  struct Capsule {V p,d;float id,r,dr;};
  constexpr int K=7;
  Capsule limits[2][K];
  for(int j=0;j<2;j++)for(int k=0;k<K;k++){
    auto&r=finger[j];
    float s=k*.21f,t=s+.21f;
    V p=g.loc(r.at(s)),q=g.loc(r.at(t));
    float cr=j==0?.937f:.953f;
    limits[j][k]={p,q-p,1.f/(q-p).dot(q-p),r.radius(s)*cr,(r.radius(t)-r.radius(s))*cr};
  }
  bool changed=false;
  for(auto &v:m.v){
    float local=(v.rest.x-.5f)*54.f*g.side;
    if(local<4.f)continue;
    V x=g.nipLocal(v.p);
    float d2=x.x*x.x+x.z*x.z;
    float slot=ss(97.f,46.f,d2);
    if(slot>0.f){
      float a=g.nip(x.x,x.z,1),b=g.nip(x.x,x.z,0);
      float yi=clamp(x.y,-a,b);
      float dy=(yi-x.y)*slot*weight;
      v.p+=g.nipVector(V(0,dy,0));changed|=abs(dy)>.000001f;
    }
    if(slot>=1.f)continue;
    for(int j=0;j<2;j++){
      V first=v.p-limits[j][0].p;
      if(first.dot(first)>sq(34.f))continue;
      float nearest=1.e7f;
      V radial;float radius;
      for(auto &cap:limits[j]){
        V u=v.p-cap.p;
        float t=sat(u.dot(cap.d)*cap.id);
        V n=u-cap.d*t;
        float r=cap.r+t*cap.dr;
        float q=n.dot(n)-sq(r);
        if(q<nearest){radial=n;radius=r;nearest=q;}
      }
      if(nearest>=.0f)continue;
      float d=radial.len();float shift=max(0.f,radius-d);
      v.p+=radial*((1.f-slot)*weight*shift/max(.035f,d));
      changed=true;
    }
  }
  if(changed){
    m.normals(true);
    for(int j=0;j<=m.ny;j++)for(int i=0;i<=m.nx;i++){
      int k=j*(1+m.nx)+i;
      m.v[k].warp=(m.v[k+(i<m.nx)].p-m.v[k-(i>0)].p).unit();
    }
  }
}

// The paper fan can also touch the flank of a digit, several millimetres
// clear of the pinch. Section the finished glove across the pressure axis.
// The two resulting height fields move with the nip. They also cover the
// thumb gusset and deviations from the centreline model at the distal pad.
struct Nip {
 static constexpr int size=209;
 static constexpr float scale=7.71f;
 const Glove& g;
 array<float,size*size> cloth[2];
 Nip(const Glove&hand):g(hand){
   for(auto&f:cloth)f.fill(100.f);
 }
 V coords(V p)const{
   V u=g.nipLocal(p);float centre=.5f*(size-1);
   return {u.x*scale+centre,u.z*scale+centre,u.y};
 }
 void section(const Surface&m,int j){
   vector<V> q(m.v.size());
   for(size_t i=0;i<q.size();i++)q[i]=coords(m.v[i].p);
   auto paint=[&](int a,int b,int c){
    World::tri<true>(q[a],q[b],q[c],size,size,[&](int k,float z,float,float){
      cloth[j][k]=min(cloth[j][k],j?-z:z);
    });
   };
   for(int y=0;y<m.ny;y++)for(int x=0;x<m.nx;x++){
    int i=x+y*(m.nx+1),n=i+m.nx+1;
    paint(i,i+1,n);paint(i+1,n,n+1);
   }
 }
 float seat(int j,V q)const{
    int x=int(q.x),y=int(q.y);
    if(x<0||y<0||x>=size-1||y>=size-1)return 100.f;
    int k=x+y*size;float u=q.x-x,v=q.y-y;
    const auto&a=cloth[j];
    float near=min(min(a[k],a[k+1]),min(a[k+size],a[k+size+1]));
    if(near>30.f)return near;
    float b=near+.65f;
    return mix(mix(min(a[k],b),min(a[k+1],b),u),mix(min(a[k+size],b),min(a[k+size+1],b),u),v);
 }
 // At the whipcrack the slit opens into long, oblique triangles. If a
 // triangle bridges the curved thumb, distribute the correction between
 // its three vertices in the pressure direction. The UVs remain pinned.
 bool bridge(Surface&m,V axis)const{
   if(m.v.empty()||m.v.front().rest.z<.1f)return false;
   std::vector<V> p(m.v.size());
   std::vector<float> moves(m.v.size());
   for(size_t k=0;k<p.size();k++)p[k]=coords(m.v[k].p);
   bool touched=false;
   auto inspect=[&](int a,int b,int c){
    World::tri<true>(p[a],p[b],p[c],size,size,[&](int k,float z,float v,float t){
     float d=z>cloth[0][k]?cloth[0][k]-z:z<-cloth[1][k]?-cloth[1][k]-z:0.f;
     if(abs(d)<.041f||abs(d)>4.f)return;
     float u=1.f-v-t;
     float adjust=(d+copysignf(.039f,d))/(sq(u)+sq(v)+sq(t));
     auto offer=[&](int i,float amount){
       if(abs(moves[i])<abs(amount))moves[i]=amount;
     };
     offer(a,adjust*u);offer(b,adjust*v);offer(c,adjust*t);
     touched=true;
    });
   };
   for(int j=0;j<m.ny;j++)for(int i=0;i<m.nx;i++){
     int a=j*(1+m.nx)+i,b=a+m.nx+1;
     if((m.v[a].rest.x-.5f)*54.f*g.side<3.5f)continue;
     inspect(a,a+1,b);inspect(a+1,b,b+1);
   }
   if(touched)for(size_t i=0;i<m.v.size();i++)m.v[i].p+=axis*moves[i];
   return touched;
 }
 void constrain(Surface&m)const{
   bool touched=false;float weight=ss(.07f,.42f,g.force);
   V axis=g.nipVector({0,1,0});
   for(auto &v:m.v){
     if((v.rest.x-.5f)*54.f*g.side<4.f)continue;
     V q=coords(v.p);
     if(q.x<.01f||q.y<.01f||q.x>=size-1||q.y>=size-1)continue;
     float r2=(sq(q.x-.5f*(size-1))+sq(q.y-.5f*(size-1)))/sq(scale);
     float slack=.014f+.086f*ss(7.f,33.f,r2);
     float lo=-seat(1,q)+slack,hi=seat(0,q)-slack;
     if(lo>hi)continue;
     float move=clamp(q.z,lo,hi)-q.z;
     if(abs(move)<.00001f)continue;
     v.p+=axis*(move*weight);
     touched=true;
   }
   if(weight>=.99f&&bridge(m,axis)){
     touched=true;
     bridge(m,axis);
   }
   if(!touched)return;
   m.normals(true);
   for(int j=0;j<=m.ny;j++)for(int i=0;i<=m.nx;i++){
     int k=j*(1+m.nx)+i;
     m.v[k].warp=(m.v[k+(i<m.nx)].p-m.v[k-(i>0)].p).unit();
   }
 }
};
