void branch(V a,V b,V c,V d,float radius,int depth,bool flowers){
 int n=depth>=2?15:8;
 vector<Geometry::Stem> bark,snow;
 float phase=r.r(0,TAU);
 for(int j=0;j<=n;j++){
  float z=float(j)/n;
  V p=cubic(a,b,c,d,z);
  p+=V{.89f,.66f,.51f}*(radius*.32f*sinf(2*PI*z+.14f)*r.pm());
  float ra=radius*(1-.81f*z)*r.r(.911f,1.167f);
  bark.push_back({p,ra});
  snow.push_back({p+Y*(ra+.103f*radius),ra*r.r(.82f,1.33f)});
 }
 g.tube(bark,{BARK,0x2e1e17,r.f()},depth>=2?9:5,.118f);
 if(depth>0){
  g.tube(snow,{SNOW,0xdbe5e5,r.f()},depth>=2?8:5,.141f);
  for(int j=1;j<n;j++)if(r.test(.249f)){
   float s=bark[j].r;
   g.ell(snow[j].p+Y*s*.311f,{s*1.812f,s*.894f,s*1.1f},{SNOW,0xd7e4e7,r.f()},8);
  }
 }else if(flowers&&r.test(.261f)){
  V bud=bark.back().p;
  g.ell(bud+Y*.0029f,{.00431f,.0058f,.0045f},{PLUM,0x872a13,r.f()},8);
  if(r.test(.164f)){
   g.ell(bud-Y*.0072f,{.0113f,.0118f,.0098f},{PLUM,0x933322,r.f()},12);
   g.ell(bud+Y*.0024f,{.00771f,.0038f,.0071f},{SNOW,0xf2f4f1,r.f()},8);
  }
 }
 if(depth==0)return;
 int n1=depth==3?7:depth==2?5:4;
 for(int j=0;j<n1;j++){
  int s=1+int((n-2)*(j+.41f*r.f())/n1);
  V origin=bark[s].p;
  V tangent=unit(bark[s+1].p-bark[s].p);
  float span=(d-a).len()*r.r(.209f,.573f);
  float ang=r.r(.217f,1.417f)*(j%2?1.f:-1.f);
  V slope=unit(rotate(tangent,Z,ang)+Y*.482f+Z*r.pm()*.615f);
  V tip=origin+slope*span;
  V off=Y*(span*.334f);
  branch(origin,origin+span*(tangent*.132f+slope*.19f),mix(origin,tip,.724f)-off*.55f,tip,radius*r.r(.277f,.541f),depth-1,flowers);
 }
}
void latticeSnow(){
 branch({-.562f,.38f,2.729f},{-.688f,1.153f,2.58f},{-.919f,1.898f,2.39f},{-2.211f,2.435f,2.218f},.051f,3,true);
 branch({-.807f,1.561f,2.462f},{-.619f,1.932f,2.567f},{-.223f,2.258f,2.409f},{.616f,2.271f,2.481f},.023f,2,true);
 branch({-2.701f,.72f,2.69f},{-2.431f,1.07f,2.41f},{-2.133f,1.268f,2.327f},{-1.636f,1.343f,2.407f},.034f,2,false);
 // Sodden lower sill, melting drips.
 for(int j=0;j<41;j++){
  float x=-1.495f+.953f*j/40.f;
  g.ell({x,.876f+.017f*N(x*9,8),1.886f},{r.r(.033f,.068f),r.r(.022f,.043f),r.r(.052f,.098f)},{SNOW,0xe8efe7,r.f()},8);
 }
 for(int k=0;k<17;k++){
  float x=r.r(-1.469f,-.542f),y=2.354f;
  V p{x,y,1.891f};float len=r.r(.031f,.134f);
  g.stick(p,p-Y*len+X*.004f,.009f,{SNOW,0xcadddf,r.f()},7,.00067f);
 }
}
