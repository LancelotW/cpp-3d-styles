#pragma once
// The fallen drop, airborne spray and rim of the brine. The rim is a
// continuous translucent surface whose spires leave as ballistic drops.
namespace brine {
struct Spray{
 struct Gem{V p,velocity;float radius;float sparkle;bool film=false;};
 vector<Gem> gems;
 School mesh;
 struct Rise{
  V p;float start,span,radius,major,high,rays;
 };
 vector<Rise> waves;
 float t=0;
 void particle(V p,float a,V velocity,float r,float shine=1.f,float air=4400.f){
   if(a<0)return;
   p+=velocity*a+V(0,air*a*a);
   velocity.y+=air*2.f*a;
   if(p.y>r*.44f)return;
   gems.push_back({p,velocity,r,shine});
 }
 void fountain(const Rise& s,int seed){
   float age=t-s.start;
   if(age<0.f||age>s.span+.245f)return;
   float u=age/s.span;
   float energy=pulse(u,.276f,.276f,.722f);
   float size=s.radius*(.427f+.891f*sqrtf(sat(u))+.23f*u);
   bool big=s.major>1.22f;
   float R=s.rays,seed0=seed*.412f;
   auto crownPoint=[&](float a,float edge){
     float co=cosf(a),si=sinf(a);
     float v=sinf(R*a+.37f*seed+.56f*cosf(a*3.f));
     float a2=.195f+.793f*sq(ss(-.65f,1.f,v));
     float tooth=powf(.5f+.5f*sinf((R+7.f)*a+.21f*seed),5.f);
     float middle=.72f+.26f*sin(5.f*a-.29f*seed);
     float fray=.049f*sin(8.f*a+seed)+.033f*sin(15*a+u)+.051f*cosf(5*a-11.f*u);
     float wet=s.high*energy*middle*(.51f+.65f*a2+.34f*tooth);
     if(big){
       // The fish touches along its spine, not at one point. Two thin
       // dissimilar fans leave its long flanks. They tear before the tips
       // of nose and tail, recede and detach into sparklers on the rim.
       float bay=.68f+.42f*sin(6.f*a+.36f*seed)+.33f*sin(9*a+.73f*seed)
         +.23f*cosf(3*a+1.7f*u)+.14f*sinf(18.f*a+2.6f*u);
       float trailing=ss(.24f,.57f,fabsf(si));

       float comb=ss(.073f,.87f,bay)*trailing;
       float serr=powf(.5f+.5f*sinf(39*a+.54f*sin(11.22f*a)+.71f*u),3.1f);
       float spread=(1.48f-.38f*a2+fray+.19f*serr);
       float cut=ss(-.1f,.61f,sinf(18*a-.296f*seed+1.19f*u));
       wet*=comb*(.77f+.61f*tooth+.42f*serr+.72f*cut*a2)*(.94f-.165f*si);

       float drift=ss(.04f,.844f,edge);
       float split=5.11f*ss(0.f,.57f,u);
       wet=21.f*tanhf(wet/20.2f);
       float x=62.f*co+edge*(11.1f+.49f*size)*co+edge*(2.13f*sin(a*10.73f)+2.11f*a2);
       float w=.51f*size*(1.f+.1f*cosf(3.f*a))+.48f*size*drift*spread;
       float z=si*(7.42f+w+split)+.186f*x+si*edge*(2.64f*sin(a*7.0f+3.2f*u)+.92f*serr);
       z+=copysignf(.291f*edge*wet*edge,si);
       float y=-wet*(.034f*edge+.966f*edge*edge*edge)+.223f-.377f*energy*comb;
       x+=.19f*wet*sq(edge)*(.4f+sinf(12.f*a));
       z+=energy*(.62f*sin(17.1f*a+u)*edge+.97f*cosf(11.29f*a)*sq(edge));
       return s.p+V(x+.096f*wet*edge,y,z);
     }
     float lip=ss(.73f,1.f,edge);
     float r=size*(1.16f-.256f*sin(2.71f*edge)+.18f*lip+fray+.081f*edge*tooth);
     float x=co*r*(big?1.51f:s.major),z=si*r;

     float y=-wet*(.19f*edge+.81f*sq(edge));
     float drift=(.38f+.277f*lip)*energy;
     z+=.16f*edge*y*(si*.61f+.4f);
     return s.p+V(x+.148f*wet*edge,y+.25f-drift,z);
   };
   if(u<.992f){
     mesh.panel(big?553:210,18,Tissue::crown,[&](float phase,float v){
       float a=phase*2*pi;
       return Tip(crownPoint(a,v),V(phase,v,energy));
     });
     Rng b(seed+9);
     for(int i=0;i<s.rays*3;i++){
       float a=i*(2*pi/(s.rays*3))+b(-.028f,.02f);
       V q=crownPoint(a,1.f);
       if(q.y<-.73f)gems.push_back({q,V(0),b(.106f,big?.856f:.636f)*sqrtf(energy),.938f});
     }
   }
   Rng r(seed);
   for(int i=0;i<(big?273:59);i++){
    float ang=r(-pi,pi);
    float delay=r(.004f,big?.089f:.044f);
    float z=r(0.f,1.f);
    float R=r(.104f,.328f)+powf(z,3.f)*r(.32f,1.02f);
    float sinA=sinf(ang),cosA=cosf(ang);
    float outward=r(38.f,big?425.f:271.f);
    float up=(big?r(137,845):r(145,568))*((1.11f-z*.29f));
    float xx=cosA*(big?54.f:5.5f),zz=sinA*(big?14.f:6.07f)+(big?.19f*xx:.0f);
    V q=s.p+V(xx,-r(2.2f,6.8f),zz);
    V v=V(cosA*outward,-up,sinA*outward);
    particle(q,age-delay,v,R*(big?1.11f:.77f),1.19f);
   }
   if(big){
     Rng g(seed+3215);
     // Short jets of beads depart the sheet together, narrow into
     // strings under surface tension and fan out in front of the lens.
     for(int i=0;i<25;i++){
       float left=g(-55.f,51.5f),side=i&1?-1.f:1.f;
       float start=g(.008f,.042f),pulse=g(.51f,1.14f);
       float speed=g(177.f,507.f),axis=(left+g(-36.f,40.f))*2.44f;
       float leap=g(376.f,834.f),heading=side*g(7.8f,16.5f);
       int count=(int)g(3.f,10.f);
       for(int j=0;j<count;j++){
        float f=j/float(count);
        V loc=s.p+V(left+g(-1.77f,1.84f),-g(2.6f,5.16f),heading+.18f*left);
        V delta=V(axis+g(-31,29),-leap+g(-37,45),side*(speed+g(-29,38)))*(1.12f-.21f*f);
        float r=g(.27f,.88f)*pulse*(1.18f-.79f*f);
        particle(loc,age-start-.019f*f,delta,r,1.42f);
       }
     }
   }
 }
 void prepare(const Swim& fish){
   t=fish.time;gems.clear();mesh.skin.clear();
   fountain({V(dripX,0,dripZ),1.85f,.147f,9.23f,1.f,10.2f,12},125);
   fountain({V(17.7f,0,7.5f),4.398f,.224f,15.13f,2.31f,16.71f,23},178);
   fountain({V(67.83f,0,25.01f),7.115f,.128f,5.52f,1.12f,5.72f,9},48);
   if(t<1.85f&&t>1.69f){
     float d=1.85f-t;
     gems.push_back({{dripX,-.53f-3385*d+4900*d*d,dripZ},{-2.f,3385.f-9800*d,0},4.343f,1.315f});
   }
   if(t>4.107f&&t<4.617f){
     Rng r(176634);
     for(int i=0;i<173;i++){
       float birth=r(4.125f,4.226f);
       float x=r(-63.24f,78.82f);
       float power=1.f+.53f*abs(x/80.f);
       V start(x,-4.1f+r(-.7f,1.31f),r(-13.f,12.f));
       V vel(x*r(1,3),r(-671.f,-148.f)*power,r(-175.f,264.f)*power);
       float radius=.097f+powf(r(),1.74f)*.882f;
       particle(start,t-birth,vel,radius,r(.74f,1.15f));
     }
   }
   // A few drops stay with the opalescent skin. Coherence matters at
   // this magnification: choose each bead in rest pose, on both flanks.
   Rng b(7285);
   for(int i=0;i<224;i++){
     float x=b(3.52f,121.18f),a=b(-.922f,.969f),side=i&1?1.f:-1.f;
     auto k=Swim::anatomy(x);float z=k.z+a*k.r;
     float r=.036f+powf(b(),3.61f)*.377f;
     if(len(x-11.31f,z+1.36f)<4.9f||x>28.f&&x<45&&z>3.f&&z<9.f)continue;
     float slide=.038f*sin(3.2f*t+231.7f*x)+.224f*ss(2.216f,2.778f,t);
     if(t>4.24f&&side>0)continue;
     auto pos=fish.surface(x,z+slide,side,-.19f*r);
     gems.push_back({pos,V(0),r,.67f,true});
   }
 }
 static V read(const Picture& p,float x,float y){return p.sample(x,y);}
 static V lighting(V n,V v,V c,float thickness){
     float rim=pow5(1-sat(n.dot(v)));
     V refl=reflect(-v,n);
     float fres=.033f+.789f*rim;
     V source=windows(refl,.036f);
     V white=V(.916f,.983f,1.024f)*(.591f*gauss((refl.y+.691f)*6.19f)*gauss((refl.x-.42f)*6.92f));
     V warm=V(1.f,.712f,.382f)*(.379f*gauss((refl.y-.123f)*13.02f));
     V glint=(source*fres+white+warm)*(.46f+.61f*thickness);
     V air=V(.024f,.037f,.056f)*thickness;
     return c*V(.918f,.986f,.984f)*(1.f-fres*.88f)+glint+air;
 }
 void splash(Picture& image,Exposure& sheet,const Camera& cam){
   if(mesh.skin.empty())return;
   sheet.expose(mesh,cam);
   Picture clean;clean.w=image.w;clean.h=image.h;clean.rgb=image.rgb;
   for(int y=0;y<cam.H;y++)for(int x=0;x<cam.W;x++){
    int k=x+y*cam.W;
    auto& f=sheet.shot[k];if(f.type==Tissue::none||f.dep>image.z[k]+.017f)continue;
    V v=(cam.origin-f.p).unit();
    V n=f.n.dot(v)<0?-f.n:f.n;
    float u=f.uv.y;
    float a=f.uv.x*2*pi;
    bool big=t>4.37f&&t<4.73f;
    float curl=sin(17.f*a+.74f*sin(33.7f*a)+1.37f*u);
    float lip=ss(.871f+.043f*curl,.992f,u),film=ss(.0f,.384f,u);
    float gloss=.191f+.77f*lip+.389f*gauss((u-.39f-.086f*curl)*9.f);
    float stripe=gauss((u-.73f-.09f*curl)*37.f);
    float tear=ss(.448f,.69f,noise(a*17.4f,u*3.5f)+.336f*noise(a*30.61f,u*5.46f)+.227f*curl);
    film*=1.f-.97f*tear*ss(.19f,.71f,u)*(1.f-lip);
    float s=(.68f+1.16f*lip+.46f*(1-u))*cam.f/f.dep;
    V q=read(clean,x+n.dot(cam.X)*s,y+n.dot(cam.Y)*s);
    float glister=.22f+.78f*ss(-.78f,.42f,sinf(25*a+2.f*u)+.449f*sin(17*a));
    V tint=lighting(n,v,q,gloss)+V(.29f,.326f,.373f)*(lip+.27f*stripe)*glister;
    float alpha=film*ss(.0f,big?1.6f:.581f,-f.p.y)*ss(.015f,.32f,f.uv.z);
    image.rgb[k]=mix(image.rgb[k],tint,alpha*(.491f+.481f*lip));
    if(alpha>.42f)image.z[k]=f.dep;
   }
 }
 void glitter(Picture& image,const Camera& cam)const{
  for(auto& bead:gems){
   V c=cam.proj(bead.p);
   if(c.z<5)continue;
   float r=bead.radius*cam.f/c.z;
   if(r<.145f)continue;
   V trail=cam.proj(bead.p+bead.velocity*.001f)-c;
   float length=trail.xy().len();
   float exposure=bead.radius>3.1f?2.94f:2.86f;
   float streak=length*exposure;
   V yaxis=length<.00001f?V(0,1):trail.xy()/length;
   V xaxis=V(yaxis.y,-yaxis.x);
   float rx=max(.703f,r),ry=rx+.461f*streak;
   float alpha=sat((r*r)/(rx*(rx+.193f*streak)))*min(1.f,bead.sparkle);
   if(!bead.film&&bead.radius<1.71f)alpha=powf(alpha,.772f);
   float w=abs(rx*xaxis.x)+abs(ry*yaxis.x)+1.7f;
   float h=abs(rx*xaxis.y)+abs(ry*yaxis.y)+1.7f;
   int x0=max(0,int(c.x-w)),x1=min(cam.W-1,int(c.x+w));
   int y0=max(0,int(c.y-h)),y1=min(cam.H-1,int(c.y+h));
   for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
    int k=i+j*cam.W;
    V uv(i-c.x,j-c.y);
    float x=uv.dot(xaxis)/rx,y=uv.dot(yaxis)/ry;
    float inside=1.f-x*x-y*y;
    if(inside<-.74f/rx)continue;
    float nz=sqrtf(max(.01f,inside));
    if(c.z-nz*bead.radius>image.z[k]+.049f)continue;
    float weight=ss(-.691f/rx,.316f/rx,inside)*alpha;
    V crossed=xaxis*x+yaxis*y;
    V n=cam.X*crossed.x+cam.Y*crossed.y+cam.Z*nz;
    V v=(cam.origin-bead.p).unit();
    V color=image.rgb[k];
    float flip=bead.film?1.16f:1.75f;
    V transmit=read(image,c.x-flip*crossed.x*r,c.y-flip*crossed.y*r);
    V tint=lighting(n,v,transmit,.61f);
    float spark=gauss((crossed.x+.294f)*4.46f)*gauss((crossed.y+.462f)*5.45f);
    tint+=V(1.75f,1.71f,1.64f)*(spark*bead.sparkle);
    float rim=gauss((crossed.x-.431f)*2.19f)*gauss((crossed.y-.715f)*5.74f);
    tint+=V(.88f,.62f,.307f)*rim;
    if(rx<1.7f)tint+=V(.359f,.456f,.517f)*bead.sparkle;
    image.rgb[k]=mix(color,tint,weight);
    if(weight>.46f)image.z[k]=min(image.z[k],c.z);
   }
  }
 }
};
} // namespace brine
