// The reverse of the dress-circle rail. The lamp can rake its entire
// length before encountering a glove. The buttoning and bullion are on
// the far piping, the folded red velvet is continuous behind the action.
void World::proscenium(){
 Rng random(9228);
 int first=meshes.size();
 auto rim=[](float x){return -86.8f+.054f*x+.000213f*x*x;};
 auto pleat=[](float x,float y){
   float u=x+.048f*y+1.44f*sinf(y*.041f+x*.018f)+.48f*noise(.055f*x,.03f*y);
   float bend=5.2f*cosf(.128f*u+.13f*cosf(.27f*u))+
              1.49f*cosf(.249f*u+.71f)+.89f*cosf(.399f*u-.18f);
   float tight=ss(12,78,y+75);
   return bend*(.76f+.16f*tight)+.41f*noise(.29f*u,.054f*y)+.35f*noise(.18f*u,.29f*y);
 };
 grid(679,109,VELVET,[&](float u,float v){
  float x=(u-.5f)*560.f,y=rim(x)-3.7f+232.f*v;
  float t=pleat(x,y);
  float z=-86.6f+t-.017f*y-.000231f*x*x;
  float g=.12f*noise(.193f*x,.071f*y)+.13f*noise(.052f*x,.087f*y);
  V body=mix(hex(0x620e29),hex(0x8d1531),sat(.43f+g+.041f*t));
  return Vertex({x,y,z},body,.33f);
 });
 // The rounded, slightly overstuffed pad above the rail.
 grid(623,52,VELVET,[&](float u,float v){
   float x=(u-.5f)*560.f;
   float a=-1.95f+4.13f*v,y=rim(x)-10.f;
   float d=(frac((x+31.f)/71.81f)-.5f)*71.81f;
   float r=18.26f-1.7f*gauss(d/3.71f)+.57f*noise(x*.32f,v*8.f)
          +.17f*noise(x*.56f,v*16.f);
   V p(x,y+r*sinf(a),-88.f+r*cosf(a));
   return Vertex(p,mix(hex(0x5b0b1d),hex(0x9a1832),.37f+.22f*cosf(a)),.33f);
 });
 // A raised strip of mahogany with gilded edges and brass upholstery tacks.
 grid(82,16,WOOD,[&](float u,float v){
   float x=(u-.5f)*550.f;
   float arc=(v-.5f)*pi;
   return Vertex({x,rim(x)+5.3f+7.3f*sinf(arc),-72.f+3.81f*cosf(arc)},hex(0x522412),.28f);
 });
 for(int j:{-1,1})for(int i=0;i<3;i++){
  auto path=[&](float u){
   float x=(u-.5f)*546.f;float w=1.44f*x+2*pi*i/3+.115f*cosf(.51f*x);
   return V(x,rim(x)+5.3f+j*6.2f+.76f*cosf(w),-68.5f+.76f*sinf(w));
  };
  wire(1768,5,path,.74f,i==0?0xf1c56d:i==1?0xb88038:0x8b552b,BRAID,.42f);
 }
 for(int j=-13;j<=13;j++){
   float x=j*20.43f+random(-.3f,.3f);
   V p(x,rim(x)+5.16f+random(-.43f,.43f),-68.16f);
   disc(p,3.59f,.74f,0x4e260e,BRASS,.18f,.23f,21);
   pearl(p+V(.02f,0,.63f),{2.95f,2.95f,1.96f},0xb77c37,BRASS,.57f,19,11);
 }
 for(int i=first;i<int(meshes.size());++i)meshes[i].group=0;
}
