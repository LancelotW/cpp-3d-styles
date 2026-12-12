// A pressure constraint on the final few millimetres of wrapper. The
// cut corners of each pleat ride up the two fingertip caps even when
// the hand is rolling end over end. A free flap can leave its nip.
inline void foldAgainst(Surface&m, const Glove&g, const Rail*finger){
  if(m.mat!=FOIL||g.black||g.cup>.11f||g.point>.11f)return;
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
    if(local<8.14f)continue;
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
      v.p+=radial*(weight*shift/max(.035f,d));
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
