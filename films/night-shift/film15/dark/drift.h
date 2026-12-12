#pragma once
#include "camera.h"
namespace dark::bottom {
// Coarse fraction. All points are placed in fixed ground coordinates and
// submitted in the same order on every dive, irrespective of the camera.
struct Facet{
    V p,n;
};
inline float disturbance(float x,float z){
    float trunk=sqrtf(sq(z-.17f)+sq(max(0.f,abs(x+.331f)-5.11f)))-1.074f;
    float t=sat((.128f*(x+2.124f)-.185f*(z+1.034f)));
    float wing=sqrtf(sq(x+2.124f-2.18f*t)+sq(z+1.034f+3.57f*t))-.443f;
    return min(trunk,wing);
}
// A partly embedded mineral nodule. The low rim of displaced sediment
// follows the same chipped outline as the solid, with one lip tipped
// up on the lee side. The inner face carries a fine film of darker mud.
inline void nodule(Scene& s,V centre,V o,V a,V b,V up,float r,float lift,float power,
                   float tilt,float sway,int kind,float scale,RNG rng,Mat mat){
    int sides=scale>54?29:scale>24?21:15,rings=scale>40?10:7;
    Facet shape[11][29],rim[4][29];
    float p0=rng(-PI,PI),p1=rng(-PI,PI),p2=rng(-PI,PI),p3=rng(-PI,PI);
    float wear=kind==1?rng(.76f,1.12f):rng(.45f,.92f);
    V e=un(a),k=un(b);
    for(int i=0;i<sides;i++){
        float angle=TAU*(i+.134f*rng(-1,1))/sides;
        float x=cosf(angle),z=sinf(angle);
        float over=.881f+.132f*cosf(3*angle+p0)+.079f*sinf(5*angle+p2)+.054f*cosf(8*angle+p3)+.058f*rng(-1,1);
        float buckle=.73f+.27f*cosf(2*angle+p1);
        V axis=a*x+b*z;
        float slope=sway*x+tilt*z;
        V lip;
        for(int j=0;j<=rings;j++){
            float v=j/float(rings);
            float theta=mix(-.598f,PI*.5f,v),dy=sinf(theta);
            float scope=j==rings?0.f:powf(max(0.f,cosf(theta)),power);
            float chip=wear*(.062f*sinf(3.43f*theta+2*angle+p2)
                           +.074f*cosf(5.27f*theta-4*angle+p3)
                           +.046f*sinf(10.4f*theta+5*angle+p0)+.041f*rng(-1,1));
            float thick=scope*mix(over,1.f,.51f*v*v)*(1.051f+chip);
            float altitude=lift*(dy+scope*(.769f*chip+(buckle-.842f)*dy)) + thick*slope;
            V p=o+axis*thick+up*(altitude*r);
            if(j==0)p.y=min(p.y,centre.y-.33f*r-.0024f);
            if(j==2)lip=p;
            V n=un((e*x+k*z*(len(a)/len(b)))*(scope*lift)+up*max(-.19f,dy));
            shape[j][i]={p,n};
        }
        float height=.047f+.024f*cosf(4*angle+p1)+.014f*rng(-1,1)+.019f*cosf(angle-.74f);
        for(int j=0;j<4;j++){
            float reach=j==0?.744f:j==1?1.034f:j==2?1.206f:1.32f+.35f*sq(cosf(angle-1.232f));
            V p=mix(o,lip,reach);
            float rise=j==0?-.021f:j==1?height:j==2?height*.588f:-max(.058f,.00192f/r);
            p.y=bed(p.x,p.z)+rise*r;
            V n=un(Y+un(axis)*(j==1?-.084f:.179f)+V(-.021f,0,-.05f));
            rim[j][i]={p,n};
        }
    }
    for(int i=0;i<sides;i++){
        int im=(i+sides-1)%sides,ip=(i+1)%sides;
        for(int j=1;j<rings;j++){
            V u=shape[j][ip].p-shape[j][im].p;
            V v=shape[j+1][i].p-shape[j-1][i].p;
            V n=un(cross(v,u));
            Facet& q=shape[j][i];if(dot(n,q.n)<0)n=-n;
            q.n=un(mix(q.n,n,.674f));
        }
    }
    Mat skirt(rgb(122,116,103),.076f,6,.84f);
    for(int i=0;i<sides;i++){
        int ip=(i+1)%sides;
        for(int j=0;j<rings;j++){
            auto& A=shape[j][i];auto& B=shape[j][ip];
            auto& C=shape[j+1][ip];auto& D=shape[j+1][i];
            V f=un(cross(D.p-A.p,B.p-A.p));if(dot(f,A.n+B.n+D.n)<0)f=-f;
            float weight=kind==1?.2f:.121f;
            V na=mix(A.n,f,weight),nb=mix(B.n,f,weight);
            V nc=mix(C.n,f,weight),nd=mix(D.n,f,weight);
            s.tri(A.p,B.p,C.p,na,nb,nc,(A.p-centre)/r,(B.p-centre)/r,(C.p-centre)/r,mat);
            if(j+1<rings)s.tri(A.p,C.p,D.p,na,nc,nd,(A.p-centre)/r,(C.p-centre)/r,(D.p-centre)/r,mat);
        }
        if(scale<13.1f||r<.007f)continue;
        for(int j=0;j<3;j++){
            auto& A=rim[j][i];auto& B=rim[j][ip];
            auto& C=rim[j+1][ip];auto& D=rim[j+1][i];
            V a0(j*.3333333f,0,0),a1((j+1)*.3333333f,0,0);
            s.quad(A.p,B.p,C.p,D.p,A.n,B.n,C.n,D.n,a0,a0,a1,a1,skirt);
        }
    }
}
inline void clast(Scene& s,V ground,float r,U k,float scale,float richness,int kind=0){
    RNG rng(k);
    float az=rng(-PI,PI),breadth=rng(.382f,.97f);
    V xb=horizon(az),zb=cross(xb,Y);
    float lift=kind==2?rng(.138f,.339f):rng(.241f,.698f);
    if(kind==1)lift=rng(.51f,.84f);
    V up=un(Y+xb*rng(-.21f,.21f)+zb*rng(-.228f,.224f));
    V a=un(cross(up,zb))*r,b=un(cross(xb,up))*(breadth*r);
    V o=ground+Y*((rng(-.066f,.141f))*r);
    int sides=scale>13?10:scale>4?7:5;
    int rings=scale>25?5:scale>7?3:2;
    float power=rng(.624f,1.13f);
    float stain=rng(),dust=rng();
    V col=mix(rgb(61,54,47),rgb(139,129,115),ss(.105f,.986f,stain));
    if(kind==1)col=mix(rgb(34,33,29),rgb(112,99,88),stain);
    if(kind==2)col=mix(rgb(145,135,123),rgb(202,194,170),dust);
    Mat mat(col*(.81f+.307f*richness),.164f,2+kind,.735f);
    float tilt=rng(-.256f,.18f),sway=rng(-.113f,.226f);
    if(scale>10.7f&&r>.0047f){
        mat.tag+=10;
        nodule(s,ground,o,a,b,up,r,lift,power,tilt,sway,kind,scale,rng,mat);
        return;
    }
    Facet belt[6][10];
    for(int i=0;i<sides;i++){
        float u=TAU*(i+.232f*rng(-1,1))/sides;
        float x=cosf(u),z=sinf(u);
        float size=rng(.741f,1.142f);
        float crest=rng(-.23f,.28f);
        for(int j=0;j<=rings;j++){
            float q=j/float(rings);
            float theta=mix(-.731f,PI*.5f,q);
            float dy=sinf(theta),scope=powf(max(0.f,cosf(theta)),power);
            float width=size*scope*(.98f+.174f*(1-dy)+.096f*rng(-1,1));
            if(j==rings)width=0;
            float cy=lift*(dy+scope*crest*dy)+width*(sway*x+tilt*z);
            if(!j)cy=min(cy,-max(.146f,.0037f/r));
            V pos=o+a*(width*x)+b*(width*z)+up*(cy*r);
            V n=un((xb*x+zb*(z/breadth))*(scope*lift)+up*max(-.1f,dy));
            belt[j][i]={pos,n};
        }
    }
    float faceting=kind==1?.51f:.31f;
    for(int j=0;j<rings;j++)for(int i=0;i<sides;i++){
        int n=(i+1)%sides;
        auto& A=belt[j][i];auto& B=belt[j][n];
        auto& C=belt[j+1][n];auto& D=belt[j+1][i];
        V f=un(cross(D.p-A.p,B.p-A.p));if(dot(f,A.n+B.n+D.n)<0)f=-f;
        V na=mix(A.n,f,faceting),nb=mix(B.n,f,faceting);
        V nc=mix(C.n,f,faceting),nd=mix(D.n,f,faceting);
        s.tri(A.p,B.p,C.p,na,nb,nc,mat);
        if(j+1<rings)s.tri(A.p,C.p,D.p,na,nc,nd,mat);
    }
}
inline void shell(Scene& s,V o,float r,U seed,float scale){
    RNG a(seed);
    float angle=a(-PI,PI);
    V x=horizon(angle),z=cross(x,Y);
    V up=un(Y+x*a(-.21f,.221f)+z*a(-.441f,.413f));
    V X0=un(cross(up,z)),Z0=cross(X0,up);
    float tilt=a(-.63f,.43f),w=a(.32f,.71f);a();
    float hinge=a(-.77f,.616f),arc=a(.611f,1.497f);
    int n=scale>14?13:scale>5?7:4;
    auto map=[&](float f,float t){
        float v=mix(-1.f,1.f,f);
        float u=v*arc+hinge;
        float fold=(.13f+.111f*t)*sq(v)+.271f*t*t+.027f*sinf(8.3f*v+2.66f*t)*v;
        float h=-.012f+tilt*.36f*t+fold+.017f*cosf(f*47.7f+hinge)-.084f*(1-t);
        float y=t*mix(1.f,.731f,abs(v));
        V point=o+r*(X0*((.42f+w*y)*sinf(u))+Z0*((.42f+w*y)*cosf(u)-.652f)+up*h);
        V normal=un(up-X0*(.326f*v)-Z0*(.241f*t));
        return Facet{point,normal};
    };
    Mat m(mix(rgb(133,120,101),rgb(209,198,181),a()),.135f,5,.613f,.11f);
    int strips=scale>9?4:2;
    for(int j=0;j<strips;j++){
        Facet b=map(0,j/float(strips)),c=map(0,(j+1.f)/strips);
        for(int i=1;i<=n;i++){
            Facet d=map(i/float(n),j/float(strips)),e=map(i/float(n),(j+1.f)/strips);
            s.quad(b.p,d.p,e.p,c.p,b.n,d.n,e.n,c.n,m);b=d;c=e;
        }
    }
}
// A survey of the complete camera move sets a fixed mesh for each pebble.
// This keeps the jagged rims and the fragments in a little group intact
// while the lens passes over them, even as their size on the gate doubles.
struct Survey {
    std::array<Camera,13> eyes;
    Survey(const Scene& s){
        for(int i=0;i<13;i++)eyes[i]=dive(s.shot,1824,1200,i/12.f).c;
    }
    float scale(V p)const{
        float largest=0;
        for(const Camera& c:eyes){
            V q=p-c.p;
            float f=dot(q,c.f);
            // Lying on a plane, a stone under a passing camera need not
            // be tessellated for where its extension would meet the lens.
            float d=max(.068f,max(f,.531f*len(q)));
            largest=max(largest,c.F/d);
        }
        return largest;
    }
    float distance(V p)const{
        float d=1e8f;
        for(const auto& c:eyes)d=min(d,len2(c.p-p));
        return sqrtf(d);
    }
};
inline void clusters(Scene&s){
    Survey survey(s);
    float limit=s.shot==TOUCH?18:s.shot==SCENT?9:s.shot==PULSE?2.9f:
                s.shot==PARISH||s.shot==VAULT?5.7f:12.4f;
    V cam=s.cam.p;
    for(int z=int(floorf(cam.z-limit));z<=ceilf(cam.z+limit);z++)
    for(int x=int(floorf(cam.x-limit));x<=ceilf(cam.x+limit);x++){
        V c(x+.5f,.022f*x+.045f*z,z+.5f);
        float far=survey.distance(c);
        if(far>limit+1||!s.visible(c,.903f))continue;
        U key0=key(x,z,192746);
        float variance=noise(x*.426f,z*.492f,175);
        float intensity=(.354f+variance*.994f)*ss(limit+1,limit-1.f,far);
        for(int layer=0;layer<3;layer++){
            if(layer==2&&far>4.63f)continue;
            U groupSeed=mixhash(key0+91836*layer);
            int n=layer==0?3:layer==1?15:46;
            if(layer==2&&far>2.28f)n=24;
            for(int j=0;j<n;j++){
                RNG r(mixhash(groupSeed+U(j)*31337U));U salt=r.word();
                float a=x+r(),b=z+r();
                float rho=noise(a*2.13f,b*2.21f,815);
                float band=.17f+.74f*ss(.32f,.71f,rho);
                bool group=r.test(.213f);
                float radius=layer==0?r(.011f,.036f)+.079f*q4(r()):layer==1?r(.005f,.023f):r(.0021f,.0106f);
                if(layer==0&&r.test(.13f))radius*=1.761f;
                float keep=r();
                if(keep>intensity*band)continue;
                if(radius>.023f&&disturbance(a,b)<radius*2.243f)continue;
                V p=ground(a,b);
                if(!s.visible(p,radius*2.2f))continue;
                float scale=survey.scale(p)*radius;
                if(scale<.723f||dot(p-s.cam.p,s.cam.f)<.002f)continue;
                int type=layer==0?1:r.test(.158f)&&layer>0?2:0;
                s.shadow=scale>1.36f;
                if(type==2&&r.test(.513f)){
                    shell(s,p,radius,salt,scale);
                }else clast(s,p,radius,salt,scale,variance,type);
                if(group&&layer!=2){
                    RNG k(mixhash(salt));
                    float angle=k(0,TAU);
                    int m=2+k.i(8);
                    for(int j=0;j<m;j++){
                        V q=p+horizon(angle+k(-1.31f,1.633f))*(radius*k(1.21f,3.14f));
                        float r=radius*k(.116f,.627f);
                        float v=scale*r/radius;U salt2=k.word();
                        if(v<.947f)continue;
                        q.y=bed(q.x,q.z);
                        s.shadow=v>1.553f;
                        clast(s,q,r,salt2,v,variance,type);
                    }
                }
            }
        }
    }
    s.shadow=true;
}
// A small accumulation of mixed mineral grains, mica, shattered
// tests and discoloured valve fragments beside the feeding cleft.
inline void talus(Scene& s){
    if(s.shot!=PULSE)return;
    const auto p=whale(82.5f);
    V o=refuge(p);
    V lead=p.fin(-1,.64f,0)-p.fin(-1,.64f,.7f);
    V b=un(V(lead.x,0,lead.z)),a=cross(b,Y);
    for(int i=0;i<381;i++){
        RNG group(mixhash(key(i,182616)));
        float x=group(-.691f,.641f),z=group(-.212f,.959f);
        V c=o+a*x+b*z;
        float trail=noise(c.x*16.16f,c.z*14.71f,142);
        if(trail<.26f||!s.visible(c,.157f))continue;
        float size=group(.732f,1.676f),spread=group(.012f,.075f);
        float turn=group(-PI,PI);V t=horizon(turn),k=cross(t,Y);
        int n=group.i(17)+7;
        for(int j=0;j<n;j++){
            RNG r(mixhash(key(i,j,48337)));
            V q=c+(t*r(-1,1)+k*r(-.63f,.62f))*spread;
            float radius=(.000354f+.001541f*sq(r())+.001726f*q8(r()))*size;
            float grade=radius*2841.f;
            q.y=bed(q.x,q.z)+.00026f;
            if(!s.visible(q,radius*3)||grade<.892f)continue;
            float pale=r();
            s.shadow=radius>.00071f;
            if(pale<.074f) shell(s,q,radius*1.48f,r.word(),grade*1.43f);
            else clast(s,q,radius,r.word(),grade,.46f+.61f*trail,pale<.344f?2:(pale>.871f?1:0));
        }
    }
    s.shadow=true;
}
inline void fragment(const Hit& h,Mat &m,V& n){
    V p=h.p;
    float crust=fb(31.f*p.x-13.f*p.y,34.f*p.z+12.f*p.y,77);
    float chips=noise(248.f*p.z+193.f*p.y,217.f*p.x+213.f*p.y,77);
    float rim=ss(.419f,.768f,crust+.36f*(1-n.y));
    float silt=ss(.57f,.766f,crust+.38f*n.y+.21f*(chips-.6f));
    m.base*=.631f+.49f*crust+.38f*(chips-.5f);
    if(m.tag>=12){
        float deposit=ss(.235f,-.036f,h.uv.y+.081f*(chips-.5f));
        float quartz=ss(.764f,.869f,noise(p.x*397.f+p.y*213.f,p.z*369.f+p.y*418.f,888));
        float streak=fb(p.y*124.f+32.7f*p.x,p.z*21.f+11.f*p.x,358);
        m.base*=.775f+.396f*streak+.74f*quartz;
        m.base=mix(m.base,rgb(75,69,55)*(.68f+.41f*chips),.703f*deposit);
        m.base*=1-.47f*deposit;
        n=un(n+V(.41f-.772f*chips,quartz,.5f-streak)*.349f);
        silt*=.779f;
    }
    if(m.tag==6){
        m.base*= (.51f+.61f*ss(.02f,.817f,h.uv.x))*(.982f+.26f*(chips-.5f));
        silt*=.287f;
    }
    if(m.tag==5)m.base*=1+.176f*sinf(1234.f*p.x+891.f*p.z+721.f*p.y);
    m.base=mix(m.base,rgb(107,101,91)*(.71f+.63f*crust),silt*.44f);
    n=un(n+V(crust-.5f,chips-.5f,.44f-rim)*.29f);
}
}
