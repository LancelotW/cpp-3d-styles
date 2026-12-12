// Low warm sun rakes the chestnut bench. The open north window is a very
// large blue reflector. Muted ink remains matte, old polished handles do not.
static inline V iw(V c,float amount){ return mix(c,V(c.x*.82f+.14f,c.y*.80f+.08f,c.z*.79f+.03f),amount); }
V World::shade(const Fragment& f,int i,int j){
 if(f.mat==UNUSED)return V(.011f,.009f,.007f);
 V p=f.p,q=f.rest,n=f.n.unit(),v=(cam.eye-p).unit();
 if(v.dot(n)<0)n=-n;
 float x=q.x,y=q.y,z=q.z;
 V base=f.col;float gloss=f.spec;
 float bias=sign?.18f:.62f; float mill=key.scale;
 float skey=n.dot(keyDir),fill=n.dot(fillDir),sun=max(0.f,skey);
 bool paper=f.mat==PAPER||f.mat==SPOIL||f.mat==DEBRIS;
 float shadow=skey<-.13f?0.f:key.visible(p+n*(.51f*bias),.9f*bias,(paper?1.74f:.82f)*mill,10);
 float front=fill<-.1f?0.f:fillDepth.visible(p+n*bias,bias*1.5f,3.64f*mill,8);
 if(paper||f.mat==ATELIER||f.mat==TIMBER||f.mat==FELT||f.mat==SKIN||f.mat==LACQUER||f.mat==PLATEN){
  if(shadow<.999f||paper){
   shadow=.65f*shadow+.35f*key.visible(p+n*(.93f*bias),1.69f*bias,mill*(paper?4.93f:3.8f),12);
  }
  if(front<.999f||paper)front=.31f*front+.69f*fillDepth.visible(p+n*1.65f*bias,2.1f*bias,(sign?5.11f:10.67f)*mill,10);
 }
 float count=f.ao;
 float p0=(p.x-.55f*p.y-.10f*p.z+.67f*phase/12.f);
 float p1=p.y+.37f*p.x+1.55f*p.z;
 // A second lattice printed by the translucent panes on the far side of the bench.
 float post=abs(frac((p0+107.f)/282.f)-.5f)*282.f;
 float bar=abs(frac((p1+94.f)/327.f)-.5f)*327.f;
 float flicker=.59f+.41f*ss(0.f,1.f,nse(p0*.0037f,p1*.0056f+.00054f*phase));
 float pane=(.36f+.64f*ss(2.1f,23.67f,post))*(.58f+.42f*ss(2.18f,24.f,bar));
 float evening=sat(.53f+.27f*cosf(.003f*p.x+.0031f*p.y)+.24f*ss(-190.f,104.f,-p.y-.35f*p.x));
 float cloud=.72f+.28f*ss(-117,106,-p.y-.57f*p.x-50.f);
 float scattering=.42f+.91f*flicker;
 float beam=1.66f*pane*(.65f+.35f*evening)*scattering;
 float ambient=.21f+.57f*sat(.73f*n.z-.33f*n.x-.26f*n.y+.17f);
 float side=.11f+.82f*sat(n.dot(V(.46,.52,.75)));
 float keyTerm=sun*beam*shadow;
 V skylight=V(.206f,.324f,.49f)*(ambient*(.28f+.72f*front)*cloud);
 V bounceLight=V(.123f,.078f,.041f)*side*(.42f+.58f*front);
 V core=V(1.03f,.777f,.5f)*keyTerm;
 V warmth=V(.038f,.024f,.014f)*(.76f+.21f*abs(n.z));
 V glow=skylight+bounceLight+core+warmth;
 if(f.mat==FLOOR)return hex(0x2d2019)*(.29f+.18f*noise(.009f*x,.013f*y));
 if(paper){
  bool mess=f.mat==SPOIL;
  const Image &img=still[f.mat==DEBRIS||mess?1:page];
  base=img.at(x,y);
  // The reflection is outside the face of the block. Let it slowly take
  // in the lake as the impression beds and lifts, ahead of the living ink.
  if(stamping&&page>0&&f.mat==PAPER&&y>68.f){
   const float touch=page==1?(encore?34.f:50.f):(encore?94.f:98.f);
   float wick=ss(touch+1.21f,touch+18.54f,phase-(y-75.f)*.067f);
   if(wick<1.f)base=mix(base,still[page-1].at(x,y),ss(68.f,80.f,y)*(1-wick));
  }
  if(awakening>0&&f.mat==PAPER){
   const Image& bridge=awakening>=1.f?endpoint:livePage;
   base=mix(base,bridge.at(x*expansion,y*expansion),ss(0,.103f,awakening));
  }
  if(f.mat==DEBRIS){
   if(z>.5f)base=mix(base,hex(0xe7d4ac),.86f);
   count*=.67f+.22f*ss(-202.f,-24.f,p.z);
  }
  // The spoiled pull: a head double-struck askew and the wet image dragged by
  // an inky palm. Streaks retain the tooth and much of the brush's pressure.
  if(mess){
   float smear=noise(.035f*x,.04f*y)+.48f*noise(.08f*x,.18f*y)+.24f*noise(.33f*x,.52f*y);
   float mask=ss(86.f,56.f,len(x+52.f,y*.78f+15.f)+11*smear);
   V d=img.at(x-8.3f-y*.041f,y+4.9f);
   if(mask>.002f){
    float dark=sat((.19f-d.y)*7.6f);
    base=mix(base,d,mask*(.23f+.51f*dark));
   }
   float xp=x+.21f*y+32.f;
   float streak=y-.146f*x-.0011f*x*x-4.62f*noise(.032f*x,.066f*y);
   float bristle=noise(.031f*x,.71f*streak)+.58f*noise(.18f*x,2.11f*streak)+.41f*noise(.052f*x,.15f*streak);
   float weight=ss(-.11f,.56f,.46f+bristle+.34f*smear);
   float s=ss(1.03f,.76f,len((xp-12.f)*.0121f,(streak+11.f)*.048f)+.27f*smear);
   float finger=ss(1.2f,.68f,len((xp-24.f)*.0114f,(streak+35.f)*.091f)+.38f*smear);
   float bleed=ss(.27f,.48f,smear+.31f*bristle)*ss(135.f,68.f,len(x+26.f,y+20.f));
   base=mix(base,hex(0x101720),sat((s+.69f*finger)*(.41f+.68f*weight)+bleed*.75f));
  }
  float fiber=nm(x,y,4.1f)+.43f*noise(1.18f*x,9.1f*y)+.31f*noise(7.8f*x,1.43f*y)+.35f*nm(x,y,.81f);
  float grain=fb(.27f*x,.39f*y);
  base*=.98f+.199f*fiber+.135f*grain+.09f*noise(.81f*x,y);
  float worn=max(abs(x)/195.f,abs(y)/130.f);
  float satin=.42f+.5f*ss(.98f,.20f,worn);
  float sheen=ss(.15f,.03f,base.y)*satin;
  float border=ss(.988f,1.f,worn);
  base=mix(base,hex(0xd6b783),.07f*border);
  float torn=ss(.88f,.12f,z);
  if(mess&&z>0&&z<1.5f)base=mix(base,hex(0xf9e4bc),.98f*ss(1.5f,.15f,z));
  if(hanging&&f.mat!=DEBRIS){
   float thin=.39f*ss(35,141,p.z)*(.78f+.22f*ss(109.f,-100.f,y));
   V transmitted=V(.95f,.66f,.34f)*thin;
   glow+=transmitted*(.31f+.69f*front)*(.73f+.27f*ss(-.6f,.7f,skey));
   float fingers=0;
   for(int h:{0,1}){
    V dst=p-gripPoint[h];
    float dir=h?1:-1;
    float a=dst.x*dir-.66f*(dst.y+2.f);
    fingers+=gauss((a-4.f)/11.2f)*gauss((dst.y-6.f)/22.f)+.41f*gauss((a-19.f)/8.3f)*gauss((dst.y-7.f)/17.f);
   }
   glow*=1.f-.38f*sat(fingers);
   float slideX=p.x-.531f*p.y+.62f*p.z;
   float shade=ss(34.f,-107.f,slideX+347.f);
   float bar=gauss((slideX+472.f)*.038f);
   glow=glow*mix(V(.72f,.78f,.846f),V(1.25f,1.16f,1.01f),shade)*(1-.34f*bar);
   count*=1.f+.12f*noise(x*.61f,y*.61f);
   count*=.99f+.11f*(1.f-.37f*abs(n.y));
  }
  // Wet impressed colour and stray kozo fibres glitter in the oblique sheen.
  float cosN=sat(n.dot((v+keyDir).unit()));
  V dust=V(1,.78f,.48f)*(powf(cosN,35.f)*(.008f+.019f*sheen)*shadow);
  float grazing=pow5(1-sat(n.dot(v)));
  V physical=base*glow*count+dust+V(.19f,.14f,.08f)*grazing+V(.56f,.32f,.16f)*(.005f*ss(.47f,.62f,fiber));
  if(sign){
   float paste=ss(.093f,.28f,base.x-base.y)*ss(.03f,.22f,base.x-base.z)
        *ss(10.38f,9.14f,max(abs(x-162.5f),abs(y-97.5f)));
   float fleck=fb(.82f*x+.113f*y,1.18f*y-.091f*x)+.46f*fiber;
   float tooth=ss(.19f,.47f,fleck);
   physical*=1.f+.13f*tooth+.14f*fiber+.31f*fleck*paste;
   physical+=V(.021f,.018f,.013f)*tooth*tooth*(.17f+.82f*paste)*shadow;
  }
  return physical;
 }
 if(f.mat==SKIN){
  float pores=noise(5.4f*x+.71f*z,4.8f*y-.67f*z);
  float nail=ss(.15f,.28f,gloss);
  float ridge=ss(.17f,.49f,abs(noise(x*.78f+y*.41f,z*.91f-y*.42f)));
  float pigment=fb(x*.37f+.11f*z,y*.31f-z*.054f);
  base*=.835f+.22f*pores+.29f*pigment+.13f*ridge;
  base=mix(base,hex(0x6b3924),.39f*ss(.21f,.42f,pigment+.24f*pores));
  V fillColour=V(.27f,.34f,.446f)*((.22f+.7f*sat(n.z))*(.29f+.71f*front));
  V flesh=V(1.f,.753f,.58f)*(.83f*ss(-.46f,.86f,skey)*beam*(.13f+.87f*shadow));
  V rim=V(.86f,.24f,.102f)*(.091f*ss(.1f,.96f,-skey)*(.43f+.57f*front));
  V direct=base*(fillColour+flesh+bounceLight+V(.035f,.018f,.009f))*count;
  float ndv=sat(n.dot(v)),grazing=sq(1-ndv);
  float spec=powf(sat(n.dot((keyDir+v).unit())),mix(21.f,49.f,nail));
  float strip=powf(sat(n.dot((V(-.52f,.22f,.83f)+v).unit())),55.f);
  V highlight=V(.92f,.75f,.62f)*((.034f+.092f*nail)*spec*shadow*beam+.025f*grazing);
  highlight+=V(.42f,.72f,1.f)*((.022f+.085f*nail)*strip*(.29f+.71f*front));
  return direct+rim*(.19f+1.39f*grazing)+highlight;
 }
 if(f.mat==TIMBER||f.mat==ATELIER||f.mat==PLATEN||f.mat==ENDGRAIN||f.mat==MARK||f.mat==BAMBOO){
  bool tool=f.mat==PLATEN||f.mat==ENDGRAIN||f.mat==MARK;
  float X=tool?y:x,Y=tool?x:y;
  if(f.mat==BAMBOO){X=z;Y=x+.71f*y;}
  if(f.mat==ENDGRAIN){X=x+.45f*z;Y=y+.34f*x;}
  if(f.mat==MARK){X=z;Y=atan2f(y,x)*19.9f;}
  float knot=gauss(len((X-48)*.014f,(Y+122.f)*.041f));
  Y+=.00131f*X+2.42f*fb(.016f*X,.027f*Y)+.94f*noise(.031f*X,.113f*Y)+knot*8.8f;
  float ray=fb(.009f*X,.083f*Y);
  float ring=Y*.33f+1.78f*ray+.16f*noise(.22f*X,.39f*Y);
  float pores=fb(.13f*X,.42f*Y)+.27f*noise(.53f*X,2.17f*Y);
  float wrinkle=gauss((frac(ring)-.45f)/.14f);
  float little=noise(.11f*X,4.3f*Y)+.55f*noise(.89f*X,2.9f*Y);
  float gap=ss(.22f,.54f,noise(.051f*X,1.7f*Y)+.33f*pores);
  float oak=.88f+.84f*ray+.48f*pores+.19f*little+.15f*wrinkle-.49f*gap-.21f*knot;
  float tint=ss(-.25f,.33f,ray+.29f*pores);
  base=base*V(.86f+.22f*tint,.86f+.28f*tint,.77f+.43f*tint)*oak;
  float pigment=0;
  if(f.mat==ATELIER||f.mat==TIMBER){
   float dots=ss(.39f,.55f,noise(4.71f*x,3.85f*y)+.32f*noise(.67f*x,.73f*y));
   float wet=ss(.1f,.47f,fb(.021f*p.x,.013f*p.y)+.44f*fb(.084f*x,.11f*y)+.31f*pores);
   float stain=abs(len(p.x+129,p.y+201)-48.7f);
   pigment=sat(.86f*wet+.23f*dots+.74f*gauss(stain/1.43f));
   gloss*=.59f;
  }else if(tool){
   pigment=.29f*ss(.19f,.49f,fb(.076f*x,.067f*y)+.41f*pores);
   if(f.mat==PLATEN){
    float rx=x-63.1f,ry=y-2.72f;
    V A=still[0].at(rx,ry),B=still[1].at(rx,ry);
    float mark=ss(.079f,.32f,(B-A).len());
    float edge=ss(.66f,.11f,abs(sdrect(x,y,52,75,1.6f)));
    pigment+=mark*(.36f+.23f*pores)+edge*.19f;
   }
  }
  if(f.mat==PLATEN){
    float sideEdge=ss(1.19f,.01f,abs(sdrect(x,y,57.7f,79.22f,1.37f)));
    float corner=ss(45.f,57.8f,abs(x))*ss(65.f,80.2f,abs(y));
    // Finger prints and black pigment around the dry mortise and ledge.
    float bloom=fb(.113f*x+.017f*z,.16f*y)+.43f*pores+.21f*little;
    float tip=gauss((len(x-.72f,y+.47f)-26.61f)/2.87f);
    pigment+=.49f*tip+.50f*sideEdge*ss(7.8f,2.94f,z)+.66f*ss(.11f,.43f,bloom)*(corner+.66f*sideEdge);
    pigment+=.57f*ss(.61f,.9f,noise(.063f*x,.058f*y)+.57f*noise(.51f*x,.23f*y)+.43f*bloom);
    float ridge=gauss((z-5.73f)/.27f)+.66f*gauss((z-6.95f)/.18f);
    pigment+=ridge*.63f;
    base*=1.f+.19f*ss(15.61f,16.99f,z)-.18f*sideEdge+.24f*noise(.146f*x+1.9f*z,.17f*y+.57f*z);
   }
   if(f.mat==ENDGRAIN&&z<2.34f){
    // North light bounced from the unprinted white margin of the sheet on
    // to the dark, wet underside while the block turns in the hand.
    float bounce=ss(8.f,84.f,p.z);
    glow+=V(.37f,.289f,.215f)*bounce*(.53f+.47f*sat(.77f+1.3f*n.y));
    float ink=ss(1.28f,.19f,z);
    float cut=frac(.381f*x+1.1f*fb(.015f*y,.14f*x)+.67f*noise(.073f*x,.031f*y));
    base*=1.f+.29f*(1-ink)*(ss(.04f,.19f,cut)-ss(.37f,.92f,cut)-.38f);
    base*=1.f+.16f*ink;
    gloss*=1.f+.72f*ink;
   }
  base=mix(base,hex(0x100f12),sat(pigment));
  gloss*=.97f+.47f*little-.25f*wrinkle;
  n=(n+V(.021f*pores,.099f*little,.012f*ray)).unit();
 }
 if(f.mat==FELT||f.mat==CLOTH){
  float fiber=noise(1.3f*x,8.9f*y)+.68f*noise(6.f*x,1.5f*y);
  if(f.mat==CLOTH){
   float a=atan2f(q.y,q.z)*36.f;
   float weave=sin(x*6.15f+.33f*sin(a*5.83f))*sin(a*5.73f);
   base*=.96f+.27f*weave+.46f*fiber+.28f*nm(y,z,.49f);
  }else base*=.83f+.33f*fiber+.34f*nm(x,y,.13f);
 }
 if(f.mat==WICKER){
  float u=atan2f(y-basin.y,x-basin.x)*192.72f;
  base*=.84f+.54f*noise(.012f*u,.79f*z)+.17f*noise(.146f*u,3.48f*z)+.35f*fb(.038f*x,.12f*y);
  count*=.47f+.51f*ss(-135.f,-16.f,p.z);
 }
 if(f.mat==HORN||f.mat==INK||f.mat==STONE||f.mat==SEALFACE||f.mat==CORD){
  float clump=fb(x*.41f+.064f*z,y*.42f-.269f*z),spot=fb(.064f*x-.16f*z,y*.11f);
  float fine=noise(x*3.06f+.83f*z,y*2.35f-.19f*z);
  if(f.mat==STONE){
   float r=fb(x*.12f-.19f*y+1.41f*clump,z*.056f+x*.04f);
   float ivory=gauss((r+.05f*clump+.059f*fine+.086f)/.033f);
   base=mix(base,hex(0x889891),ss(.06f,.39f,spot+.41f*clump)*.61f);
   base=mix(base,hex(0xccba9a),ivory*(.16f+.33f*spot));
   base*=.91f+.55f*spot+.32f*clump+.11f*fine;
   if(z<2.f)base=mix(base,hex(0x981b0e),ss(1.94f,.11f,z+clump*2.f));
   // Subtle transmission and abrasion in the soapstone.
   glow+=V(.152f,.201f,.168f)*(.76f+.61f*spot+.18f*fine);
   base+=V(.031f,.048f,.034f)*ss(.16f,.39f,r+.23f*clump);
   gloss*=1.19f+.51f*fine+.31f*spot;
  }else{
   base*=.95f+.48f*clump+.39f*spot+.25f*fine;
   if(f.mat==CORD)base*=.83f+.18f*cosf(1.86f*x-2.16f*y+2.53f*z);
  }
 }
 V reflect=n*(2*n.dot(v))-v;
 float fresnel=pow5(1-sat(n.dot(v)));
 float lobe=powf(sat(n.dot((keyDir+v).unit())),13.f+154.f*gloss);
 float angular=gauss((reflect.x+.59f)/(.07f+.17f*(.49f-gloss)))*ss(-.82f,-.56f,reflect.y)*ss(.34f,.13f,reflect.y);
 float rect=ss(-.92f,-.59f,reflect.y)*ss(.27f,-.12f,reflect.y)*ss(-.91f,-.28f,reflect.x)*ss(.56f,.32f,reflect.x);
 float glaze=max(0.f,gloss)*(.59f+.41f*sat(n.z));
 float rough=(.34f+.66f*front);
 V direct=base*glow*count;
 V spec=V(1.f,.784f,.514f)*(lobe*glaze*(.13f+.87f*shadow)*1.87f);
 spec+=V(.58f,.72f,.96f)*((.56f*angular+.087f*rect+.18f*fresnel)*glaze*rough);
 if(f.mat==BRASS){
  spec=spec*V(1,.61f,.21f);
  if(sign)spec+=V(.168f,.076f,.013f)*(.64f+.44f*noise(x*.6f,y*.7f));
 }
 if(f.mat==WATER)spec+=V(.53f,.71f,.98f)*(.09f*front+.22f*rect);
 return direct+spec;
}
