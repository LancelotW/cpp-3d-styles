// The front rail of the box. The velvet was tacked by hand, worn along
// its crown, and dressed with three opposed lays of bullion cord.
void World::theatre(){
 Rng rand(19208);
 // Lamps a long way below the performer.
 grid(1,1,FLOOR,[&](float u,float v){return Vertex({(u-.5f)*2516.f,(v-.5f)*1500.f,-680.f},hex(0x1f0a14));});
 for(int row=0;row<4;row++)for(int j=-8;j<9;j++){
   float x=108.41f*j+26.1f*row+rand(-11,11);
   float y=-231.f+row*28.71f-.043f*x-.00021f*x*x;
   if(rand()>.66f)continue;
   V p(x,y,-501.f-40.f*row);
   float r=rand(4.6f,13.f);
   houseLights.push_back({p,hex(row%3==0?0xffbe5a:0xffe7af)*rand(1.61f,4.81f),r});
 }
 int rail=meshes.size();
 float y0=-54.f,z0=-95.2f;
 auto ridge=[&](float x){return .85f*noise(x*.03f,.68f)+.31f*noise(.24f*x,3.f)+.069f*noise(.91f*x,.16f);};
 auto railPoint=[&](float x,float s){
  float r=41.5f-7.8f*ss(.3f,1,s);
  float a=-1.81f+3.86f*s;
  float seam=abs(frac((x+13.6f)/77.3f)-.5f)*77.3f;
  float sh=3.4f*gauss((seam+.57f*sinf(a*7.6f))/3.46f)*gauss((s-.38f)/.39f);
  float wrinkles=ss(12.f,1.f,seam)*(.74f*cosf(3.8f*seam+9.07f*s)+.33f*noise(.91f*x,s*16.83f));
  float rad=r+ridge(x)+wrinkles-sh+1.01f*noise(.12f*x,11.f*s);
  return V(x,y0+rad*sinf(a),z0+rad*cosf(a));
 };
 auto &roll=grid(737,72,VELVET,[&](float u,float v){
   float x=(u-.5f)*814.f;float top=gauss((v-.21f)/.29f);
   return Vertex(railPoint(x,v),mix(hex(0x460a23),hex(0x88162f),.24f+.59f*top+.22f*noise(x*.057f,3.87f*v)),.31f);
 });
 // Front apron, ripple-gathered mohair.
 grid(513,56,VELVET,[&](float u,float v){
  float x=(u-.5f)*812.f;float y=y0+7.f+v*209;
  float crest=8.2f*cosf(.128f*x+.23f*noise(.021f*x,.009f*y)+.34f*sinf(v*3.07f));
  float q=(crest+.43f*abs(crest))*(.71f+.28f*ss(.12f,.51f,v))+1.8f*noise(.29f*x,3.62f*v)+.51f*noise(.47f*x,19.f*v);
  return Vertex({x,y,z0+12.f+q},mix(hex(0x360717),hex(0x821832),.47f+.41f*noise(x*.213f,v)),.34f);
 });
 // The frame recedes at an angle. Rounded brass studs with dark washers.
 block({0,-32.f,-61.24f},808.f,19.7f,10.16f,2.11f,1.45f,0x432213,WOOD,.33f);
 for(float off:{-8.23f,8.23f})
   rod({-405.f,-32.f+off,-49.61f},{405.f,-32.f+off,-49.61f},1.59f,0x9e6435,BRASS,.47f,18);
 for(int i=-20;i<=20;i++){
   float x=i*19.5f+rand(-.72f,.72f),y=-31.9f+rand(-.68f,.68f),z=-50.58f+rand(-.29f,.29f);
   disc({x,y,z},4.17f,1.17f,0x3b2316,BRASS,.34f,.26f,20);
   pearl({x,y,z+.82f},{3.7f,3.7f,2.2f},0xb47b37,BRASS,.54f,23,12);
 }
 for(int s=0;s<2;s++)for(int j=0;j<3;j++){
   auto path=[&](float u){
    float x=(u-.5f)*800.f;float a=1.59f*x+2.094f*j;
    float var=.12f*sin(.27f*x)+.19f*noise(.66f*x,.96f);
    return V(x,-46.01f-2.97f*s+1.08f*sinf(a)+var,-50.1f+1.f*cosf(a)+var);
   };
   wire(2308,5,path,1.12f,j==1?0xc3893a:0x945921,BRAID,.34f);
 }
 apply(rail,{0,4.32f,-46.71f},{-9.43f,-5.1f,6.71f});
 // A lap of heavy black faille, catching amber edges from the floor.
 grid(263,90,MOIRE,[&](float u,float v){
  float x=(u-.5f)*814.f,y=8.f+v*383.f;
  float flow=x+.26f*y+.00079f*x*y+7.6f*sinf(.021f*y+.031f*x);
  float pleat=11.5f*sinf(flow*.14f)+2.2f*sinf(.29f*flow+1.41f)+.57f*noise(.21f*x,.17f*y);
  float z=-190.71f+.179f*y+pleat+2.1f*sin(y*.13f-.247f*x);
  float neckline=33.7f+.00276f*sq(x-15.f);
  if(who){
    float level=ss(neckline-4.f,neckline+5.f,y);
    z=mix(z,-17.26f+.17f*y+pleat*.317f,level);
  }
  return Vertex(V(x,y,z),hex(0x191421),.47f);
 });
 // A falling strand of seed pearls is most visible during the question.
 if(who){
  int first=meshes.size();
  auto string=[&](float u){
   float x=(u-.5f)*321.f;
   float y=62.41f+.0047f*sq(x-17.f)+.42f*noise(x*.41f,3.f);
   float z=-8.6f+.187f*y+1.16f*cosf(.27f*x);
   return V(x,y,z);
  };
  wire(130,6,string,.73f,0xa77948,BRASS,.31f);
  V last=string(.0f);
  for(int i=0;i<1280;i++){
   float u=float(i)/1279;
   V p=string(u);
   if((p-last).len()<6.82f)continue;
   pearl(p,V(rand(3.03f,3.24f)),0xefe3c9,PEARL,.55f,21,13);last=p;
  }
  for(int k=first;k<meshes.size();++k)meshes[k].group=2;
 }
}
