// Section the organza at the same pitch as the palm volume.  This lets the
// buckle in the cuff flow right through to the web of the thumb; the seam
// between the lining and the arm then falls underneath the pearl bracelet.
template<class T> static void stitch(Vol& form, T skin){
 constexpr int A=196;
 for(int i=1;i<form.nx;i++){
   float x=form.low.x+i*form.step;
   if(x<91.f || x>134.f)continue;
   V centre=(skin(x,0)+skin(x,pi)+skin(x,-pi*.5f)+skin(x,pi*.5f))*.25f;
   array<float,A> radial{};
   auto sample=[&](float a){
     V p=skin(x,a)-centre;
     return V(A*(.5f+atan2f(p.y,p.z)/(2*pi)),p.len());
   };
   V last=sample(-pi);
   for(int j=1;j<=A;j++){
     V pt=sample(-pi+(j/float(A))*2.f*pi);
     float a=last.x,b=pt.x,ra=last.y,rb=pt.y;
     if(a>b+A/2.f)b+=A;
     if(b>a+A/2.f)a+=A;
     if(a>b){std::swap(a,b);std::swap(ra,rb);}
     for(int h=int(ceilf(a));h<=int(floorf(b));h++){
       float at=(h-a)/max(1e-7f,b-a);
       int k=(h+A)%A;
       radial[k]=max(radial[k],mix(ra,rb,at));
     }
     last=pt;
   }
   float k=4.96f-3.86f*ss(106.f,121.f,x);
   float tuck=ss(117.f,128.f,x)*1.03f+ss(124.f,134.f,x)*6.7f;
   for(int iz=1;iz<form.nz-1;iz++)for(int iy=1;iy<form.ny-1;iy++){
     V p=form.point(i,iy,iz)-centre;
     float r2=p.y*p.y+p.z*p.z;if(r2>43*43)continue;
     float u=A*(.5f+atan2f(p.y,p.z)/(2*pi));
     int t=int(u);
     float radius=mix(radial[t%A],radial[(t+1)%A],u-t);
     float d=sqrtf(r2)-radius+tuck;
     int h=form.key(i,iy,iz);
     float g=form.iso[h];
     float softness=max(0.f,k-abs(g-d));
     form.iso[h]=min(d,g)-.25f*softness*softness/k;
   }
 }
}
