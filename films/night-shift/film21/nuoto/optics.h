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
   // The perspective divide sends the end of a near-clipped rail thousands
   // of pixels off negative. A float determinant of these very long, thin
   // triangles gave them a false depth. Interpolate in double on the two
   // edges. Inside the span z is then a convex combination of their depths.
   double idy=1.0/(double(c.y)-a.y),sm=(double(c.x)-a.x)*idy;
   double sz=(double(c.z)-a.z)*idy;
   auto section=[&](V p,V q,int l,int r){
     if(l>=r)return;
     double inv=1.0/(double(q.y)-p.y),sp=(double(q.x)-p.x)*inv;
     double zp=(double(q.z)-p.z)*inv;
     for(int j=l;j<r;j++){
       double y=j+.5,e1=a.x+(y-a.y)*sm,e2=p.x+(y-p.y)*sp;
       int x1=max(0,int(ceil(min(e1,e2)-.5))),x2=min(w,int(ceil(max(e1,e2)-.5)));
       if(x1>=x2||abs(e2-e1)<1e-10)continue;
       double z1=a.z+(y-a.y)*sz,z2=p.z+(y-p.y)*zp;
       double slope=(z2-z1)/(e2-e1);
       int i=j*w+x1,end=j*w+x2;
       float v=float(z1+(x1+.5-e1)*slope),dx=float(slope);
       if(id<0){for(;i<end;i++,v+=dx)z[i]=max(z[i],v);}
       else{for(;i<end;i++,v+=dx)if(v>z[i]){z[i]=v;ids[i]=id;}}
     }
   };
   section(a,b,lo,mid);section(b,c,mid,hi);
 }
};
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
       if(t.mat.kind==LIGHT)continue;
       if(fine&&t.layer!=STAR&&t.layer!=FACES&&t.layer!=PLAYERS&&t.layer!=HALL)continue;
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
V faceNormal(const Face& f,V p,V ray){
    if(!f.factor)return dot(f.na,ray)>0?-f.na:f.na;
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
 {1,0,0,0}, {47,.31f,0,.072f}, {52,.074f,0,.0f}
};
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
