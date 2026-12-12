#pragma once
// Long, narrow points worked in pearl silk on the back of an evening glove.
// The two rows meet at each end. Follow a shallow curve from the bases
// of the fingers to the wrist, over the bulge of the extensor tendons.
struct Pointing {
 float twins=0,groove=0,cord=0,ends=0;
 Pointing(float x,float y,float c){
  if(x<45.f||x>104.f)return;
  for(int j=-1;j<=1;j++){
    float start=54.8f-3.2f*j+5.1f*abs(j),end=99.8f-2.6f*j-2.1f*abs(j);
    if(x<start-2.f||x>end+2.f)continue;
    float u=sat((x-start)/(end-start));
    float centre=-23.8f+c*10.97f+j*(14.31f-5.87f*u)+.037f*(x-68.f)+1.08f*sq(u-.29f);
    float offset=y-centre+.071f*sinf(.571f*x+1.67f*j);
    float width=.85f*sqrtf(max(0.f,4.f*u*(1.f-u)));
    float body=ss(0.f,.044f,u)*ss(1.f,.953f,u);
    float edge=abs(offset)-width;
    float d=sinf(4.11f*x+2.4f*offset+j);
    float hem=gauss(edge/.38f);
    twins+=body*hem;
    groove+=body*(.78f*gauss((edge-.53f)/.39f)+.41f*gauss(offset/.37f));
    cord+=body*hem*(.57f+.43f*d*d);
    float bar=min(sq((x-start)/.79f),sq((x-end)/.79f))+sq(offset/.44f);
    ends+=expf(-bar);
  }
 }
};

// The thumb has its own fitted piece. Its inner seam takes the strain
// as the hand turns over and the palm opens under the falling lozenge.
struct Saddle {
 float line=0,hem=0,backstitch=0;
 Saddle(float x,float y,float z,float c){
   if(x<26.f||x>89.f||y<-11.f||y>32.f)return;
   float a=(x-59.f+6.f*c)*.78f,b=(y-11.f-c*4.8f)*1.03f;
   float d=sqrtf(a*a+b*b)-19.21f;
   if(abs(d)>2.36f)return;
   float u=atan2f(a,-b);
   float w=ss(30.f,38.f,x)*ss(29.f,18.f,y)*ss(.04f,-.48f,z);
   float r=d+.07f*cosf(7.f*u);
   line=w*gauss(r/.397f);
   hem=w*gauss((abs(r)-.61f)/.37f);
   backstitch=w*gauss((r-.93f)/.32f)*ss(-.39f,.33f,cosf(79.6f*u+.91f*r));
 }
};
