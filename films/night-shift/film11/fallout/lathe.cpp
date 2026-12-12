#include "loaf.h"
namespace pompeii {
void Pen::box(V p,V size,M m)const{
    V a=X*(size.x*.5f),b=Y*(size.y*.5f),c=Z*(size.z*.5f);
    for(int side:{-1,1}){
        V q=p+c*side;quad(q-a-b,q+a-b,q+a+b,q-a+b,m);
        q=p+a*side;quad(q-b-c,q+b-c,q+b+c,q-b+c,m);
        q=p+b*side;quad(q-c-a,q+c-a,q+c+a,q-c+a,m);
    }
}
void Pen::bevel(V p,V size,float cut,float edge,M m,M trim)const{
    float w=size.x*.5f,h=size.y*.5f,d=size.z*.5f;
    cut=min(min(w,h)*.999f,max(cut,.00001f));edge=min({edge,cut*.83f,d*.92f});
    auto loop=[&](float e,V* v){
        float x=w-e,y=h-e,k=cut-e*.58f;
        v[0]={x-k,y};v[1]={-x+k,y};v[2]={-x,y-k};v[3]={-x,-y+k};
        v[4]={-x+k,-y};v[5]={x-k,-y};v[6]={x,-y+k};v[7]={x,y-k};
    };
    V a[8],b[8];loop(0,a);loop(edge,b);
    for(int i=0;i<8;i++){
        int j=(i+1)&7;V q=Z*(d-edge);
        quad(p+a[i]+q,p+a[j]+q,p+a[j]-q,p+a[i]-q,m);
        for(int side:{1,-1}){
            V k=p+Z*(side*d),u=p+q*side;
            tri(k,k+b[i],k+b[j],m);
            if(edge>0)quad(k+b[i],k+b[j],u+a[j],u+a[i],trim);
        }
    }
}
void Pen::revolve(float r0,float z0,float r1,float z1,M m,int n,float q,float sweep)const{
    V d=norm(V(z1-z0,0,r0-r1));
    V v=radial(q),na=v*d.x+Z*d.z;
    for(int j=1;j<=n;j++){
        V w=radial(q+sweep*(float(j)/n)),nb=w*d.x+Z*d.z;
        V a=v*r0+Z*z0,b=w*r0+Z*z0,c=w*r1+Z*z1,k=v*r1+Z*z1;
        if(r0>.000001f)tri(a,b,c,na,nb,nb,m);
        if(r1>.000001f)tri(a,c,k,na,nb,na,m);
        v=w;na=nb;
    }
}
void Pen::ring(float r,float outer,float z,float depth,M m,int n,float edge)const{
    edge=max(0.f,min(edge,min(depth*.47f,(outer-r)*.48f)));
    float front=z+depth*.5f,b=z-depth*.5f;
    revolve(r==0?0:r+edge,front,outer-edge,front,m,n);
    if(edge>0){
        revolve(outer-edge,front,outer,front-edge,m,n);
        revolve(outer,b+edge,outer-edge,b,m,n);
        if(r>0)revolve(r+edge,front,r,front-edge,m,n);
    }
    revolve(outer,b+edge,outer,front-edge,m,n);
    if(r>0)revolve(r,b,r,front-edge,m,n);
    revolve(r,b,outer-edge,b,m,n);
}
void Pen::rod(V a,V b,float r,M m,int n)const{
    V d=b-a;float len=length(d);if(len<.00001f)return;
    auto p=shift(along(a,d));
    p.revolve(r,0,r,len,m,n);
    p.revolve(0,0,r,0,m,n);p.revolve(0,len,r,len,m,n);
}
void Pen::bulb(V center,V radii,M m,int n,int k)const{
    auto vertex=[&](int i,int j,V&nrm){
        float a=(float(i)/n)*tau,b=(float(j)/k-.5f)*pi;
        V u=radial(a)*cosf(b)+Z*sinf(b);
        nrm=norm({u.x/radii.x,u.y/radii.y,u.z/radii.z});
        return center+V(u.x*radii.x,u.y*radii.y,u.z*radii.z);
    };
    for(int j=0;j<k;j++){
        V na,nb;V a=vertex(0,j,na),b=vertex(0,j+1,nb);
        for(int i=1;i<=n;i++){
            V nc,nd;V c=vertex(i,j+1,nc),d=vertex(i,j,nd);smooth(a,b,c,d,na,nb,nc,nd,m);
            a=d;b=c;na=nd;nb=nc;
        }
    }
}
void Pen::torus(float radius,float z,float wire,M m,int n,int slices)const{
    for(int j=0;j<slices;j++){
        float a=tau*(float(j)/slices),b=tau*(float(j+1)/slices);
        float r0=radius+cosf(a)*wire,r1=radius+cosf(b)*wire,z0=z+sinf(a)*wire,z1=z+sinf(b)*wire;
        V u=X;
        for(int i=1;i<=n;i++){
            V v=radial(tau*(float(i)/n));
            smooth(u*r0+Z*z0,v*r0+Z*z0,v*r1+Z*z1,u*r1+Z*z1,
                   u*cosf(a)+Z*sinf(a),v*cosf(a)+Z*sinf(a),v*cosf(b)+Z*sinf(b),u*cosf(b)+Z*sinf(b),m);
            u=v;
        }
    }
}
void Pen::wire(const vector<V>&pts,float wire,M m,int sides)const{
    if(pts.size()<2)return;
    vector<V>a(sides+1),b(sides+1);V prev=axis(norm(pts[1]-pts[0]));
    for(int j=0;j<int(pts.size());j++){
        V tangent=norm(pts[min(j+1,int(pts.size()-1))]-pts[max(j-1,0)]);
        V by=norm(cross(tangent,prev));prev=cross(by,tangent);
        for(int i=0;i<=sides;i++){
            float q=tau*(float(i)/sides);b[i]=prev*cosf(q)+by*sinf(q);
            if(i&&j){
                V l=pts[j-1],p=pts[j];smooth(l+a[i-1]*wire,l+a[i]*wire,p+b[i]*wire,p+b[i-1]*wire,
                    a[i-1],a[i],b[i],b[i-1],m);
            }
        }
        a.swap(b);
    }
}
// Revolve a lathe profile around a vertical axis. The irregularity follows
// one hand-thrown pot consistently from foot to shoulder to lip.
void Pen::profile(vector<V> path,M m,int sides,float wobble)const{
    vector<V> prev(sides+1),pn(sides+1);
    for(int j=0;j<int(path.size());j++){
        V q=path[j],a=path[max(0,j-1)],b=path[min(int(path.size())-1,j+1)];
        V d=norm(b-a);
        V last,ln;
        for(int k=0;k<=sides;k++){
            float x=k*(tau/sides);
            V u=ground(x);
            float ripple=wobble*(sinf(3*x+.205f*q.y)+.327f*sinf(7*x-.28f*q.y)+.137f*sinf(12*x+.143f*q.y));
            V v=u*q.x*(1+ripple)+Y*(q.y+q.x*wobble*.48f*sinf(2*x+.172f*q.y));
            V n=norm(u*d.y-Y*d.x+wobble*ground(x+pi*.5f)*(2*cosf(3*x+.205f*q.y)+1.38f*cosf(7*x-.28f*q.y)));
            if(k&&j)smooth(prev[k-1],prev[k],v,last,pn[k-1],pn[k],n,ln,m);
            if(k){prev[k-1]=last;pn[k-1]=ln;}
            if(k==sides){prev[k]=v;pn[k]=n;}
            last=v;ln=n;
        }
    }
}
void Pen::rope(V a,V b,V c,V d,float radius,M m,int sectors,int rings)const{
    vector<V>pts;
    for(int i=0;i<=sectors;i++)pts.push_back(bezier(a,b,c,d,float(i)/sectors));
    wire(pts,radius,m,rings);
}
}
