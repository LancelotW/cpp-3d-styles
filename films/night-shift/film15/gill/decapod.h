#pragma once
#include "scuttle.h"
namespace gill {
template<class Stage> struct Shrimp{
    using Axis=Scuttle::Axis;
    const Scuttle& a;
    Stage& g;
    float t;
    int serial=75119;
    Shrimp(Stage& stage,const Scuttle& pose):a(pose),g(stage),t(a.t){}
    uint32_t m(Skin kind,float value=.5f){return (tag(kind,value,0)&65535u)|(((unsigned(serial++)*40503u+17u)&65535u)<<16);}
    V P(float x,float y,float z)const{return a.at(x,y,z);}
    void line(V p,V q,float r,float s,Skin kind,float age=.51f,bool shadow=true){
        g.cord(p,r,q,s,m(kind,age),0,1,shadow&&r>.021f);
    }
    void bead(V p,float r,Skin k,float tone=.6f){g.point(p,r,m(k,tone),false);}
    void ball(V p,V x,V y,V n,Skin kind,float age,int lod=1){
        g.oval(p,x,y,n,m(kind,age),lod==0?9:lod==1?16:kind==EYE?40:28,lod==0?6:lod==1?11:kind==EYE?25:18,kind!=IRIS&&kind!=GLASS);
    }
    // A stiffened line with two little hinges and a thinner reflective edge.
    void limb(V p,V q,float r,float b,float tone,bool bright=true){
        V d=q-p;
        auto id=m(LEG,tone);
        g.cord(p,.81f*r,p+.11f*d,r,id,0,.11f,false);
        g.cord(p+.11f*d,r,p+.88f*d,b,id,.11f,.88f,false);
        g.cord(p+.88f*d,b,q,.82f*b,id,.88f,1,false);
        if(r>.031f)g.lamp.put(p,r,q,b);
        if(bright){
            V dir=unit(flatten(g.lamp.f,unit(d)));
            line(p+d*.072f+dir*(.91f*r),q-d*.176f+dir*(.97f*b),.0077f,.0046f,STRIPE,.67f,false);
        }
        bead(q,b*1.14f,JOINT,tone);
    }
    void bent(V p,V m1,V m2,V q,float r0,float r1,Skin kind,float shade,int cuts){
        V x=p;uint32_t id=m(kind,shade);float r=r0;
        for(int i=1;i<=cuts;i++){
            float u=i/float(cuts);V y=cubic(p,m1,m2,q,u);
            float next=mix(r0,r1,u);
            g.cord(x,r,y,next,id,(i-1.f)/cuts,u,false);
            x=y;r=next;
        }
    }
    template<class Surface>
    void loft(Surface sh,int rings,int sides,uint32_t id){
        std::array<Vertex,51> last,row;
        for(int i=0;i<=rings;i++){
            float u=i/(float)rings;
            for(int j=0;j<=sides;j++){
                float v=j/(float)sides;
                V p=sh(u,v),along=sh(sat(u+.0015f),v)-sh(sat(u-.0015f),v);
                V across=sh(u,v+.0015f)-sh(u,v-.0015f);
                V n=unit(cross(across,along));
                row[j]=g.vertex(p,n,u,v);
                if(i&&j)g.quad(last[j-1],last[j],row[j],row[j-1],id);
            }
            swap(last,row);
        }
    }
    // The thin elliptical blades of the uropods, swimmerets and antennal
    // scales share a laminar shell with a thickened edge and branching ribs.
    void foil(V start,V tip,V across,float width,float bow,Skin type,float shade,int rays,int fringe){
        V axis=unit(tip-start);
        across=unit(flatten(across,axis));V n=unit(cross(axis,across));if(dot(n,a.up)<0)n=-n;
        auto skin=[&](float u,float v){
            float x=2*v-1;
            float b=powf(max(.0001f,sinf(PI*(u*.965f+.012f))),.61f)*(.70f+.48f*u);
            return mix(start,tip,u)+across*(x*b*width)+n*((bow+.028f*(1-x*x))*b+.025f*u*x);
        };
        loft(skin,13,6,m(type,shade));
        for(int i=0;i<rays;i++){
            float q=float(i)/max(1,rays-1);
            auto id=m((i==0||i==rays-1)?STRIPE:ANTENNA,.19f+.62f*shade);
            V x=skin(.026f,q);
            for(int j=1;j<=7;++j){
                float u=j/7.f;V p=skin(u,q);
                float r=(i==0||i==rays-1)?.014f:.0079f;
                g.cord(x,r*(1-.32f*u),p,r*(1-.58f*u),id,(j-1.f)/7,u,false);x=p;
            }
        }
        for(int i=0;i<fringe;i++){
            float u=.322f+.671f*(i+.43f)/fringe;
            float v=i%2?1:0;
            V p=skin(u,v);
            float len=.035f+.093f*sw(19.1f*i+.7f*shade);
            V d=unit(axis*.93f+across*((v*2-1)*.51f)+n*(.19f*sinf(2*u+t*5.32f)));
            line(p,p+len*d,.0053f,.0018f,BRISTLE,shade,false);
        }
    }
    void carapace(){
        // The shield is lower on the cheek than the roof of the thorax.
        // Dorsal lobes and lateral points project beyond the first somite.
        auto skin=[&](float u,float v){
            float angle=TAU*v,b=cosf(angle),c=sinf(angle);
            float f=powf(max(.0001f,sinf(PI*(.011f+.959f*u))),.26f);
            float side=ss(.44f,.993f,fabsf(c));
            float x=-1.119f+2.35f*u-.224f*side*(1-u)+.143f*side*u+.135f*b+.1f*ss(.75f,1,u);
            float y=.059f+(.643f+.177f*u)*b*f+.146f*sin(PI*u)+.077f*u;
            y-=.155f*side*bell((u-.393f)*3.12f);
            float z=(.546f+.082f*u)*c*f*(1-.087f*b);
            return P(x,y,z);
        };
        // The digestive gland and stomach show through the suspended plate.
        ball(P(-.016f,.29f,.122f),a.tail*.69f,a.up*.294f,a.near*.297f,GUT,.35f,2);
        ball(P(-.536f,.245f,.081f),a.tail*.311f,a.up*.289f,a.near*.213f,GUT,.052f,2);
        ball(P(.623f,.31f,.047f),a.tail*.527f,a.up*.272f,a.near*.254f,VENTRAL,.62f);
        // Beneath each translucent cheek is a row of paired gills. A pale
        // central arch carries two ranks of thin, inclined lamellae. Their
        // edges are just visible through the branchiostegite at close focus.
        for(int s:{-1,1})for(int i=0;i<6;i++){
            float u=i/5.f;
            float pace=6.814f*t-.73f*i+.34f*s;
            V p=P(-.53f+u*.973f,-.091f+.076f*u,s*(.326f+.061f*sinf(4.11f*u)));
            V axis=unit(a.tail*(.534f+.23f*u+.049f*sinf(pace))+a.up);
            V edge=unit(cross(a.near,axis));
            float span=.227f+.06f*u+.013f*sinf(i*2.14f);
            ball(p,axis*span,edge*.064f,a.near*.043f,VENTRAL,.183f+.55f*u,1);
            V bone=p+a.near*(.024f*s);
            line(bone-axis*span,bone+axis*span,.016f,.009f,BRANCHIA,.71f,false);
            for(int k=0;k<12;k++){
                float q=(k+.63f)/12.f;
                float h=.124f+.876f*sqrtf(max(.0f,sinf(q*PI)));
                V root=bone+axis*(span*(2*q-1));
                for(float row:{-1.f,1.f}){
                    V tip=root+edge*(row*h*(.073f+.012f*u))+a.near*(.053f*h*s)+
                         axis*((.029f+.009f*sinf(pace-3*q))*h);
                    V mid=mix(root,tip,.467f)+axis*(.0091f*h);
                    auto tint=m(BRANCHIA,.325f+.218f*sw(1.955f*k+2.818f*i+row));
                    g.cord(root,.011f,mid,.0138f,tint,0,.51f,false);
                    g.cord(mid,.0138f,tip,.0057f,tint,.51f,1,false);
                }
            }
        }
        // A fine network of digestive tubules runs beneath the saddle, the
        // terminal lobes fading from ochre to amber in the narrow cold light.
        for(int j=0;j<7;j++){
            float x=-.612f+.182f*j;
            float y=.327f+.149f*sinf(.428f+j*.392f);
            V point=P(x,y,.278f+.056f*sinf(.414f*j));
            V lead=unit(a.tail+.173f*a.up*sinf(j*.61f));
            ball(point,lead*(.128f+.062f*sw(j*2.11f)),a.up*.115f,a.near*.062f,
                 GUT,.18f+.31f*sw(j*1.79f),1);
            for(int k=0;k<3;k++){
                V u=point+lead*(.052f*k-.075f)+a.near*.047f;
                V end=u-a.up*(.103f+.038f*sinf(k+j*2.1f))+lead*.066f;
                line(u,end,.0162f,.0082f,GUT,.437f+.316f*sw(k*.963f+j),false);
            }
        }
        loft(skin,44,42,m(CHITIN,.32f));
        g.lamp.put(P(-.68f,.078f,0),.559f,P(.836f,.11f,0),.668f);
        for(float s:{-1.f,1.f}){
            for(int k=0;k<3;++k){
                float v=s*(k==0?.267f:k==1?.183f:.359f);
                V old=skin(.023f,v);
                for(int j=1;j<=20;++j){
                    float f=j/20.f;
                    float w=v+s*(.021f*sinf(PI*f*1.14f)+.012f*k*sinf(f*5.1f));
                    V next=skin(f,w);
                    line(old,next,.0052f+.0017f*(k==0),.0059f,k==0?REDFIBRE:STRIPE,k==0?.25f:.79f,false);
                    old=next;
                }
            }
            for(float u:{.062f,.814f,.924f}){
                V last=skin(u,s*.015f);
                for(int i=1;i<=15;i++){
                    float v=i*.025f;
                    V p=skin(u-.041f*sinf(9.68f*v),v*s);
                    line(last,p,.0135f,.012f,u>.8f?STRIPE:JOINT,.47f,false);last=p;
                }
            }
        }
        // The narrow toothed rostrum rises between the stalked eyes.
        V start=P(-.387f,.786f,0),end=P(-2.744f,.52f,0);
        V prev=start;
        for(int j=1;j<=20;j++){
            float u=j/20.f;
            V next=cubic(start,P(-1.25f,.749f,0),P(-2.23f,.343f,0),end,u);
            float rad=.077f*(1-.88f*u);
            line(prev,next,rad+.006f,rad,CHITIN,.45f,false);
            if(j>5&&j<19&&j%2==0){
                float m=.72f+.21f*sinf(j*.793f);
                V d=next+a.up*(.137f*m)-a.tail*.154f;
                line(next,d,.034f,.0018f,STRIPE,.79f,false);
            }
            if(j==13||j==17)line(next,next-a.up*.062f-a.tail*.098f,.025f,.001f,STRIPE,.47f,false);
            prev=next;
        }
        // Dark chromatophores cluster over the branchial chamber, each
        // with a few irregular arms rather than a repeated painted spot.
        RNG r{814027u};
        for(int j=0;j<66;j++){
            float v=r.range(.032f,.409f),u=r.range(.056f,.924f);
            V c=skin(u,v);
            float size=r.range(.006f,.024f)*(.77f+.43f*sw(7.4f*u));
            bead(c,size,REDFIBRE,.132f+.62f*r());
            if(j%3==0)for(int k=0;k<5;k++){
                float a=r()*TAU;
                V p=skin(sat(u+cosf(a)*size*1.74f),v+sinf(a)*size*1.28f);
                line(c,p,.0062f,.0017f,REDFIBRE,.41f,false);
            }
        }
    }
    void head(int side){
        float s=float(side);
        V stalk=P(-.854f,.296f,s*.287f),centre=a.eye(side);
        V ray=unit(centre-stalk),across=unit(cross(ray,a.up)),up=cross(across,ray);
        V base=centre-.123f*ray;
        line(stalk,base,.178f,.164f,JOINT,.34f);
        ball(base,ray*.105f,up*.186f,across*.19f,IRIS,.22f,1);
        ball(centre,ray*.204f,up*.219f,across*.227f,EYE,.3f+.162f*s,2);
        // Subocular and antennal spines, then the curved scale which lies
        // outside the two pairs of antennae.
        V p=P(-.97f,-.026f,s*.407f),q=P(-1.35f,.011f,s*.48f);
        limb(p,q,.137f,.113f,.28f);
        V last=P(-1.879f,-.032f+.068f*sinf(t*3+.8f*s),s*.611f);
        limb(q,last,.091f,.062f,.57f);
        foil(p,P(-2.19f,.021f,s*.673f),a.near*.86f+a.up*.54f,.139f,.036f,GLASS,.722f,4,7);
        line(q,q-a.tail*.42f-a.up*.139f+a.near*.109f*s,.066f,.004f,JOINT,.25f,false);
        // Antennules fork beyond the third short articulation. The heavier
        // antenna is carried lower and lags the tail's rapid acceleration.
        V root=P(-1.257f,.218f,.17f*s);
        for(int i=0;i<3;i++){
            V b=root-a.tail*.203f+a.up*(.058f+.017f*sinf(3.60f*t+i*.278f))+.037f*s*a.near;
            limb(root,b,.072f-.009f*i,.063f-.01f*i,.73f,false);root=b;
        }
        for(int k=0;k<3;k++){
            float phi=1.17f*k+.85f*s;
            V origin=k==0?last:root;
            float len=k==0?5.86f+(s<0?.419f:0):k==1?3.78f:2.72f;
            int sections=k==0?67:32;
            V q=origin;
            for(int j=0;j<sections;j++){
                float u=(j+.5f)/sections;
                float phase=t*(k==0?2.47f:3.91f)+phi-u*(2.83f+.69f*k);
                float down=k==0?-.04f:k==1?.261f:.039f;
                float bend=.203f*sinf(phase)+.118f*cosf(2.13f*phase+.37f)+.098f*sinf(7*u+1.41f*t);
                float sweep=.27f*s+.206f*sinf(1.44f*t+phi+3*u);
                float recoil=bump(6.406f+.17f*u,6.735f+.16f*u,7.36f+.22f*u,t);
                V dir=unit(-a.tail+a.up*(down+bend+.53f*(k==1)*u-.234f*(k==0)*u+.181f*recoil)
                    +a.near*(sweep+.291f*s*recoil)+drift(q,132+t,.41f*u)*(.033f+.159f*u*u));
                V next=q+dir*(len/sections);
                float floor=a.rock.height(next.x,next.z)+.064f;
                if(next.y<floor)next.y=floor;
                float r=(.0163f+.0064f*(k==0))*(1-.801f*u);
                line(q,next,r,r*.98f,ANTENNA,(j%7==2||j%7==3)?.165f:.67f,false);
                if((j%5==3)&&k!=0){
                    V d=unit(a.up*(s*.23f)+a.near*.93f*s-a.tail*.44f);
                    line(q,q+d*(.041f+.034f*sinf(j*2.618f)),.0047f,.001f,BRISTLE,.67f,false);
                }
                q=next;
            }
        }
    }
    void abdomen(){
        auto b=a.abdomen();
        constexpr float radii[]={.606f,.604f,.531f,.453f,.367f,.289f,.173f};
        for(int i=0;i<6;i++){
            auto f=b[i];float L=length(b[i+1].p-f.p);
            auto segment=[&](float u,float v){
                float co=cosf(TAU*v),si=sinf(TAU*v),side=ss(.09f,.94f,fabsf(si));
                float shoulder=(i==1?.139f:i==0?.017f:.064f)*side;
                float rr=mix(radii[i],radii[i+1],u)*(.91f+.102f*sinf(PI*u));
                float leading=-.075f-shoulder*(i==1?1.48f:.74f);
                float trailing=L+.081f+shoulder*(i==1?1.38f:.38f);
                float along=mix(leading,trailing,u)+.114f*co*(1-u)-.043f*co;
                float width=rr*(.796f+.066f*side)+.336f*shoulder;
                float pleuron=side*(.137f+.15f*(i==1)+.036f*(1-u))*ss(5.6f,2.19f,i);
                return f.at(along,rr*co-pleuron*(.36f-.64f*co),width*si);
            };
            float d=.11f+.122f*i;
            loft(segment,12,26,m(CHITIN,d));
            // An opalescent wedge of muscle, a fine gut and the dorsal
            // vessel are visible through each transparent segment.
            V centre=f.at(.464f*L,.009f,0);
            float r=.5f*(radii[i]+radii[i+1]);
            ball(centre,f.x*(L*.66f),f.y*(r*.78f),f.z*(r*.557f),VENTRAL,.36f+.069f*i);
            line(f.at(-.073f,r*.36f,.096f),f.at(L+.1f,r*.285f,.083f),.051f,.039f,GUT,.341f+.061f*i,false);
            for(int s:{-1,1}){
                for(float u:{.071f,.926f}){
                    V p=segment(u,0);
                    for(int j=1;j<=12;j++){
                        float v=.038f*j*s;
                        V q=segment(u+.026f*sinf(v*6),v);
                        line(p,q,u<.5f?.017f:.0106f,.013f,u<.5f?STRIPE:JOINT,.28f+.067f*i,false);
                        p=q;
                    }
                }
                RNG r{137306u+unsigned(i*5381+s)};
                for(int j=0;j<11;j++){
                    float u=.1f+.74f*r(),v=r.range(.047f,.328f)*s;
                    V p=segment(u,v);
                    bead(p,r.range(.004f,.022f),REDFIBRE,.11f+.64f*r());
                }
                if(i<5){
                    // One pair of biramous swimmerets under each of the
                    // first five somites, with a travelling power stroke.
                    float phase=(13.42f*t-1.44f*i+.17f*s);
                    float pace=.19f+.44f*ss(.6f,4.13f,fabsf(a.speed))+.39f*a.jump;
                    float angle=.561f+pace*sinf(phase)+a.gather*.249f;
                    V root=f.at(.088f,radii[i]*-.622f,s*radii[i]*.261f);
                    V tip=root-f.y*(.276f*cosf(angle))+f.x*(.319f*sinf(angle))+f.z*s*.081f;
                    limb(root,tip,.054f,.042f,.44f,false);
                    for(int k=0;k<2;k++){
                        float phi=angle+.28f+.169f*k;
                        V end=tip+(f.x*sinf(phi)-f.y*cosf(phi))*(.416f+.079f*k)+f.z*(s*(k?.073f:-.032f));
                        end.y=max(a.rock.height(end.x,end.z)+.046f,end.y);
                        foil(tip,end,f.x*cosf(phi)+f.y*sinf(phi),k?.096f:.061f,.026f,PLEOPOD,.48f+.056f*i,3,7);
                    }
                }
            }
        }
        auto f=b[6];
        for(int s:{-1,1})for(int i=0;i<2;i++){
            V root=f.at(-.117f,.012f,s*.113f);
            float spread=(.311f+i*.34f)*(.87f+.68f*a.jump+.21f*sw(t*3.11f));
            V end=f.at(i?.983f:1.279f,.199f+.148f*i+.133f*a.load+.233f*a.curl,spread*s);
            float h=a.rock.height(end.x,end.z);
            end.y=max(h+.072f,end.y);
            foil(root,end,f.z+f.y*(.23f*s)-f.x*(spread*.37f*s),i?.192f:.171f,.069f,TELSON,.41f+.32f*i,7,21);
        }
        V end=f.at(1.38f,.197f+.096f*a.load,0);
        end.y=max(end.y,a.rock.height(end.x,end.z)+.062f);
        foil(f.p-f.x*.11f,end,f.z,.155f,.052f,TELSON,.24f,7,15);
        line(f.p,end,.091f,.014f,JOINT,.36f,false);
        for(int s:{-1,1}){
            V p=end+f.z*(.061f*s);
            line(p,p+.107f*f.x+f.z*(.03f*s),.013f,.001f,BRISTLE,.69f,false);
        }
    }
    static V hinge(V start,V end,float len1,float len2,V direction){
        float d=max(.0001f,length(end-start));V x=(end-start)/d;
        V y=unit(flatten(direction,x));
        float c=min(len1,max(-len1,(sq(len1)-sq(len2)+d*d)/(2*d)));
        return start+x*c+y*sqrtf(max(0.f,sq(len1)-sq(c)));
    }
    void walkingLegs(int side){
        float s=side;
        for(int i=0;i<3;i++){
            V hip=P(.018f+.371f*i,-.357f,.236f*s);
            V foot=a.foot(i,side);
            V basis=hip+a.near*(.218f*s)+a.tail*(.137f*(i-1))-a.up*.081f;
            V bend=a.near*(s*.84f)+a.tail*(.38f*(i-1))+a.up*.883f;
            V toe=foot+a.up*(.208f-.029f*a.gather)+a.near*s*.038f-a.tail*(.081f-.039f*i);
            // The leading walking legs span the fissure. The middle pair
            // are shorter, with the aft pair folded farther toward the fan.
            constexpr float merus[3]={1.002f,.853f,.952f};
            constexpr float reach[3]={1.277f,1.179f,1.265f};
            constexpr float carpus[3]={.427f,.408f,.434f};
            constexpr float propodus[3]={.898f,.813f,.872f};
            V knee=hinge(basis,toe,merus[i],reach[i],bend);
            V ankle=hinge(knee,toe,carpus[i],propodus[i],a.tail*(i==0?.43f:-.64f)+a.near*(s*.43f));
            limb(hip,basis,.096f,.088f,.315f);
            limb(basis,knee,.076f,.055f,.499f);
            limb(knee,ankle,.055f,.047f,.634f);
            limb(ankle,toe,.043f,.022f,.717f);
            line(toe,foot,.021f,.0057f,JOINT,.12f,false);
            for(int k=0;k<9;k++){
                V p=mix(ankle,toe,.113f+.09f*k);
                float orient=(k%2==1?-1.f:1.f);
                line(p,p+a.tail*(orient*.063f)-a.up*(.079f+.031f*sinf(k*2.24f)),.006f,.0009f,BRISTLE,.48f,false);
            }
        }
    }
    void chelae(int side){
        float s=side;
        for(int n=0;n<2;n++){
            float phase=t*7.92f+1.21f*side+1.88f*n;
            V base=P(-.57f+n*.242f,-.381f,s*(.219f+.119f*n));
            float rhythm=.162f*sinf(phase)+.39f*(a.pick+a.probe);
            V end=P(-1.643f-.311f*n-.122f*sinf(phase),-.834f-.241f*n-rhythm,s*(.434f+.262f*n+.107f*cosf(phase*.71f)));
            V lip=P(-1.15f,-.337f,.245f);
            float grasp=.14f+.105f*sw(phase),food=0;
            if(side>0&&n==1){
                float reachA=ss(4.029f,4.38f,t),liftA=ss(4.477f,4.937f,t);
                float reachB=ss(5.031f,5.338f,t),liftB=ss(5.434f,5.838f,t);
                float back=ss(5.92f,6.27f,t);
                V first=a.clawFind(false),second=a.clawFind(true);
                V selected=mix(mix(first,lip,liftA),mix(second,lip,liftB),reachB);
                end=mix(end,selected,reachA*(1-back));
                food=ss(4.295f,4.438f,t)*(1-ss(4.922f,5.04f,t));
                float closed=food+ss(5.27f,5.403f,t)*(1-ss(5.801f,5.932f,t));
                grasp=mix(grasp,.024f,closed);
            }
            end=mix(end,P(-1.411f,-.469f,.384f*s),a.gather);
            end.y=max(end.y,a.rock.height(end.x,end.z)+.033f);
            V wrist=end+a.up*.253f+a.tail*.172f-a.near*(.026f*s);
            V elbow=hinge(base,wrist,.827f+.102f*n,1.056f+.243f*n,a.near*s-a.up*.437f+a.tail*.492f);
            V hand=hinge(elbow,wrist,.566f+.085f*n,.638f+.169f*n,a.up*.38f-a.tail*.716f);
            limb(base,elbow,.093f,.069f,.344f);
            limb(elbow,hand,.063f,.041f,.606f);
            limb(hand,wrist,.05f,.067f,.753f);
            V mid=mix(wrist,end,.469f);
            limb(wrist,mid,.073f,.057f,.728f);
            for(int k:{-1,1}){
                V dir=unit(a.tail*.794f-a.up*.66f);
                V joint=mid+dir*(.035f*k),gap=dir*(.46f*grasp*k);
                V metacarpal=mix(joint,end,.58f)+gap;
                line(joint,metacarpal,.026f,.017f,JOINT,.29f,false);
                line(metacarpal,end+gap*.67f,.018f,.0036f,STRIPE,.861f,false);
            }
            if(side>0&&n==1&&t<5.055f){
                V food=mix(a.clawFind(false)+Y*.046f,end,ss(4.32f,4.435f,t));
                float r=(1-ss(4.903f,5.057f,t))*.061f;
                if(r>.001f)ball(food,a.up*r*.73f,a.near*r,a.tail*(r*1.26f),SILT,.636f,0);else ++serial;
            }else if(side>0&&n==1)++serial;
        }
        // Short, overlapping maxillipeds at the mouth, in constant motion.
        for(int j=0;j<4;j++){
            float p=21.42f*t+1.77f*j+s;
            float stir=.086f*sinf(p)*(.51f+a.munch)+.061f*(a.pick+a.probe);
            V root=P(-.786f+.069f*j,-.262f,.136f*s);
            V m=P(-.95f+.017f*j,-.517f-stir,.293f*s);
            V point=P(-1.233f-.06f*j,-.357f-stir-.04f*j,(.109f+.053f*j)*s);
            m=hinge(root,point,.352f+.038f*j,length(point-m),m-root);
            limb(root,m,.052f,.036f,.282f,false);
            limb(m,point,.042f,.016f,.592f,false);
            for(int i=0;i<6;i++){
                V p=mix(m,point,.156f*i);
                line(p,p-a.tail*.139f+a.up*(.077f+.03f*i),.0047f,.00092f,BRISTLE,.51f,false);
            }
        }
    }
    void build(){
        carapace();
        abdomen();
        for(int side:{-1,1}){head(side);walkingLegs(side);chelae(side);}
    }
};
inline void visitor(Glass& g,const Calcite& bone){
    if(g.q.shot!=DRIFT)return;
    Scuttle a(g.q.s-132.f,bone);
    Shrimp<Glass> shrimp(g,a);shrimp.build();
}
} // gill
