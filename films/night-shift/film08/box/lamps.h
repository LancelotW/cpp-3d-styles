// The bulbs sit hundreds of millimetres behind the action. Resolve the
// convolution of a circular filament and the entrance pupil analytically
// rather than letting one or two far samples turn into a little polygon.
void World::bulbs(vector<V>&color,const vector<float>&depth,int w,int h){
 for(auto &bulb:houseLights){
  V centre=cam.project(bulb.p);float z=centre.z;if(z<.01f)continue;
  centre.x=(centre.x+.5f)*w/W-.5f;centre.y=(centre.y+.5f)*h/H-.5f;
  float field=2.f*centre.x/w-1.f;
  float size=min(w*.024f,abs(z-focus)*blur*w*.00032f);
  float radius=bulb.radius*cam.f*w/(z*W)*.69f;
  float peak=float(w)*.0011f+size+radius;
  if(centre.x < -peak||centre.y < -peak||centre.x>w+peak||centre.y>h+peak)continue;
  float height=1.f-.073f*sq(field),aspect=.928f-.126f*sq(field);
  float scale=1.f/(pi*sq(size));
  int x0=max(0,int(centre.x-peak)),x1=min(w-1,int(centre.x+peak+1));
  int y0=max(0,int(centre.y-peak)),y1=min(h-1,int(centre.y+peak+1));
  // The velvet trim can occult part of a bulb. Its own blur circle is
  // much smaller than the distant one. Measure the coverage of this iris.
  auto open=[&](int i,int j){
   int q=clamp(i,0,w-1)+w*clamp(j,0,h-1);return depth[q]>=z-2.f?1.f:.0f;
  };
  float a=w*.0084f;
  V points[29];
  for(int g=0;g<29;g++){
    float theta=2.39996323f*g;
    points[g]=V(cosf(theta),sinf(theta))*sqrtf((g+.5f)/29.f)*a;
  }
  for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
    V q((i-centre.x)/aspect,(j-centre.y)/height);
    float d=q.len();
    if(d>radius+size)continue;
    float v=0.f;
    for(auto p:points)v+=open(int(i+p.x+.5f),int(j+p.y+.5f));
    v=smooth(v*(1.f/29.f));
    if(v==0.f)continue;
    float a2=pi*sq(min(radius,size));
    if(d>abs(radius-size)){
      float x=(sq(d)+sq(size)-sq(radius))/(2.f*d),y=d-x;
      float h=sqrtf(max(0.f,sq(size)-sq(x)));
      a2=sq(size)*acosf(clamp(x/size,-1.f,1.f))+sq(radius)*acosf(clamp(y/radius,-1.f,1.f))-d*h;
    }
    float edge=gauss((d-size)/(.24f*radius+.081f*size));
    float e=max(0.f,a2*scale)*(1.07f+.11f*edge);
    V c=bulb.energy*(e*v);
    color[i+j*w]+=c;
  }
 }
}
