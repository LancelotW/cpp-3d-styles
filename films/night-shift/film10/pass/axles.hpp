#pragma once
// On a constant grade in a turn, a plane tangent at the centre of the
// chassis can miss the surface beneath an outboard tyre by several mm.
// Project each wheel independently onto its own station on the road.
inline V seatTyre(const Car& c,int side,int front){
 V p=c.point(side*(c.red?.758f:.747f),0,front*(c.red?1.22f:1.20f));
 float station=c.station;
 for(int i=0;i<2;i++){
  Road q=road(station);V local=q.local(p);
  station+=local.z/(1.f-q.curve*local.x);
 }
 Road contact=road(station);
 // Loaded tread includes a softened contact patch approximately 1 mm
 // above the nominal axle radius. Settle it in the surface water.
 float gap=dot(p-contact.p,contact.u)+.000993f;
 return c.u*(-gap/std::max(.75f,dot(c.u,contact.u)));
}
struct AxleSeats {
 V delta[2][2][2];
 void measure(const Car* car){
  for(int i=0;i<2;i++)for(int x=0;x<2;x++)for(int z=0;z<2;z++)
   delta[i][x][z]=seatTyre(car[i],2*x-1,2*z-1);
 }
 V at(int id,V local)const{return delta[id][local.x>0][local.z>0];}
};
