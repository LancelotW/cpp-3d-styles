#pragma once
// A short standing pile. The yarn is attached to barycentric coordinates
// on the folded towel. Project the two legs of each little loop through the
// taking lens. Coverage gives sub-pixel cotton its weight without a second
// complete oversampling pass on the basket.
void World::nap(const Surface&m,int id,float direction,int length,int end){
 if(w<410)return;
 Rng random(21071u+203u*id);
 int count=draft?40593:89500;
 loops.reserve(loops.size()+count*2/5);
 for(int j=0;j<count;j++){
   bool hem=j%4==2;
   float a=hem?random():random(.63f,1.f),b=hem?length+random()*end:random()*length;
   float h=1.f+random(-.54f,.59f),angle=random(0,2*pi);
   float s=random(.77f,1.16f),scale=random(.16f,.44f);
   int i=min(int(a*m.nx),m.nx-1),k=int(b);
   const auto&A=m.v[i+k*(m.nx+1)];
   const auto&B=m.v[i+k*(m.nx+1)+1];
   const auto&C=m.v[i+(k+1)*(m.nx+1)];
   const auto&D=m.v[i+(k+1)*(m.nx+1)+1];
   float q=a*m.nx-i,t=b-k;
   V n=mix(mix(A.n,B.n,q),mix(C.n,D.n,q),t).unit()*direction;
   float nv=n.dot(V(0,.43f,.90f));
   if(nv<-.51f)continue;
   if(nv>.38f&&j%8!=0)continue;
   V x=(B.p-A.p).unit(),y=x.cross(n).unit();
   V across=(x*cosf(angle)+y*sinf(angle))*scale;
   V p=mix(mix(A.p,B.p,q),mix(C.p,D.p,q),t);
   V uv=mix(mix(A.uv,B.uv,q),mix(C.uv,D.uv,q),t);
   V col=spugna::stripe(id,uv.x);
   float stripe=band(19.5f,24.5f,.28f,uv.x)+band(32.75f,35.25f,.24f,uv.x);
   col=mix(col,hex(spugna::ivory),max(stripe,.39f*ss(.91f,.98f,uv.z)));
   loops.push_back({p,n,across,col,h*(hem?.74f:.91f),s});
 }
}
void World::fibres(vector<V>&lit)const{
 if(loops.empty())return;
 for(auto&r:loops){
   V p=cam.project(r.p);
   if(p.x<2||p.y<2||p.x>W-3||p.y>H-3)continue;
   int center=int(p.x+.5f)+W*int(p.y+.5f);
   auto&frag=sample[center];
   float dz=frag.dep-p.z;
   if(dz< -2.5f)continue;
   float nv=r.n.dot(cam.z);
   float root=cam.f/p.z;
   float radius=.154f*root;
   V n=r.n;
   V v=r.across;
   V top=cam.project(r.p+n*r.height+v*.4f);
   V tangent=V(cam.x.dot(v),cam.y.dot(v))*root;
   V color;
   bool near=dz<4.f&&((frag.mat>=ROSSO&&frag.mat<=BLU)||frag.mat==PILE);
   if(near)color=(lit[center]+r.dye*.154f)*r.shade;
   else{
     float sunbeam=key.visible(r.p+n*.61f,n,.63f,1.1f);
     V skylight=V(.26f,.32f,.35f)+V(1.1f,.94f,.74f)*(sunbeam*sat(.17f+n.dot(sun)));
     color=(r.dye*skylight+V(.041f,.038f,.031f))*r.shade;
   }
   if(nv<.5f)color+=V(1.f,.98f,.83f)*(.041f*sat(.55f+n.dot(sun)));
   auto segment=[&](V a,V b){
     V u=(b-a).xy();float den=1.f/(u.dot(u)+.0001f);
     float span=.55f+radius;
     int x0=max(0,int(ceilf(min(a.x,b.x)-span))),x1=min(W-1,int(floorf(max(a.x,b.x)+span)));
     int y0=max(0,int(ceilf(min(a.y,b.y)-span))),y1=min(H-1,int(floorf(max(a.y,b.y)+span)));
     for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
       V d=V(x-a.x,y-a.y);float q=sat(u.dot(d)*den);
       float w=sat(span-(d-u*q).len())*min(1.f,radius*2.61f);
       int i=x+y*W;
       if(w<.02f||sample[i].dep+.29f<mix(a.z,b.z,q))continue;
       lit[i]=mix(lit[i],color,w*(near?.49f:.70f));
     }
   };
   segment(p-tangent,top);segment(top,p+tangent);
 }
}
