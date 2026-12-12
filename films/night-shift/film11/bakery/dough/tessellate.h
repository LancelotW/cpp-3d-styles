#pragma once
namespace baker::dough {
// In a very sharp furrow the two smooth banks can meet at more than a
// right angle. Split those corner normals without moving a single vertex.
inline void crease(Mesh& mesh,int first){
    for(int i=first;i<int(mesh.tris.size());i++){
        auto& f=mesh.tris[i];
        auto& a=mesh.verts[f.i];auto& b=mesh.verts[f.j];auto& c=mesh.verts[f.k];
        V n=cross(b.p-a.p,c.p-a.p);
        float den=length(n),d=dot(n,a.n+b.n+c.n);
        if(d>=.331f*den)continue;
        n=n/max(1.e-15f,den);
        auto cap=[&](int& index){
            Vertex v=mesh.verts[index];float cosine=dot(v.n,n);
            if(cosine<.174f){
                v.n=norm(v.n+n*(.174f-cosine));
                index=mesh.add(v);
            }
        };
        cap(f.i);cap(f.j);cap(f.k);
    }
}
}
namespace baker {
void bread(Mesh&mesh,const Request&r){
    using namespace dough;
    Loaf loaf(r);
    const bool hero=r.hero==1;
    const bool macro=r.shot==STAMP||r.shot==COAL||r.shot==NAME;
    int n=hero?448:136,rows=hero?236:93,upper=hero?132:47;
    const bool die=r.shot==STAMP;
    int size=hero?(die?9:macro?7:4):0;
    int first=int(mesh.verts.size()),firstFace=int(mesh.tris.size());
    int margin=die?36:40;
    int left=n/2-margin,right=n/2+margin,top=die?71:67,bottom=die?113:119;
    int nx=(right-left)*size,ny=(bottom-top)*size;
    int count=n*(rows+1)+(nx+1)*(ny+1);
    mesh.verts.reserve(first+count+(macro?27000:3200));mesh.tris.reserve(mesh.tris.size()+2*count);
    auto ix=[&](int i,int j){return first+j*n+(i+n)%n;};
    auto read=[&](float i,float j){
        float t=j<=upper?10.5f*j/upper:j<=rows-8?10.5f+14.f*(j-upper)/(rows-upper-8):24.5f+2.5f*(j-rows+8)/8;
        return loaf.grain(tau*i/n-pi,t);
    };
    for(int j=0;j<=rows;j++)for(int i=0;i<n;i++)mesh.add(read(i,j));
    auto cell=[&](int u,int v,int x,int y,bool flip){
        if(flip){mesh.tri(u,v,y);mesh.tri(u,y,x);}
        else{mesh.tri(u,v,x);mesh.tri(x,v,y);}
    };
    for(int j=0;j<=rows;j++)for(int i=0;i<n;i++){
        auto &v=mesh.verts[ix(i,j)];
        V a=mesh.verts[ix(i+1,j)].p-mesh.verts[ix(i-1,j)].p;
        V b=mesh.verts[ix(i,min(j+1,rows))].p-mesh.verts[ix(i,max(0,j-1))].p;
        v.n=j==0?V(0,1,0):j==rows?V(0,-1,0):norm(cross(b,a));
        if(j==rows)continue;
        if(hero&&i>=left&&i<right&&j>=top&&j<bottom)continue;
        int p=ix(i,j),q=ix(i,j+1),u=ix(i+1,j),v1=ix(i+1,j+1);
        if(!j)mesh.tri(u,q,v1);
        else if(j+1==rows)mesh.tri(p,q,u);
        else cell(p,q,u,v1,(i+j)%2);
    }
    if(!hero){crease(mesh,firstFace);return;}
    int start=int(mesh.verts.size());
    auto idx=[&](int i,int j){return start+j*(nx+1)+i;};
    // This patch resolves the cuts of the seal at 0.09–0.16 mm in the macros.
    // The outer ring is interpolated on the existing coarse edges to seal it.
    for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
        if(i==0||i==nx||j==0||j==ny){
            bool horiz=j==0||j==ny;
            int x=left+i/size,y=top+j/size;
            float t=float((horiz?i:j)%size)/size;
            Vertex a=mesh.verts[ix(x,y)],b=mesh.verts[ix(x+horiz,y+!horiz)];
            mesh.add({mix(a.p,b.p,t),norm(mix(a.n,b.n,t)),mix(a.a,b.a,t),mix(a.b,b.b,t)});
        }else mesh.add(read(left+i/float(size),top+j/float(size)));
    }
    for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
        if(i&&i<nx&&j&&j<ny){
            V x=mesh.verts[idx(i+1,j)].p-mesh.verts[idx(i-1,j)].p;
            V y=mesh.verts[idx(i,j+1)].p-mesh.verts[idx(i,j-1)].p;
            mesh.verts[idx(i,j)].n=norm(cross(y,x));
        }
        if(i<nx&&j<ny)cell(idx(i,j),idx(i,j+1),idx(i+1,j),idx(i+1,j+1),((i+j)&1)!=0);
    }
    crease(mesh,firstFace);
    if(macro)Meal{mesh,start,nx,ny,r.charred}.dust();
}
}
