#include "pair.h"
#define main beach_main
#include ".study/sea/main.cpp"
#undef main

// The two planes meet as the camera comes out of the woodcut. A wide
// view all the way through the gilt would expose the unfinished back of
// the portrait, then retreat, then approach again. Start the nearer plane
// outside the gate. Both lenses are registered by the first ball contact.
static double leftEdge(const tide::Lens& v){
  double mm=tide::shoulderMM/v.g;
  return tide::mix(tide::sandEdge+75.*mm,
      tide::portraitX(v.follow.x)-v.x*mm,tide::ease(16.88,17.59,v.t));
}
static double gilding(double t){
  tide::Lens v(t);
  return (tide::rugEdge-leftEdge(v))*v.g/tide::shoulderMM;
}

Cross::Cross(int frame,int W,int H):w(W),h(H),t(frame/24.){
  using namespace tide;
  Lens v(t);
  Sheet image(w,h);
  // This is the same emulsion, footwork, paw marks and wash as in the
  // earlier ocean negative. A second exposure supplies just the opacity
  // where the animal casts a shadow on the chased wood.
  landscape(image,v);
  whitening(v);
  hairs();
  inkwash=impress(image,v);
  x=v.x;y=v.y;scale=v.g;
  world=portraitX(returnX(t));
  left=leftEdge(v);
  sweep=(gilding(t+.5/24.)-gilding(t-.5/24.))*w/1920.;
  dog=actor(v);
  Sheet soft(w,h);
  dogPaint(v,dog);
  CGContextFlush(soft.context);
  matte.resize(w*h);
  for(int i=0;i<w*h;i++)matte[i]=soft.px[4*i+3];
}
