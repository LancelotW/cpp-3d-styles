#pragma once
namespace milo {
// A combed scalp below the rolled rubber. A strip of glossy under-hair,
// then broader crossing waves and finer fibres emerge from its parting.
struct Coiffure {
    const Helmet& cap;const Bust& b;const Basis& q;const Bench& g;
    int who;float wet,wind;
    Coiffure(const Helmet&h):cap(h),b(h.b),q(b.q),g(b.w.face),who(b.who),wet(b.a.wet){
        wind=score(b.p.t,{{40.14f,0},{40.69f,-.21f},{41.29f,0},{41.57f,-.71f},{42.015f,.22f},
             {42.38f,-.12f},{42.69f,0},{47.19f,0},{47.45f,.49f},{47.697f,-1.28f},
             {48.13f,.4f},{48.59f,-.16f},{48.76f,0},{81.1f,0},{81.42f,-.71f},{81.76f,.7f},
             {82.14f,-.67f},{82.57f,.41f},{82.92f,0},{96.61f,0},{97.11f,-.73f},{97.83f,.69f},
             {98.57f,.98f},{98.72f,0}})*(1-.73f*wet);
    }
    float wrap(float a)const{return a>pi?a-tau:a<-pi?a+tau:a;}
    V out(float a)const{return q.r*sinf(a)+q.f*cosf(a);}
    C dark()const{
        return (who==1?C{66,36,23}:who==0?C{48,29,21}:C{56,31,23})*(1-.21f*wet);
    }
    // The brow is combed with short broken waves. Their control points
    // lie on the curved forehead. The narrow trailing edges are loose.
    void forelock(V root,V m,V n,V tip,float width,float high,int key)const{
        Chisel ch(3366+key);
        float rot=ch(-.74f,.71f);
        C tone=dark()*ch(.81f,1.15f);
        auto spine=[&](float t){
            V d=bez(root,m,n,tip,t);
            d.x+=wind*2.47f*step(.21f,.91f,t);
            d.y+=wind*.83f*t*t;d.z+=.91f*abs(wind)*t;
            // Curls weighed down by water keep their roots under the
            // lip but lose the spring at the last turn of the comb.
            float damp=wet*step(.21f,1.f,t);
            d.x+=damp*(2.46f*sinf(4.11f*key)+1.19f);
            d.y-=damp*(4.22f+3.26f*cosf(1.31f*key));
            d.z=blend(d.z,.56f,.82f*damp);
            return d;
        };
        auto hair=[&](float a,float t){
            V p=spine(t),h=spine(t+.007f)-spine(t-.007f);
            V r=safe(V{-h.y,h.x,0},X);
            float e=powf(max(.0001f,sinf(pi*(.024f+.976f*t))),.69f);
            p+=r*(width*e*(a+.072f*sinf(10.f*t+rot)));
            p.z+=e*high*(1-a*a)*(1-.34f*wet);
            p.z+=e*.119f*sinf(33.f*a-4.7f*t+key);
            return b.S(p.x,p.y,p.z);
        };
        g.grid(g.n(11,4),g.n(21,7),[&](float u,float v){return hair(2*u-1,v);},
              [&](float u,float v,int i,int j){
            float strand=.31f*cosf(23*u-6*v)+.34f*sinf(42*u-v+key);
            return M{tone*(1+.121f*strand-.227f*sq(2*u-1)),HAIR};
        },.079f);
        if(g.quality<2)return;
        int count=g.count(17);
        for(int j=0;j<count;j++){
            float rung=ch(-.924f,.974f),slide=ch(-.227f,.25f);
            float start=ch(.069f,.24f),end=ch(.716f,1.048f);
            C shade=mix(dark()*.59f,C{135,86,49},sq(ch(.12f,.89f)));
            auto strand=[&](float t){
                float v=min(.995f,blend(start,end,t));
                return hair(rung+slide*t,v)+q.f*(.000076f+.000117f*arc(0,1,t));
            };
            g.filament(strand,ch(.00008f,.000208f),.000027f,M(shade,HAIR),13);
        }
        for(int n=0;n<g.count(4);n++){
            V p=hair(ch(-1,1),ch(.43f,.71f)),w=hair(ch(-1.16f,1.14f),.87f);
            V e=tip+V{ch(-2.1f,2.3f),ch(-4.7f,2.f),ch(-.91f,.85f)};
            g.curl(p,w,mix(w,b.S(e.x,e.y,.67f),.7f)+q.f*.0017f,b.S(e.x,e.y,.33f),
                   .00017f,.000024f,M(dark()*.97f,HAIR),8);
        }
    }
    void brow()const{
        if(who==2){
            forelock({-49,50,-4},{-54,41,4},{-49,26,2},{-61,25,.32f},5.77f,3.44f,11);
            forelock({-46,49,-3},{-46,36,3},{-33,33,2},{-27,39,.31f},8.43f,3.98f,12);
            forelock({-45,50,-4},{-40,28,4},{-28,25,3},{-17,39,.16f},5.3f,2.17f,13);
            forelock({-39,56,-6},{-31,44,4},{-19,36,2},{-12,42,.28f},6.1f,3.1f,14);
            forelock({-38,56,-3},{-28,43,6},{-17,44,3},{-4,46,.28f},5.6f,2.54f,15);
            forelock({-24,54,-2},{-21,46,3},{-7,43,3},{-4,39,.14f},2.71f,1.31f,16);
            forelock({-55,45,-4},{-57,32,4},{-53,29,3},{-45,26,.6f},3.22f,2.45f,17);
            forelock({47,48,-4},{49,38,3},{61,32,1},{66,23,.16f},5.01f,2.54f,18);
            forelock({54,46,-3},{56,34,4},{66,24,2},{64,16,.42f},3.03f,2.16f,19);
        }else{
            float s=who==1?1:-1;
            forelock({s*51,47,-5},{s*56,35,3},{s*65,33,2},{s*63,21,.29f},4.28f,2.74f,20);
            forelock({s*42,49,-5},{s*50,38,3},{s*63,43,1},{s*66,31,.14f},3.08f,2.18f,21);
        }
    }
    void band(int side0)const{
        const bool nape=side0==0;
        const float sign=side0<0?-1:1;
        const float lo=nape?1.77f:.802f,hi=nape?(tau-lo):1.487f;
        const float span=hi-lo;
        // Roll a common bed inwards between the lip and the skin.
        auto tailor=[&](float u,float v){
            float x=lo+span*u;
            float s=sign;
            if(nape)s=1;
            float a=wrap(s*x);
            float y0=cap.scallop(a);
            float length;
            if(nape){
                float ray=.52f+.26f*sinf(12*a-.36f)+.14f*cosf(19.1f*a)+.13f*sinf(7*a);
                length=(14.f+7.7f*ray+3.7f*b.older)*step(1.763f,2.062f,abs(a));
            }else{
                float roll=step(.822f,1.127f,x)*step(1.476f,1.292f,x);
                length=roll*(who==2?29.41f+5.76f*sinf(13.72f*x+.78f*s):18.7f+2.23f*cosf(27*x));
            }
            length+=step(2.4f,14.f,length)*(1.51f*sinf(54.86f*a+.96f)+.91f*sinf(73.49f*a+2.47f));
            length=max(1.21f,length);
            float y1=max(-101.f,y0-length);
            float sweep=nape?.102f*sinf(3*a+.67f)-.073f:.052f*s;
            float turn=sweep*sinf(v*pi*.83f)+.039f*cosf(7.49f*a)*v;
            float z=wrap(a+turn);
            return std::array<float,4>{a,z,y1,length};
        };
        auto weave=[&](float u,float v,float lift){
            auto [a,z,y1,length]=tailor(u,v);
            V n=out(z),up=q.u;
            V a0=cap.P(a,.018f,-4.f);
            V h0=cap.P(a,.001f,-1.42f);
            V e=b.contour(z,y1)+n*(-.00062f);
            V m=h0-up*(length*.00036f)+n*(nape?.0034f:.00091f);
            V l=e+up*length*.00017f+n*(nape?.0108f:.0057f);
            V p=bez(a0,m,l,e,v);
            float edge=step(0,.13f,u)*step(1,.87f,u);
            float e0=powf(max(0.f,sinf(v*pi)),.77f);
            float rib=(.00043f+.00033f*cosf(83*a+3*v))*e0;
            float rise=edge*(lift+rib+.0009f*e0)*(.98f-.29f*wet);
            return p+n*rise;
        };
        int count=nape?19:8;
        auto body=[&](float u,float v){return weave(u,v,0);};
        g.grid(g.n(nape?88:37,nape?31:12),g.n(15,6),body,[&](float u,float v,int i,int j){
            return M{dark()*(.845f+.07f*cosf(12*v+31*u)+.085f*sinf(86*u+4*v)),HAIR};
        },.034f);
        Chisel ch(11681+67*(side0+1)+3*who);
        for(int j=0;j<count;j++){
            float u0=(j+ch(.18f,.82f))/count;
            float swing=ch(-.81f,.89f),end=ch(.61f,.999f),width=ch(.25f,.87f)/count;
            float arcHeight=ch(.00057f,.0021f),eddy=ch(.012f,.247f);
            C colour=dark()*ch(.77f,1.17f);
            auto lock=[&](float h,float v,float off=0.f){
                float crest=powf(max(0.f,sinf(pi*v)),.693f);
                float wave=sinf(v*5.82f+eddy)*.37f;
                float x=u0+(swing*v+.182f*wave)/count+width*h*crest;
                float y=blend(.04f,end,v);
                float z=arcHeight*crest*(1-h*h)+off;
                return weave(sat(x),y,z);
            };
            g.grid(g.n(6,3),g.n(14,5),[&](float u,float v){return lock(2*u-1,v);},
                   [&](float u,float v,int x,int y){return M{colour*(1-.204f*sq(2*u-1)),HAIR};},.073f);
            if(g.quality<2)continue;
            for(int i=0;i<g.count(nape?6:10);i++){
                float lateral=ch(-.86f,.93f),start=ch(.01f,.37f),span=ch(.55f,.991f);
                float tip=ch(-.161f,.132f);
                auto fibre=[&](float t){return lock(lateral+t*tip,blend(start,span,t),.000156f);};
                C pigment=mix(dark()*.64f,C{155,97,54},sq(ch(.04f,.78f)));
                g.filament(fibre,ch(.00009f,.000217f),.000047f,M(pigment,HAIR),8);
            }
        }
        if(g.quality<2)return;
        // Do not extend the cubic above blindly. Its last tangent goes
        // into the skull. These few locks catch on the skin beneath it
        // and then return to the scalp on their own changing tangent.
        Chisel fly(2915+117*who+side0*241);
        int tufts=g.count(nape?59:39);
        for(int j=0;j<tufts;j++){
            float u=(j+fly(.07f,.91f))/tufts;
            u=blend(nape?.019f:.089f,nape?.981f:.921f,u);
            auto [az,z,y,height]=tailor(u,1);
            if(height<4.5f)continue;
            float fall=fly(1.9f,nape?9.16f:7.41f)+1.76f*wet;
            float wave=fly(-.046f,.062f)+wind*.023f;
            float curl=fly(-.051f,.037f)*(1-.63f*wet);
            float light=fly(.00024f,.00131f)*(1-.71f*wet);
            float root=fly(.53f,.86f);
            float width=fly(.00161f,.0097f);
            C pigment=mix(dark(),C{147,86,54},sq(fly(.04f,.681f)));
            V start=weave(u,root,.00034f);
            auto wisp=[&](float v,float across){
                float f=sinf(pi*v);
                float k=1-.51f*wet;
                float loop=sinf(pi*1.67f*v+.18f+.033f*j);
                float drop=blend(-5.2f,fall,v)+f*(.78f*loop+.831f*across)*k;
                float phi=z+v*wave+curl*(.77f*loop+.39f*f)+across*width*f;
                phi+=.0087f*k*sinf(.86f*j+6.11f*v)*f;
                V point=b.contour(phi,y-drop);
                float h=.000137f+light*sq(f)+.00029f*f*(1-across*across);
                return mix(start,point+out(phi)*h,step(-.062f,.583f,v));
            };
            if(j%4==0){
                g.grid(4,g.n(13,7),[&](float x,float v){return wisp(v,2*x-1);},
                    [&](float x,float v,int h,int k){return M{pigment*(.91f+.16f*x),HAIR};},.064f);
            }
            float drift=fly(-1.52f,1.64f);
            float radius=fly(.00014f,.000379f)*(1-.16f*wet);
            g.filament([&](float v){return wisp(v,drift);},radius,.000019f,M(pigment,HAIR),12);
        }
    }
    void run()const{brow();band(-1);band(1);band(0);}
};
} // namespace milo
