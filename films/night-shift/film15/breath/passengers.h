#pragma once
#include "hide.h"
namespace vigil {

// The old individual carries Cyamus in sheltered folds, as on the
// pectoral. These are a few small ones in the lee of an old scar. Each
// foot grasps its own point on the moving animal rather than a fixed plane.
struct Mooring {
    const State& pose;
    float u,v;
    V origin,x,y,z;
    static V skin(const State&p,float s,float t){
        int side=t>0?1:-1;Along a(s);Motion m(a,p,side);
        return Fold(a,t,side).point(a,m,p);
    }
    Mooring(const State&p,float s,float t,float angle):pose(p),u(s),v(t){
        origin=skin(p,u,v);
        V a=skin(p,u+.236f,v)-skin(p,u-.236f,v);
        V b=skin(p,u,v+.236f)-skin(p,u,v-.236f);
        z=norm(cross(a,b));
        V first=norm(a),second=cross(z,first);
        x=first*cosf(angle)+second*sinf(angle);
        y=second*cosf(angle)-first*sinf(angle);
    }
    V local(V q)const{return origin+x*q.x+y*q.y+z*q.z;}
    V contact(float a,float b)const{
        V target=x*a+y*b;
        // One Newton correction in the tangent plane keeps the hooks
        // engaged even when the skin under a short body is very steep.
        V du=(skin(pose,u+.25f,v)-skin(pose,u-.25f,v))*2.f;
        V dv=(skin(pose,u,v+.25f)-skin(pose,u,v-.25f))*2.f;
        float m=dot(du,du),n=dot(dv,dv),k=dot(du,dv);
        float q=dot(target,du),r=dot(target,dv),inv=1.f/max(.03f,m*n-k*k);
        return skin(pose,u+(q*n-r*k)*inv,v+(r*m-q*k)*inv);
    }
};

struct Cyamus {
    Casting& body;
    Mooring at,was;
    float length,gold;
    Cyamus(Casting&body,float u,float v,float orientation,float length,float gold):
        body(body),at(body.state,u,v,orientation),was(body.earlier,u,v,orientation),length(length),gold(gold){}
    void segment(float x,float y,float z,float a,float b,float c,float tint){
        body.net(10,7,1,[&](int i,int j){
            float t=tau*i/10.f,r=pi*(j/7.f-.5f);
            float u=cosf(r)*cosf(t),v=cosf(r)*sinf(t),h=sinf(r);
            V q(x+a*u,y+b*v,z+c*h);
            q.z+=.017f*sq(x*1.91f)-.039f*abs(v)*b;
            q*=length;
            return Node(body.e,at.local(q),was.local(q),tint+.128f*h,2000.f+gold+.178f*abs(v));
        });
    }
    template<size_t K> void limb(const std::array<V,K>& q,const std::array<V,K>& old,float rad,float amount){
        auto tube=[&](const Mooring& moor,const std::array<V,K>& chain,int j,float sine,float cosine,float width){
            V d=norm(chain[min(int(K-1),j+1)]-chain[max(j-1,0)]);
            V side=norm(cross(d,moor.x*.86f+moor.y*.48f+moor.z*.19f));
            return chain[j]+(side*sine+cross(side,d)*cosine)*width;
        };
        body.net(6,int(K)-1,1,[&](int i,int j){
            float t=i*tau/6.f;float k=j/float(K-1);
            float w=rad*length*(1-.71f*k)*(.97f+.24f*abs(sinf(k*pi*2.79f)));
            float a=sinf(t),b=cosf(t);
            return Node(body.e,tube(at,q,j,a,b,w),tube(was,old,j,a,b,w),amount+.153f*k,2000.f+gold+.116f);
        });
    }
    void place(){
        // Head, closely fitting thoracic plates, a small tucked abdomen.
        segment(-.396f,0,.121f,.105f,.136f,.078f,.51f);
        for(int i=0;i<6;i++){
            float x=-.277f+.126f*i;
            float span=.115f+.097f*bell((x+.074f)/.34f);
            segment(x,0,.105f+.021f*bell(x/.31f),.086f,span,.095f,
                    .43f+.136f*bell((x+.09f)/.23f)-.13f*sq(sinf(i*1.24f)));
        }
        segment(.422f,0,.078f,.061f,.084f,.062f,.34f);
        for(int sign:{-1,1}){
            for(int i=0;i<5;i++){
                float a=i<2?-.369f+.144f*i:.041f+(i-2)*.131f;
                float x=a+.286f*a-.037f;
                float y=sign*(i==0?.272f:.371f+.029f*sinf(i*7.31f));
                auto leg=[&](const Mooring&m){
                    std::array<V,5> p;
                    p[0]=m.local(V(a,y*.318f,.123f)*length);
                    p[1]=m.local(V(x,y*.844f,.142f)*length);
                    p[2]=m.local(V(x+.113f*a,y,.103f)*length);
                    V end=m.contact(length*x,length*y*.841f);
                    p[3]=(p[2]+end)*.5f+m.z*(length*.027f);
                    p[4]=end-m.z*(length*.012f);
                    return p;
                };
                limb(leg(at),leg(was),i<2?.033f:.039f,.562f);
            }
            auto feeler=[&](const Mooring&m){
                std::array<V,4> p;
                float bend=.024f*sinf(3.96f*m.pose.t+1.69f*gold+sign);
                p[0]=m.local(V(-.44f,.04f*sign,.128f)*length);
                p[1]=m.local(V(-.51f,.09f*sign,.121f)*length);
                p[2]=m.local(V(-.59f,(.13f+bend)*sign,.078f)*length);
                p[3]=m.local(V(-.647f,(.172f+bend)*sign,.051f)*length);
                return p;
            };
            limb(feeler(at),feeler(was),.013f,.338f);
            // A pair of slender lateral gills under each shoulder.
            segment(-.085f,.209f*sign,.074f,.126f,.037f,.041f,.372f);
            segment(.011f,.198f*sign,.037f,.114f,.032f,.034f,.417f);
        }
    }
};
inline void colony(Casting& body){
    auto creature=[&](float u,float v,float heading,float len,float tint){
        Cyamus(body,u,v,heading,len,tint).place();
    };
    creature(55.32f,-8.67f,2.873f,4.675f,.316f);
    creature(59.57f,-8.04f,-2.49f,3.44f,.611f);
    creature(60.73f,-11.74f,.673f,2.83f,.221f);
    creature(65.23f,-4.76f,-2.71f,2.313f,.418f);
    creature(-63.54f,25.47f,-.643f,3.91f,.321f);
    creature(-67.1f,28.74f,-.94f,2.41f,.423f);
}
inline V chitin(const FilmPoint& k,V view,V shade,float energy,const Exposure&e){
    float tone=k.v-2000.f;
    V pigment=lerp(rgb(87,60,36),rgb(177,145,91),cap(tone));
    pigment*=.44f+.62f*k.u;
    V colour=velvet(view,norm(k.n),pigment,shade,energy,e.sun,.121f,.811f);
    colour+=pigment*V(.048f,.055f,.042f)*(.39f+.61f*shade.y);
    return colour;
}
} // namespace vigil
