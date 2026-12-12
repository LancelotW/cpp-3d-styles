// The image of the filament flares briefly in the narrow gold shoulder.
// Resolve a six-blade iris about the *visible* reflection. Its position
// comes from the depth-tested piece of foil and its energy from the lens,
// so a glove can cut it off completely.
inline void filament(World&w,vector<V>& image,int width,int height){
 if(!w.who||w.spot.catchlight<.25f)return;
 float t=w.framef;
 float first=ta(t,31.53f,4.08f,5.44f),second=ta(t,74.6f,6.35f,7.61f);
 float pulse=first+.55f*second;
 if(pulse<.001f)return;
 V centre=w.cam.project(w.hero);
 float pxPerMM=w.cam.f/centre.z;
 int limit=ceilf(16.f*pxPerMM);
 float weight=0.f,maxGlow=0.f;
 V sum;
 for(int y=max(0,int(centre.y)-limit);y<=min(w.H-1,int(centre.y)+limit);y++){
  for(int x=max(0,int(centre.x)-limit);x<=min(w.W-1,int(centre.x)+limit);x++){
    const auto& f=w.sample[y*w.W+x];
    if(f.mat!=FOIL)continue;
    float toLine=(f.rest.x-.5f)*54.f+(first>0?6.17f:-6.17f);
    if(abs(toLine)>1.f)continue;
    float above=(centre.y-y)/pxPerMM;
    if(above<2.7f)continue;
    int i=(x*width)/w.W,j=(y*height)/w.H;
    V light=image[i+j*width];
    float energy=min(light.x,light.y*1.67f);
    float flank=ss(2.7f,5.8f,above);
    float q=gauss(toLine*3.37f)*flank*sq(min(4.f,energy));
    sum+=V((x+.5f)*width/w.W-.5f,(y+.5f)*height/w.H-.5f)*q;
    weight+=q;maxGlow=max(maxGlow,energy*flank);
  }
 }
 if(weight<.01f)return;
 V focus=sum/weight;
 float strength=ss(.55f,1.86f,maxGlow)*pulse;
 float size=width*.00159f;
 int spread=ceilf(19.f*size);
 for(int j=max(0,int(focus.y)-spread);j<=min(height-1,int(focus.y)+spread);j++){
  for(int i=max(0,int(focus.x)-spread);i<=min(width-1,int(focus.x)+spread);i++){
   V local=(V(i,j)-focus)/size;
   float r=local.len();
   float glow=gauss(r*.279f)*.224f,ray=0;
   for(int k=0;k<3;k++){
    V u=local.rot(.158f+k*pi/3.f);
    ray+=gauss(u.y/(.349f+.024f*r))*expf(-.181f*abs(u.x));
   }
   float lens=1.76f*gauss(r*.87f)+.94f*ray+glow;
   V flare=V(1.31f,1.02f,.588f)*(strength*lens);
   image[i+j*width]+=flare;
  }
 }
}
