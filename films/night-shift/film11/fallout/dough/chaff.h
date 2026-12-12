#pragma once
// Isolated crumbs need parallax and a shadow as the light moves. Rest each
// one on a barycentric point in the dense part of the surface. All strands
// of randomness are in material coordinates, including during the release.
namespace baker::dough {
struct Meal {
    Mesh &mesh;
    int start,nx,ny;
    bool coal;
    Sequence rng{19433};
    const Vertex& at(int i,int j)const{return mesh.verts[start+j*(nx+1)+i];}
    Vertex on(float x,float y)const{
        int i=int(x),j=int(y);float u=x-i,v=y-j;
        const Vertex &a=at(i,j),&b=at(i+1,j),&c=at(i,j+1),&d=at(i+1,j+1);
        float r=(i+j)%2?min(u,v):max(0.f,u+v-1);
        auto interp=[&](V a,V b,V c,V d){return a*(1-u-v+r)+b*(u-r)+c*(v-r)+d*r;};
        return {interp(a.p,b.p,c.p,d.p),norm(interp(a.n,b.n,c.n,d.n)),
                interp(a.a,b.a,c.a,d.a),interp(a.b,b.b,c.b,d.b)};
    }
    void grain(Vertex v,float s,bool husk){
        float angle=rng(-pi,pi);
        V n=v.n;
        V e=norm(cross(n,{.387f,.093f,.912f}));
        V x=e*cosf(angle)+cross(n,e)*sinf(angle),z=cross(n,x);
        float aspect=husk?rng(.18f,.457f):rng(.49f,.99f);
        float rise=husk?rng(.096f,.312f):coal?rng(.138f,.51f):rng(.41f,.841f);
        float shade=rng(.817f,1.113f),tilt=rng(.082f,.339f);
        int k=husk?6:(rng.q()<.761f?5:7);
        auto vertex=[&](V p,V normal,float h,float value){
            return mesh.add({p,normal,v.a,V(husk?1.f:0.f,shade*value,-1-h)});
        };
        int ring=int(mesh.verts.size());
        for(int j=0;j<k;j++){
            float a=(j+rng(-.157f,.162f))*tau/k;
            float c=cosf(a),d=sinf(a);
            V radial=x*c+z*(d*aspect);
            float variation=rng(.67f,1.201f);
            float plane=husk?(c*tilt-.107f):rng(-.206f,.12f);
            V point=v.p+s*(radial*variation+n*plane);
            V normal=norm(n*(husk?.931f:.719f)+(x*c+z*d)*(husk?.37f:.798f));
            vertex(point,normal,.48f,rng(.883f,1.048f));
        }
        V wedge=x*tilt;
        int top=vertex(v.p+s*(n*rise+wedge*.534f),norm(n-wedge),1,1);
        int bottom=vertex(v.p-s*n*.662f,-n,0,.744f);
        for(int j=0;j<k;j++){
            mesh.tri(top,ring+j,ring+(j+1)%k);
            mesh.tri(bottom,ring+(j+1)%k,ring+j);
        }
    }
    void flint(){
        // A broken plane catches the moving reflection for a moment. Its
        // normal bisects the museum lamp and the lens at the sharpest pass.
        Vertex v=on(nx*(238.f/560),ny*(125.f/364));
        V n=norm(V(.57307f,.63906f,.51302f));
        V e=norm(cross(n,V(.21f,.97f,-.24f))),h=cross(n,e);
        V center=v.p+v.n*.0048f;
        constexpr float rim[][2]={{-.0085f,-.0016f},{-.0031f,-.00423f},{.0047f,-.0039f},
                                 {.0076f,.00026f},{.00267f,.00371f},{-.0046f,.0041f}};
        int origin=int(mesh.verts.size());
        for(auto& p:rim)mesh.add({center+e*p[0]+h*p[1],n,v.a,V(2,1,-3)});
        int base=mesh.add({v.p-v.n*.009f,v.n,v.a,V(1,.76f,-1.143f)});
        for(int i=1;i<5;i++)mesh.tri(origin,origin+i,origin+i+1);
        for(int i=0;i<6;i++)mesh.tri(base,origin+(i+1)%6,origin+i);
    }
    void dust(){
        mesh.verts.reserve(mesh.verts.size()+22400);mesh.tris.reserve(mesh.tris.size()+32000);
        if(coal)flint();
        int budget=coal?1763:3483;
        for(int i=0;i<5291&&budget>0;i++){
            float x=rng(3.f,nx-3.f),y=rng(3.f,ny-3.f);
            Vertex seed=on(x,y);
            V fixed=seed.a;
            float a=(fixed.x+.083f)*.899f,b=(fixed.y-7.39f)*.919f;
            float rim=cutout(a,b,2.65f,.902f,.1f);
            float field=stain(fixed.x*2.03f,fixed.y*2.284f,182);
            float weight=.327f+.49f*field+.488f*bell((rim-.196f)*6.75f);
            float nearLine=0;
            if(coal){
                nearLine=lines().read(fixed.x,fixed.y).shadow;
                weight=.157f+.287f*field+.76f*nearLine+
                    .456f*bell((a+2.393f)*2.487f)*bell((b+.265f)*1.227f);
            }else weight*=.183f+.877f*smooth(-.417f,.017f,rim);
            if(rng.q()>weight)continue;
            int count=1+int(sq(rng.q())*(coal?3.19f:4.39f));
            float reach=rng(.47f,3.68f);
            for(int j=0;j<count&&budget>0;j++){
                float xx=j?x+reach*rng.signed1():x,yy=j?y+reach*rng.signed1():y;
                if(xx<1||yy<1||xx>=nx-1||yy>=ny-1)continue;
                Vertex spot=on(xx,yy);
                float base=coal?.0047f:.0051f;
                float size=base+sq(rng.q())*(coal?.0217f:.0251f);
                bool hull=rng.q()<(coal?.446f:.117f);
                if(hull)size*=coal?1.364f:1.958f;
                if(coal)size*=1+.638f*nearLine;
                grain(spot,size,hull);
                budget--;
            }
        }
    }
};
inline Surface chaff(Vertex v,bool coal){
    float h=clamp(-v.b.z-1);
    float hull=v.b.x,shade=v.b.y;
    if(coal){
        if(v.b.z< -2.992f)return {V(.042f,.041f,.039f),norm(v.n),.042f,.973f};
        float splinter=hull*clamp((shade-.871f)*4.73f);
        V c=mix(V(.024f,.021f,.019f),V(.042f,.041f,.04f),splinter);
        c*=shade*(.59f+.53f*h);
        return {c,v.n,.668f-.27f*splinter,.79f+.111f*h};
    }
    V flour(.955f,.917f,.838f),wheat(.457f,.248f,.07f);
    V c=mix(flour,wheat,hull)*shade*(.812f+.198f*h);
    return {c,v.n,.875f-.127f*hull,.739f+.261f*h};
}
}
