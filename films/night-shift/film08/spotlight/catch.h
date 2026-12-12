// Resolve contact in the moving palm frame. A high-resolution depth
// section through the cupped glove is sufficient for this small rigid
// body. The bottom-most glass point changes as the sweet goes on rolling.
// Compute it again after each exposure, including random-access renders.
struct Catch {
 static constexpr int size=111;
 static constexpr float pixels=5.11f;
 V U,VV,N,origin;
 array<float,size*size> glove;
 float lift=-1000.f,pad=0;
 Catch(const Glove&g,V centre):
  U(g.vec({1,0,0})),VV(g.vec({0,1,0})),N(g.vec({0,0,-1})),origin(centre){
    glove.fill(-1000.f);
 }
 V local(V p)const{
  V d=p-origin;
  return {U.dot(d)*pixels+(size-1)*.5f,VV.dot(d)*pixels+(size-1)*.5f,N.dot(d)};
 }
 void add(const Surface&m,bool sugar){
   std::vector<V> points(m.v.size());
   for(size_t i=0;i<points.size();i++)points[i]=local(m.v[i].p);
   auto triangle=[&](int a,int b,int c){
    World::tri<true>(points[a],points[b],points[c],size,size,[&](int k,float z,float,float){
      if(!sugar)glove[k]=max(glove[k],z);
      else if(glove[k]-z>lift){lift=glove[k]-z;pad=glove[k];}
    });
   };
   if(!m.index.empty()){
     for(const auto&i:m.index)triangle(i[0],i[1],i[2]);
   }else{
     for(int y=0;y<m.ny;y++)for(int x=0;x<m.nx;x++){
       int i=x+y*(m.nx+1),j=i+m.nx+1;
       triangle(i,i+1,j);triangle(i+1,j,j+1);
     }
   }
 }
 V settle(Surface&m,float f,bool encore,V& contact){
    add(m,true);
    if(lift<-38.f||lift>19.f)return V();
    float approach=max(0.f,80.f-f);
    float u=sat((f-80.f)/6.f);
    float travel=approach*(1.32f+.126f*approach);
    float indentation=.049f+.048f*ta(f,80,1.1f,1.7f)+.021f*ta(f,86,1.3f,1.9f);
    float arc=encore?-.049f:travel+12.48f*u*(1-u)-indentation;
    float follow=encore?1.f:ss(75.f,77.f,f);
    // The palm can stop an approaching lozenge, never pull it down.
    float correction=lift+arc;
    if(!encore&&f<80)correction=max(0.f,correction);
    V move=N*(correction*follow);
    contact=origin+N*pad;
    for(auto&v:m.v)v.p+=move;
    return move;
 }
};
