#pragma once
#include "mass.h"

namespace cetus {

// Each raised area follows the same moving datum as the flank below it.
// The brow and the nasal splash guards disappear below the surrounding
// skin at their outer margins. There is no separate spherical eye socket.
template<class Sink>struct Features:Mass<Sink>{
    using M=Mass<Sink>;
    using M::sink;using M::g;using M::p;using M::baby;using M::macro;
    using M::close;using M::shadow;using M::see;using M::pixels;
    using M::tri;using M::sheet;using M::surface;
    Features(Sink&sink,const Stage&g,const Pose&p):M(sink,g,p){}
    float persistence(float start=.15f,float end=.82f)const{return ss(end,start,p.loss);}

    void orbit(int side){
        if constexpr(shadow)return;
        float keep=persistence(.26f,.701f)*ss(.015f,.19f,p.margin(-3.072f,1.487f,side));
        V ctr=p.eye(side);
        if(!see(ctr,.32f)||keep<.001f)return;
        bool life=p.live();
        int n=close?94:36;
        float opened=life?(baby?.0303f:.0228f):.0014f;
        auto eye=[&](float angle,float t,float r){
            float sn=sinf(angle),cs=cosf(angle);
            // The medial corner is deeper and the caudal fold falls away
            // along the cheek. Vary the pleat spacings over the upper lid.
            float dx=(r*.074f+t*(.17f+.032f*cs))*cs;
            float e=expf(-sq(dx/.086f));
            float arc=.047f+.069f*dx-.0067f*e+.0017f*sinf(36.3f*dx-.17f);
            float taper=1-.291f*powf(abs(cs),3.f);
            float extent=r*opened+t*(sn<0?.116f:.142f);
            float dy=sn*extent*taper;
            float x=-3.072f+dx;
            Breadth b=profile(x);
            float a=skinArc(b,arc+dy);
            float crease=t+.019f*sinf(4.f*angle+.34f)+.0087f*sinf(13.f*angle-.61f);
            float pad=ss(1.f,.0f,t)*(.029f+.009f*e)*(.86f+.14f*sq(sn));
            float lift=pad-.0013f-.0024f*ss(.62f,.99f,t);
            lift+=.0023f*bell((crease-.676f)/.177f);
            lift-=.0098f*bell((t+.032f)/.064f)*(.772f+.228f*sq(sn));
            lift-=.0044f*bell((crease-.294f-.074f*sn)/.063f);
            lift-=.0021f*bell((crease-.473f-.053f*sn)/.045f)*(.72f-.28f*cs);
            lift+=.0016f*sinf(21.35f*crease+cs)*ss(.065f,.407f,t)*ss(.846f,.49f,t);
            lift+=.00083f*(sinf(18*angle+4.f*t)+.41f*sinf(27*angle+2.f*t))*ss(.006f,.76f,t);
            if(t<=0)lift+=(1-r*r)*(life?.015f:-.0009f);
            V q=p.skin(x,a,side)+p.section(x).across*(side*lift*keep);
            V blend=t>.46f?surface(x,a,side).n*ss(.46f,.79f,t):V(0);
            return Vertex{q,blend,{x,a,t}};
        };
        sheet(close?41:13,n,[&](int i,int j){
            float s=i/float(close?41:13);
            return eye(TAU*j/n,s*(.556f+.444f*s),1.f);
        },Ink(LID,side),true);
        int rings=life?6:2;
        sheet(rings,n,[&](int i,int j){
            float r=i/float(rings),a=TAU*j/n;
            auto v=eye(a,0,r);
            v.q={r*cosf(a),r*sinf(a),r};
            return v;
        },Ink(life?IRIS:SLIT,side),true);
    }
    void nares(int side){
        float keep=persistence(.21f,.715f)*ss(.015f,.19f,p.margin(-4.162f,.09f,side));
        if(keep<.001f||!see(p.blow(side),.384f))return;
        int n=shadow?10:close?53:28;
        int rings=shadow?3:close?14:9;
        auto at=[&](float s,float t,float r){
            float co=cosf(s),si=sinf(s);
            float dx=co*(.145f*r+.109f*t);
            float x=-4.162f+dx;
            float z=.104f+.257f*dx-.033f*bell((dx-.025f)/.112f)+
                (.004f*r+(.082f+.018f*si)*t)*si;
            float a=asinf(clip(z/profile(x).width,-.98f,.98f));
            float height=.039f*(1-.44f*co)*bell((t-.286f)/.413f)
                +.018f*bell((t-.578f)/.296f)-.009f*ss(.61f,.97f,t)
                -.012f*bell(t/.073f);
            V q=p.skin(x,abs(a),a<0?-side:side)+p.section(x).up*(height*keep);
            V blend=!shadow&&t>.57f?surface(x,abs(a),a<0?-side:side).n*ss(.57f,.85f,t):V(0);
            return Vertex{q,blend,{x,abs(a),t}};
        };
        sheet(rings,n,[&](int i,int j){
            return at(TAU*j/n,i/float(rings),1);
        },Ink(SEAM,side),true);
        if constexpr(!shadow)sheet(1,n,[&](int i,int j){
            return at(TAU*j/n,0,i);
        },Ink(SLIT,side),true);
    }

    void hair(BedPoint a,float length,float rad,int id){
        if constexpr(shadow)return;
        float phase=TAU*h(id,743);
        V side=a.along*cosf(phase)+a.across*sinf(phase);
        V base=un(a.n+.23f*side);
        V left=un(cross(a.n,side));
        int nr=5,nc=5;
        sheet(nr,nc,[&](int i,int j){
            float u=i/float(nr),v=TAU*j/nc;
            float r=rad*(1.08f-.94f*u);
            V c=a.p+base*(length*(u-.046f))+
                side*(length*u*u*.157f)+a.along*(length*u*u*.174f);
            V off=(left*cosf(v)+side*sinf(v))*r;
            return Vertex{c+off,0,{u,cosf(v),sinf(v)}};
        },Ink(HAIR,1,id),true);
    }
    // A broad basal swell, a rough summit dimple and (on a close view)
    // a single sensory hair. Atlas angles may cross zero on the median row.
    void knob(int id,int side,float x,float a,float radius,float rise,float aspect=1){
        if constexpr(shadow){if(radius<.085f||baby)return;}
        float keep=persistence(.163f,.73f)*ss(.018f,.174f,p.margin(x,a,side));
        if(baby)rise*=.766f;
        float scale=p.scale;
        V centre=p.skin(x,a,side);
        float size=pixels(centre,radius);
        if(!see(centre,radius*2.27f)||keep<.001f||(!shadow&&size<.46f))return;
        bool portrait=close&&!baby&&side<0;
        int n=shadow?7:portrait?35:size>31?33:size>7?21:13;
        int rings=shadow?3:portrait?12:size>38?11:size>9?8:5;
        auto datum=surface(x,a,side);
        V along=datum.along;
        float width=max(.181f,profile(x).width);
        float xRad=radius*(1.246f+.28f*h(id,817)),aRad=1.267f*radius*aspect/width;
        float tilt=h(id,784)*6.27f;
        float taper=h(id,757)*.251f-.126f;
        auto knobPoint=[&](float s,float q){
            float sn=sinf(s),co=cosf(s);
            float rag=1+.075f*sinf(3*s+tilt)+.036f*sinf(6*s-1.25f*tilt)+.021f*sinf(11*s+.44f*tilt);
            float r=(1-q)*rag;
            float dx=xRad*r*(co+taper*sn),a1=a+aRad*r*(sn-.13f*co);
            float x1=clip(x+dx,-6.995f,-2.85f);
            float ht=rise*(q*q*(2.917f-1.917f*q)+.042f*bell((q-.803f)/.094f)
                -.132f*bell((q-1)/.097f)+.021f*sinf(7.f*s+tilt)*sinf(q*PI))
                -.0041f*ss(.32f,.0f,q);
            V orig=p.skin(x1,abs(a1),a1<0?-side:side);
            V v=orig+(datum.n*(ht*keep)+along*(q*q*.11f*radius))*scale;
            V blend=0;
            if(!shadow&&q<.46f){
                V support=surface(x1,abs(a1),a1<0?-side:side).n;
                blend=support*ss(.46f,.174f,q);
            }
            return Vertex{v,blend,{x1,a1,q}};
        };
        sheet(rings,n,[&](int i,int j){
            return knobPoint(TAU*j/n,i/float(rings));
        },Ink(KNOB,side,id),true);
        if constexpr(!shadow){
            if(!baby&&(portrait||size>9.f)&&keep>.18f){
                auto top=knobPoint(.1f,1);
                datum.p=top.p;
                hair(datum,(.021f+.026f*h(id,922))*scale*keep,(.00067f+.00046f*h(id,824))*scale,id);
            }
        }
    }
    void tubercles(){
        if(p.loss>=.73f)return;
        int individual=baby?3417:p.live()?1905:0;
        constexpr float median[]={-6.841f,-6.62f,-6.306f,-6.01f,-5.688f,-5.274f,-4.873f};
        for(int j=0;j<7;j++){
            int id=j+10+individual;
            float rad=.069f+h(id,491)*.035f;
            knob(id,1,median[j],.017f*h(id,301),rad,.041f+.019f*h(id,826),1.107f);
        }
        for(int k:{-1,1}){
            int count=k<0?15:14;
            for(int j=0;j<count;j++){
                int id=50+j+53*(k+1)+individual;
                float t=(j+.3f*h(id,483))/(count-.734f);
                float x=-6.884f+3.147f*t;
                float a=.992f+.15f*sinf(j*1.217f+.16f*k)+.19f*h(id,911)+.21f*t;
                float rad=(.062f+.052f*h(id,77))*(1-.22f*ss(.811f,.997f,t));
                float rise=(.491f+.318f*h(id,464))*rad;
                knob(id,k,x,a,rad,rise,.967f);
            }
            for(int j=0;j<14;j++){
                int id=218+j+57*(k+1)+individual;
                float t=(j+.27f*h(id,693))/13.26f;
                float x=-6.919f+2.714f*t;
                Breadth b=profile(x);
                float a=skinArc(b,b.line-(.094f+.068f*h(id,11)));
                float rad=(.053f+.047f*h(id,166))*(1-.29f*ss(.64f,.97f,t));
                float rise=(.41f+.32f*h(id,319))*rad;
                knob(id,k,x,a,rad,rise,.648f);
                if(j>=2&&j<8&&h(id,455)>.34f)
                    knob(id+210,k,x+.06f,a+.15f,.042f+.011f*h(id,908),rise*.64f,.974f);
            }
        }
    }
    void portrait(){
        this->mainForm();
        for(int k:{-1,1}){orbit(k);nares(k);}
        tubercles();
    }
};
}
