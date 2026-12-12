#pragma once
#include "../hound/dog.hpp"
// The shoulder and all four contacts are measured on one ground line.
struct Cross{
  int w,h;
  double t,x,y,scale,world,left,sweep;
  dog::Pose dog;
  std::vector<unsigned char> inkwash,matte;
  Cross(int frame,int W,int H);
};
