// Ivory silk. Work in the bone's own plane so that the nail, pad and
// two fourchette seams turn with the finger. A bent joint puts its
// lining in compression on only one side, and stretches the other.
struct Cut {
 V dir,edging;
 float dist,angle,span,recovery;
};
struct Pleat {
 V inset;
 float flex,runIn,runOut;
};
struct Ivory {
 const Glove& g;
 const Rail& r;
 int j;
 float seed,press;
 Pleat joint[3];
 Ivory(const Glove& glove,const Rail& rail,int digit,float key):
    g(glove),r(rail),j(digit),seed(key),press(glove.pressure()){
  for(int k=1;k<=3;k++){
   V x=r.piv[k].pos;
   V a=r.piv[k-1].pos-x,b=r.piv[k+1].pos-x;
   V toA=a.unit(),toB=b.unit();
   float bend=(toA+toB).len();
   joint[k-1]={(toA+toB).unit(),min(1.3f,bend),a.len(),b.len()};
  }
 }
 Cut straighten(const LoomRow& row) const{
  float s=row.s;
  V tangent=row.A;
  V nail=tangent.cross(V(0,1,0)).unit();
  if(j<2){
    float contact=(1-g.cup)*ss(1.95f,.64f,s);
    V axis=g.nipToHand(V(j?-.21f:.13f,j?-1.f:1.f,j?.68f:.41f));
    if(!j)nail=mix(nail,V(.02f,.84f,.59f),.61f);
    nail=mix(nail,axis,contact);
  }
  V out=(nail-tangent*tangent.dot(nail)).unit();
  V side=tangent.cross(out).unit();
  float hollow=gauss((s-.66f)/.32f),nodule=gauss((s-1.05f)/.2f);
  float distal=ss(.85f,.26f,s);
  float flow=ss(2.02f,2.38f,s);
  float thickness=(1.f-.027f*hollow+.017f*nodule-.029f*gauss((s-1.47f)/.35f));
  return {out,side,thickness,distal,ss(-.526f,-.35f,s),flow};
 }
 Vertex weave(const LoomRow& row,const Cut& cut,float a,V norm) const{
   float s=row.s,l=row.mm,radius=row.r;
   float back=norm.dot(cut.dir),across=norm.dot(cut.edging);
   // The slim strip inserted between the fingers is cut on the bias.
   // Its join rolls up round the tip, slightly off the nail edge.
   float height=(j==0?.353f:j==1?.211f:-.118f);
   float flutter=.014f*sinf(.67f*l+seed)+.037f*sinf(.161f*l+seed);
   float bias=height+.094f*across+.084f*gauss((s-.46f)/.51f);
   float d=(back-bias+flutter)*radius;
   float distance=abs(d);
   float covered=ss(-.537f,-.507f,s);
   float piping=gauss(distance/.315f)*covered;
   float welt=gauss((distance-.47f)/.36f)*covered;
   float stitch=gauss((d-.71f)/.27f)*ss(.17f,.79f,cosf(4.29f*l-2.86f*d+.37f*cosf(.37f*l)))*covered;
   float relief=0,fold=0;
   // Each pair of ridges is short, raked and tapered. The only broad
   // crease is on the inside of the knuckle. Silk lies taut over the nail.
   for(int k=1;k<=2;k++){
     const Pleat& p=joint[k-1];
     float x=(s-k)*(s<k?p.runIn:p.runOut);
     if(abs(x)>10.f)continue;
     float inner=p.inset.dot(norm);
     float ridge=ss(-.56f,.83f,inner);
     float pressure=ss(.13f,1.24f,p.flex);
     float phase=seed+.87f*k;
     float skew=.97f*across+.71f*back+.64f*inner+.34f*cosf(2.f*a+phase)+.27f*sinf(3*a+.63f*phase);
     float t=(x+skew)/(.96f+.24f*across+.19f*cosf(a+phase));
     float rise=.45f+.64f*pressure;
     float deep=.75f*ridge+.48f*gauss((across-.61f*sinf(phase))/.54f);
     float curl=rise*(.091f+.78f*deep);
     float bump=.29f*gauss((t+1.16f)/1.1f)-.32f*gauss((t+.1f)/.61f)+.46f*gauss((t-1.03f)/1.01f);
     float secondary=(.16f*gauss((t+2.77f)/.87f)-.11f*gauss((t+1.81f)/.75f))*(.79f+.72f*across);
     relief+=curl*(bump+secondary);
     relief+=.15f*gauss((x+1.61f*skew-3.67f)/1.5f)*ridge*pressure;
     float ribbon=gauss((x+.47f*skew+2.7f*across+2.43f)/1.03f);
     float dart=gauss((x+.47f*skew+2.7f*across+3.48f)/.61f);
     relief+=(.149f*ribbon-.077f*dart)*gauss((back-.61f*sinf(phase))/.48f);
     relief+=.084f*gauss((x+.31f)/3.1f)*(1-ridge)*pressure;
     float twist=cosf(.87f*seed+.91f*k);
     float oblique=x+.64f*skew+3.17f*across+1.56f*back+2.64f*twist;
     float gather=ss(-.36f,.66f,back)*gauss((across-.37f*twist)/.88f);
     float turn=.13f+.09f*pressure;
     relief+=turn*gather*(gauss(oblique/.97f)-.72f*gauss((oblique+.99f)/.76f));
     relief+=turn*.63f*gather*gauss((oblique-2.36f-1.4f*back)/1.19f);
     // A small amount of ease was left on the bias at the base of the
     // thumb. It breaks into two short diagonals instead of a ring.
     float rake=x+3.51f*across+.91f*back+1.4f*twist;
     float draw=ss(-.37f,.51f,back+.21f*across);
     float slack=(j==0?.79f:.36f)*(.54f+.79f*pressure)*draw;
     float roll=rake-.81f*back+1.34f*cosf(2.f*a+.69f);
     relief+=slack*(.34f*gauss((roll-1.18f)/1.22f)-.23f*gauss((roll-.14f)/.74f)
                  +.21f*gauss((roll+1.3f-.81f*across)/.93f));
     fold+=slack*.36f*gauss((roll-.18f)/.61f);
     fold+=.54f*gather*gauss((oblique+.97f)/.68f);
     fold+=curl*(gauss((t+.08f)/.49f)+.58f*gauss((t+1.84f)/.51f));
   }
   float pad=ss(-.04f,-.98f,back);
   float dorsal=ss(.28f,.92f,back);
   float span=cut.span;
   float tip=cut.angle;
   float pressZone=j<2?press*(j?1-g.lift():1):0;
   float roomy=.071f*sq(2.f*back*across)*(.51f+.49f*tip);
   float crown=1.f-(.019f+.112f*tip)*dorsal+(.018f+.053f*tip)*pad+roomy;
   float sideSpread=1.f+.055f*tip+.047f*gauss((s-.04f)/.57f)*pressZone;
   float slack=.032f*noise(l*.87f,seed+.55f*radius*back)+.04f*noise(l*.19f,.42f*radius*across+seed);
   slack+=.034f*cosf(.51f*l+across*2.3f+seed)*sq(1.f-dorsal);
   float seam=.152f*welt-.133f*piping+.069f*stitch;
   float m=cut.recovery;
   float r=radius*mix(cut.dist,1.f,m)*ss(2.72f,2.38f,s);
   // Once the thumb and fingertips have let go, the silk contracts
   // along the pad. Keep the nail side flatter than the finger pulp.
   float open=g.cup*ss(.78f,-.265f,s);
   r*=1.f-(j==0?.064f:.113f)*open;
   crown-=.67f*open*roomy;
   float shape=r*mix(crown,1.f,m)+((relief+slack)*covered+seam)*(1-m);
   float nailD=.901f+.029f*(1.f-tip);
   float dd=mix(nailD,1.f,m);
   V q=row.center+cut.dir*(back*shape*dd)+cut.edging*(across*shape*mix(sideSpread,1.f,m));
   // The nail ends just behind a soft rounded pad. Sit the outer gusset
   // slightly behind it, even in the end-on view of a tip.
   float end=ss(.36f,-.532f,s);
   q+=row.A*((.74f*dorsal-.44f*pad)*end*span);
   q+=cut.dir*(-.49f*end*(1.f-m));
   q+=row.A*(-g.cup*(j==0?1.34f:1.52f)*ss(.09f,-.538f,s));
   float contact=1.f;
   // Once the wing is out, let the finger pad recover its curved shape
   // before it sweeps past the old grip on the way to the open palm.
   if(j<2&&s<.93f&&g.cup<.122f){
     V u=g.handToNip(q);
     float sign=j?-1.f:1.f;
     float depth=sign*u.y;
     float ceiling=g.nip(u.x,u.z,j);
     float footprint=sq(u.x)+sq(u.z);
     float w=ss(98.f,43.f,footprint)*ss(.93f,.54f,s)*ss(.122f,.053f,g.cup);
     float e=max(0.f,.32f-abs(depth-ceiling));
     depth=mix(depth,max(depth,ceiling)+e*e/1.28f,w);
     u.y=sign*depth;
     contact=1.f-.32f*gauss((depth-ceiling)/1.15f)*ss(88.f,12.f,footprint)*pressZone;
     q=g.nipToHand(u);
   }
   float shade=(1.f-(.079f*piping+.044f*welt+.06f*stitch+.169f*fold)*(1-m))*
               (1.f+.042f*noise(.69f*l,back*radius*.51f+seed));
   float taper=ss(2.29f,1.81f,s)*ss(-.54f,-.498f,s);
   Vertex out(q,hex(0xf5ecda)*shade,taper,contact);
   out.rest.z=32.f+d;
   out.warp=row.A;
   return out;
 }
};
