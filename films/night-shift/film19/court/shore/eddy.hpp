#pragma once
#include "waterbend.hpp"
namespace shore::wild {
// Carry the painted foliage into its own wet shadow. The bank is a curve,
// so the height of the looking-glass is tabulated anew for each column.
// Sample only above that height. Ripples drift along the bank but the
// submerged reflection remains attached to the branch or root that owns it.
inline void leafGlass(const View&v){
   double top=v.top();
   if(top>v.waterY(2290.)+212.)return;
   const double dx=v.span/page.w,inv=1./dx;
   const int w=page.w,h=page.h;
   auto edge=[&](double x){
      ShorePoint point(v,x);return P{(point.p.x-v.left())*inv,(point.p.y-top)*inv};
   };
   vector<double> shore(w,-h);
   double last=-1350.;P p=edge(last);
   for(int j=1;j<=540;j++){
      P q=edge(last+j*5.);
      if(q.x>p.x){
         int start=max(0,int(ceil(p.x-.5))),end=min(w,int(ceil(q.x-.5)));
         double slope=(q.y-p.y)/(q.x-p.x);
         for(int i=start;i<end;i++)shore[i]=p.y+(i+.5-p.x)*slope;
      }
      p=q;
   }
   const double t=v.t;
   int stride=max(1,page.ss);
   for(int x=0;x<w;x+=stride){
      int i=min(w-1,x+stride/2),end=min(w,x+stride);
      double base=shore[i],worldX=v.left()+(i+.5)*dx;
      double middle=step(41.,233.,abs(worldX-204.));
      double shade=.149+.203*middle;
      double depth=(47.+32.*middle)*(1.04+.091*cos(.027*worldX));
      int first=max(page.top,int(ceil(base+1.53*inv))),stop=min(page.bot,int(base+depth*inv));
      if(first>=stop)continue;
      for(int j=first;j<stop;j+=stride){
          double dz=(j+.5*stride-base)*dx;
          double k=dz/depth;
          double y=top+(j+.5*stride)*dx;
          double pulse=.547*cos(1.021*y-.742*t)+.38*sin(1.74*y+.118*worldX+t*1.93)
                        +.171*sin(4.23*y+t*1.42+1.91*sin(.131*worldX));
          double sway=sin(y*.23+.028*worldX+t*.647)+pulse*.671;
          double offset=(.76+4.1*k)*sway;
          int u=std::clamp(i+int(offset*inv),0,w-1);
          double sample=dz*(2.69+.53*middle)+sway*(2.41+4.3*k)+pulse*1.4;
          int z=int(shore[u]-max(2.,sample)*inv);
          if(z<0||z>=h)continue;
          C src=page.raster[z*w+u];
          C c=over(0x134851,src&0xffffff,154);
          double alpha=shade*(.94+.29*pulse)*step(1.0,.024,k)*step(.01,.071,k);
          int a=std::clamp(int(alpha*256),0,256);
          if(!a)continue;
          for(int row=j;row<min(j+stride,stop);row++){
             C* dest=page.raster.data()+row*w;
             for(int l=x;l<end;l++)dest[l]=over(dest[l],c,a);
          }
      }
   }
}
}
