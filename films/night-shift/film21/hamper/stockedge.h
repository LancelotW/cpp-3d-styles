#pragma once
// At an in-focus knife edge in front of much softer detail the near
// surface can be two hundred times thinner than the depth break. Integrate
// the elongated footprint of that edge along its own projected tangent.
// This is for the unprinted cut edge, well outside the lettering.
inline void integrateCut(const World& plate,const vector<float>& depths,vector<V>& source,
                         vector<V>& dest,vector<float>& coverage){
 int w=plate.w,h=plate.h;
 if(w<425)return;
 fill(coverage.begin(),coverage.end(),0.f);
 dest=source;
 auto read=[&](float x,float y){
   x=clamp(x,0.f,w-1.01f);y=clamp(y,0.f,h-1.01f);
   int i=int(x),j=int(y),k=j*w+i;float a=x-i,b=y-j;
   return mix(mix(source[k],source[k+1],a),mix(source[k+w],source[k+w+1],a),b);
 };
 for(int leaf:{0,3})for(int edge=0;edge<4;edge++){
  auto project=[&](float t){
   float u=edge<2?edge:t,v=edge<2?t:edge-2;
   V q=plate.cam.project(plate.paperPoint(u,v,leaf));
   return V((q.x+.5f)*w/plate.W-.5f,(q.y+.5f)*h/plate.H-.5f,q.z);
  };
  int divisions=64;
  V a=project(0);
  for(int j=1;j<=divisions;j++){
   V b=project(j/float(divisions));
   float size=(b-a).xy().len();
   if(size<.2f){a=b;continue;}
   V along=(b-a).xy()/size;
   float across=min(4.65f,.73f+1.48f*w/1000.f);
   int lo=max(0,int(min(a.y,b.y)-across)),hi=min(h-1,int(max(a.y,b.y)+across+1));
   int left=max(0,int(min(a.x,b.x)-across)),right=min(w-1,int(max(a.x,b.x)+across+1));
   for(int i=lo;i<=hi;i++)for(int u=left;u<=right;u++){
    V d=V(u,i)-a.xy();float t=d.dot(along);
    if(t<-.42f||t>size+.42f)continue;
    float r=fabsf(along.x*d.y-along.y*d.x);
    float alpha=.91f*ss(across,.48f*across,r);
    int k=i*w+u;
    if(alpha<=coverage[k]||depths[k]<mix(a.z,b.z,t/size)-5.f)continue;
    V sum=source[k];float weight=1;
    for(int s=1;s<=8;s++){
     float q=s*.68f;
     float a=1.f-.79f*sq(s/8.f);
     V t=along*q;
     sum+=(read(u+t.x,i+t.y)+read(u-t.x,i-t.y))*a;weight+=2*a;
    }
    coverage[k]=alpha;dest[k]=mix(source[k],sum/weight,alpha);
   }
   a=b;
  }
 }
 dest.swap(source);
}
