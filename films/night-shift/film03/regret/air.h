// Loose fibres move with the sheet. Store the neutral registration once and
// always work outwards from it so a cut can be requested at any time.
int paperBase=0;
bool displaced=false;
vector<vector<V>> neutral;
void memorise(World&w){
 paperBase=w.meshes.size();
 w.proof();
 for(int i=paperBase;i<(int)w.meshes.size();i++){
  auto& p=neutral.emplace_back();
  for(auto &v:w.meshes[i].v)p.push_back(v.p);
 }
}
void restorePaper(World&w){
 if(!displaced)return;
 for(int i=paperBase;i<w.staticCount;i++){
  auto&m=w.meshes[i];auto&q=neutral[i-paperBase];
  for(int j=0;j<(int)m.v.size();j++)m.v[j].p=q[j];
  if(i==paperBase)m.normals();
 }
 displaced=false;
}
void flutter(World&w,float f){
 displaced=true;
 float gust=breathOut(f);
 float kick=gauss((f-191.6f)/2.35f);
 float ruffle=gauss((f-205.74f)/3.68f);
 float edge2=gauss((f-230.f)/7.41f);
 float drag=gauss((f-311.4f)/2.68f);
 float load=gauss((f-281.35f)/2.9f),retreat=gauss((f-294.8f)/2.87f);
 float fold=gauss((f-350.f)/3.31f);
 for(int i=paperBase;i<w.staticCount;i++){
  auto &m=w.meshes[i];auto &q=neutral[i-paperBase];
  for(int j=0;j<(int)m.v.size();j++){
   V p=q[j];float x=p.x,y=p.y;
   float hem=ss(108,194.1f,x);
   float upper=ss(21,-111,y),lower=ss(17,127,y);
   float t=f+.042f*y-.013f*x;
   float whisper=(3.44f+2.33f*sinf(.58f*t)+1.61f*sinf(.96f*t))*gust;
   float flutter=whisper*(1.11f*upper+.42f*lower)+ruffle*(5.92f+2.1f*sinf(.36f*t))*(.4f+.6f*upper)
    +(2.04f+.64f*sinf(.77f*t))*edge2*lower+fold*(4.11f+.89f*cosf(.51f*t))*lower;
   float rise=hem*max(0.f,flutter)+kick*gauss((x-71.f)/42.4f)*gauss((y-41.f)/61.f)*2.84f;
   rise+=load*ss(-68.f,-129.f,y)*gauss((x-28.f)/58.4f)*4.26f;
   rise+=retreat*hem*gauss((y-16.f)/58.4f)*5.12f;
   rise+=drag*gauss((x-82.f)/37.4f)*gauss((y+38.f)/42.1f)*2.07f;
   m.v[j].p=p+V(-.017f*sq(rise),.003f*rise*y/20.f,rise);
  }
  if(i==paperBase)m.normals();
 }
}
// A large window above the right shoulder supplies part of the room fill.
// First the hair enters the light, then the weight of the shoulder. The
// penumbra narrows as she bends down. The low sunlight still gets through.
V passingShadow(const Fragment &g,V light,float f){
 if(f<119.f||f>=365.f)return light;
 float sigh=ss(120,153,f)-ss(166.2f,194,f);
 float bend=ss(198.4f,226.7f,f)-ss(234.3f,257.64f,f);
 float reach=ss(244.95f,277.8f,f)-ss(295.4f,318.1f,f);
 float check=ss(309,331,f)-ss(340.65f,365.f,f);
 float ahead=.73f*sigh+bend+.41f*reach+.88f*check;
 V p=g.p;
 float k=ss(.0f,1.f,ahead);
 if(k<.0001f||p.x<-215.f)return light;
 float z=p.z-deck;
 float x=p.x-.33f*z,y=p.y-.121f*z;
 float dx=258.f-143.f*ahead+5.38f*catchBreath(f)+4.69f*sinf(f*.053f);
 float dy=-219.f+125.f*ahead+.077f*z+9.f*sinf(.073f*f)+22.f*check;
 V t=V(x-dx,y-dy).rot(-.36f);
 float edge=26.f-11.f*ahead+.034f*max(0.f,z);
 float hair=ss(104.f+edge,104.f-edge,len(.937f*t.x,1.092f*t.y));
 float knot=ss(36.f+edge,36.f-edge,len(t.x+93.f,t.y+26.f));
 float collar=ss(123.f+edge,123.f-edge,len(.83f*(t.x-129.f),.537f*(t.y-66.f)));
 float sh=1-(1-hair)*(1-knot)*(1-collar);
 float sky=k*sh*ss(199,107,z);
 return light*mix(V(1),V(.404f,.477f,.612f),sky);
}
