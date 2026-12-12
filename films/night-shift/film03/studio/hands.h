// An elderly woman's right thumb, shaped about the distal and proximal phalanges.
// Local s is distance from the tip; q is signed arclength across the dorsum.
void World::digit(int seed){
 grid(191,123,SKIN,[&](float u,float v){
  float s=.01f+71.f*powf(u,1.37f),a=2*pi*(v-.5f),q=7.94f*a;
  float lat=abs(q),bend=ss(16.f,26.f,s);
  float fine=noise(9.4f*s,9.9f*q),pore=noise(5.2f*s,6.8f*q),n1=noise(.43f*s,.39f*q);
  float stria=noise(.27f*s,q*5.09f)+.39f*noise(.31f*s,11.4f*q);
  float red=noise(s*.33f+4,q*.38f-3)+.46f*noise(.87f*s,q*.89f);
  float mottle=noise(.12f*s,.14f*q)+.37f*noise(s*.44f,q*.47f);
  float edge=.12f*noise(q*1.4f,s*.72f)+.036f*fine;
  // Curved edge, unevenly clipped white crescent, cuticle and paired nail folds.
  float nailX=(s-8.0f)+.09f*q-.33f*ss(-2.f,4.f,q)+.021f*sq(q)*ss(8.f,13.f,s);
  float nailY=q+.11f*s-.56f+.14f*sinf(.26f*s)+.068f*noise(s*.8f,1.f);
  float nw=6.1f+.22f*ss(12.f,6.f,s)-.38f*ss(5.f,.5f,s);
  float sd=sdrect(nailX,nailY,6.29f,nw,3.52f)+edge+.08f*noise(nailX*1.16f,nailY*.63f);
  float plate=ss(.18f,-.31f,sd);
  float side=ss(2.1f,4.9f,s);
  float ridge=gauss((sd-.47f)/.48f)*side;
  float ditch=gauss((sd-.067f)/.147f);
  float free=plate*ss(3.03f,2.54f,s-.041f*sq(nailY)+.061f*(pore+stria));
  float lunule=ss(.48f,-.19f,len((s-15.7f)*1.25f,q+.75f)-3.64f+edge)*plate;
  // The small loose transverse folds continue into the distal joint.
  float w=0,tension=0;
  for(int i=0;i<12;i++){
   float seam=16.3f+i*1.33f+.37f*sinf(i*2.41f)-.053f*q+.016f*q*q;
   seam+=.44f*sinf(q*.37f+i*.38f)+.17f*noise(i*.66f,q*.64f)+.085f*noise(i+q*1.38f,2.86f);
   float strength=.18f+.54f*gauss((i-3.5f)/2.7f)+.26f*gauss((i-7.f)/3.1f);
   strength*=ss(.0f,.48f,.26f+.29f*sinf(.24f*q+i)+.61f*noise(i*.67f,q*.14f));
   float dx=s-seam,width=.058f+.12f*strength;
   float groove=gauss(dx/(1.71f*width));
   w+=strength*(-.225f*groove+.148f*gauss((dx-.28f)/.33f));
   tension+=groove*strength;
  }
  float trace=noise(.91f*s+.22f*q,.33f*q)+.22f*noise(1.7f*s,.87f*q);
  float line0=s+.45f*q+.26f*sinf(q*.7f+1.1f)+.16f*noise(.69f*s,.77f*q);
  float etched=gauss((noise(line0*.63f,.24f*q)+.17f*trace)/.075f)*ss(.18f,.49f,.41f+noise(.51f*s,.6f*q));
  float nested=gauss((noise(-.45f*s+q*.47f,.19f*q)+.18f*trace)/.089f);
  float finefold=ss(-.16f,.5f,sd)*ss(4.4f,7.7f,lat)*ss(17.f,14.f,lat)*(etched+.47f*nested);
  w-=.088f*finefold;
  float micro=ss(.05f,.38f,trace)*gauss((.19f-abs(noise(2.98f*s+.85f*q,.78f*q)))/.066f);
  float whorl=sinf(2*pi*(len(s-6.2f,q-17.3f)*2.63f+.12f*noise(s*.47f,q*.5f)))*ss(8.f,14.7f,lat);
  float rough=.022f*fine+.034f*pore+.074f*trace-.048f*micro+.021f*whorl;
  float tip=powf(max(.00001f,1-sq(max(0.f,1.f-s/6.43f))),.428f);
  float flare=gauss((s-10.6f)/6.2f),bone=gauss((s-23.2f)/4.8f);
  float wid=tip*(7.92f+.41f*flare+.61f*bone+.067f*max(0.f,s-29.f));
  float depth=tip*(6.28f+.72f*gauss((s-7.56f)/4.9f)+.77f*bone+.09f*max(.0f,s-27.f));
  float y=wid*sinf(a),z=depth*cosf(a);
  float plateH=6.4f+.23f*gauss((s-8.2f)/5.9f)-.029f*sq(nailY)-.012f*sq(s-7.9f)+.048f*stria;
  z=mix(z,plateH,ss(1.25f,.25f,sd));
  float relief=rough*(1-plate)+(.23f-.14f*ss(6.f,14.f,s))*plate+.14f*ridge-.036f*ditch+w;
  y+=sinf(a)*relief;
  z+=cosf(a)*relief;
  z-=.74f*ss(9.f,1.f,s)*ss(.09f,.9f,cosf(a));
  // Thin skin with broken pigmentation and small liver spots.
  float freckles=ss(.34f,.51f,noise(1.13f*s+4,q*1.19f)+.33f*noise(2.5f*s,q*2.4f)+.072f*fine);
  float spot=gauss(len((s-17.66f)*1.28f,q-4.1f)/.76f)+.86f*gauss(len((s-25.73f),q+.83f)/1.04f);
  float soft=ss(9.4f,1.6f,s)+.58f*gauss((s-22.2f)/3.1f);
  float fineLine=ss(.21f,.41f,abs(n1)+.41f*pore)*gauss((noise(s*.44f+q*.28f,.71f*q)+.26f*trace)/.13f);
  float veins=ss(.3f,.64f,noise(s*.16f,q*.15f)+.46f*noise(s*.46f,q*.29f));
  V skin=mix(hex(0xc28b68),hex(0xb77055),sat(.48f*soft+.34f*red+.29f*mottle));
  skin=mix(skin,hex(0x744630),sat(.41f*freckles+.41f*spot+.17f*micro+.27f*fineLine));
  skin=skin*(.94f+.194f*pore+.13f*fine+.25f*mottle+.15f*n1-.63f*tension+.10f*whorl-.15f*veins-.32f*finefold);
  V keratin=mix(hex(0xb37b64),hex(0x8c5546),sat(.13f+.20f*ss(-2.2f,.3f,sd)+.25f*red+.16f*mottle));
  keratin=mix(keratin,hex(0xefd6bb),.55f*lunule);
  keratin=mix(keratin,hex(0xdecfb2),.63f*free);
  keratin*=.97f+.143f*stria+.042f*fine+.058f*trace;
  V col=mix(skin,keratin,plate)*(.995f-.102f*ditch+.048f*ridge);
  float violet=ss(.08f,.42f,noise(.19f*s+seed,.29f*q)+.28f*noise(s*1.73f,q*1.67f)+.25f*noise(s*4.42f,q*3.37f)+.1f*noise(s*19.f,q*16.f)+.72f*ss(4.7f,1.f,s)-.25f);
  float blue=sat(violet*.84f+ss(13.f,1.f,s)*.37f)*ss(20.f,5.f,s)*(1-.56f*plate);
  blue+=ditch*(.47f+.48f*noise(.81f*s,1.42f*q))+.86f*free*(.54f+.34f*noise(.51f*s,1.42f*q));
  blue+=.77f*gauss(len(s-3.4f,lat-6.2f)/2.28f);
  if(seed==1)blue*=.49f; if(seed==2)blue*=.85f;
  col=mix(col,hex(0x161a22),sat(blue));
  col*=1.f+.043f*noise(s*3.f+seed,q*3.1f);
  return Vertex(V(s,y,z),col,.064f+.032f*pore+.27f*plate+.062f*stria*plate,.997f-.028f*ditch);
 });
 moulds.emplace_back(std::move(meshes.back()));meshes.pop_back();
}

