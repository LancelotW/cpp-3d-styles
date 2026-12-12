// A held envoi to the shot in the recess of the bakery, on the same clock.
// Keep the near dust in motion until the oxygen-starved light disappears.
// After the light goes, leave the actual camera closed until Naples.
#define PROOF_LENS
#include "../fallout/render.cpp"
int main(int ac,char **av){
 using namespace pompeii;
 if(ac!=7||std::string(av[1])!="absence")return 2;
 int w=atoi(av[2]),h=atoi(av[3]),n=atoi(av[4]),i0=atoi(av[5]),count=atoi(av[6]);
 if(w<16||h<16||n!=48||i0<0||count<1||i0+count>n)return 3;
 const float factor=w<1280?1.32f:1.182f;
 int W=int(w*factor+.5f),H=int(h*factor+.5f);
 std::vector<unsigned char> bed(size_t(w)*h*3,3);
 for(int i=i0;i<i0+count;++i) {
  if(i>=13) {
   if(fwrite(bed.data(),1,bed.size(),stdout)!=bed.size())return 9;
   continue;
  }
  const double d=i/24.;
  auto a=cues(BLAST,84.999);
  a.t=85.+d;
  Lens lens(a.cam,W,H);Image screen(W,H);
  shroud(screen,lens,a);fallingDust(screen,lens,a);
  const auto &f=ovenFlow();
  for(int y=0,k=0;y<H;++y)for(int x=0;x<W;++x,++k) {
   float u=(x+.5f)/W,v=(y+.5f)/H;
   // The right edge of the aperture is towards the open courtyard.
   // Last indirect ray vanishes there, just after the sound has gone.
   float drift=(f(3.58f*u+float(d),2.03f*v-.3f*float(d),.76f)-.5f);
   float cut=.31f+.132f*u+.039f*(1.f-v)+.093f*drift;
   float t=smooth(.0f,cut,float(d));
   screen.l[k]*=(1-t)*(1-t);
  }
  output(screen,w,h);
 }
 return 0;
}
