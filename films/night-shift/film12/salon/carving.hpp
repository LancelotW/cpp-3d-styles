#pragma once
// One corner and the adjoining half-rails of a carved and water-gilt frame.
// Coordinates of relief are measured on the backboard. The corner, side
// reserve and central shell are sculpted independently of the mouldings.
template<int S=2,int xmin=-292,int ymin=-292,int xmax=1000,int ymax=750>
struct Carving {
 static constexpr int margin=292;
 static constexpr int W=(xmax-xmin)*S+5,H=(ymax-ymin)*S+5;
 static constexpr bool macro=S>2;
 struct Point {float z=-130.f; int16_t i=0,j=0; uint8_t occ=255,cut=0,wear=0,res=0;};
 vector<Point> tile;
 int edge=0;
 static constexpr float Void=-130.f;
 V rail(V a)const{return edge==0?V(a.x,-a.y,a.z):edge==1?V(-a.y,a.x,a.z):a;}
 static float profile(float d){
   struct Knot{float d,z;};
   static const Knot knots[]={{-.32f,8},{1,14},{3,17},{6,18},{8,16},{9,13},{12,14},{13,15.5},{15,17},{24,20},{25,23},{27,24},{30,20},{32,19},{33,22},{36,23},{39,20},{41,17},{45,16},{49,18},{54,21},{59,27},{63,35},{66,42},{68,46},{69,48},{71,52},{73,51},{74,46},{77,46},{81,48},{82,44},{84,40},{91,37},{101,38},{109,43},{115,49},{122,60},{123,64},{124,66},{126,68},{128,67},{130,62},{132,63},{135,65},{137,62},{141,57},{147,54},{157,57},{163,61},{165,65},{167,68},{171,70},{173,72},{176,74},{180,73},{183,67},{184,61},{186,62},{188,67},{190,68},{193,66},{195,62},{196,55},{197,51},{198,47},{200,44},{201,41},{202,26},{203,19},{204,5},{205,-44},{205.2f,-100}};
   for(int i=1;i<int(sizeof(knots)/sizeof(knots[0]));i++)if(d<knots[i].d){
     auto a=knots[i-1],b=knots[i];return mix(a.z,b.z,(d-a.d)/(b.d-a.d));}
   return Void;
 }
 static V ij(V p){return {S*(p.x-xmin)+2.f,S*(p.y-ymin)+2.f,p.z};}
 int at(int i,int j)const{return i+j*W;}
 void surface(int i,int j,float z,int type){
   Point &t=tile[at(i,j)];
   if(z>=t.z){t.z=z;t.cut=type;}
 }
 void seed(V c,float ru,float rv,float h,float angle=0,int type=2){
  V a=ij(rail(c));V b=rail(V(cosf(angle),sinf(angle)));V n=V(-b.y,b.x);
  int r=int(ceilf(max(ru,rv)*S))+1;
  int i0=max(0,int(a.x)-r),i1=min(W-1,int(a.x)+r),j0=max(0,int(a.y)-r),j1=min(H-1,int(a.y)+r);
  for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
    V q(i-a.x,j-a.y);
    float d=1.f-sq(q.dot(b)/(S*ru))-sq(q.dot(n)/(S*rv));
    if(d>0){float z=a.z+h*sqrtf(d);surface(i,j,z,type);}
  }
 }
 void tri(V a,V b,V c,int type){
  V u=b-a,v=c-a;
  float det=u.x*v.y-u.y*v.x;
  if(abs(det)<.0001f)return;
  float ax=v.y/det,ay=-v.x/det,bx=-u.y/det,by=u.x/det;
  int i0=max(0,int(floorf(min(a.x,min(b.x,c.x))))),i1=min(W-1,int(ceilf(max(a.x,max(b.x,c.x)))));
  int j0=max(0,int(floorf(min(a.y,min(b.y,c.y))))),j1=min(H-1,int(ceilf(max(a.y,max(b.y,c.y)))));
  for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
   float s=ax*(i-a.x)+ay*(j-a.y),t=bx*(i-a.x)+by*(j-a.y);
   if(s>=-.0002f&&t>=-.0002f&&s+t<=1.0002f)surface(i,j,a.z+u.z*s+v.z*t,type);
  }
 }
 // A frond has a raised midrib and two running flutes on either side.
 void carve(V a,V b,V c,V d,float width,float rise,int type=1,float taper=.12f){
  int n=clamp(int(((b-a).len()+(c-b).len()+(d-c).len())/(macro?1.15f:2.6f)),5,macro?256:96);
  int stride=type==1?(macro?62:26):(macro?26:10);
  V ring[2][64];
  for(int j=0;j<=n;j++){
    float t=j/float(n);
    V p=lerp4(a,b,c,d,t);
    V tangent=((b-a)*sq(1.f-t)+(c-b)*(2.f*t*(1-t))+(d-c)*sq(t)).xy().unit();
    V u(-tangent.y,tangent.x);
    float q=type==1?max(.013f,powf(max(.0f,sinf(pi*t)),.64f)*(.75f+.46f*t)+taper*(1-t)):mix(1.f,taper,t);
    for(int i=0;i<=stride;i++){
      float v=i*2.f/stride-1.f,w=max(0.f,1.f-v*v);
      float rib=sqrtf(w);
      if(type==1)rib=.55f*rib+.28f*gauss(v*8.f)+.32f*rib*sq(cosf(pi*(v*2.25f+.118f*sinf(pi*t))));
      V point=p+u*(v*q*width)+V(0,0,rise*sq(.33f+.67f*q)*rib);
      ring[j%2][i]=ij(rail(point));
      if(i&&j){
        V a=ring[(j-1)%2][i-1],b=ring[(j-1)%2][i],c=ring[j%2][i-1],d=ring[j%2][i];
        tri(a,b,c,type);tri(b,d,c,type);
      }
    }
  }
 }
 void leaf(V a,V b,V c,V d,float w,float h){carve(a,b,c,d,w,h);}
 void wire(V a,V b,V c,V d,float w,float taper=.86f){carve(a,b,c,d,w,.87f*w,3,taper);}
 void rosette(V q,float size,int count,float angle=0){
    seed(q,size*.87f,size*.87f,.42f*size);
    for(int i=0;i<count;i++){
     float a=i*2*pi/count+angle;V axis(cosf(a),sinf(a),0);
     V side(-axis.y,axis.x,0);
     leaf(q+V(0,0,.44f*size),q+axis*size*.36f+side*(size*.37f)+V(0,0,.56f*size),
       q+axis*size*.93f+side*(size*.24f)+V(0,0,.23f*size),q+axis*size*1.1f,size*(2.8f/count),size*.34f);
    }
    seed(q+V(0,0,size*.49f),size*.38f,size*.38f,size*.4f);
    for(int k=0;k<count;k++){
     float a=2*pi*k/count+angle;
     seed(q+V(cosf(a)*.3f,sinf(a)*.3f,.67f)*size,size*.095f,size*.095f,size*.1f);
    }
 }
 void acanthus(float x,float span,float lift){
   auto Q=[&](float u,float y,float z){return V(x+span*u,y,z+lift);};
   wire(Q(0,149,64),Q(.25f,198,76),Q(.72f,100,67),Q(1,149,64),7,1.f);
   wire(Q(.36f,158,66),Q(.74f,149,76),Q(.78f,196,91),Q(.58f,183,79),5.6f);
   wire(Q(.58f,183,79),Q(.51f,175,76),Q(.564f,165,77),Q(.605f,172,78),4.24f,.33f);
   seed(Q(.608f,172,78),4.6f,4.6f,5);
   for(int k=0;k<5;k++){
     float u=k*.104f;
     leaf(Q(u,149+12*sinf(2*pi*u),69),Q(u+.067f,135.f+12*sinf(2*pi*u),73),
      Q(.26f+u,118.f-3*k,77),Q(.19f+u,135.f-5*k,76),9.f+.94f*k,9.3f);
   }
   for(int k=0;k<4;k++){
     float u=.95f-.106f*k;
     leaf(Q(u,141-5*sinf(pi*u),68),Q(u-.03f,163,79),
       Q(u+.014f,171+5*k,77),Q(u-.1f,171+6*k,76),9.1f+k,9.9f);
   }
   leaf(Q(.06f,156,75),Q(.17f,167,65),Q(.36f,190,78),Q(.4f,181,83),10,9);
   rosette(Q(.306f,164,76),14.3f,8,.49f);
   wire(Q(.13f,134,65),Q(.2f,104,60),Q(.40f,116,55),Q(.4f,102,49),3.f,.31f);
 }
 void repeat(float length){
   int n=roundf((length+18.f)/13.2f);
   for(int k=0;k<=n;k++){
     float x=k*(length+18.f)/n-18;
     seed({x,18.4f,19.3f},5.65f,5.52f,5.1f);
     seed({x+6.65f,18.4f,19.2f},.96f,4.1f,3.1f);
   }
   for(float x=-59;x<length+10;x+=22.f){
     leaf({x,36,22},{x+8,39,24},{x+21,50,28},{x+26,63,35},6.3f,4.4f);
     leaf({x+14,36,21},{x+14,48,29},{x+20,55,30},{x+15,59,31},4.7f,4.1f);
     seed({x+9.4f,55.f,29.8f},2.42f,4.3f,2.2f,-.33f);
   }
   for(float x=-65;x<length+10;x+=11.9f){
     seed({x,71.1f,48.9f},3.8f,4.44f,5.4f,-.33f);
     seed({x+5.8f,71.1f,49.3f},1.1f,3.8f,4.f,-.33f);
   }
   for(float x=-111;x<length+30;x+=38.f){
      seed({x,98.9f,44.f},11.4f,15.66f,10.1f);
      leaf({x,115,53},{x-17,121,53},{x-23,91,39},{x-1,83,45},5.7f,4.3f);
      leaf({x,115,53},{x+17,121,53},{x+23,91,39},{x+1,83,45},5.7f,4.3f);
      wire({x+19,121,57},{x+18,114,55},{x+19,98,42},{x+19,80,45},3.31f,.33f);
   }
   for(float x=-190;x<length+20;x+=23.55f){
     seed({x,178,70.2f},10.22f,7.53f,7.96f,.38f);
     seed({x+11.5f,174.1f,74},3.3f,7.5f,3.5f,-.44f);
   }
   for(float x=-202;x<length+10;x+=6.8f){
     seed({x,193.24f,63.f},2.8f,3.7f,3.6f,-.41f);
   }
   for(int k=0;k<5;k++){
    float span=length/5.f;
    acanthus(k*span,span,0);
   }
 }
 void shell(float x){
   // A scallop shell in the central heraldic reserve.
   auto P=[&](float u,float v,float z){return V(x+u,v,z);};
   wire(P(0,59,48),P(-55,48,55),P(-136,79,53),P(-135,129,67),9,.81f);
   wire(P(-135,129,67),P(-132,168,88),P(-70,155,94),P(-105,113,80),7.6f,.44f);
   seed(P(-104,114,83),7,9,7);
   leaf(P(-203,139,66),P(-160,135,89),P(-125,94,81),P(-119,68,67),19,12);
   leaf(P(-199,163,78),P(-158,182,89),P(-153,120,88),P(-172,99,62),15,12);
   leaf(P(-181,162,81),P(-161,180,93),P(-135,197,94),P(-133,176,82),21,12);
   seed(P(-3,154,79),90,68,23);
   for(int i=0;i<7;i++){
    float a=i*14.8f*deg;
    V q(-sinf(a),cosf(a),0);
    V p=P(-3,134,104)+q*(97.f-5.26f*i);
    leaf(P(0,124,94),P(0,142,93)+q*39.f,p-q*12.f,p,12+i*.65f,19);
    seed(p,11.6f,11.5f,9.1f,a);
    seed(p+V(0,0,6.63f),5.2f,5.33f,5.3f,a);
   }
   rosette(P(0,114,90),27,13,.32f);
   for(int i=0;i<4;i++){
     leaf(P(-76+8*i,140,81),P(-120-10*i,156,93),P(-90-14*i,232-5*i,95),P(-50-22*i,246-8*i,87),11+i*.76f,14);
   }
   wire(P(-37,223,93),P(-95,272,103),P(-148,211,91),P(-141,204,89),6,.48f);
 }
 void corner(){
  edge=2;
  auto Q=[](float a,float b,float z){return V(-a,-b,z);};
  wire(Q(37,113,65),Q(131,82,76),Q(99,54,70),Q(66,65,67),10.f,.38f);
  wire(Q(77,162,78),Q(141,110,99),Q(143,3,92),Q(96,10,78),9.6f,.46f);
  for(int flip=0;flip<2;flip++){
   auto P=[&](float a,float b,float z){return flip?Q(a,b,z):Q(b,a,z);};
   wire(P(1,124,60),P(-40,103,69),P(-16,42,56),P(35,65,65),6,.55f);
   for(int i=0;i<6;i++){
    float u=i/5.f;
    leaf(P(120,162,94),P(114.f-49*i,131.f,86),P(69-40*i,55.f+21*i,59+6*i),
          P(48-42*i,38+24*i,46+10*i),14+3*u,14);
   }
   for(int i=0;i<6;i++){
     leaf(P(101-14*i,167,88),P(71-17*i,153,93),P(108-27*i,222,88),P(68-31*i,236-5*i,87),14,13);
   }
   wire(P(137,177,93),P(87,257,85),P(-13,213,93),P(-64,187,82),6,.35f);
   wire(P(36,111,70),P(36,27,50),P(121,21,54),P(86,57,65),7,.55f);
   rosette(P(90,109,85),18,10,.4f);
   leaf(P(37,45,41),P(62,56,59),P(67,10,73),P(34,12,32),12,9);
   for(int i=1;i<8;i++){
     float a=i*9.f*deg;
     leaf(Q(139,139,84),P(174,142,89),P(140+80*cosf(a),135+78*sinf(a),87),
       P(147+90*cosf(a),121+97*sinf(a),88),18,14);
   }
  }
  rosette(Q(153,153,99),52,12,.87f);
  leaf(Q(129,129,106),Q(106,106,94),Q(77,64,65),Q(26,26,36),26,17);
  leaf(Q(183,183,91),Q(204,195,94),Q(204,233,92),Q(231,237,98),22.6f,13.f);
 }
 void build(){
  if(!tile.empty())return;
  tile.resize(W*H);
  float strip[293*S+1];
  for(int i=0;i<=293*S;i++)strip[i]=profile(float(i)/S);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
    int di=max(-xmin*S+2-i,-ymin*S+2-j);
    if(di>=0&&di<205*S)tile[at(i,j)].z=strip[di];
  }
  edge=0;repeat(1000);shell(1000);
  if constexpr(!macro){
   edge=1;repeat(750);shell(750);
   corner();
  }
  for(int j=1;j<H-1;j++)for(int i=1;i<W-1;i++){
    auto& a=tile[at(i,j)];
    if(a.z<Void+1)continue;
    int k=at(i,j);
    V n=V(tile[k-1].z-tile[k+1].z,tile[k-W].z-tile[k+W].z,2.f/S).unit();
    a.i=short(n.x*32764);a.j=short(n.y*32764);
    float oc=0;
    for(int step:{1,-1,W,-W,W+1,-W-1,W-1,1-W}){
      float peak=0;
      for(int d:{4,11,32,71}){
       int l=k+step*d*(S/2);if(l<0||l>=W*H)continue;
       peak=max(peak,ss(0.f,.8f,(tile[l].z-a.z)/(d*.765f)));
      }
      oc+=peak;
    }
    float x=2.f+2.f*(xmin+margin)+(i-2)*(2.f/S);
    float y=2.f+2.f*(ymin+margin)+(j-2)*(2.f/S);
    float age=fb(x*.061f,y*.059f)+noise(x*.38f,y*.32f)*.17f;
    a.occ=uint8_t(clamp(255.f*expf(-.223f*oc),0.f,255.f));
    a.wear=uint8_t(clamp((age+.5f)*255,0.f,255.f));
  }
 }
 int closest(float x,float y)const{
   float i=min(x,2000.f-x),j=min(y,1500.f-y);
   if(i<xmin||j<ymin||i>xmax||j>ymax||min(i,j)>3.f)return -1;
   return int(2.5f+S*(i-xmin))+W*int(2.5f+S*(j-ymin));
 }
 float height(float x,float y)const{
   int k=closest(x,y);return k<0?Void:tile[k].z;
 }
 // Continuous relief through the lower rail and flutes when the
 // objective is close enough to resolve individual tool marks.
 float continuous(float x,float y)const{
  float u=2.f+S*(min(x,2000.f-x)-xmin);
  float v=2.f+S*(min(y,1500.f-y)-ymin);
  if(u<0||v<0||u>=W-1||v>=H-1)return Void;
  int i=int(u),j=int(v),k=i+j*W;u-=i;v-=j;
  return mix(mix(tile[k].z,tile[k+1].z,u),mix(tile[k+W].z,tile[k+W+1].z,u),v);
 }
 float nearHit(V q,V slope)const{
   float last=159.f;
   for(int j=0;j<44;j++){
    float z=last-4.12f;
    float v0=continuous(q.x+slope.x*z,q.y+slope.y*z);
    if(v0>=z){
      float lo=z,hi=last;
      for(int i=0;i<7;i++){
       float v=.5f*(lo+hi);
       if(continuous(q.x+slope.x*v,q.y+slope.y*v)>=v)lo=v;else hi=v;
      }
      return lo;
    }
    last=z;
   }
   return Void;
 }
 float hit(V q,V slope)const{
   // Intersect from the viewing side. Near grazing angles, a recess can
   // briefly disappear behind a leaf, the same as in carved timber.
   float last=164.f,z=last;
   for(int n=0;n<24;n++){
    if(height(q.x+slope.x*z,q.y+slope.y*z)>=z){
     float lo=z,hi=last;
     for(int i=0;i<5;i++){
       float v=.5f*(lo+hi);
       if(height(q.x+slope.x*v,q.y+slope.y*v)>=v)lo=v;else hi=v;
     }
     return lo;
    }
    last=z;z-=8.25f;
   }
   return Void;
 }
 struct G {V n;float oc,patina;};
 G norm(V a)const{
  float u=2.f+S*(min(a.x,2000.f-a.x)-xmin);
  float v=2.f+S*(min(a.y,1500.f-a.y)-ymin);
  u=clamp(u,1.f,W-2.01f);v=clamp(v,1.f,H-2.01f);
  int i=int(u),j=int(v);u-=i;v-=j;
  V n;float oc=0,patina=0;
  for(int dj=0;dj<2;dj++)for(int di=0;di<2;di++){
    auto &p=tile[at(i+di,j+dj)];
    float w=(di?u:1.f-u)*(dj?v:1.f-v);
    float x=p.i*(1.f/32764.f),y=p.j*(1.f/32764.f);
    n+=V(x,y,sqrtf(max(.001f,1.f-x*x-y*y)))*w;
    oc+=p.occ*w;patina+=p.wear*w;
  }
  if(a.x>1000)n.x=-n.x;
  if(a.y>750)n.y=-n.y;
  return G{n.unit(),oc/255.f,patina/255.f};
 }
};


