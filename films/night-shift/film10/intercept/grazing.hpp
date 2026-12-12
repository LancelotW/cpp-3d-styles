#pragma once
// At ground level, the two headlight directions can be within a degree
// of antiparallel to the viewing ray. Normalise their actual half vector
// before applying any visibility floor. A floor inside the half-vector
// identity turns the reflection of a small lamp into a large flat ellipse.
namespace tar {
inline float fifth(float x){return x*x*x*x*x;}
inline V shade(const Scene& s,const Hit& hit){
 if(!(s.shot=="jump"&&s.time>53&&s.time<54))return choice::scuff.treatment(hit,water::shade(s,hit));
 Hit h=hit;
 float nv=std::max(.00004f,dot(h.n,h.view));
 V estimate{};
 auto spec=[&](V v,V energy,float width){
  float dist=len(v);V d=v/std::max(.0001f,dist);float nl=dot(h.n,d);
  if(nl<=0)return;
  V ab=norm(d+h.view);
  float cosine=sat(dot(h.n,ab));
  float soft=sq(.021f)+sq(width);
  float distribution=soft/sq((1-cosine*cosine)+soft*cosine*cosine);
  float k=.0105f,geometry=nl/(4*(nl*(1-k)+k)*(std::max(nv,.021f)*(1-k)+k));
  float f=.0525f+.9475f*fifth(sat(1-dot(ab,d)));
  estimate+=energy*(f*std::min(415.f,.69f*distribution*geometry));
 };
 for(auto& l:s.lamps){
  V v=l.p-h.p;float d2=dot(v,v);
  if(d2>=sq(l.radius))continue;
  float fall=.95f*sq(1-d2/sq(l.radius))/(d2+.35f);
  spec(v,l.power*fall,.021f+.132f/sqrtf(.001f+d2));
 }
 spec(norm(h.r*.76f+V(0,.74f,0.f)-h.f*.31f),V(.052f,.091f,.157f),.24f);
 for(int i:{0,1}){
  auto &c=s.car[i];V p=c.local(h.p);
  if(p.z<1.72f||p.z>=98)continue;
  float z=std::max(0.f,p.z-1.88f),y=p.y-.674f-c.pitch*1.89f+(.054f-c.pitch)*z;
  float tail=sq(1-z*.0101f)*c.lights*smooth(1.72f,1.94f,p.z);
  for(float e:{-1.f,1.f}){
   V delta=c.point(e*(i?.586f:.582f),.677f+c.pitch*1.888f+c.roll*e*.584f,1.875f)-h.p;
   float d2=dot(delta,delta),x=p.x-e*(.583f+.027f*z);
   float v=sq(y/(.246f+.114f*z));
   float lobe=1/(1+sq(x/(.304f+.345f*z))+v);
   float hot=1/(1+sq(x/(.241f+.172f*z))+sq((y-.018f*z)/(.135f+.061f*z)));
   float power=tail*(67.f*lobe*lobe+116.f*hot*hot+1.03f/(1+.47f*v))/(d2+1.05f);
   spec(delta,(i?V(1,.942f,.806f):V(1,.89f,.69f))*power,.025f+.058f/sqrtf(.03f+d2));
  }
 }
 h.spec=estimate;
 return water::shade(s,h);
}
}
