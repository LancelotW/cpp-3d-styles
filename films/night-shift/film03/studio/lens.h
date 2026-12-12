 sample.assign(W*H,{});
 if(moving){
  for(int i=0;i<staticCount;i++)if(!meshes[i].group)raster<false>(meshes[i],key);
  back=sample;
  for(int i=0;i<(int)meshes.size();i++){
   auto&m=meshes[i];
   if(i<staticCount&&!m.group)continue;
   trajectory=i<int(advance.size())&&advance[i].size()==m.v.size()?advance[i].data():nullptr;
   raster<false>(m,key);
  }
  trajectory=nullptr;
 }else for(auto&m:meshes)raster<false>(m,key);
 vector<V> lit(W*H);
 vector<float> coc(W*H),depthPlane(W*H);
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int k=j*W+i;
  V col=shade(sample[k],i,j);
  lit[k]=col*ev;
  depthPlane[k]=sample[k].dep;
  float delta=fabsf(depthPlane[k]-focus);
  coc[k]=min(W*.019f,delta*blur*W*.00032f);
 }
 if(moving)exposure(lit,coc,W,H,ev);
 // Oversample crossing fine relief, then integrate a depth-aware ellipse on
 // the film plane. Minute near-field speculars retain their bright pupil.
 vector<unsigned char> out(w*h*3);
 vector<V> filmPlane(w*h);
 vector<float> blurMM(w*h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  float fx=(i+.5f)*W/w-.5f,fy=(j+.5f)*H/h-.5f;
  int ix=int(fx+.5f),iy=int(fy+.5f),k=j*w+i;
  V sum;float sw=0;
  for(int dj=-1;dj<=1;dj++)for(int di=-1;di<=1;di++){
   int xx=clamp(ix+di,0,W-1),yy=clamp(iy+dj,0,H-1);
   float a=max(.0f,1.27f-fabsf(xx-fx))*max(.0f,1.27f-fabsf(yy-fy));
   if(sample[xx+yy*W].dep+10.f<sample[ix+iy*W].dep)a*=.003f;
   sum+=lit[xx+yy*W]*a;sw+=a;
  }
  filmPlane[k]=sum/sw;blurMM[k]=coc[ix+iy*W]*(float(w)/W);
 }
 int w2=(w+1)/2,h2=(h+1)/2;
 vector<V> diffuse(w2*h2);
 for(int j=0;j<h2;j++)for(int i=0;i<w2;i++){
  V sum;
  for(int dj=-1;dj<3;dj++)for(int di=-1;di<3;di++){
   int x=clamp(2*i+di,0,w-1),y=clamp(2*j+dj,0,h-1);
   float weight=(di==-1||di==2?1:3)*(dj==-1||dj==2?1:3);
   float z0=blurMM[min(2*j,h-1)*w+min(2*i,w-1)];
   if(blurMM[x+y*w]<.6f*z0)sum+=filmPlane[min(2*j,h-1)*w+min(2*i,w-1)]*weight;
   else sum+=filmPlane[x+y*w]*weight;
  }
  diffuse[i+j*w2]=sum*(1.f/64.f);
 }
 constexpr int count=39;V disk[count];
 for(int p=0;p<count;p++){
  float a=2.39996323f*p,r=sqrtf((p+.5f)/count);
  disk[p]={r*cosf(a)*.86f,r*sinf(a)};
 }
 vector<V> resolved(w*h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int k=j*w+i;
  float radius=blurMM[k];V col=filmPlane[k];
  if(radius>.51f){
   V acc=col*.58f;float sum=.58f;
   for(int p=0;p<count;p++){
    V pt=disk[p]*radius;int xx=min(w-1,max(0,int(i+pt.x+.5f))),yy=min(h-1,max(0,int(j+pt.y+.5f)));
    int l=yy*w+xx;
    float wt=ss(radius*.13f,radius*.79f,blurMM[l]);
    V f=filmPlane[l];
    if(radius>3.3f && wt>.93f && blurMM[yy/2*2*w+xx/2*2]>radius*.76f)
      f=mix(f,diffuse[yy/2*w2+xx/2],.69f*ss(3.3f,11.f,radius));
    acc+=f*wt;sum+=wt;
   }
   col=acc/sum;
  }
  resolved[k]=col;
 }
 // A distant object may be seen through the blurred edge of the nearer
 // object. A two-sided approach prevents a sharp cut-out halo at the edge
 // of a far wicker strip or along the narrow, defocused tip of the thumb.
 // The front surface owns the iris diameter on both sides of an occlusion.
 for(int d: {1,2,4,8}){
  for(int pass=0;pass<2;pass++){
   int step=pass?d*w:d;
   for(int j=0;j<h;j++)for(int i=0;i<w;i++){
    int k=j*w+i,c=pass?j:i,limit=pass?h:w;
    V v=resolved[k];
    if(c<d||c+d>=limit){filmPlane[k]=v; continue;}
    float nearDepth=depthPlane[k];
    float z0=depthPlane[k-step],z1=depthPlane[k+step];
    float mask=ss(.63f*d,4.5f*d,max(abs(z0-nearDepth),abs(z1-nearDepth)));
    if(mask<.01f){filmPlane[k]=v;continue;}
    for(int off:{-step,step}){
      int l=k+off;
      float circle=blurMM[nearDepth<depthPlane[l]?k:l];
      float k0=(d==1?.123f:0.f);
      float strength=mask*(k0+(.242f-k0)*ss(d*1.13f,d*3.1f,circle));
      v+=(resolved[l]-resolved[k])*strength;
    }
    filmPlane[k]=v;
   }
   resolved.swap(filmPlane);
  }
 }
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int k=j*w+i;
  V col=resolved[k];
  float u=i/float(w)-.5f,v=j/float(h)-.5f;
  float vig=1.f-(hanging?.24f:.205f)*(sq(u*1.65f)+sq(v*1.56f));
  col*=powf(vig,1.85f);
  float d=grainHash(i,j)-.5f;
  for(int c=0;c<3;c++){
   float f=(c==0?col.x:c==1?col.y:col.z);
   out[3*k+c]=(unsigned char)clamp(int(film(f)*253.f+1.94f+d*1.71f),0,255);
  }
 }
 if(match>.00001f){
   const auto &plate=endpoint.data;
   for(int k=0;k<w*h*3;k++)out[k]=static_cast<unsigned char>(.5f+mix(float(out[k]),float(plate[k]),match));
 }
 if(fwrite(out.data(),1,out.size(),stdout)!=out.size())exit(1);
}
