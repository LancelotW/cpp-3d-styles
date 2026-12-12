// Reproject the moving surfaces over a stationary negative. The background plate is
// sampled only in the footprint vacated by the foreground during the exposure.
void World::exposure(vector<V>&lit,vector<float>&coc,int w,int h,float ev){
 struct Track{V c;float opacity=0,defocus=0;};
 vector<Track> sweep(w*h);
 int first=w*h,last=-1;
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int k=j*w+i;
  auto&f=sample[k];if(!f.actor)continue;
  V delta=f.velocity;
  float d=delta.len();
  if(d>.0145f*w){delta*=.0145f*w/d;d=.0145f*w;}
  if(d<.31f){sweep[k].c+=lit[k];sweep[k].opacity+=1;sweep[k].defocus+=coc[k];continue;}
  first=min(first,k);last=max(last,k);
  int n=min(43,max(5,3+int(d*1.7f)));
  float weight=1.f/n;
  V color=lit[k]*weight;
  float v=coc[k]*weight;
  float jitter=(grainHash(i,j)-.5f)*.23f;
  for(int a=0;a<n;a++){
   float time=(a+.5f+jitter)*2.f/n-1.f;
   float fx=i+delta.x*time,fy=j+delta.y*time;
   int xx=floorf(fx),yy=floorf(fy);
   if(unsigned(xx)>=w-1||unsigned(yy)>=h-1)continue;
   float u=fx-xx,vv=fy-yy;int slot=xx+yy*w;
   auto put=[&](int p,float a){
    auto&dst=sweep[p];dst.c+=color*a;dst.opacity+=weight*a;dst.defocus+=v*a;
   };
   put(slot,(1-u)*(1-vv));put(slot+1,u*(1-vv));put(slot+w,(1-u)*vv);put(slot+w+1,u*vv);
  }
 }
 if(first>last)return;
 int margin=int(.016f*w+1)*(w+1);
 for(int k=max(0,first-margin);k<=min(w*h-1,last+margin);k++){
  auto&a=sweep[k];
  bool occupied=sample[k].actor;
  if(a.opacity<.001f&&!occupied)continue;
  float alpha=sat(a.opacity*1.026f);
  V behind=lit[k];float blurBack=coc[k];
  if(occupied&&alpha<.89f){
   int x=k%w,y=k/w;
   if((x>2&&y>2&&x<w-3&&y<h-3)||a.opacity<.04f){
    behind=shade(back[k],x,y)*ev;
    blurBack=min(w*.019f,abs(back[k].dep-focus)*blur*w*.00032f);
   }else alpha=1.f;
  }else if(occupied)alpha=1.f;
  if(a.opacity<.002f)alpha=0;
  float norm=1.f/max(a.opacity,.001f);
  lit[k]=mix(behind,a.c*norm,alpha);
  coc[k]=mix(blurBack,a.defocus*norm,alpha);
 }
}
