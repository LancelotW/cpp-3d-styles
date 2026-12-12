struct Buffer{
 int w=0,h=0,top=0,bottom=0;
 vector<float> z;
 vector<int> ids;
 void reset(int W,int H,bool id=true){w=W;h=H;top=H;bottom=0;z.assign(w*h,0.f);if(id)ids.assign(w*h,-1);}
 void scan(V a,V b,V c,int id){
   if(max(max(a.x,b.x),c.x)<.5f||min(min(a.x,b.x),c.x)>w-.5f||max(max(a.y,b.y),c.y)<.5f||min(min(a.y,b.y),c.y)>h-.5f)return;
   if(a.y>b.y)std::swap(a,b);if(b.y>c.y)std::swap(b,c);if(a.y>b.y)std::swap(a,b);
   int lo=max(0,int(ceilf(a.y-.5f))),mid=std::clamp(int(ceilf(b.y-.5f)),0,h),hi=min(h,int(ceilf(c.y-.5f)));
   if(lo>=hi)return;top=min(top,lo);bottom=max(bottom,hi);
   V ab=b-a,ac=c-a;float det=ab.x*ac.y-ac.x*ab.y;
   if(abs(det)<1e-8f)return;
   float dx=(ab.z*ac.y-ac.z*ab.y)/det,dy=(ac.z*ab.x-ab.z*ac.x)/det;
   float sm=ac.x/ac.y;
   auto section=[&](V p,V q,int l,int r){
     if(l>=r)return;float sp=(q.x-p.x)/(q.y-p.y);
     for(int j=l;j<r;j++){
       float y=j+.5f,e1=a.x+(y-a.y)*sm,e2=p.x+(y-p.y)*sp;
       int x1=max(0,int(ceilf(min(e1,e2)-.5f))),x2=min(w,int(ceilf(max(e1,e2)-.5f)));
       if(x1>=x2)continue;
       int i=j*w+x1,end=j*w+x2;float v=a.z+(x1+.5f-a.x)*dx+(y-a.y)*dy;
       if(id<0){for(;i<end;i++,v+=dx)z[i]=max(z[i],v);}
       else{for(;i<end;i++,v+=dx)if(v>z[i]){z[i]=v;ids[i]=id;}}
     }
   };
   section(a,b,lo,mid);section(b,c,mid,hi);
 }
};
V viewspace(V p,bool refl=false){if(refl)p.y=-p.y;p=p-cam.o;return {dot(p,cam.r),dot(p,cam.u),dot(p,cam.d)};}
// On a close plate the entire actor stands in front of the set. Project him to
// a separate field so the hair and the moving baton can cross background lights
// with their actual fractional aperture coverage. The rail occludes the lower
// body in both high shots and during the quick sweep across the apron.
// Those shots need one common z-buffer for the figure and rail.
inline bool separateActor(){
    return cam.house||cam.key==EAR||cam.key==DECISION||cam.key==UPBEAT||
      cam.key==DEFEAT||(cam.key==VOLTE&&cam.live>=19);
}
void drawPass(Buffer& b,bool foreground=false){
   const float near=.047f;bool solo=separateActor();
   float f=cam.lens*b.w/cam.w;
   auto project=[&](V q){float k=1.f/q.z;return V{b.w*.5f+q.x*f*k,b.h*.5f-q.y*f*k,k};};
   for(int id=0;id<(int)mesh.size();id++){
      const auto& t=mesh[id];

      bool nearPlane=t.layer==LUSTRE||(solo&&t.layer==STAR);
      if(nearPlane!=foreground)continue;
      V x=viewspace(t.a),y=viewspace(t.b),z=viewspace(t.c);
      if(max(x.z,max(y.z,z.z))<=near)continue;
      if(min(x.z,min(y.z,z.z))>=near)b.scan(project(x),project(y),project(z),id);
      else{
         V abc[3]={x,y,z},sel[5];int count=0;
         for(int i=0;i<3;i++){V a=abc[i],q=abc[(i+1)%3];if(a.z>=near)sel[count++]=project(a);if((q.z>=near)!=(a.z>=near))sel[count++]=project(mix(a,q,(near-a.z)/(q.z-a.z)));}
         for(int i=2;i<count;i++)b.scan(sel[0],sel[i-1],sel[i],id);
      }
   }
}
struct Shadow{
 Buffer atlas;
 V r,u,d,c;
 float cen,scale;
 void init(V dir,V centre,float width,int size,bool fine){
    c=centre;d=dir;r=unit(cross(Y,d));u=cross(d,r);cen=size*.5f;scale=size/width;
    atlas.reset(size,size,false);
    auto proj=[&](V p){p-=c;return V{cen+scale*dot(p,r),cen+scale*dot(p,u),64.f+dot(p,d)};};
    for(int i=0;i<int(mesh.size());i++){
       const auto&t=mesh[i];
       if(t.mat.kind==LIGHT||t.layer==FACES||t.layer==SOLOIST||t.layer==LUSTRE)continue;
       if(t.layer==HALL&&(t.a.y>3.6f||t.a.z< -1.35f))continue;
       if(fine&&t.layer!=STAR&&t.layer!=STAND&&t.layer!=PLAYERS)continue;
       if(fine&&t.layer==PLAYERS&&(abs(t.a.x)>2.51f||t.a.z>1.64f))continue;
       atlas.scan(proj(t.a),proj(t.b),proj(t.c),-1);
    }
 }
 float sample(V p,V normal,float ndl,bool detailed)const{
    V v=p-c;float x=cen+scale*dot(v,r)-.5f,y=cen+scale*dot(v,u)-.5f;
    int i=int(x),j=int(y),w=atlas.w;
    if(i<11||j<11||i>w-13||j>w-13)return 1;
    float lightZ=dot(v,d)+64.f;float slopeI=1/(scale*max(.205f,ndl));
    float sx=-dot(normal,r)*slopeI,sy=-dot(normal,u)*slopeI;
    float bias=(.32f+.29f*(1.f-ndl))*slopeI;
    float ref=lightZ+bias;
    const float* p0=&atlas.z[j*w+i];x-=i;y-=j;
    auto check=[&](int a,int b){return p0[b*w+a]-ref-sx*(a-x)-sy*(b-y);};
    float base=check(0,0),right=check(1,0),top=check(0,1),diag=check(1,1);
    float c=blend(blend(float(base<0),float(right<0),x),blend(float(top<0),float(diag<0),x),y);
    float widen=detailed?2.4f:1.8f;
    float blocker=max(max(base,right),max(top,diag));
    blocker=max(blocker,max(max(check(0,2),check(2,0)),max(check(-1,0),check(0,-1))));
    if(blocker<=.00001f)return 1.f;
    float rad=std::clamp(blocker*scale*(detailed?.067f:.055f),.93f,detailed?7.1f:5.1f);
    rad=max(rad,widen*.53f);
    // Compare at the receiver's local tangent plane. Small blockers keep a contact edge
    // and an arm in the air gives a broad penumbra on the music.
    auto filter=[&](float dx,float dy){
       float u=x+rad*dx,v=y+rad*dy;int ax=(int)floorf(u),ay=(int)floorf(v);
       float k=u-ax,l=v-ay;
       return blend(blend(float(check(ax,ay)<=0),float(check(ax+1,ay)<=0),k),
                    blend(float(check(ax,ay+1)<=0),float(check(ax+1,ay+1)<=0),k),l);
    };
    float q=c*1.42f+filter(-.686f,.207f)+filter(.544f,.386f)+filter(.19f,-.748f)+filter(-.223f,.856f)+filter(-.363f,-.425f);
    if(!detailed)return q/6.42f;
    return (q+filter(.914f,-.183f)+filter(-.087f,.454f)+filter(-.77f,-.418f)+filter(.381f,-.11f))/10.42f;
 }
} keymap,solo;
V key=unit(V{-3.3f,5.24f,-3.86f}),rim=unit(V{.88f,1.47f,1.12f});
V faceNormal(const Face& f,V p,V ray){
    if(!f.factor)return f.na;
    V w=cross(f.base,p-f.a)*f.factor;
    float b=-dot(w,f.c-f.a),c=dot(w,f.b-f.a);
    // w is the barycentric dual in the triangle plane.
    V n=unit(f.na+f.nb*(-b)+f.nc*(-c));
    return dot(n,ray)>0?-n:n;
}
float ambientShadow(const Buffer& buf,int k,int x,int y,V ray,V n,float depth){
    int step=std::clamp(int(cam.lens*.021f/depth),2,31);
    int w=buf.w;if(x<step*2||x>=w-step*2||y<step*2||y>=buf.h-step*2)return 0;
    float nr=dot(n,cam.r),nu=dot(n,cam.u),nv=dot(n,ray);float sum=0;
    static constexpr int dirs[8][2]={{1,0},{0,1},{-1,0},{0,-1},{-2,2},{2,2},{2,-2},{-2,-2}};
    float iL=1/cam.lens;
    for(auto&d:dirs){
      int dx=step*d[0],dy=step*d[1];float iz=buf.z[k+dy*w+dx],dr=1-depth*iz;
      float delta=dr*nv+(nr*dx-nu*dy)*iL;
      float w=step*iL;
      sum+=sat(1.81f*delta/(abs(dr)+w*(abs(d[0])+abs(d[1])))-.12f)*sat(1-abs(dr)/max(.019f,w*10.8f));
    }
    return min(.94f,sum*.177f);
}
struct Detail{float rough,shine,fuzz,grain;};
constexpr Detail surface[]={
 {12,.03f,0,.11f}, {19,.11f,0,.23f}, {25,.08f,0,.16f}, {21,.063f,0,.072f}, {14,.019f,.145f,.177f}, {29,.135f,.225f,.117f},
 {20,.039f,.255f,.207f}, {16,.039f,.075f,.153f}, {23,.14f,.022f,.119f}, {19,.102f,.176f,.193f},
 {49,.65f,0,.13f}, {38,.31f,0,.16f}, {77,.81f,0,.028f}, {11,.045f,.013f,.104f}, {27,.145f,.015f,.066f},
 {1,0,0,0}, {47,.31f,0,.072f}
};
V relight(const Face& f,V p,V ray,V n,float z,float occ){
   Mat mat=f.mat.kind;V base=f.mat.rgb;
   if(mat==LIGHT)return base*(1.35f+.5f*abs(dot(n,unit(ray))));
   Detail info=surface[mat];
   float nx=abs(n.x),ny=abs(n.y),nz=abs(n.z);
   float a=(nx>nz&&nx>ny)?p.z:p.x,b=(ny>nx&&ny>nz)?p.z:p.y;
   float fine=grain(485*a,493*b),coarse=grain(18.1f*a+2*p.z,19.7f*b+1.2f*p.x);
   float tooth=(fine-.5f)*.78f+(grain(173.76f*a,167.f*b)-.5f)*.51f+(coarse-.5f)*.49f;
   float finish=1+info.grain*tooth;
   if(mat==WOOD||mat==VARNISH){
     float w=grain(a*12.7f,b*1.79f);
     float lines=grain(a*128.f+coarse*2.3f+w*11.f,b*7.2f);
     if(f.layer==HALL&&ny>.93f&&p.y<.45f&&p.z>-1.46f){
        float wave=grain(b*21.8f,a*.883f);
        float slow=grain(b*8.25f,a*1.12f);
        float slip=b*111.f+wave*3.93f+slow*1.77f;
        float stripe=grain(slip*1.13f,a*4.17f);
        float grainlet=grain(slip*2.21f,a*8.56f);
        finish*=.796f+.104f*slow+.153f*stripe+.077f*grainlet+.042f*wave;
      } else finish*=.86f+.174f*w+.094f*lines;
   }else if(mat==WOOL||mat==LINEN||mat==SILK||mat==VELVET){
      float level=step(220.f,840.f,cam.lens/z);
      finish+=level*.033f*cosf((a*.85f+b*.33f)*1453.f)*sinf((b*.85f-a*.33f)*1451.f);
   }else if(mat==BRASS){
      finish*=.83f+.25f*grain(11.23f*a,15.74f*b)+.075f*fine;
   }
   base*=finish;
   V toward=unit(-ray);
   float nv=sat(dot(n,toward)),sl=sat(dot(n,key)),back=sat(dot(n,rim));
   float shadow=sl>.017f?((f.layer==STAR||(f.layer==STAND&&p.y>.2f))?solo.sample(p,n,sl,true):keymap.sample(p,n,sl,false)):0;
   float flank=sat(dot(n,unit(V{.65f,.29f,-.51f})));
   float pool=1/sqrtf(1.f+.036f*sq(p.x)+.025f*sq(p.z-.5f));
   float edge=sq(1-nv);
   bool star=f.layer==STAR;
   float spot=star?1.114f:f.layer==PLAYERS?.917f:f.layer==FACES?.695f:f.layer==STAND?.958f:.733f;
   if(f.layer==HALL||f.layer==PLAYERS){
      float sdr=sq(p.x+.36f*p.y)+.69f*sq(p.z-.33f+.25f*p.y);
      float wash=1/(1+.112f*sdr);
      spot*=.765f+.353f*wash+.076f*pool;
      if(f.layer==HALL&&p.y>1.1f)spot+=.048f;
   }
   if(cam.house&&f.layer!=STAR){
      float nearBox=sq(p.x-6.6f)+sq(p.z+8.25f)+1.67f*sq(p.y-4.35f);
      spot*=.748f+.373f/(1.f+.133f*nearBox);
   }
   float keyPower=shadow*sqrtf(sl)*(.42f+.58f*pool);
   float backPower=back*back*(.53f+.53f*edge);
   V ambient=V{.315f,.274f,.372f}*(.82f+.28f*n.y+.13f*flank);
   ambient+=V{.115f,.08f,.063f}*max(0.f,-n.y);
   V light=ambient*(1-.78f*occ)+V{.91f,.797f,.669f}*(keyPower*(1-.24f*occ))+V{.61f,.429f,.247f}*(backPower*(1-.37f*occ));
   if(star){
      float show=cam.key==DECISION?step(29.1f,30.74f,cam.live):1.f;
      float eyebrow=step(1.38f,1.613f,p.y)*(.7f+.3f*show);
      light+=V{.064f,.059f,.071f}*flank*(.46f+.84f*eyebrow);
      if(cam.key==BRIO||cam.key==EAR){
         float side=sat(dot(n,unit(V{1,.61f,.08f})));
         light+=V{.186f,.13f,.101f}*(side*(.79f-.45f*shadow));
      }
      if(cam.key==EAR&&mat==HAIR){
         // A little warm light from below the desk on the wire under the ear.
         float wing=step(.047f,.163f,p.x)*step(1.397f,1.499f,p.y)*(1-step(1.594f,1.711f,p.y));
         float footlight=sat(dot(n,unit(V{1.f,-.37f,-.53f})));
         light+=V{.356f,.285f,.216f}*(wing*(.28f+.72f*footlight));
      }
      if(cam.house)spot*=.644f;
   }
   if(f.layer==HALL){
      float wall=max(.0f,abs(p.x)-5.9f);
      float lamp=0;
      if(p.z>6.06f)lamp=max(lamp,1.f/(1+2.86f*(sq(abs(p.x)-2.73f)+sq(p.y-3.45f)+sq(p.z-7.84f))));
      if(wall>0.f)lamp=max(lamp,1.f/(1+3.28f*(sq(abs(p.x)-6.87f)+sq(p.y-3.07f)+sq((fract((p.z-.1f)/2.18f+.5f)-.5f)*2.18f))));
      light+=V{.52f,.31f,.109f}*(lamp*(1-.64f*occ));
   }
   if(f.layer==PLAYERS){
      float seat=step(3.61f,5.47f,-p.x);
      light+=V{.26f,.174f,.132f}*(seat*sat(dot(n,unit(V{.66f,.78f,-.69f}))));
   }
   if(f.layer==FACES||cam.house){
      V room=unit(V{-p.x,3.33f-p.y,.18f-p.z});
      light+=V{.423f,.29f,.175f}*(sat(dot(n,room))*(.59f+.47f*edge));
      if(f.layer==FACES&&cam.house&&p.y<2.51f)spot*=.8f;
   }
   V c=base*light;
   float spec1=powf(sat(dot(n,unit(key+toward))),info.rough)*shadow;
   float spec2=powf(sat(dot(n,unit(rim+toward))),info.rough*.83f);
   float shine=info.shine*(.72f+.51f*fine)*(1-.42f*occ);
   V glint={255,217,161};
   c+=glint*((spec1+.52f*spec2)*shine);
   if(mat==BRASS||mat==GLASS||mat==VARNISH||mat==LACQUER){
      V refl=n*(2.f*nv)-toward;
      float rayline=sq(sq(sat(1.f-abs(refl.y-.32f-.09f*refl.x)*4.3f)));
      float softBox=step(.07f,.0f,abs(refl.x+.55f*refl.z-.24f))*step(-.55f,.65f,refl.y);
      c+=V{225,167,87}*((.19f*edge+.82f*rayline+.73f*softBox)*shine);
      if(mat==BRASS)c+=V{63,36,14}*(.32f+.59f*edge);
   }
   if(info.fuzz>.0f)c+=(base*.51f+V{87,67,52})*(info.fuzz*(.31f+edge*1.88f)*(.48f+back+keyPower));
   if(mat==SKIN)c+=V{13,5,3}*(.29f+.83f*edge);
   if(f.layer==SOLOIST){
      if(base.y>base.x*1.15f)c=base*1.12f+V{5,49,26}*edge;
      else c=c*.52f+base*(.617f+.12f*n.y);
      spot=1.02f;
   }
   c+=V{2.4f,1.3f,2.5f};c*=spot*cam.exposure;
   float air=min(.176f,max(0.f,z-2.f)*.0071f);
   return mix(c,V{70,36,28},air);
}
struct Accum{
 float x,y,z,w;
 Accum&operator+=(Accum b){x+=b.x;y+=b.y;z+=b.z;w+=b.w;return *this;}
 Accum&operator-=(Accum b){x-=b.x;y-=b.y;z-=b.z;w-=b.w;return *this;}
};
void lensBlur(vector<V>& color,const vector<float>& coc){
 int w=cam.W,h=cam.H;
 int radmax=std::clamp(int(w*.016f),5,30);
 int span[32][63]{};float weights[32]{};
 for(int r=1;r<=radmax;r++){
    int sum=0;
    for(int y=-r;y<=r;y++){int b=int(sqrtf(sq(r+.28f)-y*y));span[r][y+r]=b;sum+=2*b+1;}
    weights[r]=1.f/sum;
 }
 vector<Accum> rows(size_t(w+1)*h);
 for(int pass=0;pass<2;pass++){
   if(pass)std::fill(rows.begin(),rows.end(),Accum{});
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
      int k=y*w+x;float radius=(pass?1:-1)*coc[k];if(radius<.47f)continue;
      int r=std::clamp(int(radius+.5f),1,radmax);float a=weights[r];V c=color[k];
      Accum t{c.x*a,c.y*a,c.z*a,a};int lo=max(-r,-y),hi=min(r,h-y-1);
      for(int j=lo;j<=hi;j++){
         int b=span[r][j+r];int i=(y+j)*(w+1);
         rows[i+max(x-b,0)]+=t;rows[i+min(w,x+b+1)]-=t;
      }
   }
   for(int y=0;y<h;y++){
     Accum sum{};
     for(int x=0;x<w;x++){
        sum+=rows[y*(w+1)+x];int k=y*w+x;
        if(sum.w<.001f)continue;
        float q=pass?min(1.f,sum.w):step(.44f,1.58f,-coc[k]);
        if(pass&&coc[k]>1.64f)q=max(q,.93f);
        V v{sum.x,sum.y,sum.z};color[k]=mix(color[k],v/sum.w,q);
     }
   }
 }
}
// Expose the near geometry with a separately focused room behind it. This
// lets the aperture spread light across an occluding edge without leaving a
// sharp outline inside the blur.
template<class Shade>
void nearPlane(Buffer& buf,vector<V>& base,Shade expose){
   int W=cam.W,H=cam.H,ss=cam.ss;
   buf.reset(cam.w,cam.h);drawPass(buf,true);
   if(buf.bottom<=buf.top)return;
   int maxR=std::clamp(int(W*.0195f+.5f),6,38);
   int shape[39][77]{};float alpha[39]{};
   for(int r=0;r<=maxR;r++){
      int area=0;
      for(int y=-r;y<=r;y++){
         int dx=int(sqrtf(max(0.f,sq(r+.237f)-y*y)));shape[r][y+r]=dx;area+=1+2*dx;
      }
      alpha[r]=1.f/area;
   }
   int ymin=max(0,buf.top/ss-maxR),ymax=min(H,(buf.bottom+ss-1)/ss+maxR);
   vector<Accum> rows(size_t(W+1)*(ymax-ymin));
   vector<uint8_t> margin(size_t(W)*(ymax-ymin));
   for(int j=buf.top/ss;j<min(H,(buf.bottom+ss-1)/ss);j++)for(int i=0;i<W;i++){
       int k=j*ss*cam.w+i*ss;int id=buf.ids[k];V sum;
       float depth=0;int n=0;
       if(ss==2&&id==buf.ids[k+1]&&id==buf.ids[k+cam.w]&&id==buf.ids[k+cam.w+1]){
           if(id<0)continue;
           depth=(buf.z[k]+buf.z[k+cam.w+1])*.5f;
           V ray=cam.ray(ss*i+1,ss*j+1);
           sum=expose(ss*i,ss*j,k,id,1/depth,ray);n=4;
       }else{
           for(int v=0;v<ss;v++)for(int u=0;u<ss;u++){
              int m=k+v*cam.w+u;int face=buf.ids[m];if(face<0)continue;
              int x=ss*i+u,y=ss*j+v;float inv=buf.z[m];
              sum+=expose(x,y,m,face,1/inv,cam.ray(x+.5f,y+.5f));depth+=inv;++n;
           }
           if(!n)continue;depth/=n;sum=sum/float(n);
       }
       if(n==ss*ss)margin[(j-ymin)*W+i]=maxR+2;
       float radius=abs(depth-1.f/cam.focus-cam.tiltX*((i+.5f)/W-.5f))*cam.aperture;
       radius=min(float(maxR),radius);
       int lo=int(radius);
       // Interpolate adjacent discs close to the focal plane, especially on
       // fine strands that would otherwise jump from a one to a five pixel arc.
       float blendR=fade(radius-lo);
       auto deposit=[&](int r,float fraction){
          if(fraction<=1.e-5f)return;
          float a=n*alpha[r]*fraction/(ss*ss);
          Accum t{sum.x*a,sum.y*a,sum.z*a,a};
          auto scan=[&](int cx,int cy){
             for(int q=max(-r,-cy);q<=min(r,H-1-cy);q++){
                int dx=shape[r][q+r];if(cx+dx<0||cx-dx>=W)continue;
                int row=(cy+q-ymin)*(W+1);
                rows[row+max(0,cx-dx)]+=t;rows[row+min(W,cx+dx+1)]-=t;
             }
          };
          scan(i,j);
          // Continue the outermost samples off the edge of the gate. Opaque
          // dark sleeves must stay opaque all the way to the bottom of frame.
          if(i==0||i==W-1||j==0||j==H-1){
             for(int y=j==0?-r:j;y<=(j==H-1?j+r:j);y++)
              for(int x=i==0?-r:i;x<=(i==W-1?i+r:i);x++)
                if(x!=i||y!=j)scan(x,y);
          }
       };
       deposit(lo,1-blendR);
       if(lo<maxR)deposit(lo+1,blendR);
   }
   // Measure the largest square of solid coverage around every sample. Near
   // folds scatter different amounts of light but cannot transmit the set. The
   // correction falls away before the silhouette, even on an isolated hair.
   for(int pass:{1,-1}){
      int y0=pass>0?ymin:ymax-1,x0=pass>0?0:W-1;
      for(int y=y0;y>=ymin&&y<ymax;y+=pass)for(int x=x0;x>=0&&x<W;x+=pass){
         int k=(y-ymin)*W+x;
         if(!margin[k])continue;
         int distance=margin[k];
         if(x!=x0)distance=min(distance,margin[k-pass]+1);
         if(y!=y0){
            int j=k-W*pass;
            distance=min(distance,margin[j]+1);
            if(x>0)distance=min(distance,margin[j-1]+1);
            if(x+1<W)distance=min(distance,margin[j+1]+1);
         }
         margin[k]=uint8_t(distance);
      }
   }
   for(int y=ymin;y<ymax;y++){
     Accum sum{};
     for(int x=0;x<W;x++){
       sum+=rows[(y-ymin)*(W+1)+x];if(sum.w<.0001f)continue;
       float a=min(1.f,sum.w+step(.7f,.987f,sum.w)*.071f);
       int z=y*ss*cam.w+x*ss;
       int extent=margin[(y-ymin)*W+x];
       if(a<1.f&&extent){
          float radius=abs(buf.z[z]-1.f/cam.focus-cam.tiltX*((x+.5f)/W-.5f))*cam.aperture;
          radius=min(float(maxR),radius);
          a=blend(a,1.f,step(.81f*radius+.04f,radius+1.11f,float(extent)));
       }
       V blurred=V{sum.x,sum.y,sum.z}/sum.w;
       int k=x+y*W;base[k]=mix(base[k],blurred,a);
     }
   }
}

