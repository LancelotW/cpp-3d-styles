#pragma once
// The little animal is only 156 mm long. Resolve the penumbra around
// each ray of a fin, the arc of the glass eye and the edge against its
// own reflection at four sensor positions. Only boundaries need this.
// The rollover instead takes as many as nine moments through its shutter.
namespace brine {
struct Contour {
 static constexpr int taps=4;
 struct Cell {
   int pixel=-1;
   Fragment view[taps];
   V under;
 };
 vector<int> to;
 vector<Cell> arc;
 vector<Fragment> second;
 static bool film(Tissue m){return m==Tissue::pectoral||m==Tissue::pelvic;}
 void collect(const Exposure& real,const School& skin,const Picture& floor){
   int w=real.w,h=real.h;
   to.assign(w*h,-1);arc.reserve(38*w);
   for(int j=1;j<h-1;j++)for(int i=1;i<w-1;i++){
      int k=i+j*w;
      auto& a=real.shot[k];
      bool capture=false;
      for(int step:{1,-1,w,-w}){
         auto& b=real.shot[k+step];
         if(a.type!=b.type||abs(a.dep-b.dep)>2.48f){capture=true;break;}
      }
      if(capture){
        to[k]=int(arc.size());
        Cell& c=arc.emplace_back();
        c.pixel=k;c.under=floor.rgb[k];
      }
   }
   static constexpr float tx[taps]={-.125f,.375f,.125f,-.375f},ty[taps]={-.375f,-.125f,.375f,.125f};
   vector<V> trace;
   for(const auto& piece:skin.skin){
      trace.resize(piece.v.size());
      for(int i=0;i<int(trace.size());i++)trace[i]=real.cam.proj(piece.v[i].p);
      auto print=[&](int A,int B,int C){
         V p=trace[A],b=trace[B],c=trace[C];
         int y0=max(1,int(ceilf(min({p.y,b.y,c.y})-.375f)));
         int y1=min(h-2,int(floorf(max({p.y,b.y,c.y})+.375f)));
         int x0=max(1,int(ceilf(min({p.x,b.x,c.x})-.375f)));
         int x1=min(w-2,int(floorf(max({p.x,b.x,c.x})+.375f)));
         if(y0>y1||x0>x1)return;
         V u=b-p,v=c-p;
         float d=u.x*v.y-u.y*v.x;
         if(abs(d)<1.e-10f)return;
         float fx=v.y/d,fy=-v.x/d,gx=-u.y/d,gy=u.x/d;
         const auto& I=piece.v[A];const auto& J=piece.v[B];const auto& K=piece.v[C];
         for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
           int idx=to[x+w*y];if(idx<0)continue;
           auto& cell=arc[idx];
           for(int l=0;l<taps;l++){
             float i=x+tx[l]-p.x,j=y+ty[l]-p.y;
             float s=i*fx+j*fy,t=i*gx+j*gy;
             if(s<-.000052f||t<-.000052f||s+t>1.000052f)continue;
             float dep=p.z+u.z*s+v.z*t;
             Fragment& f=cell.view[l];
             if(dep>=f.dep||dep<1.f)continue;
             float r=1.f-s-t;
             if(film(piece.type)&&(f.type==Tissue::flank||f.type==Tissue::cheek)){
               second.push_back(f);f.under=int(second.size())-1;
             }
             f.p=I.p*r+J.p*s+K.p*t;f.n=(I.n*r+J.n*s+K.n*t).unit();
             f.uv=I.uv*r+J.uv*s+K.uv*t;f.dep=dep;f.type=piece.type;
           }
         }
      };
      for(int y=1;y<piece.h;y++)for(int x=1;x<piece.w;x++){
         int k=x+piece.w*y;
         print(k-piece.w-1,k-piece.w,k);print(k,k-1,k-piece.w-1);
      }
   }
 }
 void apply(Picture& image,const Material& shader,const Camera& cam){
   for(auto& c:arc){
     V sum;
     float focus=image.z[c.pixel];
     int count=0;
     for(auto& f:c.view){
       if(f.type==Tissue::none||f.p.y>.12f){sum+=c.under;continue;}
       V view=(cam.origin-f.p).unit();
       V through=c.under;
       if(film(f.type)&&f.under>=0)through=shader.finish(second[f.under],view,c.under);
       V color=shader.finish(f,view,through);
       sum+=mix(color,c.under,.41f*ss(-.85f,.16f,f.p.y));
       focus=min(focus,f.dep);++count;
     }
     image.rgb[c.pixel]=sum*(1.f/taps);
     if(count>=2)image.z[c.pixel]=focus;
   }
 }
};
} // namespace brine