// A second impression of the little section visible in the macro.
// Recut it with the same tools at 125 micron intervals. The PSF now
// sees the actual roundness of each terminal and the gilt wire behind.
struct Gilt:Carving<>{
 static constexpr int X0=443,Y0=-234,X1=867,Y1=-66;
 Carving<8,X0,Y0,X1,Y1> inset;
 // Bound the relief on overlapping 4 mm cells. Up to twelve test
 // points of one oblique ray fit in these windows. Skip the empty part
 // of its path and keep every one of the small steps at the surface.
 static constexpr int cell=32,A=(decltype(inset)::W+cell-1)/cell,
                            B=(decltype(inset)::H+cell-1)/cell;
 vector<float> cap;
 void limits(){
   if(!cap.empty())return;
   cap.assign(A*B,Void);
   const int w=decltype(inset)::W,h=decltype(inset)::H;
   for(int y=0;y<h;y++){
      int line=y/cell*A;
      for(int x=0;x<w;x+=cell){
        float v=Void;
        for(int j=x;j<min(x+cell,w);j++)v=max(v,inset.tile[y*w+j].z);
        auto& a=cap[line+x/cell];a=max(a,v+.001f);
      }
   }
   auto simple=cap;
   for(int j=1;j<B-1;j++)for(int i=1;i<A-1;i++){
      float& top=cap[i+j*A];
      for(int y=j-1;y<=j+1;y++)for(int x=i-1;x<=i+1;x++)top=max(top,simple[x+y*A]);
   }
 }
 bool fine=false;
 void prepare(bool high){
    fine=high;
    build();
    if(high){inset.build();limits();}
 }
 static bool inside(float x,float y,float spare=.43f){
    return x>2000-X1+spare&&x<2000-X0-spare&&y>1500-Y1+spare&&y<1500-Y0-spare;
 }
 float continuous(float x,float y)const{
    if(fine&&inside(x,y))return inset.continuous(x,y);
    return Carving<>::continuous(x,y);
 }
 G norm(V p)const{
    if(fine&&inside(p.x,p.y,2.f)){
      auto m=inset.norm(p);
      float w=min({p.x-(2000-X1),2000-X0-p.x,p.y-(1500-Y1),1500-Y0-p.y});
      if(w>=17.f)return {m.n,m.oc,m.patina};
      auto b=Carving<>::norm(p);
      float a=ss(2,17,w);
      return {mix(b.n,m.n,a).unit(),mix(b.oc,m.oc,a),mix(b.patina,m.patina,a)};
    }
    return Carving<>::norm(p);
 }
 float nearHit(V q,V slope)const{
   if(q.y>1698.f){
     float minY=q.y+min(-24.f*slope.y,159.f*slope.y);
     if(minY>1765.f|| (minY>1705.85f&&q.x+min(-24.f*slope.x,159.f*slope.x)>1221.f
           &&q.x+max(-24.f*slope.x,159.f*slope.x)<1728.f))return Void;
   }
   if(!fine||!inside(q.x+slope.x*78.f,q.y+slope.y*78.f))return Carving<>::nearHit(q,slope);
   float last=113.f;
   float delta=max(abs(slope.x),abs(slope.y));
   float step=clamp(.339f/max(.01f,delta),.593f,1.919f);
   // A closer pass is essential grazing the sharply cut edges. A
   // sloping ray can slip beneath a thin overhanging leaf at a coarse step.
   bool tight=delta*step<.54f;
   int hop=0;
   for(int j=0;j<179;j++){
      if(tight&&hop==0){
        float mid=last-6.5f*step;
        float x=q.x+slope.x*mid,y=q.y+slope.y*mid;
        if(inside(x,y,5.f)){
          int i=int((2000-X0+.25f-x)*.25f);
          int k=int((1500-Y0+.25f-y)*.25f);
          if(last-12.f*step>cap[k*A+i]){
            if(last-12.f*step< -4.f)break;
            for(int l=0;l<12;l++)last-=step;
            j+=11;
            continue;
          }
        }
        hop=12;
      }
      --hop;
      float z=last-step;
      if(z<-4.f)break;
      if(continuous(q.x+slope.x*z,q.y+slope.y*z)>=z){
        float lo=z,hi=last;
        for(int i=0;i<6;i++){
           float v=.5f*(lo+hi);
           if(continuous(q.x+slope.x*v,q.y+slope.y*v)>=v)lo=v;else hi=v;
        }
        return .5f*(lo+hi);
      }
      last=z;
   }
   return Void;
 }
};
