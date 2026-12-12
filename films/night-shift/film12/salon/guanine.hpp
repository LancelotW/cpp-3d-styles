#pragma once
// Thin plates of guanine. The silver is both interference colour and
// a highly directional reflection. The near-clear wet coat is a second
// surface, optically separate from the tiny faces of the scales.
namespace brine {
inline V glint(V a,V b,float power){
 float c=sat(a.dot(b));
 return V(expf(power*(c-1.f)));
}
inline V mirror(V r,float rough=.128f){
 float y=-r.y;
 float sky=ss(-.31f,.34f,y);
 float trim=sq(.129f+rough*.44f);
 float band=y-.347f-.292f*r.x+.033f*r.z;
 V c=mix(V(.121f,.058f,.024f),V(.26f,.364f,.431f),sky);
 // Old oak below the object on the underside of its scales, the green
 // wall, a bright east-facing side light and the interrupted gold horizon.
 float gilt=expf(-sq(y-.046f+.238f*r.x-.091f*r.z)/trim)*ss(.21f,-.44f,r.z);
 float a=expf(-sq(band)/(.023f+rough*.318f))*ss(.066f,.65f,-r.z);
 float b=expf(-sq(y-.633f+.236f*r.x-.081f*r.z)/(.015f+rough*.248f))*ss(-.13f,.41f,-r.x);
 float q=expf(-sq(.329f*r.z+r.x+.172f)/(.002f+.182f*rough))*ss(.45f,.894f,y);
 c+=V(.84f,.51f,.209f)*gilt+V(1,.927f,.798f)*a*.508f;
 c+=V(.863f,1.088f,1.413f)*b*1.272f+V(.96f,1.004f,1.11f)*q*.754f;
 c+=V(.674f,.815f,.958f)*ss(.672f,.932f,y)*(.389f+.312f*cosf(8.11f*r.x));
 c*=1-.48f*ss(.3f,-.49f,y);
 return c;
}
struct Material{
 const Swim& rig;
 const Penumbra& keyMap;
 float t;
 V key;
 float density=1;
 Material(const Swim& a,const Penumbra& shadow,V lamp,float scale):rig(a),keyMap(shadow),t(a.time),key(lamp),density(scale){}
 V eye(const Fragment& f,V n,V v)const{
   float x=f.uv.x,y=f.uv.y,r=len(x,y);
   float look=.041f+ss(2.161f,2.325f,t)-.111f*ss(2.35f,2.416f,t)-.864f*ss(2.897f,3.17f,t);
   float bob=ss(2.127f,2.299f,t)-1.61f*ss(2.784f,3.115f,t);
   float settled=ss(4.386f,4.495f,t);
   float pupilX=.036f-.326f*look+.033f*sin(t*3.57f)+.347f*settled;
   float pupilY=-.068f+.282f*bob-.112f*settled+.081f*flash(t,7.078f,.113f);
   float q=x-pupilX*(1.f-.719f*sq(r)),w=(y-pupilY*(1.f-.69f*sq(r)))*1.06f;
   float theta=atan2f(q,w),rho=len(q,w);
   float arc=sin(theta*5.f+.6f)+.58f*sinf(theta*11.f+2.11f);
   rho+=rho*.009f*arc;
   float fleck=noise(94.f*x+3.32f,94.f*y-.4f)+.41f*noise(46.4f*x-.204f,45.3f*y+41.2f);
   float bloom=ss(.164f,.5f,noise(28.4f*x,19.7f*y)+.52f*fleck);
   float z=ss(.614f,.657f,rho+.019f*noise(63.f*q,60.f*w));
   float rib=noise(theta*24.f,rho*4.f)+.55f*noise(theta*53.81f,rho*19.85f)+.36f*noise(theta*91.38f,rho*67.18f);
   float ring=ss(.603f,.657f,rho)*ss(.848f,.716f,rho)+.54f*gauss((r-.811f)*39.f);
   float sun=sat(.5f+.45f*y-.22f*x);
   V iris=mix(hex(0x503921),hex(0xb0935c),sun);
   iris=mix(iris,hex(0xeee3bd),(.069f+.29f*ring+.22f*sq(x)+.13f*sq(y)));
   iris*=.63f+.675f*rib+.278f*ring+.194f*fleck;
   iris*=1.f-.78f*bloom;
   iris+=V(.156f,.138f,.069f)*ss(.43f,.67f,noise(31.f*x,31.f*y)+.463f*fleck);
   iris=mix(iris,V(.168f,.243f,.212f),.56f*ss(.31f,.93f,y)+.091f*noise(31.f*x,31.f*y));
   iris+=V(.193f,.108f,.021f)*gauss((r-.755f)*26.f)*sat(.25f+rib);
   iris=mix(iris,V(.009f,.013f,.011f),ss(.832f,.961f,r+.016f*arc));
   iris+=V(.101f,.135f,.141f)*ss(.48f,.881f,-x*.3f+y)*(.717f+.363f*rib);
   V pupil=V(.0012f,.0031f,.0037f)+V(.0071f,.0079f,.0096f)*ss(.38f,.556f,rho);
   V c=mix(pupil,iris,z);
   V R=reflect(-v,n);
   float fres=fresnel(n.dot(v));
   V gleam=windows(R,.016f);
   c+=gleam*(fres*.595f)+V(.022f,.043f,.061f)*powf(sat(1.f-y*.496f-.64f*r),2.4f);
   c+=V(.006f,.011f,.014f)*(.93f+.41f*noise(34.1f*x,51.2f*y))*gauss((rho-.44f)*7.42f);
   float irisRim=gauss((r-.934f-.009f*arc)*38.f);
   c+=V(.349f,.306f,.221f)*irisRim*ss(.64f,1.f,.56f*x+.86f*y)*(.74f+.71f*fleck);
   c+=V(1.f,.971f,.818f)*gauss((R.x+.577f)*27.6f)*gauss((R.y+.753f)*21.87f)*ss(-.86f,.06f,R.z)*3.5f;
   c+=V(.842f,.96f,1.08f)*(.63f*gauss((r-.884f)*85.f)*gauss((y+.61f)*11.6f)*ss(.61f,-.13f,x));
   return c;
 }
 V kelp(const Fragment& f,V n,V v)const{
   float u=f.uv.x,y=f.uv.y*2-1,a=f.uv.z;
   float lx=16.f*u+a*8.6f,w=4*y+.47f*noise(u*7.14f,a);
   float z=.2f*noise(lx,w*2)+.17f*noise(lx*2,w*8)+.46f*noise(u*12,y*1.4f);
   float rib=gauss(y*9.f);
   float fen=.5f+.246f*sin(lx*1.439f+3.22f*a)+z+.24f*ss(.74f,1.f,abs(y));
   V base=mix(hex(0x172712),hex(0x828335),sat(fen));
   base=mix(base,hex(0xa87623),sat(.175f*noise(u*8.17f+a*32.f,y*1.7f)+rib*.48f));
   float facing=sat(n.dot(key));
   V r=reflect(-v,n);
   V c=base*(.352f+1.23f*facing)*(.93f+.6f*z);
   c+=windows(r,.057f)*(.735f*fresnel(n.dot(v)));
   return c;
 }
 V membrane(const Fragment& f,V n,V v,V through)const{
  bool secondary=f.type==Tissue::pectoral;
  bool forked=f.type==Tissue::tail;
  bool bony=f.type==Tissue::dorsal;
  float u=f.uv.x,y=f.uv.y;
  float k=forked?19:secondary?13:bony?14:16;
  float a=k*y+.073f*sin(10.f*y+4.7f*u)+.114f*noise(y*21.43f,u*2.8f);
  float r=sq(cosf(pi*a)),strands=r*r*r;
  float striae=noise(y*391.68f,u*16)+.46f*noise(y*673.27f,u*9.11f);
  float low=noise(19.2f*y,4.71f*u),bevel=gauss((fract2(a)-.118f)*13.6f);
  float fibre=.131f*low+.08f*striae;
  float notch=ss(.47f,.63f,low+.307f*striae)*ss(.57f,.91f,u);
  float thin=ss(.64f,.97f,u)*(.81f+.29f*sin(a*3.08f+u));
  float border=ss(.869f,.985f,abs(2*y-1));
  float dark=ss(.11f,.48f,u)*.253f+.36f*border+.248f*strands+.32f*striae;
  if(forked)dark+=.3f*gauss((u-.22f)*9.f);
  V main=mix(hex(0x686b4e),hex(0x192a2e),sat(dark+.17f));
  if(bony)main=mix(main,hex(0x244144),.42f);
  V r0=reflect(-v,n);float facing=sat(n.dot(v));
  V c=main*(.726f+.76f*sat(n.dot(key)))*(.874f+striae*.314f);
  c+=V(.946f,.812f,.47f)*(strands*ss(.43f,1.f,u)*(.136f+.139f*sin(43.36f*y)));
  c+=mirror(r0,.081f)*(.029f+.183f*pow5(1.f-facing)+.069f*strands);
  c+=V(.088f,.058f,.032f)*(ss(.63f,1.f,u)*strands);
  c*=max(.072f,.76f+.251f*ss(.57f,.97f,u)+.314f*noise(15*u,96.f*y)+fibre);
  c+=V(.076f,.081f,.069f)*(bevel*ss(.2f,.81f,u));
  c+=windows(r0,.094f)*(.102f*fresnel(facing));
  float coverage=sat(.715f+.216f*r-.313f*thin+.147f*border-.176f*striae);
  if(secondary){
    float insertion=ss(.223f,.016f,u);
    float curve=ss(.71f,.21f,y);
    V tendon=mix(hex(0x35423f),hex(0x9a8564),.39f+.263f*low+.126f*striae+.21f*y);
    c=mix(c,tendon*(.731f+.413f*curve),insertion*.879f);
    c+=V(.31f,.262f,.184f)*(gauss((u-.137f-.032f*sin(3.63f*y))*43.f)*(.43f+.61f*ss(.9f,.3f,y)));
    c+=V(.182f,.237f,.24f)*ss(.143f,.0f,y)*ss(.007f,.28f,u)*(.41f+.41f*striae);
    c*=.786f+.34f*ss(.2f,.66f,u)+.22f*low;
    through*=.43f+.35f*ss(.06f,.71f,u);
    coverage=sat(.68f+.193f*strands+.086f*border-.397f*thin+.31f*insertion+.079f*striae)*ss(.02f,.122f,u);
    coverage*=1.f-.611f*notch;
  }
  if(f.type==Tissue::pelvic&&abs(f.uv.z)>.5f){
     float muscle=ss(.31f,.037f,u);
     c=mix(c,hex(0x888472)*(.62f+.43f*strands),muscle);
     c+=V(.17f,.21f,.22f)*strands*(.45f+.175f*y);
     coverage*=ss(.083f,.327f,u)*(.514f+.262f*strands+.081f*striae);
     coverage*=1-.67f*notch;
     through*=1.f-.317f*ss(.18f,.83f,u);
  }
  if(forked){
     float gilt=ss(.57f,.91f,u)*ss(.56f,.927f,abs(2.f*y-1.f));
     c+=V(.379f,.21f,.0972f)*gilt*(.49f+.51f*strands);
     c+=V(.083f,.096f,.114f)*gauss((u-.117f+.106f*sq(y*2-1))*23.f);
     coverage*=.93f+.071f*low-.39f*notch;
   }
   return mix(through,c,coverage);
 }
 V flank(const Fragment& f,V n,V v,float visibility)const{
  float x=f.uv.x,z=f.uv.y,a=f.uv.z;
  bool face=x<31.23f;
  bool operculum=f.type==Tissue::cheek;
  float q=operculum?z*.0761f:sinf(a);
  float angle=operculum?q:asinf(clamp(q,-1.f,1.f));
  float water=ss(.27f,3.38f,-f.p.y);
  float ga=Swim::gillX(z);
  float vertebra=x*.0407f;
  float fine=noise(x*9.17f,z*9.3f),rough=noise(x*3.02f,z*4.77f),hard=noise(x*1.811f,z*1.628f);
  float grit=.5f*fine+.325f*rough+.175f*hard;
  float lateral=.042f*sin(.055f*x+.82f)-.033f+.036f*hard+.012f*fine;
  float d=q-lateral;
  // A staggered tessellation of overlapping scales from the lateral
  // groove right over the back. Preserve their aspect on the thin wrist.
  float row=angle*12.78f+.048f*noise(x*.182f,z*.33f)+.088f*sinf(x*.214f+q*2.9f);
  int j=floorf(row+.5f);
  float v0=row-j;
  float column=x*.577f+.0109f*sq(max(.0f,x-82.f))*.116f+.5f*(j&1)+.333f*q;
  float dx=column+.45f*sq(v0*2.f);
  int i=floorf(dx);
  float pos=frac(dx);
  float cell=grainHash(i+149,j+841)-.5f;
  float cell2=grainHash(i-134,j+17)-.5f;
  float margin=ss(.5f,.381f,abs(v0));
  float fwd=expf(-sq((pos-.91f)*18.f))*margin;
  float tucked=expf(-sq((pos-.037f)*8.41f))*margin;
  float scale=ss(ga+.22f,ga+3.52f,x)*ss(128.f,119.f,x)*ss(1.42f,.91f,abs(angle));
  float striation=sinf(pos*31.f+v0*14.81f+.4f*cell)*margin;
  float pat=.26f*cell+.46f*grit+.0372f*striation+.124f*fwd-.109f*tucked;
  float lateralLine=gauss((q-lateral-.041f)*113.f)*scale*(.546f+.242f*cell);
  // Some scales have been lost and the neighbouring edges lifted.
  float missing=ss(.785f,.891f,cell*1.71f+.17f*noise(.1f*x,z*.35f)+.24f*cell2)*scale;
  float back=d+.033f*noise(.72f*x,.27f*z);
  float blue=ss(.065f,-.585f,back);
  float ink=ss(-.269f,-.737f,back);
  float shimmer=ss(-.622f,-.295f,back)*ss(-.095f,-.338f,back);
  float fade=ss(.13f,.658f,back);
  V silver=mix(hex(0x9db2b3),hex(0xb1cfd5),sat(.48f+rough*.26f+.097f*sinf(.31f*x+2*z)));
  V lead=mix(hex(0x284851),hex(0x091c26),ink);
  V body=mix(silver,lead,blue);
  body=mix(body,hex(0xe1d4b6),fade*.739f);
  // Iridescence comes from changes in both incidence and packing angle.
  float edge=1.f-sat(n.dot(v));
  float lustre=1.57f*edge+.061f*x+.126f*z+.112f*cell+.056f*rough;
  V nacre(.811f+.19f*sin(8.32f*lustre+.103f),.902f+.11f*sin(8.32f*lustre+1.905f),.92f+.196f*sin(8.32f*lustre+4.7f));
  body=body*mix(V(1),nacre,.392f*scale);
  body+=V(.006f,.043f,.069f)*shimmer;
  body+=V(.061f,.047f,.021f)*(gauss((d+.191f)*19.f)+.37f*gauss((d-.032f)*29.f));
  float spots=0;
  if(x>28&&x<119){
   float s=(x-35.17f)*.1152f;
   int k=int(roundf(s));
   float m=grainHash(k,15);
   float pmx=8.68f*(s-k)+1.47f*(m-.5f);
   float pmy=angle*12.2f+3.62f+1.39f*noise(k,.62f);
   float R=len(pmx,pmy*1.24f);
   float w=(1.03f+.814f*m)*(.99f-.44f*ss(3,10,k));
   spots=ss(w+.311f,w-.52f,R+.695f*grit+.186f*hard)*ss(28.24f,32.62f,x);
   float pock=gauss((R-w)*4.73f);
   body=mix(body,hex(0x0b1e28),spots*.926f);
   body+=V(.101f,.105f,.088f)*(.31f*pock*scale);
   float other=gauss((pmx-.971f)*1.68f)*gauss((pmy-1.57f)*2.17f)*sat((.64f-m)*3.f);
   body*=1.f-.62f*other;
  }
  if(face){
    float r=len((x-11.31f)*.969f,z+1.36f);
    float eyeocket=gauss((r-4.79f+.053f*hard)*2.51f);
    float fanRib=.128f*sin(1.43f*z+2.11f*rough)+.1f*hard;
    float innerEdge=gauss((r-5.137f+fanRib)*5.21f)*ss(-3.06f,1.8f,z);
    float orbit=gauss((r-5.83f+fanRib)*2.83f)*ss(-2.86f,2.13f,z)*ss(19.42f,10.29f,x);
    float brow=gauss((z+5.84f-.299f*sin(.53f*x))*2.9f);
    float gcut=gauss((x-ga-.133f)*2.91f);
    float under=gauss((x-21.39f-.354f*z+.0337f*sq(z))*2.2f);
    float fan=gauss((x-17.f-.61f*z+.059f*sq(z))*2.681f);
    float a=gauss((z-3.15f-.344f*x-.04f*sin(.579f*x))*6.27f);
    float bronze=ss(-.5f,.6f,fb(x*.161f,z*.11f)+.4f*q);
    V plate=mix(hex(0x435960),hex(0xb5a787),bronze);
    plate=mix(plate,hex(0xd4c5aa),ss(.09f,.69f,q)*.87f);
    plate=mix(plate,hex(0x122f38),ss(-.139f,-.719f,q)*.94f);
    plate*=.876f+.27f*rough+.37f*grit+.052f*sin(1.41f*x-2*z);
    plate*=1-.218f*orbit;
    plate+=V(.079f,.127f,.146f)*(innerEdge*(.67f+.34f*rough));
    // The pearly operculum has very fine growth seams and traces of
    // red along two vessels. The edge is a lifting gill, never a decal.
    float cover=ss(12.49f,18.14f,x)*ss(ga+.317f,ga-1.72f,x);
    float stem=x-25.12f-.39f*z+.0471f*sq(z)-.19f*sinf(.92f*z+.861f);
    float seam=gauss((stem+.09f*rough)*12.04f);
    float twig=gauss((stem+.472f*(z-1.4f)-.152f*sin(1.47f*z))*13.4f)*ss(1.3f,4.13f,z);
    float twig2=gauss((z-4.37f-.71f*(x-20.34f)-.163f*hard)*13.5f)*ss(24.32f,21.37f,x);
    float vessel=sat((seam+.84f*twig+.53f*twig2)*cover*(.45f+.26f*hard+.36f*grit))*ss(-4.74f,-2.81f,z);
    float stipple=ss(.31f,.511f,noise(2.934f*x,2.351f*z)+.37f*grit);
    float green=gauss((x-20.991f-.34f*z+.04f*sq(z))*.358f);
    plate=mix(plate,V(.086f,.071f,.056f),.42f*cover*stipple+.21f*vessel);
    plate=mix(plate,hex(0x7e3431),vessel*.74f);
    plate=mix(plate,hex(0x35515a),ss(4.41f,-3.93f,z)*green*.48f);
    plate+=V(.03f,.12f,.198f)*(cover*gauss((z-2.81f+.074f*x+.11f*rough)*1.17f)*(.64f+.33f*hard));
    float gillR=gauss((x-19.41f-.323f*z+.049f*sq(z))*4.17f);
    float dent=gauss((z-5.18f-.11f*x-.31f*sin(x*.477f))*2.42f);
    float streaks=gauss((x-17.3f-.778f*z+.047f*sq(z))*.469f)*ss(.0f,6.1f,z);
    plate*=1.f-.242f*dent-.184f*gillR-.34f*streaks;
    plate+=V(.055f,.021f,.012f)*streaks;
    plate*=1.f-.64f*eyeocket-.187f*brow-.222f*under-.385f*fan-.139f*a;
    plate=mix(plate,hex(0x5d1b16),gcut*(operculum?.14f:.91f));
    plate+=V(.161f,.123f,.076f)*(gauss((x-ga+.57f)*3.86f)+.33f*gauss((x-17.44f-.61f*z+.06f*sq(z))*3.71f));
    float nostril=gauss((x-4.48f)*2.74f)*gauss((z+1.29f)*4.32f)+.91f*gauss((x-5.42f)*2.72f)*gauss((z+2.146f)*4.67f);
    float edgeNose=gauss((x-4.47f)*2.24f)*gauss((z+1.03f)*5.12f)+gauss((x-5.51f)*2.51f)*gauss((z+1.867f)*4.41f);
    plate+=V(.189f,.161f,.124f)*edgeNose;
    plate*=1.f-.966f*nostril;
    body=mix(plate,body,ss(ga+.125f,ga+1.01f,x));
    if(operculum)body*=.79f+.061f*sin(12.2f*f.uv.z+.2f*z)+.217f*f.uv.z;
  }
  body*=max(.15f,(1.f+.66f*scale*pat+.29f*grit-.24f*missing-.548f*lateralLine));
  float fern=ss(.219f,.581f,noise(x*2.22f,z*6.36f)-.171f*noise(x*4.19f,z*1.17f));
  body*=.86f-.38f*fern;
  float lateralStripe=gauss((q+.128f+.019f*rough)*11.7f);
  body+=V(.057f,.067f,.055f)*lateralStripe*scale;
  if(x<16.8f){
   float slit=z-Swim::slit(x);
   float pucker=gauss(slit*1.782f)*ss(16.8f,11.26f,x);
   body=mix(body,hex(0x5a4234),.89f*pucker);
   body+=V(.057f,.053f,.039f)*gauss((slit+.736f)*4.911f);
  }
  if(x>24.f&&x<49.f){
   float base=x-27.486f-.631f*(z-4.27f);
   float hollow=gauss((z-5.611f-.08f*(x-28.f))*1.29f)*gauss((base-2.07f)*.44f);
   float arcZ=z-(6.71f+.154f*(x-28.f)+.03f*rough);
   float underFin=ss(26.9f,29.3f,x)*ss(47.0f,34.3f,x)*ss(-.01f,.37f,base)*gauss((arcZ+.82f)*.521f);
   body*=1.f-.526f*hollow-.26f*underFin;
   body+=V(.12f,.094f,.044f)*gauss((base-1.42f)*5.17f)*gauss((z-6.91f)*.54f);
  }
  float nx=.063f*grit+scale*(.122f*cell-.119f*tucked+.133f*fwd+.097f*(pos-.58f)+.056f*missing);
  float nz=.044f*rough+scale*(.156f*cell2+.077f*v0+.049f*fwd);
  auto rib=rig.at(x);
  V sn=(n+rib.axis*nx+rib.wide*nz).unit();
  V wetn=(n+rib.axis*(.037f*grit+.021f*scale*cell)+rib.wide*(.024f*rough+.026f*scale*cell2)).unit();
  V R=reflect(-v,sn);
  V wet=reflect(-v,wetn);
  float ndl=sat(sn.dot(key));
  float steel=ss(-.89f,-.21f,d)*ss(.958f,.397f,d);
  V incident=mirror(R,.073f+.18f*missing);
  V diffuse=V(.338f,.42f,.53f)+V(1.282f,1.079f,.84f)*(ndl*visibility*.85f);
  V c=body*mix(diffuse,incident*1.494f,.49f+.184f*steel);
  float gl=expf(289.f*(R.dot(key)-1.f))*visibility;
  c+=V(1.157f,.951f,.663f)*gl*(.752f+.23f*scale);
  float coat=fresnel(wetn.dot(v)),reflectance=coat*(.78f+.181f*rough+.059f*fine);
  c+=(windows(wet,.097f)*.53f+mirror(wet,.086f)*.76f)*reflectance;
  float leftHot=gauss((wet.x+.601f)*7.63f)*gauss((wet.y+.701f)*12.87f)*ss(-.47f,.31f,wet.z);
  c+=V(1.196f,1.121f,.923f)*leftHot*visibility;
  if(face){
    float crown=ss(15.66f,19.61f,x)*ss(32.f,27.7f,x);
    c*=1.f-.178f*crown;
    c+=V(.031f,.063f,.077f)*gauss((z-2.68f+.11f*x+.1f*rough)*1.58f)*crown;
  }
  c+=V(.207f,.339f,.384f)*(.014f*ink+.043f*edge);
  float reflectedRail=ss(11.f,48.f,rig.rise);
  if(reflectedRail>.0f){
    float gilt=gauss((wet.y+.23f-.321f*wet.x)*6.83f);
    float band=gauss((wet.y-.12f+.133f*wet.x)*21.1f);
    c+=V(.69f,.449f,.199f)*reflectedRail*(.112f*gilt+.148f*band)*(.714f+.34f*rough);
    float sweep=gauss((wet.y+.44f-.286f*wet.x)*6.77f);
    float sliver=gauss((wet.y+.517f-.302f*wet.x)*29.86f);
    float scintilla=ss(.17f,.53f,rough*.51f+grit+cell*.56f);
    c+=V(.82f,.962f,1.123f)*reflectedRail*(.221f*sweep+.163f*sliver+.071f*scintilla*scale);
    c+=V(.082f,.108f,.131f)*reflectedRail*(.17f+1.214f*sq(edge));
    c*=1+.11f*reflectedRail;
  }
  c*=.261f+.739f*water;
  return c;
 }
 V finish(const Fragment& f,V view,V through=V(.033f,.018f,.013f),bool reflected=false)const{
  V n=f.n;
  if(n.dot(view)<0)n=-n;
  float vis=reflected?.32f:keyMap.visible(f.p);
  if(f.type==Tissue::flank||f.type==Tissue::cheek)return flank(f,n,view,vis);
  if(f.type==Tissue::iris)return eye(f,n,view);
  if(f.type==Tissue::socket){
    float r=len(f.uv.x,f.uv.y);
    return mix(hex(0x06090a),hex(0x778180),ss(.839f,1.088f,r))*(.689f+.42f*sinf(8.9f*f.uv.x+.13f))+
           windows(reflect(-view,n),.069f)*(.72f*fresnel(n.dot(view)));
  }
  if(f.type==Tissue::lip){
    float u=f.uv.z,l=abs(u-.5f),k=ss(.088f,.426f,l);
    float x=f.uv.x;
    float rim=gauss((l-.351f)*19.9f);
    float fine=noise(x*6.23f,u*4.32f);
    V c=mix(hex(0x21151a),hex(0x6e5941),k);
    c=mix(c,hex(0xaba289),ss(.237f,.487f,l)*(.71f+.47f*fine));
    c+=V(.116f,.107f,.099f)*rim*(.849f+.57f*fine);
    c*=.87f+.31f*fine+.28f*gauss((u-.811f)*4.0f);
    return c*(.648f+.48f*vis)+windows(reflect(-view,n),.061f)*(.488f*fresnel(n.dot(view))*k);
  }
  if(f.type==Tissue::weed)return kelp(f,n,view);
  return membrane(f,n,view,through);
 }
};
} // namespace brine
