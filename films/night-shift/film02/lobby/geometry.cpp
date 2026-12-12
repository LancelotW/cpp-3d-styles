#include "lobby.h"

void Scene::oriented(V p,V x,V y,V z,Mat m){
    V a=p-x-y-z,b=p+x-y-z,c=p+x+y-z,d=p-x+y-z,u=z*2;
    quad(a,d,c,b,m);quad(a+u,b+u,c+u,d+u,m);
    quad(a,b,b+u,a+u,m);quad(b,c,c+u,b+u,m);
    quad(c,d,d+u,c+u,m);quad(d,a,a+u,d+u,m);
}
void Scene::box(V p,V f,Mat m){oriented(p,{f.x*.5,0,0},{0,f.y*.5,0},{0,0,f.z*.5},m);}
void Scene::tube(V a,V b,float r,Mat m,int n){cone(a,b,r,r,m,n);}
void Scene::cone(V a,V b,float r,float s,Mat m,int n){
    V axis=norm(b-a),x=norm(cross(axis,std::abs(axis.x)>.9f?V(0,1,0):V(1,0,0))),z=cross(axis,x);
    float slope=(r-s)/std::max(length(b-a),.00001f);V prev=x;
    V na=norm(x+axis*slope);
    for(int j=1;j<=n;j++){
        float u=(j*6.28318530718f)/n;
        V q=j==n?x:x*cosf(u)+z*sinf(u),nb=norm(q+axis*slope);
        V a0=a+prev*r,b0=b+prev*s,a1=a+q*r,b1=b+q*s;
        if(r>0){smooth(a0,a1,b1,na,nb,nb,m);tri(a,a1,a0,m);}
        if(s>0){smooth(a0,b1,b0,na,nb,na,m);tri(b,b0,b1,m);}
        prev=q;na=nb;
    }
}
void Scene::ball(V p,V r,Mat m,int slices,int rings){
    V inv(1/std::max(r.x,.00001f),1/std::max(r.y,.00001f),1/std::max(r.z,.00001f));
    V pol(0,-1,0);
    for(int j=1;j<=rings;j++){
        float lat=1.570796327f*(2.f*j/rings-1);
        V row(cosf(lat),sinf(lat),0);
        V prev=pol,next=row;
        for(int i=1;i<=slices;i++){
            float ang=6.283185307f*i/slices,cs=cosf(ang),sn=sinf(ang);
            V a(pol.x*cs,pol.y,pol.x*sn),b(row.x*cs,row.y,row.x*sn);
            if(j>1)smooth(p+prev*r,p+next*r,p+a*r,norm(prev*inv),norm(next*inv),norm(a*inv),m);
            if(j<rings)smooth(p+a*r,p+next*r,p+b*r,norm(a*inv),norm(next*inv),norm(b*inv),m);
            prev=a;next=b;
        }
        pol=row;
    }
}
