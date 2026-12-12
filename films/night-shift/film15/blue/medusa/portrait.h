#pragma once
#include "emulsion.h"
#include "transmission.h"

namespace blue::glass {
inline float rack(float t){
    return ss(3.72f,4.911f,t)*ss(7.106f,6.172f,t);
}
inline void follow(Stage& g){
    const float t=g.s-begins[VEIL];
    float focus=dot(position(t)-g.cam.p,g.cam.f)-.0029f;
    g.cam.focus=1/mix(1/focus,1/3.311f,rack(t));
    g.cam.iris=.000734f-.000127f*ss(7.761f,10.79f,t);
}
struct Portrait:Emulsion {
    Body jelly,earlier,later;
    const Veil& tissue;
    float t;
    V key,fill,velocity,da,db,dc;
    Transmission glassShade;
    float energy;
    Portrait(Frame& f,const Stage& g,const Veil& animal):
        Emulsion(f,g,position(g.s-begins[VEIL])),jelly(g.s-begins[VEIL]),
        earlier(jelly.t-.0061f),later(jelly.t+.0061f),tissue(animal),t(jelly.t){
        velocity=(later.origin-earlier.origin)/(.0122f);
        da=(later.up-earlier.up)/(.0122f);
        db=(later.right-earlier.right)/(.0122f);
        dc=(later.across-earlier.across)/(.0122f);
        key=c.r*.152f+c.u*.117f+c.f*.024f-base;
        fill=-c.r*.226f+c.u*.064f+c.f*.11f-base;
        glassShade.setup(key,jelly.up);
        for(int branch=0;branch<8;branch++)for(int i=0;i<=88;i++){
            float a=.145f+.803f*i/88;
            float bulb=gaussian((a-.465f)/.252f);
            glassShade.occluder(canalPos(branch,a,0),.00053f+.00119f*bulb,.413f+.151f*bulb);
        }
        for(int i=0;i<8;i++){
            float u=i/7.f;
            V p=jelly.up*(.0048f-.0067f*u)+jelly.flow*(radius*2.53f*u);
            glassShade.occluder(p,.0037f+.00044f*sinf(PI*u),.797f);
        }
        float x=dot(un(base),c.f);
        energy=(.78f+.22f*ss(.792f,.983f,x))*(1-.483f*rack(t));
    }
    V motion(V p)const{
        return velocity+da*dot(p,jelly.up)+db*dot(p,jelly.right)+dc*dot(p,jelly.across);
    }
    Vertex point(V p,V dye,float opacity)const{
        return sample(p,dye,opacity,motion(p));
    }
    void bead(V p,float r,V dye,float opacity,float shine=1){
        sphere(p,r,dye,opacity,shine,motion(p));
    }
    V eye(V p)const{return -un(p+base);}
    float incident(V p)const{
        return energy*min(1.561f,.0625f/(.0194f+len2(key-p)))*glassShade.attenuation(p);
    }
    V lamps(V p,V n,float reflection,float subsurface)const{
        V v=eye(p),l=un(key-p),f=un(fill-p);
        V a=un(v+l),b=un(v+f);
        float gl=abs(dot(n,a)),gl2=abs(dot(n,b));
        float gloss=q8(q8(gl)),sheen=q8(q4(gl2));
        float slope=abs(dot(n,l)),slope2=abs(dot(n,f));
        float k=reflection*gloss*gloss*(.311f+1.65f*gloss*gloss)+subsurface*(.27f+.73f*slope);
        float y=reflection*sheen*sheen*.46f+subsurface*(.13f+.87f*slope2);
        return V(1,.973f,.883f)*(k*incident(p))+V(.342f,.728f,.963f)*(y*energy*.065f/(len2(fill-p)+.019f));
    }
    Vertex dome(float a,float f,float layer)const{
        V p=jelly.bell(a,f,layer);
        V n=jelly.surfaceNormal(a,f,layer),toward=eye(p);

        float px=cosf(a)*f,py=sinf(a)*f;
        float m=fb(px*5.7f,py*5.7f,7);
        float phr=noise(px*10.71f,py*10.71f,67),phl=noise(px*13.53f,py*13.53f,88);
        V wrinkling=jelly.right*(phr-.5f)+jelly.across*(phl-.5f);
        n=un(n+wrinkling*(.129f+.061f*layer));
        float b=abs(dot(n,toward));
        float scuff=noise(px*127.1f,py*127.1f,811);
        float striation=.5f+.5f*sinf((284.f*a+2.34f*cosf(8*a)+f*3)+3.21f*m);
        float lines=.481f*(m-.5f)+.114f*(scuff-.5f)+.116f*(striation-.5f)*ss(.41f,.94f,f);
        float surface=(1-.622f*layer)*(1+lines);
        float edge=1/(1+q4(b*5.21f));
        float lip=gaussian((f-.977f)/.038f);
        float core=gaussian(f/.23f);
        float gradient=.19f+.81f*sat(.5f+.5f*dot(n,un(key-p)));
        float ink=(.0047f+.0186f*q4(1-b)+.081f*edge+.026f*lip+.013f*core)*surface;
        float opacity=surface*(.053f+.138f*(1-b)+.153f*edge+.061f*core+.071f*lip);
        float glint=.058f+.061f*sq(m)+.209f*ss(.572f,.894f,f)+.191f*edge+.188f*core;
        V color=lamps(p,n,glint*surface,ink);
        color+=V(.394f,.714f,.964f)*energy*(.0031f+edge*.067f+.029f*lip)*surface*(1.36f-gradient);
        color+=V(1.046f,.961f,.73f)*incident(p)*surface*(.0081f*sq(1-b)+.063f*edge)*gradient;
        V pulse=(later.bell(a,f,layer)-earlier.bell(a,f,layer))/.0122f;
        Vertex out=sample(p,color,opacity,velocity+pulse);
        if(layer<.1f&&dot(n,toward)>.123f){
            // The significant deflection is water into mesoglea, not air
            // into glass. Scale it with path length through the thick apex.
            float thick=len(p-jelly.bell(a,f,1));
            float bend=.0123f*thick*c.F/(out.p.z*max(.369f,b));
            bend*=ss(.102f,.31f,b);
            out.dx=-dot(c.r,n)*bend;out.dy=dot(c.u,n)*bend;
        }
        return out;
    }
    void umbrella(){
        for(int l=0;l<=1;l++)
            patch(352,111,[&](float x,float y){return dome(TAU*x,y,l);});
        // The velum hangs inside the lip and narrows the water exit.
        patch(384,12,[&](float x,float y){
            float a=TAU*x;
            V p=jelly.bell(a,.974f,.888f);
            float wave=cosf(8*a+.788f*sinf(5*a)-jelly.beat);
            float wrinkle=.81f*sinf(28*a+.807f*cosf(7*a))+.32f*sinf(43*a);
            p-=radius*(jelly.dir(a)*(.141f+.074f*jelly.squeeze(a)+.016f*wave)+
                            jelly.up*(.061f+.034f*wave+.016f*wrinkle))*y;
            V n=un(jelly.up+jelly.dir(a)*(.137f+wrinkle*.261f));
            float border=ss(.724f,.99f,y);
            float a0=(.118f+.132f*border+.037f*wave);
            V lit=lamps(p,n,.093f,.018f+.02f*border);
            return point(p,lit+V(.021f,.013f,.009f)*(1+.46f*wave)*incident(p),a0);
        });
        // Sparse refractive inclusions. Locations are material coordinates,
        // so they follow every deformation of the living umbrella.
        RNG r(47182);
        for(int k=0;k<2021;k++){
            float a=r(0,TAU),u=sqrtf(r(.0001f,.997f)),d=r(.09f,.931f);
            V p=jelly.bell(a,u,d);
            float size=r(.000012f,.000056f);
            float spot=r(.021f,.169f)*incident(p);
            bead(p,size,V(.844f,.945f,1)*spot,.134f,.064f*energy);
        }
    }
    V canalPos(int branch,float u,float q)const{
        float a=jelly.canal(branch,u);
        float flank=gaussian((u-.49f)/.335f);
        float width=(.031f+.057f*flank+.009f*sinf(branch*3.122f+u*11))*ss(.086f,.17f,u);
        float w=width/max(.16f,sinf(u*PI*.5f));
        w*=.912f+.148f*noise(8.1f*u,branch*1.41f,65)+.068f*sinf(branch*7.21f);
        float muscle=.052f*sinf(61*u+branch*3.6f)+.034f*sinf(141*u+4*branch);
        a+=w*q*(1+muscle);
        V p=jelly.bell(a,u,.953f);
        float fold=.33f*cosf(14*q+.295f*sinf(u*55))+.102f*cosf(56*q+u*29);
        p-=jelly.up*radius*(.024f+.052f*flank*(1-q*q)*(.84f+.41f*fold)+.008f*muscle);
        return p;
    }
    void canals(){
        RNG r(12515569);
        for(int k=0;k<8;k++){
            float seed=r(0,7.f);
            float distal=r(.721f,.811f),proximal=r(.126f,.231f);
            auto material=[&](float u,float q,V p){
                float haze=noise(28*u+seed,5*q,k+1),pore=noise(146*u,11*q,k+82);
                float active=ss(proximal-.051f,proximal+.029f,u)*ss(distal+.071f,distal-.051f,u);
                float edge=ss(.72f,1.f,abs(q));
                float pipe=gaussian((q+.071f*(haze-.5f))*7.13f);
                float fold=.5f+.5f*cosf(17.32f*q+.72f*sinf(17*u+seed)+haze*1.112f);
                float wall=.44f+.71f*haze+.321f*pore;
                float flesh=active*(.71f+.294f*fold)*ss(1.17f,.633f,abs(q));
                V red(.383f,.028f,.0063f),buff(.797f,.314f,.138f),moss(.994f,.806f,.446f);
                V dye=mix(red,buff,.107f+haze*.861f);
                dye=mix(dye,moss,.23f*edge+.374f*sq(fold)*pore);
                dye=mix(dye,V(.561f,.039f,.018f),pipe*.902f);
                float absorb=(.176f+.489f*flesh+.298f*pipe+.087f*edge);
                float shine=.047f*edge+.012f*fold+.009f*pore;
                V col=dye*((.108f+.372f*flesh+.109f*pipe)*wall)+V(1,.93f,.814f)*shine;
                float scatter=(.547f+.453f*sat(.5f+.5f*dot(jelly.dir(jelly.canal(k,u)),un(key-p))));
                V folded=un(jelly.up+jelly.tangent(jelly.canal(k,u))*(.69f*(fold-.5f)+.94f*q));
                V glitter=lamps(p,folded,.12f*(.61f+.39f*pore),.0027f);
                return point(p,col*incident(p)*scatter+glitter,min(.949f,absorb));
            };
            patch(16,139,[&](float x,float y){
                float q=2*x-1,u=.093f+.88f*y;V p=canalPos(k,u,q);
                return material(u,q,p);
            });
            // A narrow clear rim bounds each flat, corrugated gonad.
            for(float side:{-1.f,1.f}){
                Vertex prev;
                for(int j=0;j<=101;j++){
                    float u=.137f+.826f*j/101;
                    V p=canalPos(k,u,side);
                    float light=incident(p)*(.036f+.049f*noise(u*38,side,533+k));
                    Vertex curr=point(p,V(1,.91f,.751f)*light,.29f);
                    if(j)thread(prev,curr,.000034f,.000034f);
                    prev=curr;
                }
            }
            for(int j=0;j<428;j++){
                float u=r(proximal,distal),q=r(-.949f,.949f);
                V p=canalPos(k,u,q)+jelly.up*r(-.00027f,.00016f);
                float flicker=r(.14f,.62f)*(.31f+sq(q)*.818f);
                float size=r(.000023f,.000106f);
                bead(p,size,V(.883f,.591f,.287f*flicker)*incident(p)*flicker,.371f,.128f);
            }
        }
    }
    void stomach(){
        auto form=[&](float a,float u){
            a+=.271f*(u-.41f)*cosf(.61f*t+.71f*u);
            float muscle=.083f*cosf(8*a+.486f*cosf(u*6+a*3))+.043f*sinf(17*a+3*u)+.052f*cosf(3*a+t*.71f);
            float mouth=.741f+.189f*sinf(a*4-jelly.beat*.57f)+.087f*cosf(9*a+.76f*t);
            float r=(.178f+.056f*sinf(PI*u)-.037f*ss(.22f,.591f,u)+(.047f+.021f*mouth)*q4(u))*(1+muscle);
            float height=(.274f+.101f*jelly.squeeze(a,.12f))*(1-u)-u*(.136f*mouth+.032f*muscle);
            V q=jelly.dir(a)*r+jelly.up*height+jelly.flow*(1.932f*u);
            return q*radius;
        };
        patch(192,43,[&](float x,float u){
            float a=TAU*x;
            V p=form(a,u);
            float ridge=.5f+.5f*cosf(16*a+.641f*sinf(u*7+5*a));
            float wrinkle=fb(cosf(a)*6.61f+u*2.41f,sinf(a)*6.61f+u*9,1219);
            float vel=.54f+.17f*ridge+.5f*wrinkle;
            V dye=mix(V(.046f,.0046f,.0102f),V(.492f,.124f,.044f),sq(wrinkle)*1.43f);
            dye+=V(.184f,.081f,.019f)*sq(ridge)*.451f;
            float edge=ss(.731f,.994f,u);
            V glint=lamps(p,jelly.dir(a),.243f,.019f+.018f*edge);
            return point(p,glint+(dye*vel+V(.127f,.056f,.022f)*edge)*incident(p),.766f-.241f*edge);
        });
        // The aperture is open. A translucent lip turns back inside the
        // gastric cavity and then darkens in the shadow of the folds.
        patch(137,23,[&](float x,float u){
            float a=TAU*x;
            V p=form(a,1-u*.666f);
            p-=jelly.dir(a)*radius*(.017f+.091f*sm(u));
            float striae=.5f+.5f*cosf(29*a+.81f*cosf(5*a+4.19f*u));
            V dye=mix(V(.357f,.153f,.057f),V(.046f,.009f,.0031f),sm(u));
            return point(p,dye*incident(p)*(.414f+.349f*striae),.562f);
        });
        RNG rng(39342);
        for(int i=0;i<663;i++){
            float a=rng(0,TAU),u=rng(.06f,.997f);
            V p=form(a,u);
            float mottling=rng(.017f,.212f);
            float size=rng(.000029f,.000138f);
            V color=mix(V(.751f,.114f,.033f),V(.853f,.465f,.19f),rng());
            bead(p,size,color*mottling*incident(p),.263f,.044f*energy);
        }
        for(int k=0;k<2;k++){
            Vertex prev;
            for(int i=0;i<=218;i++){
                float a=TAU*i/218;
                V p=form(a,.981f-.061f*k);
                Vertex v=point(p,V(.219f,.131f,.076f)*incident(p),.367f);
                if(i)thread(prev,v,.000078f,.000078f);
                prev=v;
            }
        }
    }

