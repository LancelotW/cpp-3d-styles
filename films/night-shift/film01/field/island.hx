#pragma once
#include "action.hx"
float coast(float x){
 return -29.3f+7.92f*fb(x*.026f,-31)+2.61f*fb(x*.11f,4.52f)+19.113f*ss(24,119,abs(x))-.372f*min(0.f,abs(x+288)-148)+47.41f*fb(x*.004f,2.1f)*ss(42,156,abs(x));
}
float ground(float x,float z){
 float off=abs(x),n0=fb(x*.0147f,17+z*.0112f);
 float swell=fb(x*.0691f,z*.0624f,3);
 float shore=z-coast(x);
 float apron=ss(15.819f,17.11f,off+N(x*.13f,z*.83f)*.274f);
 float packed=apron*(.164f+.177f*swell+.091f*N(1.651f*x,z*.784f))+.34f*pulse((off-17.123f+.259f*swell)*.959f)*(.848f+.387f*N(x*.2f,z*.618f));
 float hump=(.431f+1.16f*n0+.193f*swell)*ss(18,62,off);
 float country=(2.366f+2.54f*n0+1.03f*swell)*ss(28,136,off);
 country+=ss(226,577,off)*(16.89f+17.38f*n0)+ss(699,1071,z)*(18.72f+6.15f*n0+3.f*swell);
 float cliff=(1-ss(-7.136f,4.63f,shore+fb(x*.371f,z*.291f)*1.83f))*(18+8*swell+2.03f*n0);
 float lane=ss(4.4f,1.83f,abs(z-15.92f-.096f*(off-17)))*ss(84,47,off);
 lane=max(lane,ss(3.96f,2.156f,abs(z-21.72f))*ss(53,41,off));
 return (packed+hump+country)*(1.-.998f*lane)-cliff;
}
struct Island {
 Geometry&g;
 vector<Glow>townlights,edge;
 Mat roof{ROOF,0x434448},rib{IRON,0x6c7072},cream{TIMBER,0xd4cebd},black{TIMBER,0x232524},post{MAST,0x584841};
 Rnd r{3612};
 Island(Geometry&g):g(g){}
 static float mountain(float x,float z){
  float u=x+.066f*z+.000031f*z*z+50.31f*N(x*.007f,z*.0021f);
  float w=abs(u),nz=z*.000822f;
  float warp=280.f*fb(x*.00079f,z*.000673f,4);
  float u0=x-200*fb(.00052f*x+.139f,.000754f*z,3);
  float a=fb(u0*.0018f,z*.00154f,7);
  float n=fb(x*.000974f,z*.000921f,6);
  float crag=abs(fb(x*.00319f+1.184f,z*.00239f,6));
  float b=fb(x*.000369f+184,z*.000441f,5);
  float sf=ss(129,511,w-56*n+max(0.f,z-1250)*.622f);
  float height= .394f*(w-199.f)+116*n+62*a;
  float hike=(x+.427f*z)*.0074f;
  float rib=abs(fb(hike+.138f*warp*.01f,.0031f*z,5))-.21f;
  float cirque=abs(fb(hike*2.29f+.17f*n,.00614f*z,3))-.171f;
  height-=147.f*rib+57.f*cirque;
  height+=192.f*bell((w-438.f-.118f*z+warp*.339f)/235.f)*ss(-41.f,761.f,z);
  height=max(height,(z-1380.f)*.218f-196.f*bell((x+31.f)/636.f)-113*cirque);
  height=height*(.847f+.144f*b+.147f*a)+138*a+51.693f*N(x*.00267f+3.5f,z*.0034f)-119.72f*crag;
  float fiord=ss(202,601,w+max(0.f,z-1340)*.414f+57*n+130*a);
  float den=ss(128,491,z+warp*.29f)*ss(3631,2931,z);
  float scale=ss(278.1f,521.4f,w+max(0.f,z-1374)*.673f);
  float taper=1-.21f*abs(n);
  height-=166.f*ss(1.f,.21f,abs((x-268)/768.f))*ss(1309,1921,z);
  return -28.f+den*scale*max(0.f,height+22)*taper;
 }
 void masses(){
  // Long ridged island. Sample the relief more closely at the valley mouth.
  vector<float>xs,zs;
  for(float k=-3118;k<3120;k+=5.81f+.0111f*abs(k))xs.push_back(k);
  for(float k=-139;k<3945;k+=5.89f+.0063f*abs(k))zs.push_back(k);
  struct Relief{V p;float q;};int m=xs.size();
  vector<Relief> ps(m*zs.size());
  for(int j=0;j<zs.size();j++)for(int i=0;i<m;i++){
   float x=xs[i]+(r.pm())*1.97f,z=zs[j]+r.pm()*2.1f;
   ps[i+j*m]={{x,mountain(x,z),z},r.f()};
  }
  vector<Vert>last(m);
  for(int j=0;j<zs.size();j++){
   Vert u,v;
   for(int i=0;i<m;i++){
    auto q=ps[i+j*m];
    V dx=ps[min(i+1,m-1)+j*m].p-ps[max(i-1,0)+j*m].p;
    V dz=ps[i+min(j+1,int(zs.size())-1)*m].p-ps[i+max(j-1,0)*m].p;
    Vert b{q.p,unit(cross(dz,dx)),{q.q,1}};
    if(i&&j&&max(max(b.p.y,u.p.y),max(v.p.y,last[i].p.y))>-.21f){
     g.quad(u,last[i],b,v,Mat{CLIFF,0x33363d});
    }
    u=last[i];last[i]=b;v=b;
   }
  }
 }
 void apron(){
  vector<float>xs,zs;
  for(float i=0;i<=820;i+= i<10?1.73f:i<20?.176f:i<52?.783f:2.04f+i*.043f)xs.push_back(i);
  int n=xs.size();for(int j=1;j<n;j++)xs.push_back(-xs[j]);
  std::sort(xs.begin(),xs.end());
  for(float j=-128;j<1160;j+=j<-46?3.5f:j<20?.312f:j<200?1.01f:j<661?2.94f:8.f)zs.push_back(j);
  int nx=xs.size();vector<Vert>b(nx);vector<V> mesh(nx*zs.size());
  for(int j=0;j<zs.size();j++)for(int i=0;i<nx;i++){
   float x=xs[i],z=zs[j];
   x+=r.pm()*.23f*(i?xs[i]-xs[i-1]:0);z+=r.pm()*.25f*(j?zs[j]-zs[j-1]:0);
   mesh[i+nx*j]={x,ground(x,z),z};
  }
  for(int j=0;j<zs.size();j++){
   Vert old,left;
   for(int i=0;i<nx;i++){
    V p=mesh[i+j*nx];
    V dx=mesh[min(nx-1,i+1)+j*nx]-mesh[max(0,i-1)+j*nx],dz=mesh[i+min(j+1,int(zs.size())-1)*nx]-mesh[i+max(0,j-1)*nx];
    Vert cur{p,unit(cross(dz,dx)),p.xz()};
    if(i&&j&&!(p.z< -60&&p.y< -15))g.quad(old,b[i],cur,left,Mat{ASPHALT,0x332f31});
    left=cur;old=b[i];b[i]=cur;
   }
  }
 }
 void cottage(float x,float z,float w,float d,float h,float yaw,bool hut=false){
  V o={x,ground(x,z),z}; V u=orient(X,yaw),v=orient(Z,yaw);
  auto at=[&](float a,float b,float c){return o+u*a+Y*b+v*c;};
  auto bar=[&](float a,float b,float c,float i,float j,float k,Mat m){g.brick(at(a,b,c),u*(i*.5f),Y*(j*.5f),v*(k*.5f),m);};
  static const U hue[]={0x885044,0x712f26,0x426055,0xba9553,0x57433c,0x618292,0xa19083,0x9d6648,0xc4b295};
  Mat paint{TIMBER,hut?0xaf712c:hue[r.i(0,8)],r.f()},tile{ROOF,r.test(.716f)?0x39373a:0x592f2d,r.f()};
  float pitch=.257f*d;
  bar(0,h*.5f-1,0,w,h+2,d,paint);
  bar(0,-.72f,0,w+.09f,1.98f,d+.117f,Mat{CEMENT,0x676668});
  for(float side:{-1.f,1.f}){
   float end=(w*.5f+.174f)*side;V c=at(0,h+pitch,0),e=at(0,h-.124f,side*(d*.5f+.25f));
   V n=unit(cross(u,e-c))*-side;
   g.quad(c-u*abs(end),c+u*abs(end),e+u*abs(end),e-u*abs(end),tile);
   g.quad(c-u*abs(end)+n*.061f,c+u*abs(end)+n*.061f,e+u*abs(end)+n*.061f,e-u*abs(end)+n*.061f,{ROOF,0xc3c8ce,1});
   g.tri(at(side*w*.5f,h,-d*.5f),at(side*w*.5f,h,d*.5f),at(side*w*.5f,h+pitch,0),paint);
   bar(side*(w*.5f-.113f),h*.5f,-d*.5f,.134f,h,.13f,cream);
   bar(side*(w*.5f+.024f),h*.6f,.1f, .087f,h*.432f,w*.22f,cream);
   bar(side*(w*.5f+.094f),h*.6f,.1f,.041f,h*.368f,w*.193f,Mat{WIN,0xffc278,r.f()});
  }
  bar(w*.293f,h+pitch-.341f,.073f,.39f,1.97f,.41f,black);
  bar(w*.293f,h+pitch+.628f,.073f,.47f,.162f,.52f,rib);
  int count=hut?6:w<8?3:4;
  for(int j=0;j<count;j++){
   float dx=w*((j+.5f)/count-.5f),dy=h*.611f;
   float ww=hut?w/count-.226f:r.r(.77f,1.33f),wh=hut?h*.466f:r.r(.927f,1.32f);
   bar(dx,dy,-d*.5f-.037f,ww+.18f,wh+.21f,.14f,cream);
   float juice=r.r(.09f,1);
   bar(dx,dy,-d*.5f-.119f,ww,wh,.04f,{WIN,0xffc45a,juice});
   bar(dx,dy,-d*.5f-.15f,.066f,wh,.05f,cream);
   if(hut||juice>.47f)townlights.push_back({at(dx,dy,-d*.5f-.174f),V{1,.387f,.091f},.161f,.036f*juice,1});
  }
  if(hut){
   bar(-w*.296f,1.51f,-d*.5f-.259f,1.467f,2.93f,.112f,black);
   bar(-w*.296f,1.916f,-d*.5f-.331f,1.086f,1.28f,.054f,{WIN,0xcbccb7,.791f});
   bar(0,.238f,-d*.5f-1,w+.561f,.45f,2.27f,rib);
   for(int j=0;j<14;j++)bar(-w*.5f+j*w/13.f,.857f,-d*.5f-2,.067f,1.081f,.067f,rib);
   bar(0,1.378f,-d*.5f-2,w,.071f,.07f,rib);
   g.stick(at(-2,h+pitch,0),at(-2,h+pitch+6,0),.061f,rib,7);
   for(int i=0;i<6;i++)bar(-2,h+pitch+5-.27f*i,0,1+i*.16f,.04f,.04f,rib);
  }
 }
 void settlement(){
  for(int i=0;i<135;i++){
   float x=-r.r(92,381),z=63+r.r(-28,624)+(-x-131)*.165f;
   if(z<coast(x)+10||ground(x,z)<-1)continue;
   cottage(x,z,r.r(5.541f,10.1f),r.r(5.611f,9.221f),r.r(2.99f,5.936f),r.r(-.783f,.621f));
  }
  cottage(43,102,11.4f,6.23f,4.01f,.481f,true);
  cottage(52,110,7.5f,4.41f,3.01f,.538f);
  for(int i=0;i<4;i++)cottage(65+r.r(-13,16),177+i*34,20,16,6,.03f);
  for(int j=0;j<2;j++){
   V prev;
   for(int i=0;i<15;i++){
    float a=i/14.f;float x=j?74.f+a*219.f:-79-a*237,z=j?92+166*a:52+237*a;
    V o{x,ground(x,z),z};float h=7.268f+r.r(-.23f,.15f);
    g.stick(o-Y,o+Y*h,.128f,post,7,.087f);
    g.box(o+Y*(h-.28f),{2.18f,.132f,.122f},post);
    for(int k:{-1,0,1}){
     V b=Y*.056f+X*(k*.849f);g.stick(o+Y*h+b-Y*.34f,o+Y*h+b,.052f,rib,5);
     if(i){V d=o+Y*h-prev;g.curve(prev+b,prev+b+d*.366f-Y*.877f,prev+b+d*.643f-Y*.91f,o+Y*h+b,.011f,.011f,black,8,3,0);}
    }
    prev=o+Y*h;
    if(i%2==0)townlights.push_back({prev-Y*.82f,V{1,.384f,.063f},.153f,.437f,1});
   }
  }
 }
 void edgeLights(){
  auto lamp=[&](float x,float z,V col,int mode=0){
   V o{x,.024f,z};
   g.stick(o,o+Y*.254f,.049f,post,6);
   g.stick(o+Y*.22f,o+Y*.266f,.118f,rib,6);
   g.ell(o+Y*.312f,{.084f,.078f,.084f},Mat{GLASS,0x6d7573},6);
   edge.push_back({o+Y*.327f,col,.089f,1.047f,mode});
  };
  for(int i=0;i<29;i++)for(int side:{-1,1})lamp(12.64f*side,5.1f+26.8f*i,tungsten);
  for(int i=-5;i<=5;i++)lamp(i*2.247f,-1.5f,green);
  for(int i=0;i<5;i++)for(float side:{-1.f,1.f})lamp((13.17f+i*2.41f)*side,-1.54f,green);
  for(float s:{-1.f,1.f})for(int k=0;k<8;k++){
   V p{s*(19.16f+r.pm()*.116f),0,1.54f+34.f*k};
   g.stick(p,p+Y*1.144f,.031f,cream,4);
   g.stick(p+Y*.91f,p+Y*1.145f,.034f,{TIMBER,0xb53524},4);
  }
  V o={25.18f,.13f,41};
  g.stick(o-Y,o+Y*6.16f,.071f,rib,9,.041f);
  g.stick(o+Y*6.16f,o+Y*6.46f,.03f,cream,9);
 }
 #include "breakers.hx"
 void sock(float sec){
  V o={25.18f,6.05f,41};float drift=.161f*sinf(sec*1.36f)+.173f;
  vector<Vert>last(15);
  for(int i=0;i<=40;i++){
   float t=i/40.f;float w=2.99f*t;
   float a=sinf(5*t-sec*5.016f)+.321f*sinf(8*t-sec*7.133f);
   V p=o+V{t*(.106f*a+drift),-.311f*t*t+.111f*t*a,-w-.378f};
   Vert left,old;
   for(int j=0;j<=14;j++){
    float z=j*TAU/14;V nm={cosf(z),sinf(z),.111f};Vert cur{p+nm*((.276f-.182f*t)*(1+.037f*sin(3*z+5*t))),nm,{}};
    if(i&&j)g.quad(old,last[j],cur,left,{SOCK,(i/8)%2?0xc9c9ba:0xb43816});old=last[j];last[j]=cur;left=cur;
   }
  }
 }
};
