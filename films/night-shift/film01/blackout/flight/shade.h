#pragma once
#include "airframe.h"
#include "hamlet.h"
#include "tender.h"
inline V warmlamp(V p,float f){
    int begin=(int)floorf((p.z-10.f)/24.f);
    V col=0;
    for(int s:{-1,1}){
        for(int i=0;i<4;i++){
            int j=begin+i;if(j<0||j>25)continue;
            int seed=355+j*19+s*111;
            float dz=10.02f+24.f*j+1.86f*(h(seed,33)-.5f)-p.z;
            if(dz<.81f||dz>72.f)continue;
            float dx=14.14f*s+.34f*(h(seed)-.5f)-p.x,t=s*(.354f+.221f*h(seed,47));
            float d=dx-t*dz;
            float r=.87f+.189f*dz;
            float height=p.y-.71f;
            float fall=ss(.72f,3.87f,dz)*ss(71,42,dz)/(.91f+.0032f*dz*dz+.0017f*dx*dx);
            float span=sq(d/r)+sq(height/(.56f+.077f*dz));
            float core=1.f/(1.f+span*span*.68f);
            float soft=1.f/(1.f+span*.22f);
            V tint=mix(V(1.f,.486f,.207f),V(1.f,.788f,.543f),h(seed,43));
            col+=tint*((1.f+.46f*h(seed,15))*fall*(.817f*core+.535f*soft));
        }
    }
    return col;
}
struct LightRig{
    const Action&act;Stage&g;
    V eye,sun;
    Camera shadowcam;
    Stage shade;
    LightRig(const Action&ac,Stage&g):act(ac),g(g),eye(g.cam.p),sun(un(V(.36f,.51f,-.79f))),
         shadowcam(896,896,ac.ship.o+sun*249.f,-2*PI+atan2f(-sun.x,-sun.z),-asinf(sun.y),0,10.94f),shade(shadowcam,ac.t,ac.s){
             Twin(shade,ac).build();
    }
    float visibility(V p){
        V q=shadowcam.project(p);
        if(q.x<1||q.y<1||q.x>894||q.y>894)return 1;
        int i=(int)(q.x-.5f),j=(int)(q.y-.5f);
        float s=1.f/(q.z-.041f);
        float u=q.x-i-.5f,v=q.y-j-.5f;
        return mix(mix(float(shade.image(i,j).iz<s),float(shade.image(i+1,j).iz<s),u),mix(float(shade.image(i,j+1).iz<s),float(shade.image(i+1,j+1).iz<s),u),v);
    }
    inline V plane(const Surface&surf,V p,V view,float u,float v,float z){
        const M&m=surf.m;V n=surf.n;
        if(m.seed&1024){
            V a=ortho(n),b=cross(n,a);
            n=un(n*sqrtf(max(.0f,1-u*u-v*v))+a*u+b*v);
        }
        const Axis&ax=act.ship;
        V q=ax.to(p),d={dot(n,ax.r),dot(n,ax.u),dot(n,ax.f)};
        float x=q.x,y=q.y,l=q.z,w=abs(x);
        float k=m.seed&1023;
        float grunge=noise((l+x*.97f)*11.6f,y*7.26f+x*4.9f,27);
        float wear=fb((x+l)*2.861f,y*4.19f-l*.338f,87);
        float dust=noise(x*133.f+l*142.4f,y*145.f-l*7.84f,138);
        float ndv=sat(dot(n,view)),rim=sq(sq(1-ndv));
        float sunface=sat(dot(sun,n)),open=visibility(p);
        V color=m.c;
        V reflected=n*(2*dot(n,view))-view;
        float upper=ss(-.091f,.191f,reflected.y);
        float horizon=gaussian((reflected.y-.061f)*10);
        float rough=.094f;
        bool canopy=false,bar=false,seal=false;
        if(m.k==SKIN&&k==1&&l>3.485f&&y>2.02f){
            float r=min(min(l-3.58f,5.736f-.519f*w*w-l),min(y-(2.108f+.121f*ss(.88f,.11f,w)),l<4.908f?2.923f+.046f*(l-4.12f)-y:1.f));
            float grid=min(min(abs(l-4.256f),abs(l-4.869f-.216f*ss(2.82f,2.17f,y))),min(w,abs(w-.564f)+ss(5.34f,4.78f,l)));
            if(r>-.038f){
                bar=r<0||grid<.022f;seal=r<.042f||grid<.062f;canopy=!bar&&!seal;
            }
        }
        if(m.k==SKIN&&!canopy){
            if(k==1){
                float stripe=y-1.76f-.011f*l-.058f*max(0.f,-l-2.f)-.029f*max(l-4.84f,0.f);
                if(abs(stripe)<.128f||abs(stripe+.188f)<.018f)color=rgb(203,33,30);
                if(y<1.13f+.04f*max(0.f,abs(l)-3))color=rgb(172,179,168);
                if(l>5.783f&&y>2.202f-.239f*(l-5.77f))color=rgb(55,58,56);
                if(l>7.52f&&y<1.742f)color=rgb(216,210,186);
                if(seal&&!bar)color=rgb(25,27,29);
                if(l< -2.97f&&y>2.423f+.297f*(l+3.81f)+.093f*sq(l+3.81f))color=rgb(195,32,31);
                if(l< -3.1f&&l> -3.981f&&y>1.99f&&y<2.311f){
                    float st=((x>0?l+3.981f:-3.10f-l)/.881f)*3.f;
                    int id=std::clamp(int(st),0,2);
                    static const int serial[]={glyph(u'7'),glyph(u'1'),glyph(u'3')};
                    float ink=glyphs[serial[id]].at(fr(st),1-(y-1.99f)/.321f);
                    color=mix(color,rgb(33,42,46),ink*.863f);
                }
                float seam=tooth((l+.04f)/1.049f);
                float lines=ss(.487f,.499f,seam)+ss(.486f,.499f,tooth((y-1.79f)/.647f));
                float scuff=noise(l*39.74f,y*3.61f,834);
                float stain=ss(.318f,.681f,wear+.26f*grunge-.13f);
                color*=1-.146f*stain*ss(2.68f,1.217f,y)*(.21f+scuff);
                color*=1-.119f*ss(.567f,.78f,scuff)*ss(2.41f,1.7f,y)*ss(1.38f,1.85f,y);
                float hatchZ=min(abs(l-4.852f),abs(l-3.49f));
                if((hatchZ<.007f&&y>1.194f&&y<2.838f)||(abs(y-1.167f)<.009f&&l>3.49f&&l<4.845f))color*=.437f;
                if(abs(l-3.74f)<.136f&&abs(y-1.972f)<.021f)color*=.34f;
                float rivet=ss(.284f,.469f,tooth((y+l*.12f)*15.42f)) * ss(.449f,.488f,seam);
                color*=1-.215f*lines-.236f*rivet;
                // Exhaust thrown along the skin, cold dirt kicked up behind the gear.
                color*=1-.31f*ss(.73f,-3.46f,l)*bell(y,1.31f,.35f)*(.3f+wear)-.287f*ss(1.419f,.86f,y)*grunge;
            }else if(k==4){
                float lead=1.512f-.016f*w;
                if(l>lead-.146f)color=rgb(42,45,47);
                if(w>9.347f)color=rgb(186,31,38);
                if(l<-.31f-.03f*w)color*=.827f;
                color*=1-.134f*ss(.485f,.499f,tooth(w*1.267f));
                color*=1-.33f*bell(w,3.27f,.602f)*ss(1.639f,-.61f,l)*(.43f+wear);
            }else if(k==5){
                color*=1-.62f*ss(1.99f,.12f,l)*bell(y,2.83f,.23f)*(.34f+grunge);
                color*=1-.14f*ss(.421f,.659f,wear);
                if(abs(y-3.061f)<.008f)color*=.37f;
                if(l>1.227f&&l<1.656f&&abs(y-2.857f)<.062f)color*=.33f+.62f*ss(.28f,.45f,tooth(l*16.72f));
            }
        }else if(m.k==FIN){
            if((abs(y-4.292f)<.208f&&abs(l+6.924f)<.661f)||(abs(y-4.292f)<.656f&&abs(l+6.924f)<.209f))color=rgb(248,245,232);
            if(l< -7.587f)color*=.861f;
            color*=1-.094f*ss(.493f,.499f,tooth(y*2.51f));
        }else if(m.k==CABIN||m.k==WINDOW||canopy){
            float f=ss(.008f,.102f,reflected.y+.076f*(noise(l*2.41f,y*3.8f,41)-.5f));
            V glass=mix(rgb(22,32,39),rgb(106,147,164),.51f*f+.34f*rim);
            glass*=.67f+.29f*wear+.057f*grunge;
            if(m.k==CABIN){
                float b=abs(l-(-2.455f+k*1.054f));
                float amber=(k==1||k==3||k==4)?.74f:.17f;
                float head=sqrtf(sq((l-(-2.455f+k*1.054f)+.111f*sinf(k*7.61f))/.117f)+sq((y-2.316f-.079f*sinf(k*4.398f))/.164f));
                float dark=sat(ss(1.13f,.49f,head)+ss(.247f,.076f,b)*ss(2.268f,2.103f,y));
                if(k==0||k==5)dark*=.073f;
                glass*=1-.717f*dark;
                glass+=V(1,.511f,.23f)*(amber*(.101f+.35f*ss(2.16f,2.697f,y))*(1-.91f*dark));
                if(y>2.498f+.101f*b&&b<.183f)glass+=V(.66f,.45f,.234f)*amber;
            }else{
                float position=l>4.96f?(w-.34f):(l-4.168f);
                float pilot=ss(.166f,.127f,len(V(position*1.178f,(y-2.499f+.025f*x)*.89f,0)))+ss(.262f,.109f,abs(position))*ss(2.465f,2.34f,y);
                glass*=1-.88f*sat(pilot)*.896f;
                glass*=.77f+.28f*ss(2.19f,2.76f,y)+.12f*noise(l*128.f+x*109.f,y*14.7f,741);
                if(y<2.304f)glass+=V(.058f,.019f,.004f)*(noise(l*15.1f,x*11.82f,713));
            }
            if(m.k==CABIN){
                // The lamps in the medical cabin burn on the aeroplane's own
                // supply. The people interrupt the light as the lens passes.
                glass*=V(1.07f,.902f,.768f);
            }else{
                glass*=V(.234f,.303f,.401f);
                float binnacle=ss(2.22f,2.57f,y)*ss(2.79f,2.48f,y)*ss(3.72f,4.11f,l);
                glass+=V(.026f,.0054f,.0007f)*(binnacle*(.773f+.227f*wear));
            }
            return glass*.651f+V(.82f,.713f,.581f)*(horizon*(.011f+.041f*rim));
        }else if(m.k==METAL)rough=.31f;
        else if(m.k==TYRE)rough=.023f;
        if(m.k==LIGHT)return m.e+color*.109f;
        color*=.826f+.299f*(wear-.13f)+.084f*(grunge-.46f)+.093f*(dust-.5f);
        float ao=1-.484f*bell(l,.43f,1.85f)*ss(3.16f,1.79f,y)*ss(4.9f,.0f,w);
        ao*=1-.18f*bell(w,1.1f,.417f)*bell(y,3.173f,.53f);
        float uplift=ss(-1.16f,.97f,n.y);
        V env=mix(V(.091f,.114f,.151f),V(.435f,.56f,.707f),uplift);
        env*=.79f+.21f*open;
        float harsh=.098f+.24f*sunface;
        V light=env*ao+V(.561f,.365f,.231f)*(sunface*open*1.26f);
        float fres=.009f+.29f*rim;
        V c=color*light;
        float hot=powf(sat(dot(reflected,sun)),68.f);
        c+=V(1,.725f,.47f)*(rough*hot*open*1.641f);
        c+=mix(V(.087f,.116f,.154f),V(.49f,.663f,.806f),upper)*((rough*.29f+fres)*ao);
        // The wing turns through a slot of cold sky. Keep the cabin and
        // actual practical lights at separate levels from this reflected key.
        float upperBounce=sat(.16f+.73f*n.y+.19f*open);
        V shadow=mix(V(.047f,.068f,.116f),V(.166f,.203f,.263f),upperBounce);
        c*=shadow*(act.take==ABORT?1.102f:act.take==CIRCLE?1.021f:1.f);
        V key=un(V(.273f,.542f,-.794f));
        float edge=sat(dot(n,key));
        float sheen=powf(sat(dot(reflected,key)),37.f);
        float lip=ss(.691f,.997f,1.f-ndv);
        c+=V(.108f,.174f,.223f)*(open*(lip*.61f+.417f*sheen)*(.132f+.868f*edge));
        if(act.take==ABORT||act.take==CIRCLE||act.take==HORIZON){
            // The lights under the wings graze the engine cowls and brace.
            float nacelle=bell(w,3.24f,.71f)*bell(l,1.83f,1.16f)*bell(y,3.07f,.74f);
            V lamp=V(copysignf(4.3f,x),3.26f,1.67f);
            float facing=sat(dot(un(lamp-q),d));
            c+=cWarm*(color+.146f)*(nacelle*act.beam*(.071f+.421f*facing));
            // Grazing rim on the enamel and the white medical cross.
            if(m.k==FIN||k==1)c+=V(.131f,.153f,.171f)*color*((.261f+.297f*open)*ss(1.71f,3.641f,y));
        }
        V delta=q-V(0,5.84f,-7.76f);
        float beacon=q8(max(0.f,cosf(act.s*7.016f)));
        float nearFin=1/(1.f+.64f*len2(delta));
        float flash=blink(act.s,1.146f,.12f,.031f);
        c+=V(1,.044f,.012f)*((.034f+.697f*beacon)*nearFin*ss(-2.4f,-5.6f,l)*(.317f+.683f*sat(d.y)));
        if(k==4||k==5){
          float wingGlow=1.f/(1.f+.281f*sq(w-9.91f)+.153f*sq(l-.94f));
          c+=((x>0?V(.006f,.087f,.053f):V(.107f,.003f,.001f))+V(.277f,.315f,.373f)*flash)*(wingGlow*(.472f+.528f*sat(d.y)));
        }
        if(act.take==LAND){
            V pool=warmlamp(p,0);
            c+=pool*(color*(.152f+.391f*sat(-n.y))+.036f);
            c+=pool*V(.105f,.092f,.052f)*ss(.01f,.91f,rim+rough*1.41f);
        }
        if(act.take==ANSWER){
            float b=act.blue*1.28f/(1.f+len2(p-act.van.at({0,2.6f,.727f}))*.059f);
            c+=coldBlue*b*(.37f+sq(sat(dot(n,un(act.van.o+Y*2.5f-p)))))*(color+.53f);
            c+=cWarm*(act.beam*.115f*bell(l,1.61f,2)*bell(y,2.61f,.73f));
        }
        return c;
    }
    V asphalt(V p,V n,V view,float z){
        float x=p.x,y=p.y,l=p.z;
        float strip=(abs(x)<12&&l>0&&l<760)||(x>8&&x<69&&l>339&&l<454);
        float k=fb(x*.48f,l*.216f,743);
        float w=fb(x*1.283f,l*.953f,751);
        float m=noise(x*19.7f,l*19.351f,394);
        float patch=ss(.41f,.572f,.64f*k+.36f*w+.091f*(m-.5f)-.165f*strip);
        float snow=ss(11.84f,12.46f,abs(x)+w*.423f-.191f);
        float distance=abs(abs(x)-1.886f);
        float sheen=ss(.615f,.84f,k+.056f*w);
        V tau=mix(rgb(35,42,52),rgb(71,83,94),w*.678f+.317f*k);
        float lines=float((abs(abs(x)-11.31f)<.112f)||(abs(x)<.18f&&fr(l/29.f)<.461f));
        if(strip&&x<12&&l>0&&l<760)tau=mix(tau,rgb(155,164,166),lines*(.21f+.53f*w));
        tau*=1-.177f*ss(.517f,.18f,distance)*w;
        float flake=sat((strip?.32f*patch:.43f+.52f*patch)+.24f*snow*(1-strip));
        V c=mix(tau,rgb(136,161,189),flake*(.74f+.327f*w));
        c*=.72f+.31f*k+.19f*(m-.5f);
        float h=1-view.y;
        c+=rgb(91,121,142)*((.03f+.44f*sheen)*q4(h));
        V local=act.ship.to(p);
        float gap=ss(7.f,.54f,act.ship.o.y);
        float contact=bell(local.x,0,1.811f)*bell(local.z,.26f,6.71f)+.62f*bell(local.x,0,7.94f)*bell(local.z,.17f,1.57f);
        float foot=bell(abs(local.x),1.786f,.467f)*bell(local.z,-.862f,.571f)+bell(local.x,0,.35f)*bell(local.z,5.133f,.418f);
        c*=1-gap*.632f*sat(contact)-gap*.39f*foot;
        c*=V(.032f,.052f,.091f);
        if(act.take==LAND){
            c+=warmlamp(p,0)*(.139f+.097f*sheen+.106f*k+.092f*(m-.5f));
            int j=std::clamp(int(roundf((p.z-10.f)/24)),0,25),d=x<0?-1:1;
            V v=vehiclePose(j,d).to(p);
            float shade=ss(1.48f,.74f,abs(v.x))*ss(2.93f,1.53f,abs(v.z));
            c*=1-.87f*shade;
            c*=1-.747f*gap*sat(.63f*contact+.37f*foot);
        }
        if(act.take==ANSWER){
            V d=act.van.to(p);float under=ss(1.58f,.77f,abs(d.x))*ss(3.42f,1.56f,abs(d.z));
            c+=coldBlue*((.086f+.097f*w)*act.blue*bell(d.x,0,3.3f)*bell(d.z,0,5.6f));
            c+=cWarm*act.beam*bell(abs(local.x),4.31f,2.06f)*ss(1.21f,8.f,local.z)*ss(37,6,local.z)*(.176f+.17f*sheen+.103f*w);
            c+=V(1,.032f,.007f)*(.186f*bell(abs(d.x),.822f,.183f+.056f*abs(d.z+3.f))*ss(-2.f,-3.f,d.z)*ss(-11,-2,d.z)*(.37f+.731f*k));
            c*=1-.912f*under;
            c*=1-.794f*gap*sat(.811f*contact+foot);
        }
        return c;
    }
    V outside(const Surface&surf,V p,V view,float u,float v,float z){
        const M&m=surf.m;V n=surf.n;
        if(m.k==ROCK)return rockColor(p,u,v,z,m.seed);
        if(m.k==GROUND)return asphalt(p,n,view,z);
        if(m.k==LIGHT||m.k==CARLAMP)return m.e*(peak(m.e)<.051f?.11f:1.f);
        float dirt=noise(p.x*.449f+p.z*.123f,p.z*.494f-p.y*.263f,472);
        if(m.k==CLIFF||m.k==ICE){
            float f=fb(p.x*.23f+p.y*.157f,p.z*.239f-p.x*.119f,389);
            float g=noise(p.z*1.88f+p.x*.41f,p.y*2.34f+p.x*2.21f,483);
            float chip=fb(p.x*.117f+p.z*.024f,p.z*.11f-p.x*.019f,729);
            float snow=ss(.497f,.754f,.31f*n.y+.441f*f+.155f*g-.326f*ss(5,-12,p.y)+chip*.191f+(m.k==ICE?.24f:0.f));
            if(m.k==CLIFF&&u<26.f)snow*=ss(1.43f,16.3f,u);
            return mix(rgb(43,48,55),rgb(123,145,167),snow)*(.45f+.52f*dirt+.28f*f+.162f*g);
        }
        V c=m.c;
        if(m.k==HAN){
            float letter=glyphs[m.seed].at(u/surf.w,1-v/surf.h);
            return mix(m.e,m.c,letter)*.47f;
        }
        if(m.k==CARGLASS){
            float U=u/surf.w,Vv=v/surf.h;
            float xx=m.seed==3?U-.787f:abs(U-.5f)-.239f;
            float rain=noise(p.x*123.f+p.z*104.f,p.y*15.f,58);
            float d=sqrtf(sq(xx*4.1f)+sq((Vv-.596f)*1.61f));
            float driver=ss(.317f,.209f,d)+ss(.227f,.081f,abs(xx))*ss(.497f,.19f,Vv);
            float frost=ss(.179f,.006f,min(min(U,1-U),min(Vv,1-Vv)))*.34f+.28f*rain;
            if(m.seed==4){driver=0;frost+=.49f;}
            V pane=mix(rgb(28,38,46),rgb(102,128,141),sat(n.y*.87f+.114f*noise(p.z*3.4f,p.y*3.21f,84)+frost*.64f));
            pane*=1-.72f*sat(driver);
            if(act.take==ANSWER&&m.seed==4)pane+=V(.23f,.161f,.122f)*(.459f+.057f*rain);
            return pane;
        }
        if(m.k==ROOFS)c=mix(c,rgb(193,202,206),ss(m.a-.14f,m.a+.171f,dirt));
        if(m.k==SIDING)c*=.84f+.176f*ss(.493f,.459f,tooth(p.y*5.93f));
        V color=c*(mix(V(.068f,.091f,.12f),V(.317f,.426f,.539f),ss(-.66f,1.f,n.y))+V(.181f,.125f,.081f)*sat(dot(n,sun)))*(.79f+dirt*.239f);
        if(m.k==CARPAINT||m.k==DIESEL){
            float rough=noise(p.x*31.31f+p.z*43.14f,p.y*53.1f,553);
            float mud=ss(.828f,.192f,p.y+rough*.291f)*(1.19f-dirt*.43f);
            color=mix(color,rgb(59,52,48),mud*.67f);
            color*=.81f+.33f*rough;
            color+=rgb(112,125,133)*sq(1-sat(dot(n,view)))*.35f;
            if(act.take==LAND)color+=warmlamp(p,0)*c*.287f;
            if(act.take==ANSWER){
                V q=act.van.to(p);float blue=act.blue*(.191f+.117f*dirt)*ss(.81f,2.686f,q.y);
                color+=coldBlue*blue*2.23f;
                color+=V(.024f,.010f,.006f)*ss(-2.38f,-2.58f,q.z);
                if(q.y<.7f)color*=.74f+.284f*dirt;
            }
        }
        return color;
    }
};