    void papillae(){
        RNG rnd(7849571);
        for(int k=0;k<8;k++){
            int count=6+rnd.i(4);
            for(int m=0;m<count;m++){
                float l=(m+.5f)/count-.5f;
                float a=jelly.canal(k,.701f)+.269f*l+rnd(-.005f,.005f);
                float u=.708f+rnd(-.019f,.031f)+.023f*sinf(5*l);
                V root=jelly.bell(a,u);
                V axis=un(jelly.surfaceNormal(a,u,0)+jelly.dir(a)*.171f);
                V across=un(cross(axis,jelly.tangent(a)));
                V along=un(cross(across,axis));
                float r=rnd(.000366f,.000644f)*(1-.839f*l*l);
                float height=r*rnd(1.691f,3.494f)*(1-.724f*l*l);
                patch(17,11,[&](float x,float v){
                    float angle=TAU*x;
                    V radial=across*cosf(angle)+along*sinf(angle);
                    float rr=r*(.783f+.228f*sinf(v*PI)) * sqrtf(1-sq(v));
                    V p=root+axis*(height*(v-.093f))+radial*rr;
                    V normal=un(radial*(1-v*v)+axis*(v*.512f));
                    float fres=q4(1-abs(dot(eye(p),normal)));
                    V light=lamps(p,normal,.666f,.017f+.095f*fres+.024f*v*v);
                    return point(p,light,.173f+.184f*fres);
                });
                bead(root+axis*(height*.71f),r*.427f,V(.086f,.095f,.084f)*incident(root),.16f,.337f);
            }
            int n=3+rnd.i(2);
            for(int m=0;m<n;m++){
                float a=(k+(m+rnd(.16f,.78f))/n)*TAU/8;
                V p=jelly.rim(a)-jelly.up*.000132f;
                bead(p,.000146f,V(.217f,.18f,.127f)*incident(p),.54f,.79f);
            }
        }
    }
    void margin(){
        patch(499,11,[&](float x,float y){
            float a=x*TAU;
            V p=jelly.bell(a,.944f+.054f*y,.577f);
            float rib=gaussian((y-.523f)*4.6f);
            float grain=noise(145*x,2*y,120);
            V orange=mix(V(.211f,.089f,.032f),V(.391f,.214f,.107f),grain);
            V color=orange*(.231f+.649f*rib)+V(.033f,.052f,.073f)*(1-rib);
            return point(p,color*incident(p),.228f+.296f*rib);
        });
        for(int k=0;k<3;k++){
            Vertex prev;
            for(int i=0;i<=569;i++){
                float a=TAU*i/569;
                V p=jelly.bell(a,1-.03f*k,.442f+.12f*k);
                float shininess=.184f+.311f*noise(21*a,2*k,293);
                V rgb=mix(V(.21f,.278f,.309f),V(.643f,.411f,.196f),k*.5f);
                Vertex v=point(p,rgb*incident(p)*shininess,.294f);
                if(i)thread(prev,v,.000064f,.000064f);
                prev=v;
            }
        }
    }
    void filaments(){
        RNG rnd(79351);
        for(auto& strand:tissue.lines){
            const Knot* chain=tissue.nodes.data()+strand.start;
            float dist=strand.length/strand.n;
            float size=rnd(.653f,1.342f);
            float color=rnd(0,1);
            float stripe=rnd(23.41f,68.631f);
            V hue=mix(V(.443f,.694f,.843f),V(.992f,.927f,.694f),.21f+.69f*color);
            V rootTone=mix(V(.321f,.103f,.029f),V(.364f,.241f,.126f),color);
            Vertex prev;float prevWidth=0;
            for(int j=0;j<=strand.n;j++){
                float u=float(j)/strand.n;
                V p=chain[j].p;
                V tangent=un(chain[min(j+1,strand.n)].p-chain[max(0,j-1)].p);
                V l=un(key-p);
                float incidence=abs(dot(tangent,un(l+eye(p))));
                float glossy=q8(sq(1-.84f*incidence*incidence));
                float flesh=ss(.00542f,.000516f,j*dist);
                float silk=noise(stripe*u,strand.id*5,4133);
                float width=strand.r*(.931f+.293f*flesh-.601f*powf(u,1.41f))*(.871f+.249f*silk);
                float sparkle=energy*.071f*sq(1-abs(dot(tangent,eye(p))));
                float strength=incident(p)*size*(.867f-.294f*u)+sparkle;
                V dye=mix(hue*(.033f+.051f*silk+.231f*glossy),rootTone,flesh*.807f);
                dye+=V(.036f,.063f,.079f)*q4(1-abs(dot(tangent,eye(p))));
                float rho=(.242f+.194f*glossy+.188f*flesh)*(1-.36f*u);
                Vertex v=sample(p,dye*strength,rho,velocity+chain[j].v);
                if(j){
                    // A knot can span twenty pixels on the final pass.
                    // Carry the tangent through it, including through the
                    // narrowest filaments as they bend away from the fluke.
                    constexpr int n=4;
                    Vertex a=prev;
                    V root=chain[j-1].p;
                    V left=j>=2?(p-chain[j-2].p)*.5f:p-root;
                    V right=j<strand.n?(chain[j+1].p-root)*.5f:p-root;
                    int last=j-1;
                    float old=prevWidth;
                    for(int m=1;m<=n;m++){
                        float u1=m/float(n),q=1-u1;
                        Vertex b=v;
                        if(m<n){
                            V point=root+(p-root)*sm(u1)+left*(u1*q*q)-right*(u1*u1*q);
                            b.p=project(point);
                            b.mx=mix(prev.mx,v.mx,u1);b.my=mix(prev.my,v.my,u1);
                            b.dye=mix(prev.dye,v.dye,u1);
                            float flecks=noise((last+u1)*.982f,strand.id*7,318);
                            float texture=1.f+.107f*(flecks-.5f)*sinf(PI*u1);
                            b.dye.rgb*=texture;
                        }
                        float rr=mix(prevWidth,width,u1);
                        thread(a,b,old,rr);a=b;old=rr;
                    }
                }else bead(p-jelly.up*width*.46f,width*1.727f,rootTone*(.864f*strength),.49f,.314f);
                if(j&&strand.principal&&rnd.test(.66f)){
                    float rnd0=rnd(.161f,.93f);
                    V spot=mix(chain[j-1].p,p,rnd0);
                    float rr=width*rnd(.48f,1.29f);
                    sphere(spot,rr,(hue*.171f+V(.07f)*flesh)*strength*.724f,.163f,.182f*strength,velocity+chain[j].v);
                }
                prev=v;prevWidth=width;
            }
        }
    }
    void shoot(){
        umbrella();canals();stomach();margin();papillae();filaments();
        expose();
    }
};
}
