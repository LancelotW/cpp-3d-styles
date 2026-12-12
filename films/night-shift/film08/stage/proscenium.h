template<class P,class Q>void clothMesh(int U,int W,P point,Q mat){
  struct Vertex{V p,n;};
  vector<Vertex> a(U+1),b(U+1);
  for(int j=0;j<=W;j++){
     float t=j/float(W);
     for(int i=0;i<=U;i++){
        float s=i/float(U),ds=.13f/U,dt=.13f/W;
        V r=point(s+ds,t)-point(s-ds,t),u=point(s,t+dt)-point(s,t-dt);
        b[i]={point(s,t),unit(cross(u,r))};
        if(i&&j){
           M c=mat((i-.5f)/U,(j-.5f)/W);
           smooth(a[i-1].p,a[i].p,b[i].p,a[i-1].n,a[i].n,b[i].n,c);
           smooth(a[i-1].p,b[i].p,b[i-1].p,a[i-1].n,b[i].n,b[i-1].n,c);
        }
     }
     a.swap(b);
  }
}
void drape(V p,V r,V n,float w,float h,float depth,int pleats,int seed,M velvet,float tie=0){
   auto fold=[&](float x,float y){
      float a=tau*(x*pleats+.061f*sinf(x*29+seed)+.068f*sinf(y*4.7f+seed+x*13)+.043f*y*y);
      return .79f*sinf(a)+.21f*sinf(2*a+.51f)+.173f*sinf(3.6f*x+seed);
   };
   auto point=[&](float x,float y){
      float waist=expf(-sq((y-.46f)/.235f));
      float q=fold(x,y),loosen=1+.21f*sq(1.f-y);
      float work=depth*q*loosen;
      float dr=.018f*cosf(x*24+seed)+.025f*q;
      return p+r*((x-.5f)*w*(1-.26f*abs(tie)*waist)+waist*tie*w*.29f)
        +n*work+Y*(h*y+dr*(1-y));
   };
   int N=pleats*13;
   clothMesh(N,20,point,[&](float x,float y){
       float q=fold(x,y);
       return velvet*((.81f+.21f*q)*(.88f+.094f*grain(x*12.1f,y*2))*(.73f+.37f*step(.02f,.46f,y)));});
   for(float v:{.02f,.032f})for(int i=0;i<N;i++){
      V a=point(float(i)/N,v)+n*.012f,b=point(float(i+1)/N,v)+n*.012f;
      line(a,b,v<.03f?.016f:.008f,oldGold);
   }
   if(tie!=0){
      for(int i=0;i<N;i++){
         V a=point(float(i)/N,.452f)+n*.021f,b=point(float(i+1)/N,.452f)+n*.021f;
         rod(a,b,.032f,oldGold,5,false);rod(a+Y*.062f,b+Y*.062f,.015f,leaf,5,false);
      }
      V tassel=point(.5f-tie*.47f,.46f)+n*.08f;
      curve(tassel,tassel+n*.18f-Y*.28f,tassel+n*.13f-Y*.48f,tassel-Y*.67f+n*.14f,.023f,oldGold,11,5);
      V c=tassel-Y*.67f+n*.14f;
      egg(c,{.086f,.114f,.086f},gold,X,Y,9);
      rod(c-Y*.071f,c-Y*.401f,.053f,.102f,M{180,104,33,SILK},12);
      for(int i=0;i<25;i++)line(c+rad(tau*i/25)*.042f-Y*.116f,c+rad(tau*i/25)*.107f-Y*(.394f+.037f*random(i,seed)),.006f,oldGold);
   }
}
void swag(V p,V r,V n,float width,float height,int seed,M velvet){
 auto point=[&](float x,float y){
    float wave=sinf(x*pi),k=(1-y)*(.84f+.135f*wave);
    float q=tau*(5.17f*y+.194f*sinf(x*4+seed)+.1f*cosf(8*x)+.13f*wave);
    return p+r*((x-.5f)*width)+Y*(-height*(.148f+.79f*wave)*k+.022f*sinf(q))+
      n*(.17f*wave+.031f*cosf(q*2)+.108f*cosf(q)+.03f*sin(22*x+seed));
 };
 clothMesh(46,42,point,[&](float x,float y){return velvet*(.78f+.27f*y+.098f*sinf(2.61f*seed+6.f*x));});
 int N=int(width*27);
 for(int i=0;i<N;i++){
    float x=i/float(N),a=(i+1)/float(N);V start=point(x,.006f)+n*.035f,end=point(a,.006f)+n*.035f;
    rod(start,end,.021f,gold,6,false);
    float l=.094f+.045f*random(i,seed);
    line(start+Y*.009f,start-Y*l+n*.019f,.0087f,M(188,121,47,SILK));
    if(i%4==0)egg(start-Y*l,{.013f,.017f,.013f},oldGold,X,Y,6,4);
 }
}
void column(V p,float height,float r){
 V cap=p+Y*height;
 for(int j=0;j<3;j++){
    float w=2.78f*r-.054f*j;
    cuboid(p+Y*(.088f+.106f*j),w,.124f,w,j==1?oldGold:mahogany);
    cuboid(cap-Y*(.093f+.109f*j),w+.13f,.116f,w+.12f,j==1?gold:darkOak);
 }
 rod(p+Y*.292f,cap-Y*.326f,r*1.03f,r*.91f,M(143,75,30,VARNISH),24);
 for(int i=0;i<16;i++){
    V d=rad(tau*i/16);
    rod(p+Y*.48f+d*r,cap-Y*.69f+d*(.923f*r),r*.081f,r*.059f,i%2?oldGold:gold,6,false);
    V a=cap-Y*.67f+d*r;
    tri(a-d*(.2f*r),a+Y*.34f+d*(.33f*r),a+Y*.21f+rad(tau*(i+.86f)/16)*.11f,leaf);
 }
 for(float i:{.354f,.438f,height-.678f,height-.617f,height-.41f}){
    rod(p+Y*i,p+Y*(i+.052f),r*1.22f,oldGold,19);
    rod(p+Y*(i+.042f),p+Y*(i+.068f),r*1.25f,gold,19);
 }
}
void concertLyre(V p,V r,V n,float s){
  V u=Y*s;r*=s;
  rod(p-u*.62f-r*.38f,p-u*.62f+r*.38f,.064f*s,oldGold,9);
  rod(p-u*.57f-r*.48f,p-u*.57f+r*.48f,.034f*s,leaf,9);
  for(int j:{-1,1}){
     V a=r*float(j);
     curve(p-u*.53f+a*.19f,p-u*.13f+a*.91f,p+u*.28f+a*.27f,p+u*.63f+a*.62f,.052f*s,gold,16,7);
     rodArc(p+a*.58f+u*.58f,-a*.115f,u*.115f,.08f,pi*1.66f,.018f*s,oldGold,10,5);
     flower(p+a*.59f+u*.61f+n*.052f,unit(r),Y,n,.087f*s,6);
  }
  rod(p+u*.43f-r*.57f,p+u*.43f+r*.57f,.034f*s,leaf,8);
  for(int i=-4;i<=4;i++){
    V q=p+r*(i*.076f);line(q-u*.518f,q+u*.43f,.011f*s,gold);
    boss(q+u*.43f+n*.018f,n,.018f*s,.03f*s,leaf,5);
  }
  for(float rad:{.86f,.93f})rodArc(p,r*rad,u*rad,0,tau,.017f*s,oldGold,84,5);
}
void organCase(){
  cuboid({0,3.58f,8.81f},15,7.74f,.21f,darkOak);
  // A dovetailed central case, a velvet dossal, and four diminishing reed ranks.
  drape({0,.404f,8.418f},X,-Z,5.16f,6.93f,.094f,14,3,garnet);
  for(int j:{-1,1}){
     for(float x:{2.74f,4.91f,6.37f})column({j*x,.40f,8.12f},6.3f,x<3?.197f:.139f);
     for(int rank=0;rank<2;rank++){
       int pipes=rank?8:11;
       float a=rank?5.15f:3.06f,b=rank?6.16f:4.66f;
       float w=(b-a)/pipes;
       cuboid({j*(a+b)*.5f,3.78f,8.55f},b-a+.18f,6.52f,.13f,walnut);
       for(int i=0;i<pipes;i++){
          float q=i/float(pipes-1),z=8.27f-.048f*sinf(q*pi),base=1.6f+.13f*rank;
          float h=(rank?2.73f:3.61f)+.73f*powf(abs(2*q-1),1.23f)+.65f*q;
          V p={j*(a+w*(i+.5f)),base,z};
          M silver=M(162,130,83,BRASS)*(.91f+.1f*random(i,rank));
          float r=w*.474f;
          rod(p,p+Y*.34f,r*.38f,r,silver,9);
          rod(p+Y*.33f,p+Y*h,r,silver,11);
          rod(p+Y*(h-.025f),p+Y*h,r*1.043f,gold,11);
          V q0=p+Y*.45f-Z*r;
          rect(q0,X*(r*.59f),Y*(r*.46f),ebony);
          rect(q0+Y*(r*.43f)-Z*.006f,X*(r*.57f),Y*.013f,oldGold);
       }
       cuboid({j*(a+b)*.5f,1.61f,8.21f},b-a+.23f,.12f,.54f,mahogany);
       cuboid({j*(a+b)*.5f,1.684f,8.07f},b-a+.27f,.047f,.38f,gold);
       mould({j*(a+b)*.5f,1.03f,8.106f},X,Y,-Z,b-a-.06f,.83f,1);
       ornament({j*(a+b)*.5f,1.03f,8.012f},X,Y,(b-a)*.8f,.39f);
     }
     sconce({j*2.73f,3.083f,7.923f},X,-Z,.92f,5);
     sconce({j*4.92f,3.13f,7.95f},X,-Z,1.31f,3);
     sconce({j*6.41f,2.53f,7.94f},X,-Z,.87f,3);
     curve({0,4.85f,8.035f},{j*1.1f,5.33f,8.038f},{j*2.25f,4.54f,8.033f},{j*2.74f,4.87f,8.02f},.044f,gold,31,7);
  }
  concertLyre({0,4.04f,7.997f},X,-Z,.756f);
  swag({0,6.52f,7.99f},X,-Z,5.44f,1.495f,20,wine);
  for(int j:{-1,1})swag({j*4.72f,6.68f,7.87f},X,-Z,3.83f,1.16f,92+j,garnet);
  for(int i=0;i<6;i++){
    float y=6.69f+i*.087f;cuboid({0,y,8.14f},14.4f,.097f,.79f+.04f*i,i%3==1?oldGold:mahogany);
  }
}
void floorboards(){
 Dice g(873);
 for(int i=0;i<4;i++){
    float z0=i==0?-1.46f:3.35f+1.65f*(i-1),z1=i==0?3.35f:3.35f+1.65f*i;
    float h=-.28f+i*.23f;
    box({0,h-.153f,(z0+z1)*.5f},X*7.6f,Y*.143f,Z*((z1-z0)*.5f),walnut);
    int n=int((z1-z0)*5.33f+.5f);
    float d=(z1-z0)/n;
    for(int j=0;j<n;j++){
       float z=z0+d*(j+.5f);
       float x=-7.56f;
       while(x<7.55f){
          float v=g.f(1.35f,3.49f);float end=min(7.56f,x+v);
          float gap=.00072f+g.f(0,.00096f);float m=(end+x)*.5f;
          box({m,h-.008f,z},X*((end-x)*.5f-gap),Y*.008f,Z*(d*.5f-gap),oak*g.f(.76f,1.12f));
          if(!cam.tight)for(int k:{-1,1})for(float t:{x+.043f,end-.044f})rect({t,h+.0009f,z+k*d*.31f},X*.0031f,Z*.0031f,bronze);
          x=end;
       }
    }
    cuboid({0,h-.046f,z0-.004f},15.2f,.09f,.037f,mahogany);
    if(i)for(float y:{-.043f,-.186f})cuboid({0,h+y,z0-.016f},15.19f,.012f,.018f,oldGold);
 }
 cuboid({0,-.698f,-1.523f},15.8f,.836f,.19f,walnut);
 for(float y:{-.345f,-.398f,-.93f,-.994f})cuboid({0,y,-1.648f},15.4f,.032f,.057f,oldGold);
 for(int i=-7;i<=7;i++){
    V c={float(i),-.681f,-1.677f};border(c,X,Y,-Z,.86f,.364f,.019f,mahogany);
    flower(c-Z*.017f,X,Y,-Z,.135f,7);
 }
 for(int i=-19;i<=19;i++){
     V p={i*.332f,-.297f,-1.39f};
     V up=unit(V{0,.74f,.76f});
     rod(p,p+up*.096f,.1f,.141f,bronze,10);
     rod(p+up*.094f,p+up*.11f,.127f,M{189,117,54,VARNISH},10);
     egg(p+up*.115f,{.079f,.046f,.078f},M{249,171,87,LIGHT},X,up,8);
 }
}
void walls(){
 for(int j:{-1,1}){
    V r=Z*float(j),n=-X*float(j);
    cuboid({j*7.45f,3.37f,3.55f},.28f,8.5f,10.2f,walnut);
    for(int i=0;i<4;i++){
       V p={j*7.21f,2.78f,.1f+2.18f*i};
       rect(p,r*.987f,Y*2.27f,plum);
       mould(p+n*.04f,r,Y,n,2.051f,4.83f,1);
       mould(p+n*.032f,r,Y,n,1.65f,4.45f,0);
       sconce(p+n*.076f-Y*.109f,r,n,1.13f,5);
       column(p+r*1.065f-Y*2.88f,6.37f,.105f);
       ornament(p+Y*1.657f+n*.071f,r,Y,1.37f,.64f);
    }
    drape({j*6.75f,-.28f,-.94f},X,-Z,1.98f,7.24f,.183f,7,40+j,scarlet,float(j));
    drape({j*7.53f,-.3f,-1.25f},X,-Z,1.15f,7.57f,.117f,4,138+j,garnet);
    drape({j*6.97f,-.28f,3.06f},X,-Z,1.12f,6.98f,.135f,5,593+j,wine,.84f*j);
    column({j*7.95f,-.43f,-1.52f},7.82f,.32f);
 }
 for(int i=-2;i<=2;i++)swag({i*3.22f,6.59f,-1.22f},X,-Z,3.31f,1.37f+.21f*(i%2),i+21,scarlet);
 cuboid({0,7.054f,-1.21f},16.9f,1.14f,.42f,mahogany);
 for(float y:{6.54f,6.63f,7.43f})cuboid({0,y,-1.52f},16.9f,.066f,.12f,gold);
}