// Shaped heel and web of the right hand. The uneven rhythm of the
// extensor tendons is deliberately carried into the wrist.
void World::palm(V o,float angle,float size,float lift){
 float maxLen=86.f;
 grid(123,119,SKIN,[&](float u,float v){
  float a=(v-.5f)*2*pi,s=maxLen*u;
  float w=31.2f+4.1f*gauss((s-30)/15.f)-7.24f*ss(38,77,s);
  float d=14.3f+2.7f*gauss((s-33)/18.f)-1.8f*ss(40,72,s);
  float b=powf(max(0.f,1-sq(max(0.f,1-s/23.f))),.558f);
  float y=w*sin(a)*b;
  float xy=cos(a)*d*b;
  float h=.97f*noise(.042f*s,.12f*y)+.26f*noise(.46f*s,.38f*y)+.062f*noise(3.3f*s,2.41f*y);
  float tendon=0,creep=0;
  for(int k=0;k<4;k++){
   float q=y-(-22.f+k*14.7f)*(1.f-.0073f*s)+2.7f*sinf(s*.059f+.61f*k);
   tendon+=1.58f*gauss(q/3.2f)*gauss((s-29)/29.f);
   creep+=.98f*gauss((q+2.8f)/1.6f);
  }
  float z=xy+(h+tendon+1.23f*gauss((y-16.f)*.16f))*b*(.23f+.73f*ss(-.9f,.6f,cosf(a)));
  float age=ss(.29f,.51f,noise(.31f*s,.38f*y)+.29f*noise(.62f*s,.82f*y));
  V col=mix(hex(0xb88362),hex(0x895446),sat(.24f+.61f*age+.16f*creep+.22f*noise(.16f*s,.087f*y)));
  col*=.92f+.42f*noise(.079f*s,.091f*y)+.16f*noise(.71f*s,.71f*y)+.11f*noise(1.51f*s,2.29f*y);
  return Vertex(o+V(s,y,z+lift*s).rot(angle)*size,col,.059f,.94f);
 });
}
void World::cuff(V o,float angle,float size,float up){
 auto loc=[&](float s,float a,float outside){
  float y=sin(a),z=cos(a),q=a*28.f;
  float turn=ss(0,46,s);
  float lock=cosf(12*a+.077f*s+1.31f*noise(.046f*s,.057f*q));
  float fold=1.58f*lock+.41f*noise(.41f*s,.76f*q)+1.41f*fb(.15f*s,.15f*q);
  fold+=-.95f*gauss((s-3.81f+.37f*lock)/.71f)+1.82f*gauss((s-18.f-3.9f*sinf(7.f*a))/3.f);
  fold+=3.66f*gauss((s-37.f+.53f*q+6.7f*lock)/6.4f);
  fold+=turn*(5.21f*sinf(5*a+.079f*s)+1.9f*sinf(13*a+.08f*s));
  float hem=ss(1.f,0.f,s/6.f);
  float ry=33.f+9.51f*turn+fold+outside+hem*1.63f,rz=22.6f+15.1f*turn+fold+outside+hem*1.29f;
  float drape=4.82f*sinf(a*2.f-.79f)+1.62f*noise(.057f*q,.091f*s)+.6f*noise(.54f*q,.092f*s);
  return V(s+drape,y*ry,z*rz+up*s);
 };
 int k=meshes.size();
 grid(161,144,CLOTH,[&](float u,float v){
  float s=210.f*powf(u,1.3f),a=(v-.5f)*2*pi;
  V pos=loc(s,a,0);float dye=fb(.034f*s,a*3.5f);
  auto c=mix(hex(0x121f30),hex(0x2d4558),ss(-.36f,.41f,dye));
  c*=.88f+.21f*noise(.91f*s,23*a)+.21f*noise((.02f)*s,5.81f*a);
  return Vertex(pos,c,.032f);
 });
 grid(7,144,CLOTH,[&](float u,float v){
  auto p=loc(.1f,(v-.5f)*2*pi,0);
  p.y*=1-.38f*u;p.z*=1-.38f*u;p.x+=2.1f*(1.f-cosf(u*pi));
  return Vertex(p,hex(0x151d23),.036f,.55f);
 });
 wire(154,7,[&](float u){return loc(.03f,(u-.5f)*2*pi,-.1f);},.96f,0x2b3b45,CLOTH,.058f);
 for(int j=-12;j<11;j++){
  float a=j*.14f+.013f;
  wire(4,5,[&](float u){return loc(7.31f,a+.091f*u,.23f);},.26f,0x667276,CORD,.029f);
 }
 apply(k,o,{0,0,angle/deg});
}
// Paired thumbs pinch the near edge of the sheet; index pads support the
// reverse. As the stress comes off, each thumb slides back independently.
void World::clasp(V o,int hand,float release,float curl,float force,float lean,float twist){
 float sd=hand;
 float flex=ss(.04f,.9f,curl);
 float a=sd>0?.39f+.172f*lean+.12f*curl:pi-.64f+.10f*lean+.093f*curl;
 float k=1.127f+.027f*(sd<0);
 float offset=release*14.f;
 int start=meshes.size();
 // A thumb is in opposition to a palm here. Its distal phalanx sits on the
 // sheet. The metacarpal is in the act of folding down over the edge.
 finger(hand>0?0:1,k,[&](V p){
  float s=p.x,bend=ss(11,43,s);
  float roll=-sd*(.29f+.083f*force+(sd>0?.121f:.03f))-.09f*twist;
  float taper=1-.90f*ss(54.f,75.f,s);
  float width=p.y*(1.11f+.071f*force*gauss((s-8)/9.f)+.26f*ss(26,51,s))*taper;
  V pad=V(s,width,p.z*taper).rotx(roll);
  float knuckle=gauss((s-24.f)/7.3f);
  pad.z+=7.36f-.49f*force+.111f*s-.71f*gauss((s-10.f)/6.4f)+3.22f*knuckle;
  pad.z+=offset*(1-ss(19.f,57.f,s));
  pad.z-=12.7f*ss(36.f,73.f,s);
  pad.y+=sd*(9.13f*ss(21.f,56.f,s)+1.03f*knuckle);
  pad.x-=max(0.f,s-23.f)*.333f;
  if(s<29)pad.z=max(.11f,pad.z);
  pad.z+=3.82f*bend*curl;
  return pad.rot(a);
 });
 // The opposite side of the pinch. Notice the folded second knuckle below
 // the near edge. The last two digits curl into the palm.
 for(int j=0;j<4;j++){
  float r=.974f-.064f*j;
  V tip(sd*(1.62f+14.32f*j),-4.3f+5.92f*j,-8.03f-1.43f*j);
  finger((5-j)%3,r,[&](V p){
   float s=p.x;V q=p.rotx(sd*2.8f);
   q.z*=1.f-.54f*ss(34.f,62.f,s);
   q.z-=1.8f*gauss((s-29)/8.1f)+.019f*s+offset;
   q.y+=sd*(1.56f*ss(0,31,s)+.074f*s);
   V d=tip+q.rot(sd>0?.79f+.22f*j:pi-.92f-.14f*j);
   d.z=min(-.64f,d.z);
   d.z+=ss(32,58,s)*(13.1f+1.3f*curl);
   d.x-=sd*(16.f+3.1f*j)*ss(33,66,s);
   return d;
  });
 }
 palm({25.f*sd,28.44f,-4.79f+1.81f*flex},sd>0?.85f:pi-.84f,.936f,.217f);
 // Thenar muscle and its soft taper to the heel.
 grid(88,85,SKIN,[&](float u,float v){
  float angle=v*2*pi;
  float s=20.f+62.f*u,w=powf(max(.0f,sinf(pi*u)),.74f);
  float y=cosf(angle)*w*(12.11f+4.38f*u),z=sinf(angle)*w*(11.07f+1.8f*force);
  float aa=sd>0?.774f:pi-.868f;
  V p=V(s,y+sd*(-4.7f+5.f*u),z+4.16f+.072f*s).rot(aa);
  return Vertex(p,hex(0xb17c56)*(.87f+.34f*noise(.31f*p.x,.23f*p.y)+.28f*noise(.71f*p.x,.82f*p.y)),.049f);
 });
 cuff({58.f*sd,68.62f,8.f},sd>0?.91f:pi-.81f,1.02f,.36f);
 apply(start,o,{lean*1.3f,-sd*twist*4.1f,sd*twist*2.4f});
}
