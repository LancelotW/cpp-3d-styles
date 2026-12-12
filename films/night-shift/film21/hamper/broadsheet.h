#pragma once
// An eight-page programme, still folded. The positions of all four leaves
// come from the same neutral surface. The wind can get between them at
// the free corner. The spine must stay put.
namespace paper {
constexpr float width=351.f,height=width*1310.f/1500.f;
inline void lift(V& p,float x,float y,float reach,V dir,float angle){
 float d=max(0.f,x*dir.x+y*dir.y);
 if(d<=0||angle<1.e-4f)return;
 float r=reach/angle,a=d/r;
 float takeup=d-r*sinf(a);
 p.x-=takeup*dir.x;p.y-=takeup*dir.y;p.z+=r*(1.f-cosf(a));
}
}
V World::paperPoint(float u,float v,float leaf)const{
 using namespace paper;
 float x=(u-.5f)*width,y=(v-.5f)*height;
 float stiffness=expf(-.64f*leaf);
 float wave=wind*stiffness;
 float arc=1.4f*cosf(v*3.67f+.42f)+.67f*sinf(u*5.2f+v*6);
 float crease=1.1f*gauss((u-.027f)*62.f)-.45f*gauss((u-.044f)*46.f);
 float wobble=.34f*cosf(7.f*u+2.4f*v)+.22f*sinf(19.f*u-1.88f*v);
 float ripple=(.15f+.71f*wave)*sin(.052f*x-6.2f*t+v*3.f)*ss(.36f,.96f,u);
 float z=arc+crease+wobble+ripple-.47f*leaf;
 x+=leaf*(.51f+.21f*sinf(leaf*7.f))*u;y+=leaf*(.23f-.05f*leaf);
 V p(x,y,z);
 // Two oblique folds. The lower corner gives a quieter answer after the
 // quick upward flick on the seaward side.
 float breeze=stiffness*(.035f+.023f*sinf(4.1f*t-.72f));
 float flick=gauss((f-(first?44.f:19.f))/5.1f);
 float bend=(.093f+.08f*stiffness+breeze+wave*((fine?.92f:1.34f)+.27f*sinf(t*14.19f-.56f*leaf)));
 bend*=1.f-.064f*leaf;
 lift(p,x-74.f,y+104.f,112.f,V(.83f,-.558f),bend);
 lift(p,x-71.f,y-118.f,98.f,V(.62f,.785f),.084f+.14f*breeze+.22f*wave+.26f*flick*stiffness);
 // A shallow set in the fold left by the printer.
 p.z+=ss(.055f,.006f,u)*1.12f+ss(.08f,.008f,u)*.28f*sinf(.19f*y);
 if(fine){
   // The distant edge is braced just inside the basket and the front edge
   // (nearest the audience) is resting in the woven bottom.
   p.z+=1.9f*sinf(v*pi)+2.26f*sq(2*u-1)+.9f*sinf(u*4.1f+v*2.3f);
   p=p.rotx(-22.8f*deg);
   p=p.rot(.67f*deg)+V(-34.f,-70.5f,71.2f);
   // A projection of the actual wicker defines the two points on the
   // far rim and one in the base that take the weight of the programme.
   p.z+=-2.298f+1.342f*(p.x+32.97f)/175.f+3.8624f*(p.y+70.54f)/153.f;
   return p;
 }
 if(last){
   p.z+=3.72f*sq(2*u-1)+2.42f*sinf(v*pi)+1.81f*sq(2*v-1);
   p=yaw(p,19.33f*deg);
   p=p.rot(-8.95f*deg)+V(-180.2f,21.9f,67.87f);
   // The upper and lower corners of the spine rest on the wicker.
   // The exposed corner falls to the base after both towels have gone.
   p.z+=-1.183f+.34f*(p.x+179.24f)/175.f+1.268f*(p.y-21.99f)/153.f;
   return p;
 }
 p.z+=3.54f*sq(2*v-1)+1.88f*sq(2*u-1)+1.26f*sinf(.52f+v*pi);
 p.z+=.79f*gauss((u-.84f)*6)*sin(t*4.33f+6*u)*wind;
 p.z-=4.75f*4.f*u*(1.f-u);
 p=yaw(p,.79f*deg).rot(-7.7f*deg)+V(-181.1f,1.8f,125.65f);
 // A three-point seat on the lashed cane and two ridges of terry.
 p.z+=-.29f-.984f*(p.x+180.13f)/175.f+3.732f*(p.y-1.91f)/153.f;
 return p;
}
void World::paper(){
 for(int j=3;j>=0;j--){
   int n=draft?56:96;
   grid(n,n,j?SHEET:COVER,[&](float u,float v){
    V p=paperPoint(u,v,j);
    float oc=j?.975f-.092f*j:1;
    return Vertex(p,hex(j==1?0xf1cc84:0xf4dfbb),.019f,oc,V(u,v,float(j)));
   });
   for(int e=0;e<4;e++){
    grid(n,2,CUT,[&](float a,float h){
     float u=e<2?float(e):a,v=e<2?a:float(e-2);
     float gauge=j==3?.41f:j==0?.16f:.12f;
     V p=paperPoint(u,v,j)-V(0,0,gauge*h);
     V c=hex(j==1?0xdca560:0xe9c794);
     return Vertex(p,c,.02f,.88f-.17f*h,V(a,h,j));
    });
   }
 }
 // Two wire staples turned over the fold.
 for(float y:{.253f,.732f}){
   wire(19,7,[&](float a){
     float u=.012f+.0013f*sinf(a*pi);
     return paperPoint(u,y+(a-.5f)*.047f,0)+V(0,0,.33f*ss(0,.17f,a)*ss(1,.89f,a));
   },.33f,0x98765a,BRASS,.56f);
 }
}
