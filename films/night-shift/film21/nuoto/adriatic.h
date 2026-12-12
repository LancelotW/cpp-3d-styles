// Late afternoon at the water's edge. A second reversible camera sees the
// same set, characters, flags and sky in the reflection. Main and bounce
// passes use the same survey of the sun and the same movable cutting flags.
namespace stage {
#include "optics.h"
#include "deck.h"
static V sun=unit({-.51f,.78f,-.36f});
static bool closeAtlas=false;
static float realWidth;
inline V linear(V c){
    c=c/255.f;return c*c*(V{.819f,.819f,.819f}+c*.181f);
}
inline V tint(float k){return {k,k,k};}
inline V positive(V c){return {max(0.f,c.x),max(0.f,c.y),max(0.f,c.z)};}
inline float satLum(V p){return dot(p,{.221f,.706f,.073f});}
inline float sq4(float x){float a=x*x;return a*a;}
inline float pow5(float k){return sq4(k)*k;}
inline V seaSky(V o,V d){
   // Broad, sunlit limestone coast. The blue behind the umbrellas gets
   // slightly milkier in the last few degrees above the Adriatic.
   d=unit(d); float y=d.y,t=cam.cue.t;
   float mu=sat(dot(d,sun));float haze=pow5(sat(1.02f-1.71f*abs(y)));
   float a=atan2f(d.z,d.x);
   float m=grain(3.4f*a+15,2.14f)+.56f*grain(11.6f*a,117.45f)+.21f*grain(33.f*a,17.14f)+.11f*grain(61.f*a,84.1f);
   float headland=(.041f+.019f*m)*(.37f+.63f*step(-.89f,-.13f,-d.x))*step(-.28f,.33f,d.z-.33f*d.x);
   if(y>=-.0004f){
      V zenith=mix({.302f,.693f,1.015f},{.059f,.309f,.613f},step(.043f,.735f,y));
      V sky=mix(zenith,{1.086f,1.196f,1.148f},haze*.82f);
      sky+=V{1.11f,.85f,.55f}*(.33f*mu*mu*mu+1.4f*powf(mu,47)+9*powf(mu,1700));
      if(y<headland){
          float rr=grain(a*57.f,y*38.f);
          return mix({.283f,.452f,.518f},{.687f,.711f,.609f},.37f*rr+.31f*step(.015f,.041f,y));
      }
      // Slow cloud banks are three octaves of warped water vapour,
      // contoured by a second low light field. No static sky plates.
      float h=1/(.187f+y),u=d.x*h+3.81f+ t*.00208f,v=d.z*h;
      float n=grain(u*2.766f,v*2.766f)*.56f+grain(u*6.113f,v*6.113f)*.263f+grain(u*12.191f,v*12.191f)*.12f+grain(u*24.51f,v*24.51f)*.057f;
      float cotton=step(.565f,.759f,n+.064f-y*.183f)*step(.012f,.131f,y);
      sky=mix(sky,mix({1.394f,1.333f,1.18f},{.931f,.974f,.992f},step(.57f,.79f,n)),.891f*cotton);
      return sky;
   }
   float q=max(0.f,(-5-o.y)/y);V p=o+d*q;
   float n=grain(.062f*p.x+.075f*t,.527f*p.z-.13f*t);
   float b=grain(.344f*p.x-.21f*t,1.79f*p.z-.093f*t);
   float r=grain(.889f*p.x-.293f*t,4.11f*p.z+.181f*t);
   float frost=step(.709f,.877f,.64f*b+.231f*n+.173f*r)*step(425.f,33.f,q);
   V water=mix({.005f,.133f,.186f},{.039f,.318f,.411f},.61f*n+.39f*b)*(.92f+.16f*r);
   return mix(water,{.146f,.397f,.511f},haze*.74f)+V{.941f,.839f,.713f}*frost;
}
struct MirrorView{
 V o,r,u,d;
 float focal=1;
 int W=0,H=0;
 V axis(V p)const{V q=p-o;return {dot(q,r),dot(q,u),dot(q,d)};}
 V project(V q)const{float s=1/q.z;return {W*.5f+q.x*focal*s,H*.5f-q.y*focal*s,s};}
 V direction(float x,float y)const{return d+(r*(x-W*.5f)+u*(H*.5f-y))/focal;}
};
static MirrorView primary,mirror;
static Buffer body,reflect;
static vector<V> image,reflection;
static bool doReflect=false;
void exposeMesh(Buffer& b,const MirrorView& v,bool reflected){
    constexpr float near=.071f;
    float halfx=.5f*v.W/v.focal,halfy=.5f*v.H/v.focal;
    for(int id=0;id<int(mesh.size());id++){
       auto&f=mesh[id];
       if(reflected && cam.cue.shot==AIR && (f.layer==STAR || f.layer==PLAYERS))continue; // actors are traced directly in the surface
       if(reflected&&(max(max(f.a.y,f.b.y),f.c.y)<.001f||f.layer==LUSTRE))continue;
       // The underwater plate sees dry objects only in the optical window
       // at the surface. These faces belong to the second camera alone.
       if(!reflected&&(cam.cue.shot==DEEP||cam.cue.shot==FOAM)&&min(min(f.a.y,f.b.y),f.c.y)>=0.f)continue;
       // Remove the submerged part of a face before reflection, even for
       // the long retaining wall whose coping projects above the water.
       if(reflected&&min(f.a.y,min(f.b.y,f.c.y))<.001f){
           V in[3]={f.a,f.b,f.c},p[5],clip[8]; int j=0;
           for(int n=0;n<3;n++){
              V a=in[n],b=in[(n+1)%3];bool h=a.y>=.001f,bh=b.y>=.001f;
              if(h)p[j++]=v.axis(a);
              if(h!=bh)p[j++]=v.axis(mix(a,b,(.001f-a.y)/(b.y-a.y)));
           }
           int count=0;for(int n=0;n<j;n++){
              V a=p[n],k=p[(n+1)%j];
              if(a.z>=near)clip[count++]=v.project(a);
              if((a.z<near)!=(k.z<near))clip[count++]=v.project(mix(a,k,(near-a.z)/(k.z-a.z)));
           }
           for(int n=2;n<count;n++)b.scan(clip[0],clip[n-1],clip[n],id);
           continue;
       }
       V x=v.axis(f.a),y=v.axis(f.b),z=v.axis(f.c);
       float far=max(x.z,max(y.z,z.z));
       if(far<=near)continue;
       float rx=far*halfx,ry=far*halfy;
       if(min(x.x,min(y.x,z.x))>rx||max(x.x,max(y.x,z.x))< -rx||min(x.y,min(y.y,z.y))>ry||max(x.y,max(y.y,z.y))< -ry)continue;
       if(min(x.z,min(y.z,z.z))>near)b.scan(v.project(x),v.project(y),v.project(z),id);
       else {
           V a[3]={x,y,z},cp[5];int count=0;
           for(int i=0;i<3;i++){
             V h=a[i],k=a[(i+1)%3];
             if(h.z>=near)cp[count++]=v.project(h);
             if((h.z<near)!=(k.z<near))cp[count++]=v.project(mix(h,k,(near-h.z)/(k.z-h.z)));
           }
           for(int i=2;i<count;i++)b.scan(cp[0],cp[i-1],cp[i],id);
       }
    }
}
float solar(V p){return keymap.sample(p,Y,sun.y,false);}
inline float visibility(V p,V n,float ndl,bool hero){
    if(ndl<=.0001f)return 0;
    if(closeAtlas&&hero){
       V e=p-solo.c;float dist=max(abs(dot(e,solo.u)),abs(dot(e,solo.r)))*solo.scale;
       if(dist<(solo.cen-16))return solo.sample(p,n,ndl,true);
    }
    return keymap.sample(p,n,ndl,false);
}
V dress(const Face&f,V p,V ray,V n,float z,float occ,bool second){
    Mat m=f.mat.kind;
    V albedo=linear(f.mat.rgb);
    if(m==LIGHT)return albedo*2.07f;
    const bool skin=(m==SKIN||m==WETSKIN);
    bool actor=f.layer==STAR||f.layer==PLAYERS||f.layer==FACES;
    float ndl=dot(n,sun);
    bool tiled=footlight.live&&f.layer==HALL&&abs(p.y-footlight.floor.y)<.0027f&&n.y>.79f;
    float v=visibility(p,n,ndl,actor||tiled);
    float front=sat(dot(-ray,n));
    float facing=sat(n.y*.5f+.5f);
    float shine=pow5(1-front);
    float lum=satLum(albedo);
    float rough=surface[m].rough,grainPower=surface[m].grain;
    // Textures are dyed into the relief, with separate linen warps,
    // mottled enamel and worn metal. Skin detail lives in its own coordinates.
    float co=0;
    if(!second && !skin && z<62.f){
       float nx=abs(n.x),ny=abs(n.y),nz=abs(n.z);
       float a=(nx>nz&&nx>ny)?p.z:p.x,b=(ny>nx&&ny>nz)?p.z:p.y;
       float scale=cam.lens/max(z,.1f),lo=step(35,245,scale);
       float g=grain(5.31f*a+.23f*p.y,5.31f*b+p.x*.24f)-.5f;
       float lim=step(168,745,scale);
       float strand=grain(a*193.7f+.41f*g,b*181.1f)-.5f;
       co=.46f*g+.49f*(grain(a*37.7f,b*33.8f)-.5f)+lo*.881f*strand;
       if(m==LINEN||m==WOOL||m==SILK||m==VELVET){
          float fibre=(grain(a*515.f,b*81.f)-.5f)*.89f+(grain(a*84.f,b*503.f)-.5f)*.76f;
          co+=lim*fibre+.36f*lo*(grain(152*a,37*b)-.5f);
       }
       if(m==WOOD||m==PAINT||m==IVORY){
          float tool=grain(a*43.8f+.71f*g,b*4.1f+.53f*p.x);
          if(m==WOOD)co+=1.1f*tool-.64f;

       }
       if(m==LEATHER||m==VARNISH)co+=lo*.53f*strand;
       albedo=albedo*max(.51f,1+co*grainPower*1.41f);
    }
    float oc=1-min(.768f,occ*(actor?.87f:.52f));
    V hemi=mix({.268f,.204f,.154f},{.287f,.403f,.557f},facing);
    // Skylight and reflected light from outside the pool. Faces keep a core
    // and an edge even in the cool shade of the stopwatch stand.
    V q={-p.x*.061f,-.5f,-p.z*.129f};
    float pool=sat(dot(n,unit(q)))*step(25.f,4.f,len(V{p.x,p.y*2.f,p.z}));
    hemi+=V{.003f,.113f,.125f}*(pool*.82f);
    if(actor)hemi+=V{.099f,.074f,.054f}*(.24f+.76f*front);
    V key={1.156f,1.038f,.843f};
    if(skin||m==IVORY){
      float wrap=.175f;
      float kiss=sat(dot(n,unit(V{.612f,.29f,.74f})));
      hemi+=V{.197f,.101f,.061f}*kiss+V{.17f,.087f,.049f}*(1-v)*sat(ndl+.15f);
      ndl=(ndl+wrap)/(1+wrap);
    }
    float aoFloor=(1.f-.24f*step(.55f,.11f,p.y)*step(.926f,-.33f,n.y));
    V c=albedo*(hemi*(oc*aoFloor)+key*(v*sat(ndl)*(.78f+.22f*oc)));
    V r=n*(2*front)+ray;
    float halfSun=sat(dot(n,unit(sun-ray)));
    if(m==BRASS||m==LACQUER||m==GLASS||m==VARNISH||m==LEATHER){
       V specColour=m==BRASS?albedo:V{.934f,.969f,1.0f};
       float curve=step(.01f,.156f,r.y);
       float hard=powf(halfSun,(m==GLASS||m==BRASS?278.f:102.f));
       float pen=powf(halfSun,24.f);
       float skyBand=step(-.12f,.107f,r.y)*step(.24f,.095f,r.y);
       float w=surface[m].shine;
       V environment=mix({.139f,.096f,.066f},{.293f,.589f,.862f},curve);
       float strip=step(.974f,.998f,dot(unit(V{.75f,.14f,-.66f}),r));
       environment+=V{1.15f,1.043f,.906f}*(skyBand*(.369f+.317f*grain(11.3f*r.x,4.87f*r.z))+.637f*strip);
       if(m==BRASS)c*=.522f;
       c+=specColour*(environment*((w*(m==GLASS?.144f:m==LEATHER?.554f:.739f)+shine*.58f)*oc)+key*(sat(v+.043f)*(hard*5.07f+pen*.286f)*w));
    }else{
       float high=powf(halfSun,rough*1.681f);
       c+=key*(high*surface[m].shine*v*.76f);
       float back=step(.571f,.971f,dot(unit(V{.817f,.326f,.46f}),n));
       c+=V{1.26f,1.18f,1.091f}*((surface[m].fuzz+.017f)*(.071f+shine)*oc*(.56f+back));
       if(m==HAIR)c+=V{.191f,.114f,.058f}*(back*shine*oc);
    }
    if(skin){
        // Two broad return paths, warm from the striped awning and cool
        // from water and sky. Longer red wavelengths travel farther
        // in the surface layer. Keep the warm penumbra under the brows.
        float scatter=(1-oc)*.92f+.12f*sat(1-v);
        float rim=powf(1-front,2.8f)*oc;
        c+=albedo*V{.198f,.061f,.028f}*scatter;
        c+=V{.080f,.034f,.012f}*rim;
        float sky=step(-.29f,.43f,r.y);
        float wet=m==WETSKIN;
        V glint=mix(V{.102f,.124f,.154f},V{.42f,.61f,.79f},sky);
        float collar=step(-.135f,.019f,r.y)*step(.117f,.024f,r.y);
        float shoulder=powf(sat(dot(r,unit(V{-.38f,.50f,.79f}))),7.f);
        // A cool, broad return through a fine water film and a smaller,
        // sharper lobe at grazing incidence. Avoid painting a fixed white
        // band around every shoulder and cheek. The balance travels with
        // the surface normal even through a hard turn.
        float exposed=step(-.6f,.73f,n.y);
        float spec=powf(halfSun,wet?185.f+165.f*exposed:57.f);
        float soft=powf(halfSun,30.f);
        c+=glint*((.009f+.035f*shoulder+.125f*rim)*(.50f+.5f*facing)*oc);
        if(wet){
           c+=glint*(.016f+.151f*rim+.021f*shoulder+.025f*collar)*oc;
           c+=V{1.25f,1.18f,1.07f}*(sat(v+.009f)*oc*((.175f+.186f*rim+.023f*exposed)*spec+.041f*soft));
           c+=V{.034f,.061f,.085f}*(pool*rim*oc);
        }else c+=key*(.018f*v*spec);
    }
    if(tiled)c*=footlight.shade(p);
    if(z>14.f)c=mix(c,{.832f,.964f,.999f},min(.7f,(z-14.f)*.00363f));
    return positive(c);
}
V lookup(const vector<V>&l,int w,int h,float x,float y){
   x=std::clamp(x,0.f,w-1.005f);y=std::clamp(y,0.f,h-1.005f);int i=int(x),j=int(y);float a=x-i,b=y-j;
   auto p=l.data()+j*w+i;return mix(mix(p[0],p[1],a),mix(p[w],p[w+1],a),b);
}
C sampleMirror(V p,V dir){
    if(!doReflect)return seaSky(p,dir);
    V w=p-mirror.o;float l=max(.01f,len(w));
    // Use the actual hit point to anchor the glints. A change in normal
    // bends the path above the pool independently of its position.
    V ideal=unit(w);
    V h=unit(ideal*.265f+dir*.735f);
    float dotD=dot(h,mirror.d);
    if(dotD<=.025f)return seaSky(p,h);
    float f=mirror.focal/dotD;
    float x=mirror.W*.5f+f*dot(h,mirror.r)-.5f,y=mirror.H*.5f-f*dot(h,mirror.u)-.5f;
    if(x<0||y<0||x>=mirror.W-1||y>=mirror.H-1)return seaSky(p,h);
    return lookup(reflection,mirror.W,mirror.H,x,y);
}
C submerged(V p,C fallback){
    V v=primary.axis(p);if(v.z<.04f)return fallback;V s=primary.project(v);
    int i=int(s.x),j=int(s.y);
    if(i<0||i>=primary.W||j<0||j>=primary.H)return fallback;
    int k=i+j*primary.W;
    if(body.ids[k]<0||body.z[k]<=0)return fallback;
    V q=primary.o+primary.direction(i+.5f,j+.5f)/body.z[k];
    if(q.y>0)return fallback;
    return image[k];
}
void exposeMirror(){
   bool below=cam.o.y<0;
   int W=std::clamp(cam.w/2,248,958),H=int(W*float(cam.h)/cam.w+.5f);
   float focal=cam.lens*(float(W)/cam.W)*.753f;
   auto flip=[&](V p){if(!below)p.y=-p.y;return p;};
   mirror={flip(cam.o),flip(cam.r),flip(cam.u),flip(cam.d),focal,W,H};
   reflect.reset(W,H);
   exposeMesh(reflect,mirror,true);
   reflection.resize(W*H);
   for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++){
      V ray=mirror.direction(x+.5f,y+.5f);int id=reflect.ids[k];
      if(id<0){reflection[k]=seaSky(mirror.o,ray);continue;}
      float depth=1.f/reflect.z[k];V p=mirror.o+ray*depth;
      const Face& f=mesh[id];V n=faceNormal(f,p,ray);
      reflection[k]=dress(f,p,unit(ray),n,depth,0,true);
   }
}
}
