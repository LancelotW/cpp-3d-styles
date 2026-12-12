namespace stage {
static void seaside(){
   // The second dive belongs to the kiosk attendant. The eye of a scuffed
   // ring buoy fills the frame and an arc of hung rope outlines it.
   V eye=cam.o,r=cam.r,u=cam.u,d=cam.d;
   V p=eye+d*1.164f;
   auto out=[&](float a){return r*cosf(a)+u*sinf(a);};
   constexpr M red{197,53,31,LACQUER},white{248,231,187,LINEN},rope{163,113,63,LINEN},sienna{139,82,27,WOOD};
   auto pt=[&](float a,float b){return p+out(a)*(.506f+.087f*cosf(b))+d*(.085f*sinf(b));};
   auto normal=[&](float a,float b){return out(a)*cosf(b)+d*sinf(b);};
   for(int i=0;i<324;i++){
      float a=tau*i/324.f,b=tau*(i+1)/324.f;
      M m=((i+11)%81<22)?white:red;
      for(int j=0;j<36;j++){
         float v=tau*j/36.f,w=tau*(j+1)/36.f;
         V A=pt(a,v),B=pt(b,v),C=pt(b,w),D=pt(a,w),na=normal(a,v),nb=normal(b,v),nc=normal(b,w),nd=normal(a,w);
         smooth(A,B,C,na,nb,nc,m);smooth(A,C,D,na,nc,nd,m);
         if((i+11)%81==0||(i+11)%81==22)rod(A,D,.00192f,white*.78f,5,false);
      }
      auto loop=[&](float t){return p+out(t)*(.605f+.043f*sq(sinf(2*t)))-d*.041f-u*.031f*sq(sinf(2*t));};
      rod(loop(a),loop(b),.0104f,rope,7,false);
      if(i%81==0)rod(pt(a,-1.24f),loop(a),.0086f,white,6);
   }
   for(float sign:{-1.f,1.f}){
     box(p+r*(sign*1.407f)+d*.091f,r*.692f,u*1.371f,d*.041f,{47,142,139,PAINT});
     for(int j=0;j<20;j++)rect(p+r*(sign*(.725f+j*.049f))+d*.048f,r*.003f,u*1.31f,{38,116,107,WOOD});
     box(p+r*(sign*.706f)+d*.091f,r*.028f,u*1.613f,d*.059f,sienna);
   }
}
static void build(){
    mesh.clear();const auto&c=cam.cue;
    layer=HALL;summer::draw(c);
    if(c.shot==CABIN)cabina::draw(c);
    layer=FACES;staff::draw(c);
    layer=STAR;father::draw(c);
    // TUCK is a single on Red and her father. Gold is outside this setup.
    // Drop her partner with her, or his fingertips poke in at frame left.
    layer=PLAYERS;if(c.shot!=TUCK)milo::draw(c);
    #if defined(USE_SISTERS)
    if(c.shot>=SENTINELS&&c.shot<=FAMILY)sisters::draw(c);
    #endif
    layer=LUSTRE;water::draw(c);
    if(c.shot==PIKE){layer=LUSTRE;seaside();}
}
inline float transfer(float x){
    x=max(0.f,x);
    // Log shoulder on sun and linen, firm toe on the blue caps.
    float n=x*(1.394f*x+.251f)/(x*(1.386f*x+.617f)+.193f);
    return 255.f*sqrtf(sat(n));
}
inline void develop(const vector<V>&plate,int w,int h){
    int W=cam.W,H=cam.H;
    float inv=1.f/w;float ax=cam.W/float(w),ay=cam.H/float(h);
    vector<unsigned char> row(w*3);
    for(int y=0;y<h;y++){
       float sy=(y+.5f)*ay-.5f;
       for(int x=0;x<w;x++){
          float sx=(x+.5f)*ax-.5f;
          V c=lookup(plate,W,H,sx,sy);
          if(ax>1.16f){
            float dx=ax*.31f,dy=ay*.31f;
            c=c*.14f+(lookup(plate,W,H,sx-dx,sy-dy)+lookup(plate,W,H,sx+dx,sy-dy)+lookup(plate,W,H,sx+dx,sy+dy)+lookup(plate,W,H,sx-dx,sy+dy))*.215f;
          }
          float l=satLum(c);
          c=mix(tint(l),c,1.029f)*cam.exposure;
          float a=(x-w*.5f)*inv,b=(y-h*.5f)*inv;
          c*=1-.271f*(a*a+b*b);
          V print={transfer(c.x),transfer(c.y),transfer(c.z)};
          row[x*3]=int(print.x+.5f);row[x*3+1]=int(print.y+.5f);row[x*3+2]=int(print.z+.5f);
       }
       fwrite(row.data(),1,row.size(),stdout);
    }
}
static void instant(Shot which,int w,int h,float f,float scale,vector<V>&negative,float weight){
    auto begin=std::clock();auto mark=begin;
    bool notes=getenv("TIMING")!=nullptr;
    auto time=[&](const char*n){
       if(!notes)return;
       auto v=std::clock();fprintf(stderr,"%s %.3f ",n,double(v-mark)/CLOCKS_PER_SEC);mark=v;
    };
    cam.set(which,w,h,f,scale);
    int W=cam.W,H=cam.H;
    primary={cam.o,cam.r,cam.u,cam.d,cam.lens,W,H};
    realWidth=W*len(cam.target-cam.o)/cam.lens;
    build();footlight.expose(which);time("mesh");
    body.reset(W,H);
    exposeMesh(body,primary,false);time("visibility");
    // Cascaded directional depth. Camera-specific close field includes
    // contacting hand, towel, rails etc. Large field covers entire Lido.
    keymap.init(sun,{-.43f,2.65f,2.65f},53.f,w>=1376?2352:1312,false);
    closeAtlas=realWidth<16.f;
    if(closeAtlas)solo.init(sun,cam.target,max(.812f,realWidth*1.48f),w>=1540?2376:1480,true);
    time("sun");
    doReflect=which==FAMILY||which==DROP||which==TANDEM||which==TWO||which==FOAM||which==AIR||which==LIDO||which==SWAN||which==PIKE||which==TOES||which==PLAN||which==DEEP||which==READY||which==RUN||which==BAND||which==GAIT;
    if(doReflect)exposeMirror();time("reflections");
    image.resize(W*H);vector<float> coc(W*H);
    float focusInv=1.f/cam.focalPlane;
    for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++){
       V ray=primary.direction(x+.5f,y+.5f);
       int id=body.ids[k];
       float z=body.z[k];
       coc[k]=cam.lens*cam.aperture*(z-focusInv);
       if(id<0){image[k]=seaSky(cam.o,ray);continue;}
       V p=cam.o+ray/z;
       auto& face=mesh[id];V n=faceNormal(face,p,ray);
       float ao=ambientShadow(body,k,x,y,ray,n,1.f/z);
       V col=dress(face,p,unit(ray),n,1.f/z,ao,false);
       if(p.y<.0f&&abs(p.z)<6.26f&&abs(p.x)<12.51f)col=water::wet(p,n,col);
       image[k]=col;
    }
    time("print");
    vector<V> result=image;
    for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++){
       V ray=primary.direction(x+.5f,y+.5f);
       float z=body.z[k],stop=z>0?1.f/z:65536.f;
       if(cam.o.y>0&&which!=TWO&&which!=AIR){
          if(ray.y>-.00001f)continue;
          float d=-cam.o.y/ray.y;
          if(d>stop) {
             const float hit=which==SWAN?10.f:20.25f;
             if((which!=SWAN&&which!=PIKE) || cam.cue.t<hit-.04f ||
                cam.cue.t>hit+.366f || d>stop+3.5f)continue;
          }
          V p=cam.o+ray*d;
          if(abs(p.x)>12.501f||abs(p.z)>6.251f)continue;
          if(d<=stop)coc[k]=cam.lens*cam.aperture*(1.f/d-focusInv);
       }
       float l=len(ray);
       result[k]=water::pixel(cam.o,ray/l,image[k],stop*l);
       if(which==DEEP||which==TWO||which==FOAM||which==AIR)coc[k]=cam.lens*cam.aperture*(water::focus(ray/l,body.z[k])-focusInv);
       if(which==SWAN||which==PIKE){
          float depth=water::focus(ray/l,0.f);
          if(depth>0)coc[k]=max(coc[k],cam.lens*cam.aperture*(depth-focusInv));
       }
    }
    time("pool");
    if(cam.aperture>.00001f)lensBlur(result,coc);
    time("lens");
    if(negative.empty()){
       negative=std::move(result);
       if(weight!=1.f)for(auto&pix:negative)pix=pix*weight;
    } else {
       for(size_t i=0;i<result.size();++i)negative[i]+=result[i]*weight;
    }
    time("gate");
    if(notes)fprintf(stderr,"\n%s @%.4f %zu tris %.4fs CPU\n",slate[which].name,cam.cue.t,mesh.size(),double(std::clock()-begin)/CLOCKS_PER_SEC);
}

