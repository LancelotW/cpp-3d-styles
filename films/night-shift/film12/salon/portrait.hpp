#pragma once
// The vermilion is built in layers, rubbed and brushed into thin glazes.
// Its highlight is made of flecks, never a smooth white plastic dot.
struct RedBall{
 static void lay(CGContextRef g,V position,float rad,float angle,double t){
   CGContextSaveGState(g);CGContextTranslateCTM(g,position.x,position.y);
   CGContextScaleCTM(g,rad,rad);
   Rng r(78);CGContextBeginPath(g);
   for(int i=0;i<86;++i){
     float phi=i*(2*pi/86),rho=1.f+r(-.006f,.006f)+.005f*sinf(11*phi+angle);
     if(i==0)CGContextMoveToPoint(g,rho,0);
     else CGContextAddLineToPoint(g,rho*cosf(phi),rho*sinf(phi));
   }
   CGContextClosePath(g);CGContextClip(g);
   ink(g,0x7d090b);CGContextFillRect(g,{-1.1,-1.1,2.2,2.2});
   wash(g,{-.15f,-.28f},1.41f,1.43f,0xe7160d,1.f,0,.46f);
   wash(g,{-.29f,-.44f},1.19f,1.09f,0xff360c,.985f,-.36f,.54f);
   wash(g,{.39f,.81f},1.064f,.31f,0xef4516,.43f,-.54f,1.f);
   wash(g,{.61f,.43f},.62f,.23f,0x650007,.51f,-.81f);
   wash(g,{-.42f,-.57f},.57f,.36f,0xffb048,.48f,-.48f);
   for(int i=0;i<180;i++){
     float a=r(.0f,2*pi)+angle,d=sqrtf(r()),x=d*cosf(a),y=d*sinf(a);
     float u=atan2f(y+.19f,x+.25f)+pi*.5f+r(-.23f,.23f);
     V q(x,y);V b(cosf(u),sinf(u));
     V start=q-b*r(.03f,.18f),end=q+b*r(.017f,.23f);
     V c=i%5?unitColour(0xff8b3a):unitColour(0x520709);
     CGContextSetRGBStrokeColor(g,c.x,c.y,c.z,r(.028f,.134f));
     CGContextSetLineWidth(g,r(.002f,.022f));CGContextBeginPath(g);
     CGContextMoveToPoint(g,start.x,start.y);
     CGContextAddQuadCurveToPoint(g,q.x-b.y*.044f,q.y+b.x*.044f,end.x,end.y);CGContextStrokePath(g);
   }
   wash(g,{-.373f,-.56f},.265f,.149f,0xffcd6f,.66f,-.6f);
   for(int i=0;i<64;i++){
    float len=i>57?.105f:r(.001f,.025f);
    float x=r(-1,1),y=r(-1.f,1.f);
    V q(-.38f+.114f*x-.019f*y,-.57f-.078f*x+.058f*y);
    CGContextSaveGState(g);CGContextTranslateCTM(g,q.x,q.y);CGContextRotateCTM(g,-.6f);
    ink(g,i>55?0xffedbe:0xffe2a5,r(.22f,.72f));oval(g,{0,0},len,r(.004f,.012f));CGContextRestoreGState(g);
   }
   ink(g,0xffebc8,.74f);oval(g,{-.73f,-.31f},.02f,.034f);
   CGContextRestoreGState(g);
 }
};
#include "shutter.hpp"
struct Linen{
 struct Skin {float grain,u,v,crack;};
 vector<Skin> surface;
 static constexpr int N=1024;
 inline static int index(int x,int y){return (x&(N-1))+((y&(N-1))*N);}
 // Tiny dry islands on the upper paint film, over crossed flax fibres.
 void prepare(){
  if(!surface.empty())return;
  surface.resize(N*N);
  for(int j=0;j<N;j++)for(int i=0;i<N;i++){
    float x=.32f*i,y=.32f*j;
    float a=x*.080f+.054f*noise(x*.3f,y*.32f)+.096f*noise(x*.9f,y*.88f),
          b=y*.09f+.057f*noise(y*.31f,x*.37f)+.088f*noise(y*.9f,x*.88f);
    int ax=int(floorf(a)),by=int(floorf(b));
    float a0=20.f,a1=20.f,sa=.2f;
    for(int dj=-1;dj<=1;dj++)for(int di=-1;di<=1;di++){
     int q=ax+di,r=by+dj;
     float px=q+.1f+.84f*grainHash(q,r),py=r+.1f+.84f*grainHash(q+371,r+1490);
     float d=sq(a-px)+sq(b-py);
     if(d<a0){a1=a0;a0=d;sa=grainHash(q+20,r-23);}
     else a1=min(a1,d);
    }
    float crack=ss(.035f,.004f,a1-a0)*smooth(.15f+sa*1.f+noise(x*.04f,y*.05f));
    float threadX=(i+noise(.01f*x,.029f*y)*7.f+noise(.29f*x,.28f*y)*.86f)*1.522f;
    float threadY=(j+noise(.03f*x,.014f*y)*5.f+noise(.24f*x,.32f*y)*.69f)*1.296f;
    float twill=.5f+.5f*cosf(.5f*threadX)*sinf(.5f*threadY);
    float warp=.145f*(sinf(threadX)*twill+sinf(threadY)*(1.f-twill));
    float gouache=(.76f*noise(x*.7f,y*.67f)+.48f*noise(.39f*x,.9f*y)+.28f*(grainHash(i,j)-.5f));
    float h=.36f*gouache+.56f*warp-.176f*crack+.066f*noise(x*.054f,y*.05f);
    surface[index(i,j)]={h,.0f,.0f,crack};
  }
  for(int j=0;j<N;j++)for(int i=0;i<N;i++){
    auto& a=surface[index(i,j)];
    a.u=surface[index(i-1,j)].grain-surface[index(i+1,j)].grain;
    a.v=surface[index(i,j-1)].grain-surface[index(i,j+1)].grain;
  }
 }
 Skin at(float x,float y)const{
   float a=x*3.125f+.033f*y,b=y*3.125f+.016f*x;
   int i=int(floorf(a)),j=int(floorf(b));
   auto lin=[](Skin a,Skin b,float t){return Skin{mix(a.grain,b.grain,t),mix(a.u,b.u,t),mix(a.v,b.v,t),mix(a.crack,b.crack,t)};};
   return lin(lin(surface[index(i,j)],surface[index(i+1,j)],a-i),lin(surface[index(i,j+1)],surface[index(i+1,j+1)],a-i),b-j);
 }
};
struct Canvas {
 Linen linen;
 Bitmap image;
 void draw(const Cues& cu){
   auto& cam=cu.cam;
   float left=1e7f,right=-left,top=left,bottom=-left;
   for(float x:{-.02f,1.02f})for(float y:{-.02f,1.02f}){
     V q=cam.plane(x*cam.w,y*cam.h);
     left=min(left,q.x);right=max(right,q.x);top=min(top,q.y);bottom=max(bottom,q.y);
   }
   if(cu.fish){left=0;right=2000;top=0;bottom=1500;}
   if(!cu.inPicture){left=max(0.f,left);right=min(right,2000.f);top=max(0.f,top);bottom=min(1500.f,bottom);}
   float s=cu.fish?.41f:min(4.6f,cam.scale*1.18f);
   left=floorf(left);top=floorf(top);
   int w=max(16,int(ceilf((right-left)*s))+3),h=max(16,int(ceilf((bottom-top)*s))+3);
   image.setup(w,h,left,top,s);
   auto g=image.g;
   CGContextSaveGState(g);
   oils::paint(g,cu.open,cu.sec,cam.aim.x);
   CGContextRestoreGState(g);
   float t=cu.t;
   auto& p=cu.p;
   float width=cu.g;
   V foot((p.hip.x+p.shoulder.x)*.5f,cu.carpetY);
   float curled=cu.a.move==dog::Move::Sleep||cu.a.move==dog::Move::Wake?1.f:
     cu.a.move==dog::Move::Rise?ss(.713f,.017f,float(cu.a.u)):0.f;
   // Burnt umber glazes break up the carpet just beneath the animal.
   float length=clamp(1.f-(cu.carpetY-float(p.shoulder.y))/width,.0f,1.f);
   wash(g,foot+V(63,4),width*(1.19f+.11f*length),width*.188f,0x230e0c,.38f+length*.14f,-.014f);
   if(curled>.0001f){
     wash(g,foot+V(-117,-12),width*1.39f,width*.222f,0x1c0b08,curled*.79f);
     wash(g,foot+V(18,-8),width*1.04f,width*.070f,0x120904,curled*.96f);
     wash(g,foot+V(-212,-5),width*.931f,width*.052f,0x180908,.86f*curled);
     // The forehead lifts several frames before the rump. Leave the
     // glazes on the rug, diffusing separately as each part springs up.
     float jaw=ss(231.f,66.f,cu.carpetY-p.nose.y);
     float seat=ss(237.f,103.f,cu.carpetY-p.hip.y);
     wash(g,{float(p.hip.x)+37,cu.carpetY-20},161,41,0x1b0d07,.88f*curled*seat);
     wash(g,{float(p.nose.x)+24,cu.carpetY-4},160-36*jaw,76-23*jaw,0x240f05,.59f*curled*jaw,-.09f);
   }
   for(int k=0;k<4;++k){
     V paw=asPos(p.paw[k]);float d=clamp((cu.carpetY-paw.y)/width,0.f,.94f);
     wash(g,{paw.x+27*d,cu.carpetY+4},47+181*d,12+57*d,0x2e0d06,(.916f-.61f*ss(.006f,.18f,d)-.16f*d),-.025f);
     if(p.planted[k]&&d<.022f)wash(g,{paw.x,cu.carpetY},37,6.8f,0x110808,.56f);
   }
   float d=clamp((cu.carpetY-cu.rad-cu.ball.y)/cu.g,0.f,.975f);
   wash(g,{cu.ball.x+69*d,cu.carpetY+3},63+61*d,13+31*d,0x290905,.78f-.51f*d,-.018f);
   // Rework the animal in the very same split brush as the dress.
   // A small board follows the lens, with quiet margins. All strokes are
   // pinned to the carpet, not the camera, even when the room pans.
   float w0=max(left-25.f,float(p.c.x)-width*2.44f),w1=min(right+25.f,float(p.c.x)+width*2.44f);
   float h0=max(top-25.f,cu.carpetY-1.86f*width),h1=min(bottom+25.f,cu.carpetY+.16f*width);
   Shutter shutter(cu);
   if(w1>w0&&h1>h0){
     double renderScale=clamp(double(s)*.87,.93,2.46);
     double maxScale=sqrt(1.85e6/((w1-w0)*(h1-h0)));
     double density=min(renderScale,maxScale);
     double xx=floor(w0*density)/density,yy=floor(h0*density)/density;
     oils::Board board({xx,yy,w1-xx,h1-yy},density);
     shutter.actor(board,cu);
     board.scumble(.64,.97,2);
     oils::Panel dogLayer;dogLayer.adopt(board);dogLayer.draw(g);
   }
   shutter.lacquer(g,cu,s);
   CGContextSaveGState(g);oils::fingers(g,cu.open,t);CGContextRestoreGState(g);
   oils::foreground(g,cu.sec,cam.aim.x);
   image.finish();
   if(!cu.fish)linen.prepare();
 }
 V paint(const Cues& c,V point,V dir,float pixels)const{
   float x=point.x,y=point.y;
   auto silk=linen.at(x,y);
   float detail=ss(.33f,2.67f,pixels);
   float impulse=silk.u+silk.v;
   V sr=image.at(x+silk.u*.376f,y+silk.v*.324f);
   V col=square(sr); float e=luma(col);
   float crack=ss(.41f,2.21f,pixels);
   float tooth=(.22f+.48f*detail)*silk.grain;
   col*=max(.44f,1.f+tooth-silk.crack*(.19f+.27f*crack));
   float r=powf(sat(.37f+.87f*(.52f*silk.u+.84f*silk.v)),4.0f);
   float shine=(.0032f+.037f*detail)*r*ss(.009f,.112f,e);
   col+=V(.95f,.79f,.56f)*shine;
   return col;
 }
};
