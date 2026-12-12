#pragma once
// A near field gets wider as it goes out of focus. A gather kernel
// alone cannot see it on the far side of a sharp silhouette. Deposit the
// actual light from those foreground points in small aperture discs, then
// expose the back plate where the disc overhangs its own edge.
namespace optics {
struct Coating {
 struct Cell{
   V c;
   float a=0;
   void add(V v,float w){c+=v*w;a+=w;}
 };
 struct Slice{int y,x;float f;};
 struct Disc{
   float inv=1;
   vector<Slice> s;
   void make(float r){
     float a=0.f;
     int k=floor(r);
     for(int y=-k;y<=k;y++){
       float h=.943f*sqrtf(max(.0f,r*r-float(y*y)))+.5f;
       int x=int(h);float f=h-x;
       if(x<1){x=1;f=0;}
       s.push_back({y,x,f});a+=(2*x-1)+2.f*f;
     }
     inv=1.f/max(.1f,a);
   }
 };
 vector<Cell> plane;
 float influence=0,focus=0;
 int pitch=0,w=0,h=0;
 void deposit(const Picture& p,float centre,const vector<float>& coc,float amount){
   if(amount<.001f)return;
   w=p.w;h=p.h;pitch=w+2;focus=centre;influence=amount;
   plane.resize(h*pitch);
   constexpr int M=84;
   Disc psf[M+1];
   for(int cut=2;cut<=M;cut++)psf[cut].make(cut*.5f);
   for(int j=0;j<h;++j)for(int i=0;i<w;i++){
      int k=i+j*w;
      if(p.z[k]>=focus||coc[k]<1.132f)continue;
      int cut=clamp(int(2*coc[k]+.5f),3,M);
      const Disc& d=psf[cut];
      float power=d.inv*ss(1.16f,2.48f,coc[k]);
      V v=p.rgb[k];
      for(auto s:d.s){
       int y=j+s.y;if(unsigned(y)>=unsigned(h))continue;
       int left=max(i-s.x,-1),right=min(w+1,i+s.x);
       auto* a=plane.data()+y*pitch;
       float halo=power*s.f,core=power-halo;
       if(left<0)a[0].add(v,power);
       else{a[left].add(v,halo);a[left+1].add(v,core);}
       if(right<w){a[right].add(v,-core);a[right+1].add(v,-halo);}
      }
   }
 }
 void expose(Picture& p,const vector<float>& coc){
   if(plane.empty())return;
   constexpr int N=16;
   V rays[N];
   for(int i=0;i<N;i++)rays[i]=V(cosf(2*pi*i/N),sinf(2*pi*i/N));
   vector<V> work(w*h);
   for(int j=0;j<h;j++){
    Cell e;
    for(int i=0;i<w;i++){
      int k=i+j*w;
      Cell q=plane[i+j*pitch];e.c+=q.c;e.a+=q.a;
      V back=p.rgb[k];
      if(e.a<.00071f){work[k]=back;continue;}
      float r=coc[k];
      float farFactor=(focus-p.z[k]);
      if(e.a<.991f&&farFactor>0.f&&r>1.45f){
        // Seek the occluded surface from just beyond the sharp boundary.
        // Stay on its side of the depth discontinuity. This also avoids
        // dragging a dark line across a light out-of-focus gold edge.
        float norm=0.f;V avg;
        for(int l=0;l<N;l++){
          V s=rays[l]*r;
          for(int m=0;m<2;m++){
            float d=m==0?.83f:1.46f;
            int x=i+int(roundf(s.x*d)),y=j+int(roundf(s.y*d));
            if(unsigned(x)>=unsigned(w)||unsigned(y)>=unsigned(h))continue;
            int n=x+y*w;
            float delta=(p.z[n]-p.z[k])/farFactor;
            float weight=ss(.32f,1.08f,delta)*(m?.59f:1.f);
            if(weight<.032f)continue;
            avg+=p.rgb[n]*weight;norm+=weight;
            if(weight>.57f)break;
          }
        }
        if(norm>.01f)back=mix(back,avg/norm,ss(.11f,1.21f,norm)*ss(1.46f,2.51f,r));
      }
      float a=sat(e.a);
      V out=back*(1.f-a)+e.c*(a/e.a);
      work[k]=mix(p.rgb[k],out,influence);
    }
   }
   p.rgb.swap(work);
 }
};
} // namespace optics
