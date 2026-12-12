#pragma once
void World::bench(){
 // White-painted slats on a raised ledge, turquoise water immediately
 // beyond the seaward arris. A scarlet pinstripe on the outermost slat.
 int first=meshes.size();
 block(V(0,111,-43.f),2060,686.f,32.f,12.f,3.1f,0x985c37,TEAK);
 for(int j=0;j<8;j++){
  float y=j*89.3f-188.6f;
  block(V(0,y,-14.f),2060,87.5f,13.9f,6.4f,2.46f,j%3==2?0xefdfbd:0xf6e9c9,ENAMEL);
  for(float x:{-393.f,393.f})for(float d:{-24.f,24.f}){
   V p(x,y+d,-.25f);
   disc(p,3.61f,1.18f,0x9b7c55,BRASS,.25f,.5f,20);
   block(p+V(0,0,1.09f),5.4f,.77f,.23f,.31f,.08f,0x624736,TEAK,.032f,(j*.138f+d*.68f));
  }
 }
 grid(160,4,RIBBON,[](float u,float v){
  float x=(u-.5f)*1744;
  return Vertex(V(x,-218.4f+.23f*sinf(.08f*x)+13.4f*v,-.06f),hex(0xd45339),.13f,.976f);
 });
 grid(134,3,RIBBON,[](float u,float v){
  float x=(u-.5f)*1744;
  return Vertex(V(x,-198.7f+2.2f*v,-.054f),hex(0xd45339),.12f,.976f);
 });
 apply(first,V(0,0,0),V(0,0,-5.7f));
}
void World::water(){
 // Low waves in the narrow strip of pool beyond the ledge.
 grid(draft?76:125,draft?46:72,WATER,[&](float u,float v){
  float x=(u-.5f)*1440,y=-884.f+796.f*v;
  float z=-78.f+3.1f*sinf(.074f*x+.047f*y+t*2.1f)+1.4f*sinf(.056f*x-.094f*y-t*1.7f)
               +.72f*cosf(.163f*y-.016f*x+t*1.32f);
  return Vertex(V(x,y,z),hex(0x129da5),.37f,1.f,V(x,y,z));
 });
}
void World::rigging(){
 if(fine)return;
 // Blurred real bunting, not a printed border. The row of cotton
 // triangles hangs just above the seaward end of the basket.
 float l=910.f;
 auto rope=[&](float t_){
   float u=t_*2-1;
   return V(u*l*.5f,-242.f+26.f*(1-u*u)-9.4f*u+2.6f*sinf(4.6f*t+u*3)*wind,
            234.f-27.f*(1-u*u)+3.2f*sinf(3.66f*t+u*3));
 };
 wire(90,7,rope,1.62f,0xf6e2b1,CORD,.09f);
 constexpr int flags[]={0xd44530,0xf4bd37,0xfbe8bf,0x207b99,0xce4936,0xf9e3ae,0x195283,0xedac3e,0xe26039};
 for(int j=0;j<9;j++){
   float center=(j+.5f)/9,phase=j*1.716f;
   auto sail=[&](float u,float v){
     float x=u*2-1,b=1-v;
     float delay=(center-.46f)*.34f;
     float q=t-delay;
     float bend=wind*(.75f+.24f*sinf(9.f*q-.52f*phase));
     float d=60+13.82f*sinf(phase)+44.f*sq(center*2.f-1.f);
     float w=(.039f+.004f*cosf(phase))*b+.00013f;
     V p=rope(center+x*w);
     float wrinkle=sinf(6.4f*x+phase+3.4f*q+4.f*v);
     float cant=.49f+.18f*sin(phase)-.48f*bend-.17f*sinf(5.27f*q+phase+2.2f*v);
     p+=V(12.6f+4.1f*sinf(phase)+31.2f*bend+5.2f*cosf(q*7.6f+phase+2.f*v),
          d*cosf(cant),-d*sinf(cant)+5.6f*wrinkle)*v;
     p.z+=1.26f*sinf(pi*u*3+phase)*b;
     return Vertex(p,hex(flags[j]),.017f,1.f,V(x*w*l,v*d,v));
   };
   grid(17,23,PENNANT,sail);
   for(float u:{0.f,1.f})
      wire(22,5,[&](float v){return sail(u,v).p;},.71f,flags[j],CORD,.07f);
 }
}
void World::webbing(){
 // The sun projects the shadow of a gull between the flag halyard and
 // the sea. Project its little moving sculpture independently so the long
 // penumbra does not reduce the resolution of the cane and cotton.
 if(!first||f<5.f||f>43.f)return;
 float p=(f-9.f)/29.f;
 float q=.8f+2.9f*pi*p;
 V dest=V(-572+1130*p,-93.f+92*p+33*sinf(pi*p),114.f);
 V anchor=dest+sun*708.f;
 auto fly=[&](V local){
   return anchor+local.rot(.158f+.1f*sinf(p*4.f));
 };
 for(float d:{-1.f,1.f}){
   grid(41,14,SHADOWONLY,[&](float s,float u){
      float reach=196*s;
      float arc=42*sinf(pi*s);
      float tip=ss(.53f,1.f,s);
      float x=30.f+arc-78.f*tip;
      float chord=(65.f-15*sinf(pi*s)-42.f*tip)*ss(1.06f,.897f,s);
      float height=21.f*sinf(pi*s)+s*(49.f*cosf(q-.43f*s))-.17f*chord*u;
      return Vertex(fly({x-chord*u,reach*d,height}),V(0));
   });
 }
 grid(17,8,SHADOWONLY,[&](float s,float v){
   float x=-74.f+167.f*s;
   float r=14.8f*ss(1.03f,.74f,s)+4.f*ss(.23f,0.f,s);
   return Vertex(fly({x,(v*2-1)*r,8.f*sinf(pi*s)}),V(0));
 });
}
