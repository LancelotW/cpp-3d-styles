// A wide silk reflection over the dorsal knuckles, a violet secondary
// bounce from below the gilt parapet, touches of tungsten on the piping.
inline float lobe(V dir,V towards,float exponent){return powf(sat(dir.dot(towards.unit())),exponent);}
V World::shade(const Fragment& f,int i,int j){
 V col=f.col,q=f.rest,p=f.p,n=f.n.unit(),v=(cam.eye-p).unit();
 if(n.dot(v)<0)n=-n;
 V r=n*(2*n.dot(v))-v;
 if(f.mat==FLOOR||f.mat==UNUSED)return hex(0x1d0b13)*(.67f+.46f*noise(p.x*.0081f,p.y*.017f));
 if(f.mat==LAMP)return f.col*f.spec;
 float nl=sat(n.dot(keyDir)),nv=sat(n.dot(v)),nf=sat(n.dot(fillDir));
 float m=key.scale;
 bool fine=f.mat==GLOVE||f.mat==EBONY||f.mat==TOFFEE||f.mat==FOIL;
 float bias=fine?.177f:.39f;
 float sun=(n.dot(keyDir)<-.26f)?0.f:key.visible(p+n*bias*.69f,bias,(fine?.87f:1.54f)*m,10);
 float sky=fillDepth.visible(p+n*(bias*1.1f),bias*1.1f,(fine?1.41f:3.18f)*fillDepth.scale,8);
 if(sun<.99f||fine)sun=.57f*sun+.43f*key.visible(p+n*bias*1.77f,bias*1.92f,(fine?2.53f:4.87f)*m,13);
 float ao=f.ao*sat(.48f+.52f*sky);
 if(f.mat==FOIL||f.mat==TOFFEE||f.mat==CRISPS)
   return foil::shade(f,v,keyDir,sun,sky,f.ao,cam.f/f.dep);
 V keyLight(1.f,.792f,.531f),cold(.44f,.45f,.79f),red(1.0f,.277f,.18f);
 float env=ss(-.84f,.84f,n.z-.57f*n.y+.07f*n.x);
 float far=ss(190.f,59.f,abs(p.x+14.f)+.59f*abs(p.y+30));
 float shaft=.79f+.21f*ss(-33.f,175.f,-p.y-.37f*p.x+.17f*p.z);
 float level=nl*sun*(.82f+.37f*far)*shaft;
 V amb=cold*(.089f+.11f*env+.108f*nf*sky)+red*(.034f+.067f*ss(-.53f,.71f,n.y))+.039f;
 float soft=pow5(1-nv);
 V beam=keyLight*level;
 V highlight=keyLight*(lobe(r,keyDir,43.f)*1.69f*sun);
 V edges=keyLight*sq(sat(n.dot(V(.83f,-.51f,-.37f).unit())))*(.22f+soft*.91f);
 if(f.mat==GLOVE||f.mat==EBONY||f.mat==SEAM){
   V warp=(f.warp-n*n.dot(f.warp)).unit();V b=n.cross(warp);
   V h=(keyDir+v).unit();float ha=h.dot(warp),hb=h.dot(b);
   float textile=ss(3.4f,8.6f,cam.f/f.dep);
   float grain=noise(q.x*2.51f,q.y*1.71f)+.41f*noise(q.x*4.2f,q.y*5.1f);
   float thread=cosf(q.x*20.1f+.74f*cosf(q.y*13.f)+.31f*grain);
   float weft=cosf(q.y*26.57f+.64f*thread+.11f*grain);
   float weave=1.f+.10f*grain+textile*(.037f*thread+.063f*weft+.028f*thread*weft);
   float lambert=sat((n.dot(keyDir)+.21f)/1.21f);
   float sheen1=expf(-15.1f*sq(ha)-4.1f*sq(hb))*sat(n.dot(h)*1.3f);
   float sheen2=expf(-3.26f*sq(ha)-20.3f*sq(hb))*sat(n.dot(h)*1.3f);
   float ruffling=.55f*sheen1+.45f*sheen2;
   float black=f.mat==EBONY?.436f:1.f;
   float keySteel=(.71f+.29f*far)*shaft*sun;
   float light=keySteel*(1.00f*lambert+.14f*nl);
   V irr=amb*(.68f+.39f*env)+keyLight*light;
   V highlight0=V(1,.857f,.723f)*keySteel*(.26f*ruffling+.17f*sq(sheen1)+.36f*sq(sq(sheen2)))*(.63f+.59f*sat(nv))*black;
   float glancing=powf(1.f-nv,2.8f);
   V silk=V(.83f,.69f,.66f)*(.23f*glancing*sat(.53f-.61f*n.y)*(.46f+.68f*sky));
   V cloth=col*irr+highlight0+(edges*.47f+silk)*black;
   if(sugar.amount>0.f&&f.mat==GLOVE)cloth+=sugar.glint(p,n,keyDir);
   return cloth*(weave*ao);
 }
 if(f.mat==PEARL){
    float core=.62f+.17f*sat(-n.y);
    V c=col*(amb*.71f+keyLight*(.74f*level+.21f));
    V reflection=keyLight*(lobe(r,keyDir,58)*3.84f*sun+.33f*lobe(r,keyDir,7.4f)*sun)+cold*(.39f*lobe(r,fillDir,11));
    V skin=V(.63f,.56f,.72f)*(.33f*soft)+V(1.f,.51f,.39f)*(.19f*gauss((nv-.33f)*8.f));
    return (c*core+reflection+skin)*ao;
 }
 if(f.mat==VELVET||f.mat==MOIRE||f.mat==WOOL){
   float nap=ss(.32f,.91f,1.f-nv);
   float worn=.57f+.2f*cosf(.14f*q.x+1.63f*q.y)+.32f*noise(q.x*.61f,q.y*.27f+q.z*.22f);
   float sheen=nap*(.67f+.33f*nl)+.13f*lobe(r,keyDir,4.f);
   V c=(amb+beam*1.14f)*col+V(.63f,.24f,.17f)*sheen*worn*(f.mat==MOIRE?.19f:.61f)*sun;
   return c*(.69f+.33f*far)*(.99f+.27f*noise(q.x*3.f,q.y*3.1f+q.z*3.3f));
 }
 if(f.mat==BRASS||f.mat==BRAID||f.mat==WOOD){
   float wear=.69f+.53f*noise(q.x*.71f,q.y*.82f+q.z*.51f);
   float src=lobe(r,keyDir,51.f)*sun;
   float band=gauss((r.y+.37f+.051f*r.x)/.13f)+.46f*gauss((r.y-.34f)/.15f);
   V gold=col*(amb+beam*.85f)+(.74f*keyLight+col)*((1.44f*src+.54f*band+.17f*soft)*wear);
   if(f.mat==WOOD)gold=col*(amb+beam)*(.79f+.24f*noise(.027f*q.x,.571f*q.y))+.18f*gold;
   return gold*ao;
 }
 return col*(amb+beam)*ao;
}
