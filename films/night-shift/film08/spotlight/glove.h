// A soft glove fitted on an articulated miniature. The stitching lives in
// textile coordinates and remains fixed to the backward curl of the pads.
// Local +X runs back from the pinch, +Y from fingertip to thumb. A mirror
// handed transform keeps contact coordinates identical in either glove.
#include "pattern.h"
#include "sleeve.h"
struct Glove {
 int side=1;
 bool black=false,pearl=false;
 V pos;
 float roll=.721654f,turn=.0f,slant=0.f; // about outstretched finger, about Y, about Z
 float raised=0,spread=0,pulse=0,force=1,fan=0,fist=0,cup=0,point=0,dip=0;
 float wrist=0,swivel=0,fifth=0,pinky=0,breath=0;
 float gap=0,hide=0,crook=0,guard=0,cradle=0;
 Pose frame;
 // The terminal pinch has its own frame. The model can roll a pleat
 // between the pads without spinning the entire forearm through that angle.
 float bodyRoll() const {
   if(black)return roll;
   return roll+(1.f-cup)*(.27f*(.72f-roll)+.044f*side-.087f*pulse*side-.036f*breath);
 }
 V vec(V p)const{p=yaw(p.rotx(bodyRoll()),turn).rot(slant);p.x*=side;return frame.dir(p);}
 V loc(V p)const{
   if(black){
    float soft=.29f+.71f*ss(3.f,38.f,p.x);
    p=yaw(p.rotx(roll),turn*soft).rot(slant*soft);p.x*=side;
    return frame.dir(p)+frame.op(pos);
   }
   // The wrist can give. No finger bone is inside that stretch.
   p.x+=6.3f*ss(66.51f,109.f,p.x);
   return vec(p)+frame.op(pos);
 }
 V handToNip(V p)const{return yaw(p.rotx(bodyRoll()),turn).rot(slant).rotx(-roll);}
 V nipToHand(V p)const{return yaw(p.rotx(roll).rot(-slant),-turn).rotx(-bodyRoll());}
 V nipVector(V p)const{p=p.rotx(roll);p.x*=side;return frame.dir(p);}
 V nipLocal(V p)const{
   V q=p-frame.op(pos);
   return {q.dot(nipVector(V(1,0,0))),q.dot(nipVector(V(0,1,0))),q.dot(nipVector(V(0,0,1)))};
 }
 float lift() const{return ss(.185f,.875f,raised);}
 float slack() const{return sat(1.f-force);}
 float pressure() const{return (1.f-cup)*ss(.23f,.93f,force);}
 float nip(float x,float z,int j) const{
   float r=roll-.72165f;
   float q=x-(j?-.19f:.15f)*r;
   float a=(j?1.23f:1.31f)+.44f*slack()-.13f*sat(pulse);
   return a+.0241f*q*q+.043f*z*z+(j?10.37f*lift():.16f*lift());
 }
 V rest(float u=0.f)const{return loc({73.f-u*24.f,-16.f+u*6.3f,-18.62f-.37f*u*u});}
};
struct Knot {V pos;float thick;};
struct Rail {
 array<Knot,6> piv;
 float n=4;
 V at(float s)const{
  int i=clamp((int)floorf(s),0,int(n)-1);
  V a=piv[i].pos,b=piv[i+1].pos;
  V prev=i>0?piv[i-1].pos:a+a-b;
  V after=i+1<int(n)?piv[i+2].pos:b+b-a;
  V v0=(b-prev).unit()*(b-a).len(),v1=(after-a).unit()*(b-a).len();
  float t=s-i;
  return a+(v0*(1-t)*(1-t)+(b-a)*t*(3.f-2.f*t)-v1*t*(1.f-t))*t;
 }
 float radius(float s)const{
  int i=clamp((int)floorf(s),0,int(n)-1);
  return mix(piv[i].thick,piv[i+1].thick,smooth(s-i));
 }
};
#include "grasp.h"
#include "contact.h"
struct LoomRow { V center,X,Y,A;float s,r,mm;};
#include "tailoring.h"
void World::pearl(V p,V radii,int tint,Kind mat,float bright,int n,int levels){
 grid(n,levels,mat,[&](float u,float v){
  float th=u*2*pi,ph=pi*(v-.5f);
  V a(cosf(th)*cosf(ph),sinf(th)*cosf(ph),sinf(ph));
  Vertex out(p+radii*a,hex(tint),bright);
  return out;
 });
}
void World::hand(const Glove& g){
 int first=meshes.size();int sd=g.side;
 float c=g.cup,p=g.point,loose=1.f-g.force;
 Kind surface=g.black?EBONY:GLOVE;
 V satin=g.black?hex(0x242233):hex(0xf4eddf);
 V seamTint=g.black?hex(0x16141e):hex(0xc1b198);
 // The hand is built from the distal pads back out to the metacarpals.
 // Each ray has a separate rest length and knuckle position. The tips are
 // eased flat against the material in the last 2 mm of a squeeze.
 Rail finger[5];
 fitGlove(g,finger);
 float aperture=g.gap+4.31f*loose;
 for(int k=staticCount;k<first;k++)if(meshes[k].mat==FOIL)foldAgainst(meshes[k],g,finger);
 // The five sewn fingers continue around a common lining. The local
 // construction also makes the thumb web flex rather than separating.
 Vol form({-14,-78,-47},{137,55,61},W<1200?1.01f:.806f);
 {
   form.cup=c;form.pointed=p;form.color=satin;form.ivory=!g.black;
   for(int j=0;j<5;j++){
    auto&r=finger[j];int count=10;
    V prev=r.at(1.71f);float rad=r.radius(1.71f)*.531f;
    for(int i=1;i<=count;i++){
     float s=1.71f+(4.f-1.71f)*float(i)/count;
     V b=r.at(s);float next=r.radius(s);
     float join=ss(2.21f,3.41f,s);
     float thick=(j==0?(g.black?1.13f:1.066f):1.f);
     next*=mix(.53f,mix(.99f,thick,join),ss(1.71f,2.39f,s));
     form.link(prev,b,rad,next,.39f+2.61f*join,j,i);
     prev=b;rad=next;
    }
   }
   V base(72.6f,-19.87f+12.f*c+3.71f*p,1.47f);
   form.pad(base,V(31.4f,33.34f,13.61f),.04f,.14f,4.66f);
   if(c>.04f)form.pad(base+V(1.84f,-21.13f,.12f-4.f*c),V(28.29f,18.89f,11.35f)*(.63f+.37f*c),-.124f,.296f,5.8f);
   form.pad(base+V(17.1f,3.8f,.93f),V(25.2f,27.44f,13.39f),.061f,.294f,4.12f);
   form.pad(base+V(-12.91f,23.6f,-2.7f-3.61f*c),V(26.7f,13.6f,13.72f+2.3f*c),.16f,-.31f,6.23f);
   form.pad(base+V(12.16f,13.6f,1.88f-3.73f*c),V(22.66f,14.9f,13.43f),.33f,.08f,4.63f);
   form.pad(base+V(25.8f,7.33f,2.48f),V(22.3f,24.83f,14.77f),.20f,.26f,5.04f);
   form.pad(base+V(35.f,10.75f,3.9f),V(20.2f,22.18f,15.31f),.17f,.31f,2.44f);
 }
 // The lining is a closed sweep. Share the tangents of both pattern
 // edges at the basting line, including on the inside of the wrist.
 auto baste=[&](Surface&m){
   for(int row=0;row<=m.ny;row++){
     Vertex &a=m.v[row*(m.nx+1)],&b=m.v[row*(m.nx+1)+m.nx];
     a.p=b.p=(a.p+b.p)*.5f;
     a.n=b.n=(a.n+b.n).unit();
   }
 };
 auto weave=[&](int j){
  int nx=g.black?(j<2?84:54):(j<2?106:62),ny=j<2?186:123;
  float seed=j*6.19f+2.1f*sd;
  auto&r=finger[j];
  vector<LoomRow> rows(ny+1);
  V prev;float ar=0;
  for(int k=0;k<=ny;k++){
   float fraction=float(k)/ny;
   float s=mix(-.538f,2.72f,fraction);
   float t=max(s,0.f);
   float r0=r.radius(t),rad=r0;
   V dir=(r.at(t+.011f)-r.at(t-.011f)).unit();
   V center=r.at(t);
   if(s<0){
    float angle=-s/.538f*(pi*.5f-.002f);
    center=center-dir*(r0*.98f*sinf(angle));rad*=cosf(angle);
   }
   if(k==0)prev=j==0?V(.06f,.03f,1):j==1?V(.02f,.18f,1):V(.031f,1,.021f);
   V bin=(prev-dir*prev.dot(dir)).unit();prev=bin;V normal=dir.cross(bin).unit();
   if(k)ar+=sqrtf(sq((center-rows[k-1].center).len())+sq(rad-rows[k-1].r));
   rows[k]={center,bin,normal,dir,s,rad,ar};
  }
  Ivory material(g,r,j,seed);
  vector<Cut> cuts(ny+1);
  if(!g.black)for(int k=0;k<=ny;k++)cuts[k]=material.straighten(rows[k]);
  if(!g.black){
    // Steam over a curved last. Work relative to the transported frame
    // to keep the sewn edge fair as it passes over a sharp knuckle.
    auto from=cuts;
    for(int k=0;k<=ny;k++){
      float x=0,y=0;
      for(int j=max(0,k-12);j<=min(ny,k+12);j++){
        float w=gauss((rows[k].mm-rows[j].mm)/2.64f);
        x+=w*rows[j].X.dot(from[j].dir);y+=w*rows[j].Y.dot(from[j].dir);
      }
      cuts[k].dir=(rows[k].X*x+rows[k].Y*y).unit();
      cuts[k].edging=rows[k].A.cross(cuts[k].dir).unit();
    }
  }
  vector<V> lining((nx+1)*(ny+1));
  vector<float> seamDistance(lining.size());
  auto &m=grid(nx,ny,surface,[&](float u,float v){
    int k=lrintf(ny*v);auto row=rows[k];
    float a=(u-.5f)*2*pi;
    if(!g.black){
      Vertex vtx=material.weave(row,cuts[k],a,row.X*cosf(a)+row.Y*sinf(a));
      // A soft union of the stall and the hand. The edge glances into
      // the palm surface before it disappears under the common lining.
      seamDistance[lrintf(u*nx)+k*(nx+1)]=vtx.rest.z;
      V q=vtx.p;
      if(row.s>1.24f){
        float depth=form.at(q);
        float ease=ss(1.24f,1.54f,row.s);
        if(depth<2.f&&depth>-3.3f){
           float fade=ss(-3.3f,-1.56f,depth);
           V normal=form.gradient(q,.849f*form.step);
           float d=max(0.f,-depth)+.125f*sq(max(.0f,2.f-abs(depth)));
           V surface=q-normal*depth;
           Vertex join=form.satin(surface,normal);
           float blend=ease*ss(1.58f,-1.02f,depth);
           q+=(normal*d+(join.p-surface)*blend)*(ease*fade);
           vtx.color=mix(vtx.color,join.color,blend);
           vtx.warp=mix(vtx.warp,join.warp,blend).unit();
           vtx.ao=mix(vtx.ao,join.ao,blend);
           lining[lrintf(u*nx)+k*(nx+1)]=g.vec(normal)*blend;
        }
      }
      vtx.p=g.loc(q);vtx.warp=g.vec(vtx.warp);
      return vtx;
    }
    float s=row.s,r=row.r,l=row.mm;
    float y=cosf(a),z=sinf(a),b=sin(2*a+seed);
    float seamPhase=a-(j==0?.52f:j==1?-.63f:1.51f)+.17f*s+.15f*sinf(.063f*l+seed)+.031f*sinf(.68f*l+seed);
    float seam=abs(sinf(seamPhase))*max(r,.81f);
    float oo=ss(-.535f,-.48f,s);
    float roll=oo*gauss(seam/.24f),twin=oo*gauss((seam-.43f)/.171f);
    float gathering=0,welt=0;
    for(int k=1;k<=3;k++){
     float bend=(s-k)*(k==1?14.1f:20.65f)+.69f*z+.49f*b+.27f*cosf(5.f*a+seed)+.59f*y;
     if(abs(bend)>12.3f)continue;
     float outside=.36f+.67f*sat(.61f-.94f*z+.21f*y);
     float wr=.71f+.41f*(.5f+.5f*cosf(a*2.2f+seed));
     float loc=bend/wr;
     float slump=.64f+.39f*cosf(1.1f*a+k*.67f+seed);
     gathering+=outside*slump*(.74f*gauss((loc+1.31f)/.97f)-.45f*gauss(loc/.51f)+.54f*gauss((loc-1.17f)/.75f)
          +(.51f+.26f*b)*gauss((loc-3.38f-1.3f*y)/.92f)-.22f*gauss((loc+2.46f)/.47f));
     welt+=gauss(loc/.34f)+.43f*gauss((loc+2.7f)/.39f);
    }
    float silk=.117f*cosf(.59f*l+2.21f*cosf(a*2+seed))*oo+.043f*noise(1.4f*l,.74f*y*r+seed);
    float bulge=.127f*gauss((s-.28f)/.29f)-.184f*gauss((s-.64f)/.35f);
    float merge=ss(1.97f,2.41f,s);
    float shape=r*ss(2.72f,2.38f,s)+oo*((.25f*roll-.162f*twin+gathering+silk+bulge)*(1.f-merge));
    V radial=(row.X*y*mix(j==0?1.039f:.992f,1.f,merge)+row.Y*z*mix(.927f,1.f,merge));
    V q=row.center+radial*shape;
    if(g.black&&j<2&&s<.77f){
     float face=j==0?1:-1;
     float height=1.73f+aperture*.81f+sq(q.x*.063f)+.031f*sq(q.z);
     float weight=(1-c)*(1-p)*ss(.73f,.06f,s)*ss(5.94f,2.73f,abs(q.y)-aperture);
     q.y=face*mix(face*q.y,max(face*q.y,height),weight);
    }
    float shade=(1-.27f*roll-.157f*twin-.097f*welt)*(1+.054f*noise(l*.77f,r*y*.48f));
    float contact=1-.28f*(1-p)*(1-c)*gauss((abs(q.y)-aperture-1.92f)/2.7f)*ss(.38f,-.08f,s)-.069f*ss(2.8f,4.f,s);
    Vertex out(g.loc(q),satin*shade,.48f+.18f*roll,contact);
    out.warp=g.vec(row.A);
    return out;
  },sd<0);
  if(!g.black)baste(m);
  for(int k=0;k<=ny;k++)for(int i=0;i<=nx;i++){
   auto&v=m.v[i+(nx+1)*k];auto&row=rows[k];float angle=(float(i)/nx-.5f)*2*pi;
   v.rest={row.mm,angle*7.1f+seed,seamDistance[i+k*(nx+1)]};
   V blended=lining[i+k*(1+nx)];
   if(blended.dot(blended)>.00001f){
     if(blended.dot(v.n)<0.f)blended=-blended;
     v.n=(v.n*(1.f-blended.len())+blended).unit();
   }
  }
 };
 for(int j=0;j<5;j++)weave(j);
 if(!g.black&&g.cup<.12f&&g.force>.07f){
   Nip fingers(g);
   fingers.section(meshes[first],0);
   fingers.section(meshes[first+1],1);
   for(int i=staticCount;i<first;i++)if(meshes[i].mat==FOIL)fingers.constrain(meshes[i]);
 }

 // From the first knuckle through the long opera sleeve. In the light, the
 // seams of all four gussets, the three points and the pearl catch are visible.
 auto skin=[&](float x,float a){
   float u=x-45.f;
   float t=sat((x-40.f)/308.f);
   float width=36.31f+.79f*gauss((x-73.f)/22.f)-10.5f*ss(69.f,115.f,x)+12.6f*ss(120,275.f,x);
   float height=13.12f+1.38f*gauss((x-86.f)/22.f)+3.93f*ss(80.f,130.f,x)+13.8f*ss(121,287,x);
   float seal=sqrtf(max(.00001f,1.f-sq(1-sat((x-89.61f)/17.8f))));
   float fa=sinf(a),fb=cosf(a);
   float roll=ss(92,183,x)*(g.wrist*.52f-.059f);
   float w=fa*width*seal,ht=fb*height*seal;
   w*=1.f-.16f*ss(114.f,90.f,x);ht*=1.f-.22f*ss(114.f,90.f,x);
   float lateral=sq(fa-.03f)*1.1f;
   float wrist=gauss((x-135.f)/34.f);
   float hand=ss(110,87,x);
   float crease=0;
   for(int i=0;i<4;i++){
    float b=(i-1.5f)*15.13f;
    float m=w-b*(1-.005f*(x-67.f));
    crease+=1.09f*gauss(m/5.31f)-.39f*gauss((m+6.91f)/3.29f);
   }
   float fold=0.f;
   for(int i=0;i<6;i++){
    float v=(x-99-i*9.73f)+6.61f*fa*cosf(2.31f*i+1.11f)+1.83f*sinf(3.f*a+3.7f*i)+11.8f*g.wrist*fa;
    float f=(.81f+.39f*cosf(i*1.61f+2.f*a+.28f*sinf(a)))*(1.f+.47f*g.wrist);
    fold+=f*(1.74f*gauss(v/2.11f)-.59f*gauss((v-2.62f)/1.42f));
   }
   float silk=.34f*noise(x*.12f,fa*7.1f+fb*.63f)+.098f*noise(x*.69f,fa*19.f+.91f*fb);
   float sinuous=31.46f*ss(58,160,x)+.31f*max(.0f,x-147.f);
   float tuck=11.01f*sq(ss(62.f,154.f,x));
   float taper=(1-hand)*(.35f*cosf(a*9+.093f*x)+.23f*cosf(a*11-.025f*x));
   float under=ss(96.f,109.f,x);
   w+=fa*(fold+silk+taper)*under;
   ht+=fb*(.08f*fa+crease*.81f*hand+fold+silk+taper+2.4f*c*ss(-.22f,-.91f,fb)*sq(fa))*under;
   ht+=.074f*w*hand-.67f*hand+1.39f*c*hand;
   float wa=max(0.f,x-102);
   V shift(0,-20.3f+13.1f*c+3.12f*p+sinuous+.28f*wa*g.swivel-9.13f*c*gauss((x-119.f)/46.f),1.4f+tuck+wa*.37f*g.wrist-2.03f*c*ss(88.f,111.f,x));
   return V(x,w,ht).rotx(roll)+shift+V(0,0,2.51f*mix(hand,0.f,c));
 };
 {
   stitch(form,skin);
   auto&m=meshes.emplace_back(0,0,surface,group);form.form(m);
   for(auto&v:m.v){
    v.p=g.loc(v.p);v.n=g.vec(v.n);v.warp=g.vec(v.warp);
   }
 }
 auto &palm=grid(100,199,surface,[&](float u,float v){
   float start=114.72f;
   float x=start+(353.f-start)*(.48f*v+.52f*v*v),a=(u-.5f)*2*pi;
   V q=skin(x,a);
   if(x<125.f){
    V center=(skin(x,0.f)+skin(x,pi))*.5f;
    q=mix(q,center,.14f*ss(124.38f,114.72f,x));
   }
   float pipe=ss(.53f,.12f,abs(cosf(a))*26.f);
   Vertex out(g.loc(q),satin*(1-.14f*pipe+.063f*noise(x*.27f,q.y*.73f)),.49f);
   out.warp=g.vec((skin(x+.43f,a)-skin(x-.43f,a)).unit());return out;
 },sd>0);
 if(!g.black)baste(palm);
 for(int i=0;i<(int)palm.v.size();i++)palm.v[i].rest=V((float(i/101)/199)*260.f,152.f*float(i%101)/100.f,1);
 if(g.pearl){
  auto on=[&](float a){
   float x=121.94f+2.31f*sinf(a-.27f)+1.66f*ss(-.07f,.41f,cosf(a));
   return g.loc(skin(x,a)+V(.01f,sinf(a),cosf(a))*3.14f);
  };
  float length=0;
  V last=on(0);int n=256;
  vector<float> cumulative(n+1);
  for(int i=1;i<=n;i++){V p=on(i*2*pi/n);length+=(p-last).len();last=p;cumulative[i]=length;}
  int beads=lround(length/6.2f);
  for(int i=0;i<beads;i++){
   float target=i*length/beads;int slot=lower_bound(cumulative.begin(),cumulative.end(),target)-cumulative.begin();
   float f=slot==0?0:slot-(cumulative[slot]-target)/max(.00001f,cumulative[slot]-cumulative[slot-1]);
   float angle=(f/n)*2*pi;
   V pos=on(angle);
   float size=2.88f+.14f*sinf(i*5.13f);
   pearl(pos,V(size),i%4==1?0xe6dfd7:0xe1d5bc,PEARL,.64f,22,12);
  }
  wire(101,6,[&](float u){return on(u*pi*2);},.68f,0xb8905b,BRASS,.48f);
 }
}
