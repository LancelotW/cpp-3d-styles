#pragma once
#include "hermit_skin.h"

namespace coenobita {
// All the sculpting in this file is in animal coordinates. Unit length is
// the diameter of the shell it was wearing at the beginning of the film.
struct Node {
    V c;float a,b;
    Node()=default;
    Node(V c,float a,float b=-1):c(c),a(a),b(b<0?a:b){}
    Node operator+(const Node& q)const{return {c+q.c,a+q.a,b+q.b};}
    Node operator-(const Node& q)const{Node t;t.c=c-q.c;t.a=a-q.a;t.b=b-q.b;return t;}
    Node operator*(float t)const{Node q;q.c=c*t;q.a=a*t;q.b=b*t;return q;}
};
inline Node spline(const Node& a,const Node& b,const Node& c,const Node& d,float t) {
    float s=1-t;
    return b*((1+2*t)*s*s)+c*((3-2*t)*t*t)+(c-a)*(.48f*s*s*t)+(b-d)*(.48f*t*t*s);
}
inline V perp(V dir,V axis) {
    V r=dir-axis*dot(dir,axis);
    return len2(r)<1e-8f?ortho(axis):un(r);
}
inline V limit(V a,float m){float n=len2(a);return n<=m*m?a:a*(m/sqrtf(n));}
inline V bend(V a,V b,V pole,float lengthA,float lengthB) {
    V d=b-a;float dist=max(.00001f,len(d));d=d/dist;
    float f=clip((sq(lengthA)-sq(lengthB)+dist*dist)/(2*dist),.14f*dist,.86f*dist);
    V u=perp(pole,d);
    float x=sqrtf(max(0.f,sq(lengthA)-f*f));
    return a+d*f+u*min(x,.88f*lengthA);
}
struct Rib {
    V c,u,v;
    V p(float cx,float sy)const{return c+u*cx+v*sy;}
    V n(float cx,float sy)const{return un(u*(cx/max(1e-10f,len2(u)))+v*(sy/max(1e-10f,len2(v))));}
};
struct Hide {
    int rows=0;Rib row[52];
    Rib at(float t)const{
        float f=sat(t)*rows;int k=min(rows-1,int(f));float w=f-k;
        const auto& a=row[k];const auto& b=row[k+1];
        return {mix(a.c,b.c,w),mix(a.u,b.u,w),mix(a.v,b.v,w)};
    }
    V p(float t,float rad)const{return at(t).p(cosf(rad),sinf(rad));}
    V n(float t,float rad)const{return at(t).n(cosf(rad),sinf(rad));}
    V tangent(float t)const{return un(at(t+.02f).c-at(t-.02f).c);}
};

struct Engraver {
    Stage& g;const CrabPose& c;
    V R,U,F;float D,px,S,brine;int lod,code;
    Ink ink;
    Engraver(Stage& st,const CrabPose& cr):g(st),c(cr),R(c.r()),U(c.u()),F(c.f()),D(c.D),S(st.s),code(cr.id*3011+71),ink(cr.id) {
        brine=cr.id==0?ss(68.61f,69.31f,S)*ss(81.77f,76.50f,S):0.f;
        px=st.cam.F*D/max(.01f,dot(st.cam.f,c.p-st.cam.p));
        lod=px<110?0:px<275?1:px<630?2:3;
        if(st.cam.iris>0){
            // One tessellation level throughout each close shot. The distant
            // owners are heavily defocused when the lens finds the hero.
            const int id=cr.id;
            int level=1;
            if(S<8)level=3;
            else if(S<14)level=1;
            else if(S<20)level=0;
            else if(S<28)level=id==0?2:1;
            else if(S<34)level=id==4?3:id==0?2:1;
            else if(S<41)level=id==4?2:1;
            else if(S<48)level=id==4?3:id==3?2:1;
            else if(S<58)level=id==4?0:2;
            else if(S<79)level=id==0?3:0;
            else level=(S<81.36f&&id==0)?2:px<106?0:1;
            float depth=dot(st.cam.f,c.p+Y*(D*.24f)-st.cam.p);
            float coc=.5f*st.cam.iris*(st.cam.F*2016.f/st.w)*
                      abs(1.f/max(.02f,depth)-1.f/max(.02f,st.cam.focus));
            if(coc>8.f&&S>8&&S<58)level=0;
            if(st.w<820&&level>0)--level;
            lod=level;
        }
    }
    V world(V p)const{return c.p+(R*p.x+U*p.y+F*p.z)*D;}
    V normal(V p)const{return R*p.x+U*p.y+F*p.z;}
    V to(V q)const{return c.to(q)/D;}
    V localDir(V q)const{return {dot(q,R),dot(q,U),dot(q,F)};}
    int res(int full)const{return max(4,int(.5f+full*(lod==3?1.f:lod==2?.72f:lod==1?.53f:.36f)));}
    int dens(int full)const{return int(.5f+full*(lod==3?1.f:lod==2?.42f:lod==1?.16f:0.f));}
    M skin(V color,Coat type,int seed,float rough=.31f,float wet=.29f)const{
        if(type!=GLASS&&type!=MEMBRANE){
            color*=1-.073f*brine;
            wet+=(1-wet)*.37f*brine;
            rough*=1-.114f*brine;
        }
        return coat(color,type,seed+code,rough,wet);
    }
    void bead(V pos,V normal,V axis,float radius,V backing,float aspect=1.f,bool drop=false){
        if(lod<2||radius*px<.57f)return;
        V n=un(normal),a=perp(axis,n),b=cross(n,a);
        M m(backing*.56f+rgb(25,31,32),DROP,code,.078f,.93f,lenslet);
        berry(pos+n*(radius*(drop?.56f:.017f)),a*(radius*aspect),b*radius,n*(radius*(drop?1.09f:.63f)),m,11,7);
    }
    void dew(const Hide& hide,int seed,int count,float size,V backing,float first,float last){
        if(brine<.01f||lod<2)return;
        RNG r(key(code,seed,497));
        for(int i=0;i<count;i++){
            float t=r(first,last),a=r(-PI,PI),w=size*(.36f+.68f*r());
            V n=hide.n(t,a),p=hide.p(t,a),d=hide.tangent(t);
            bead(p,n,d,w*sqrtf(brine),backing,r(.86f,1.32f));
        }
    }
    void berry(V pos,V u,V v,V w,M m,int n=13,int lat=8) {
        m.a=TAU*50*(len(u)+len(w));m.b=314*len(v);
        g.oval(world(pos),normal(u)*D,normal(v)*D,normal(w)*D,m,res(n),res(lat));
    }
    void grain(V p,float r,V color,float high=1.f,int n=7) {
        g.oval(world(p),R*(r*D),U*(r*high*D),F*(r*D),M(color,CHITIN,code,.34f,.34f),res(n),max(3,res(n)/2));
    }
    void pin(V a,V b,float ra,float rb,M m,int sides=6){
        if(len2(a-b)<1e-11f)return;
        g.cyl(world(a),world(b),ra*D,m,res(sides),rb*D,false);
    }
    void brush(V a,V b,V d,float wid,V col,float warmth=.3f) {
        if(len2(d-a)<1e-10f||px*wid<.115f)return;
        // Feathered tip and semitranslucent root. A quadratic centreline
        // keeps every strand rounded when a glancing light picks it out.
        V amber=mix(col,ink.rust,.17f);
        M m(amber,HAIR,code,.42f,warmth);
        float di=max(.29f/px,wid);
        if(lod>=3){
            V q=a*.445f+b*.446f+d*.109f,r=a*.109f+b*.446f+d*.445f;
            g.wire(world(a),world(q),di*D,m);
            m.c=mix(amber,ink.bone,.11f);
            g.wire(world(q),world(r),di*.73f*D,m);
            m.c=mix(amber,ink.bone,.22f);
            g.wire(world(r),world(d),di*.38f*D,m);
        }else{
            g.wire(world(a),world(b),di*D,m);
            m.c=mix(amber,ink.bone,.15f);
            g.wire(world(b),world(d),di*.47f*D,m);
        }
    }
    // Perpendicular frames are transported along the centreline. A broad
    // elliptic knuckle can thus flatten and hook without torsion at its tip.
    Hide sweep(std::initializer_list<Node> path,V guide,M m,int facets=18,int sub=3,float ripple=.012f,float fixedLength=0) {
        const Node* k=path.begin();int n=int(path.size())-1;
        int nc=min(48,res(facets)),step=lod==3?sub:lod==2?max(1,sub-1):1;
        int nr=min(50,n*step);
        bool soft=(m.paint==cuticle&&(m.seed>>16)==MEMBRANE);
        if(soft)nr=lod==0?18:lod==1?30:48;
        Hide strip;strip.rows=nr;
        Node nodes[52];float widest=.004f,length=0;
        float span[52]{};int arc=0;
        if(soft){
            // A short coil follows a much longer pull between the shell
            // and thorax. Space the abdominal rings by anatomical length.
            for(int j=1;j<=n;j++)span[j]=span[j-1]+max(.012f,len(k[j].c-k[j-1].c));
            for(int j=1;j<=n;j++)span[j]/=span[n];
        }
        for(int i=0;i<=nr;i++) {
            float f=float(i)*n/nr;int j=min(n-1,int(f));float t=f-j;
            if(soft){
                float at=float(i)/nr;
                while(arc<n-1&&at>span[arc+1])++arc;
                j=arc;t=sat((at-span[j])/max(.00001f,span[j+1]-span[j]));
            }
            Node a=spline(k[max(0,j-1)],k[j],k[j+1],k[min(n,j+2)],t);
            nodes[i]={a.c,max(.00012f,a.a),max(.00012f,a.b)};
            if(soft){
                float v=float(i)/nr;
                float relief=1.f-.097f*suture(v)+.036f*suture(v+.033f);
                nodes[i].a*=relief;nodes[i].b*=relief;
            }
            widest=max(widest,(a.a+a.b)*.5f);
            if(i)length+=len(nodes[i].c-nodes[i-1].c);
        }
        V axis=guide,oldN;
        for(int i=0;i<=nr;i++){
            V dir=un(nodes[min(i+1,nr)].c-nodes[max(i-1,0)].c);
            if(len2(dir)<.5f)dir=i?oldN:un(k[n].c-k[0].c);
            if(len2(dir)<.5f)dir=Z;
            if(i && dot(dir,oldN)>-.98f)
                axis-= (dir+oldN)*(dot(axis,dir)/(1.f+dot(dir,oldN)));
            axis=perp(axis,dir);
            strip.row[i]={nodes[i].c,axis*nodes[i].a,cross(dir,axis)*nodes[i].b};
            oldN=dir;
        }
        m.a=100.f*TAU*widest;m.b=100.f*(fixedLength>0?fixedLength:length);
        // Closed, shaded radial sections. A little irregularity catches
        // glancing sun on tubercles. Use an analytic derivative on folds.
        PN prev[50],curr[50];float co[50],si[50];
        for(int j=0;j<=nc;j++){float a=TAU*(j%nc)/nc;co[j]=cosf(a);si[j]=sinf(a);}
        for(int i=0;i<=nr;i++){
            const Rib& rib=strip.row[i];const Rib& last=strip.row[max(0,i-1)];const Rib& next=strip.row[min(nr,i+1)];
            for(int j=0;j<=nc;j++){
                float u=float(j)/nc,v=float(i)/nr,x=co[j],y=si[j];
                V d=rib.u*x+rib.v*y;
                V K=next.p(x,y)-last.p(x,y),T=rib.v*x-rib.u*y;
                V norm=un(cross(T,K));
                if(dot(norm,d)<=0)norm=rib.n(x,y);
                float r=ripple*(hash(key(j%nc,i,m.seed))*2-1);
                V p=rib.c+d*(1.f+r);
                norm=un(norm+un(T)*(r*1.5f));
                curr[j]={world(p),normal(norm),u,v};
                if(i&&j){
                    g.facet(prev[j-1],curr[j-1],prev[j],m);
                    g.facet(curr[j-1],curr[j],prev[j],m);
                }
            }
            std::copy(curr,curr+nc+1,prev);
        }
        return strip;
    }
    // The setae around the propodus and fingers are grouped in asymmetric
    // combs. Each has a root under the shell, a shoulder and a swept tip.
    void comb(const Hide& surf,int seed,int count,float angle,float scatter,float first,float last,
              float extent,float width,float tilt=.55f,float brightness=.55f){
        RNG r(key(code,seed+107,1003));int n=dens(count);
        for(int i=0;i<n;i++){
            float t=r(first,last),a=angle+r(-scatter,scatter),k=r(.39f,1.29f);
            V p=surf.p(t,a),normal=surf.n(t,a),along=surf.tangent(t);
            V f=un(normal*r(.63f,1.05f)+along*(tilt+r(-.38f,.32f))+cross(normal,along)*r(-.33f,.32f));
            V side=un(cross(normal,along));float l=extent*k;
            V mid=p+f*(l*.60f),tip=p+f*l+along*(r(.02f,.27f)*l)+side*r(-.13f,.13f)*l;
            brush(p-normal*.00065f,mid,tip,width*r(.56f,1.32f),mix(ink.rust,ink.bone,sat(brightness+r(-.33f,.34f))),.28f);
        }
    }
    void spines(const Hide& surf,int seed,int count,float angle,float spread,float first,float last,float size,float rise,V shade,bool trailing=true){
        RNG r(key(code,seed+17,6613));int n=dens(count);
        for(int i=0;i<n;i++){
            float t=r(first,last),a=angle+r(-spread,spread),w=size*r(.44f,1.25f);
            V p=surf.p(t,a),N=surf.n(t,a),along=surf.tangent(t);
            V v=un(N+along*(trailing?r(.1f,.8f):.05f));
            float ht=w*rise*r(.62f,1.35f);
            V color=mix(shade,ink.bone,r(.015f,.22f));
            M m(color,CHITIN,seed,.33f,.42f);
            if(rise>1.3f){
                pin(p-v*(.32f*w),p+v*ht,w,w*.105f,m,6);
            } else {
                V side=un(cross(v,along)),a1=un(cross(side,v));
                g.oval(world(p-N*w*.10f),normal(side)*(D*w),normal(v)*(D*ht),normal(a1)*(D*w*1.24f),m,5,4);
            }
        }
    }
};
} // namespace coenobita
