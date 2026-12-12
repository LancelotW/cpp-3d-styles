// The small stitches are shaded from their coordinates on the sewn
// pattern, so they can survive a close lens or a half-size proof. The
// rolled edges, gathered tucks and fourchettes are in the mesh itself.
inline V eveningWear(const Fragment& f,V colour,float px){
 if(f.mat!=GLOVE)return colour;
 V q=f.rest;
 float mask=sat(f.spec);
 float under=0.f,stitches=0.f,roll=0.f,gauge=ss(1.6f,5.4f,px);
 if(q.z>12.f){
   float d=q.z-32.f;
   float l=q.x+.059f*sinf(.37f*q.x+.41f*q.y);
   float top=gauss(d/(.272f+.082f*(1.f-gauge)));
   float edge=gauss((abs(d)-.397f)/.216f);
   float beside=gauss((d-.71f)/.211f);
   float needle=cosf(4.29f*l-2.86f*d+.37f*cosf(.37f*l));
   float cross=ss(-.27f,.28f,needle);
   float close=ss(1.04f,.45f,abs(d-.49f));
   float dotted=gauss((d-.684f)/.222f);
   float detail=ss(2.62f,9.71f,px);
   float toe=ss(.08f,2.21f,l);
   under=mask*toe*(.331f*top+.154f*beside*(1.f-cross)+
            .047f*dotted+.039f*ss(.0f,1.7f,-d));
   stitches=mask*toe*(.193f*edge+.221f*dotted*cross+
                     .064f*close*detail*sq(needle));
   roll=mask*toe*(.059f*edge+.036f*beside*cross);
 }else if(q.z< -10.f){
   float side=ss(.43f,.77f,q.z+32.f);
   if(q.z+32.f<.04f){
      Saddle thumb(q.x,q.y,q.z+32.f,(f.spec-.336f)*2.f);
      under=.264f*thumb.line+.049f*thumb.hem;
      stitches=.119f*thumb.hem+.17f*thumb.backstitch;
      roll=.034f*thumb.hem;
   }else if(side>.01f){
      Pointing point(q.x,q.y,(f.spec-.336f)*2.f);
      under=(.27f*point.groove+.14f*point.twins)*side;
      stitches=(.257f*point.twins+.172f*point.cord+.211f*point.ends)*side;
      roll=(.064f*point.twins+.058f*point.ends)*side;
   }
 }
 float d=ss(.084f,.45f,colour.y);
 float sheen=.74f*sqrtf(sat(.23f*colour.x+.61f*colour.y+.16f*colour.z));
 V cord=V(1.f,.876f,.70f);
 V silk=colour*(1.f-under)+cord*stitches*sheen;
 return silk+cord*roll*sheen*(1.32f+.49f*d);
}
