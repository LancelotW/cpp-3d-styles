#pragma once
// Camera-centred inverse height field. Seen from below, every underside casts
// three increasingly soft penumbrae into the granular floor. Width increases
// with the local separation of object and floor. This keeps rising heels and
// the trundling shell honest even when the key rakes sideways across the beach.
struct Footing{
   Mask near,broad,halo;float x0,z0,k;
   void diffuse(Mask& a,int r){
       int w=a.w,h=a.h;Mask t(w,h);
       float ratio=1.f/(2*r+1);
       for(int j=0;j<h;j++){
           float acc=0;
           for(int i=-r;i<w;i++){
               if(i+r<w)acc+=a(i+r,j);
               if(i>r)acc-=a(i-r-1,j);
               if(i>=0)t(i,j)=acc*ratio;
           }
       }
       for(int i=0;i<w;i++){
           float acc=0;
           for(int j=-r;j<h;j++){
               if(j+r<h)acc+=t(i,j+r);
               if(j>r)acc-=t(i,j-r-1);
               if(j>=0)a(i,j)=acc*ratio;
           }
       }
   }
   void build(const Stage&g,V target,float span,int side){
       int n=side;
       SunMap under;
       under.init(target,V(0,-1,0),span,n,g);
       // For direction -Y, under.u is +Z and under.v is -X.
       target=under.origin;
       k=n/span;x0=n*.5f+target.x*k-.5f;z0=n*.5f-target.z*k-.5f;
       near=Mask(n,n);broad=Mask(n,n);halo=Mask(n,n);
       bool active=false;
       for(int j=0;j<n;j++)for(int i=0;i<n;i++){
           float y=target.y-under.z(i,j);if(y>3.6f)continue;
           float x=(x0-j)/k,z=(i-z0)/k;
           float lift=max(.0f,y-ground(x,z));
           near(i,j)=ss(.217f,.006f,lift);
           broad(i,j)=ss(.79f,.0f,lift);
           halo(i,j)=ss(3.221f,.327f,lift);
           active=true;
       }
       if(active){
          diffuse(near,max(1,int(.043f*k)));
          diffuse(broad,max(2,int(.188f*k)));
          diffuse(halo,max(4,int(.483f*k)));
          diffuse(halo,max(2,int(.261f*k)));
       }
   }
   float shade(V p)const{
       float x=p.z*k+z0,y=-p.x*k+x0;
       if(x<.1f||x>near.w-1.1f||y<.1f||y>near.h-1.1f)return 1.f;
       float a=near.sample(x,y),b=broad.sample(x,y),c=halo.sample(x,y);
       return max(.089f,1-.674f*a-.428f*b-.401f*c);
   }
};