vector<unsigned char> render(){
 Buffer buf;buf.reset(cam.w,cam.h);drawPass(buf);
 keymap.init(key,{0,1.8f,3.25f},18.3f,cam.W>=1280?2368:1664,false);
 solo.init(key,{0,1.2f,.0f},3.2f,cam.W>=1280?1792:1280,true);
 int W=cam.W,H=cam.H,N=W*H;
 vector<V> pixels(N);vector<float> coc(N);
 auto expose=[&](int xx,int yy,int idx,int id,float depth,V ray){
    if(id<0)return V{156,36,81};
    V p=cam.o+ray*depth;
    const Face& t=mesh[id];
    V n=faceNormal(t,p,ray);float ao=ambientShadow(buf,idx,xx,yy,ray,n,depth);
    V c=relight(t,p,ray,n,depth,ao);
    return c*c;
 };
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
    int x=i*cam.ss,y=j*cam.ss,p=i+j*W,k=x+y*cam.w;
    float inv=buf.z[k];int id=buf.ids[k];V col;
    if(cam.ss==2&&id==buf.ids[k+1]&&id==buf.ids[k+cam.w]&&id==buf.ids[k+cam.w+1]){
       inv=(inv+buf.z[k+cam.w+1])*.5f;col=expose(x,y,k,id,1/max(.00001f,inv),cam.ray(x+1.f,y+1.f));
    }else{
       inv=0;
       for(int sy=0;sy<cam.ss;sy++)for(int sx=0;sx<cam.ss;sx++){
          int a=k+sy*cam.w+sx;inv+=buf.z[a];
          col+=expose(x+sx,y+sy,a,buf.ids[a],1/max(.00001f,buf.z[a]),cam.ray(x+sx+.5f,y+sy+.5f));
       }
       col=col/float(cam.ss*cam.ss);inv/=float(cam.ss*cam.ss);
    }
    coc[p]=(inv-1/cam.focus-cam.tiltX*((i+.5f)/W-.5f))*cam.aperture;
    pixels[p]=col;
 }
 bool pinhole=getenv("STAGE_PINHOLE");
 if(!pinhole)lensBlur(pixels,coc);
 if(separateActor()||cam.wide){
    float aperture=cam.aperture;if(pinhole)cam.aperture=0;
    nearPlane(buf,pixels,expose);cam.aperture=aperture;
 }
 vector<unsigned char> out(N*3);
 auto print=[](float v){v=sqrtf(max(0.f,v));if(v>210.f)v=210.f+45.f*(1-1/(1+(v-210.f)/45.f));return (unsigned char)std::clamp(v+.5f,0.f,255.f);};
 for(int k=0;k<N;k++){V c=pixels[k];out[3*k]=print(c.x);out[3*k+1]=print(c.y);out[3*k+2]=print(c.z);}
 return out;
}
