// The fingers do not telescope when they turn over. Swing each bone
// through its own angle about the preceding joint and transport its tip.
inline V articulate(V oldDirection,V newDirection,float t){
  V a=oldDirection.unit(),b=newDirection.unit();
  float dot=clamp(a.dot(b),-1.f,1.f);
  if(t>=1.f)return b;
  if(t<=0.f)return a;
  if(dot>.999f)return mix(a,b,t).unit();
  float arc=acosf(dot);
  return a*cosf(arc*t)+(b-a*dot).unit()*sinf(arc*t);
}
inline V pointBone(float angle,float sweep){
  return {-cosf(angle)*cosf(sweep),-sinf(sweep),-sinf(angle)*cosf(sweep)};
}
inline void unroll(const Glove&g,Rail*fingers){
  if(g.cup<=0.f)return;
  float cup=g.cup,concert=g.cradle,guard=sat(g.guard);
  float fall=concert+.64f*guard;
  // When she turns the hand out, the pinky and ring fingers are last
  // to open. The middle finger goes long to give the sweet a deep palm.
  static constexpr float mcp[4]={.337f,.148f,.263f,.39f};
  static constexpr float pip[4]={.679f,.439f,.757f,.936f};
  static constexpr float dip[4]={.835f,.594f,.927f,1.191f};
  static constexpr float splay[4]={-.091f,-.026f,.027f,.076f};
  static constexpr V base[4]={{45.01f,5.4f,.04f},{43.55f,-10.9f,.72f},
                 {48.18f,-26.15f,.3f},{55.25f,-40.59f,-.35f}};
  for(int j=0;j<5;j++){
    Rail& r=fingers[j];
    int i=max(0,j-1);
    V palm,knuckle,goal[3];
    float wind=cup*(1.f-cup);
    if(!j){
      palm={82.2f,3.2f,-3.97f};
      knuckle={66.36f,13.61f,-7.3f};
      goal[2]=pointBone(.251f+.031f*fall,-.769f+.024f*concert);
      goal[1]=pointBone(.581f+.097f*fall+.211f*guard,-.474f+.12f*guard);
      goal[0]=pointBone(.827f+.14f*fall+.31f*guard,-.053f+.167f*fall+.27f*guard);
    }else{
      float edge=i/3.f;
      float lift=g.cradle*(.083f+.014f*edge);
      // The outside fingers close first around the landing.
      float brace=guard*(.67f+.49f*edge);
      float spread=splay[i]*(1.27f-.65f*fall);
      palm={66.28f+sq(edge)*6.9f,base[i].y,1.78f-.59f*i};
      knuckle=base[i];
      goal[2]=pointBone(mcp[i]+.61f*lift+.112f*brace,spread);
      goal[1]=pointBone(pip[i]+1.61f*lift+.347f*brace,spread*.21f);
      goal[0]=pointBone(dip[i]+2.33f*lift+.406f*brace,-.87f*spread);
    }
    V end[3];
    for(int h=2;h>=0;--h){
      V d=r.piv[h].pos-r.piv[h+1].pos;
      float lag=(j==0?-.027f:j==1?-.089f:j==2?-.031f:j==3?.018f:.074f);
      float weight=cup-4.f*wind*(lag+.024f*(2-h));
      end[h]=articulate(d,goal[h],weight)*d.len();
    }
    r.piv[4].pos=mix(r.piv[4].pos,palm,cup);
    r.piv[3].pos=mix(r.piv[3].pos,knuckle,cup);
    for(int h=2;h>=0;--h)r.piv[h].pos=r.piv[h+1].pos+end[h];
  }
}