// Each shutter sample is a complete visit to the set. Shadows, reflected
// water, eyelids, focus and cotton move with the actors, before the colour
// curve and the grain. The angle tightens on the two fast water entries.
static void negative(Shot which,int w,int h,int f){
    float at=slate[which].start+f/24.f;
    int n=1;float angle=163.f;
    switch(which){
    case TWO:n=at<98.83f?15:4;angle=105.f;break;
    case SWAN:case PIKE:{
       float until=(which==SWAN?10.f:20.25f)-at;
       n=until<.58f&&until>-.25f?(which==SWAN?13:7):3;angle=128.f;break;
    }
    case TANDEM:n=at<97.72f?6:9;angle=143.f;break;
    case RULES:
       // The short pan is nearly 180 pixels per frame at the gate.
       // Two exposures made a pair of whistles. Resolve the sweep before
       // settling on a still face. The shop awning remains in registration.
       n=f==0?19:(f<5?43:(f==5?27:(f==6?7:2)));
       angle=f<=6?128.f:163.f;break;
    case PATENT2:n=13;angle=130.f;break;
    case RUN:case GAIT:n=7;angle=137.f;break;
    case BAND:n=6;angle=139.f;break;
    case DROP:n=7;angle=138.f;break;
    case MATCH:n=at>=108.4f&&at<109.33f?5:3;break;
    case COUNT:n=at>96.72f?7:3;break;
    case FOAM:case AIR:case DEEP:case TUCK:case FAMILY:
    case RUNG:case REVERSE:case WALK:case CLIMB:case FINGERS:case ROSSO:
    case ORO:case COSTUME:case GIGGLES:case CABIN:case KNOCK:n=3;break;
    case MILO:case SALT:case WITHDRAW:case ARITHMETIC:case SENTINELS:
    case EXCHANGE:case COURAGE:case HEELS:
    case COMPANY:case READY:case TOES:n=2;break;
    default:break;
    }
#ifdef TESTCAM
    n=1;
#endif
    constexpr int maxExposures=48;
    if(auto* e=getenv("SHUTTER_SAMPLES"))n=std::clamp(atoi(e),1,maxExposures);
    n=std::clamp(n,1,maxExposures);
    float ss=w<1176?1.42f:n>=5?1.10f:n>=2?1.22f:1.33f;
    if(auto* e=getenv("SS"))ss=std::clamp(float(atof(e)),1.f,2.f);
    float last=(slate[which].end-slate[which].start)*24.f-1.f;
    vector<V> emulsion;
    float normal=0,weights[maxExposures];
    for(int j=0;j<n;j++){
       float u=(j+.5f)/n;
       weights[j]=.84f-.16f*cosf(tau*u);
       normal+=weights[j];
    }
    for(int j=0;j<n;j++){
       float atf=f+((j+.5f)/n-.5f)*angle/360.f;
       instant(which,w,h,std::clamp(atf,0.f,last),ss,emulsion,weights[j]/normal);
    }
    develop(emulsion,w,h);
}
}
