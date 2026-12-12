// One strip of water seen in transmission against canvas or gold.
// Surface reflection is an off-centre highlight splitting into two windows.
// A section much narrower than the film grain is integrated over a pixel.
void filament(V a,V b,float radius,float strength,float blur=0){
 if(strength<.008f||radius<.051f)return;
 V p=cam.proj(a),q=cam.proj(b);
 if(p.z<1||q.z<1)return;
 V vec=(q-p).xy();
 float lens=cam.f*2.f/(p.z+q.z);
 float rr=radius*lens;
 if(rr<.034f)return;
 float soft=abs(cam.focus-(p.z+q.z)*.5f)*.00072f*cam.scale+blur*lens;
 float r=max(.56f,rr+.24f*soft);
 float span=r+1.02f;
 int x0=max(0,int(min(p.x,q.x)-span)),x1=min(image.w-1,int(max(p.x,q.x)+span));
 int y0=max(0,int(min(p.y,q.y)-span)),y1=min(image.h-1,int(max(p.y,q.y)+span));
 if(x1<x0||y1<y0)return;
 float s2=vec.dot(vec),inv=1.f/(s2+.0001f);
 V side=V(-vec.y,vec.x)/sqrtf(s2+.0001f);
 if(side.y>0)side=-side;
 float a0=strength*min(1.f,rr/max(.58f,r))*(1-.12f*dark);
 float m=max(.38f,r),shake=ss(1.1f,3.2f,soft);
 float white=.72f-.17f*side.x+.12f*side.y;
 for(int j=y0;j<=y1;++j)for(int i=x0;i<=x1;++i){
   V off(i-p.x,j-p.y);
   float u=sat(off.dot(vec)*inv);
   V delta=off-vec*u;
   float d2=delta.dot(delta);if(d2>span*span)continue;
   float s=clamp(delta.dot(side)/m,-1.f,1.f);
   float gap=r-sqrtf(d2);
   float area=ss(-.65f,.57f,gap);
   int k=i+j*cam.W;
   V back=get(i-side.x*s*r*1.49f,j-side.y*s*r*1.49f);
   float key=gauss((s-.48f)*(4.6f-shake*1.56f))*(.52f+white);
   float lower=gauss((s+.638f)*4.09f)*.427f;
   V coat=V(.21f,.34f,.45f)*(.32f+.41f*sq(s))+V(1.f,.995f,.913f)*key
        +V(.89f,.597f,.321f)*lower;
   if(r<.8f)coat=mix(V(.49f,.72f,.91f)*.515f,coat,.35f);
   V out=coat+back*V(.63f,.775f,.875f)*(.935f-.59f*sq(s));
   image.rgb[k]=mix(image.rgb[k],out,a0*area);
 }
}
