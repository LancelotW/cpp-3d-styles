#pragma once
#include "docklines.h"

namespace littoral {

struct Rigging:Gear{
    using Gear::Gear;
    struct Canvas{
        const Keel&b;
        float W,H,s,side,top,centre,trim,takeup,jolt,shiver,foot,heel;
        V e,d;
        Canvas(const Keel&b,float s):b(b),s(s){
            bool here=b.rig==LENS;
            side=b.swing+.027f*sinf(b.id*.734f+s*1.381f);
            e=V(cosf(side),0,-sinf(side));d=cross(e,Y);
            W=b.L*(b.broad?.761f:here?.743f:.694f);
            top=b.L*(b.id==22?.657f:b.broad?.695f:here?.717f:.731f);
            centre=b.L*.061f;
            foot=here?1.744f:b.rail*1.481f+.448f;
            H=top-foot;
            trim=b.trim();
            jolt=0;takeup=0;
            shiver=.029f+.012f*sinf(4.37f*s);
            heel=.083f*sinf(s*.91f+.17f*b.id);
            if(here){
                takeup=trim;
                jolt=.152f*gaussian((s-8.16f)*12.1f)+.162f*gaussian((s-8.91f)*13.3f);
                shiver+=.055f*(1-trim);
                heel=.292f-.77f*takeup;
            }else if(b.id==21){
                takeup=1.f-trim;
                jolt=.243f*gaussian((s-60.606f)*14.7f)+.12f*gaussian((s-60.934f)*16.7f);
                shiver+=.164f*(1-trim)+.069f*gaussian((s-60.64f)*3.47f);
                heel=-.519f+.343f*trim+.071f*sinf(5.4f*s);
            }else if(b.id==2)takeup=.42f;
            else if(b.id==6)takeup=.43f;
            else if(b.id==11)takeup=.84f;
            else if(b.id==12)takeup=.63f;
            else if(b.id==22)takeup=.15f;
        }
        V yard(float u)const{
            return V(0,top,centre)+e*(.5f*W*u)+Y*(.087f*u-.056f*u*u);
        }
        V at(float u,float v)const{
            float x=2*u-1,cu=1-x*x;
            float r=.5f+.5f*sinf(2.7f*s+b.id);
            float reef=b.id==11?.804f:b.id==12?.444f:b.id==10?.147f:0.f;
            float full=(b.rig==LENS?.68f-.41f*trim:.391f+.61f*trim)*(1.f-.78f*reef);
            float gather=takeup*((b.rig==LENS?2.33f:1.96f)+
                              (b.rig==LENS?.66f:.384f)*x+.157f*sinf(13.6f*x+.14f));
            if(reef>0.f)gather=reef*H+.171f*sinf(19.72f*x+2.18f)+.58f*reef*x;
            float arch=.354f*cu+heel*x+.071f*sinf(8.11f*x+.76f*s);
            float luff=shiver*(sinf(17*x+21.7f*v-8.81f*s)+
                             .52f*sinf(26.1f*x-13.2f*v-13.37f*s)+
                             .32f*cosf(44*x+33*v+7.51f*s));
            float footY=foot+gather+arch+jolt*(.82f+.31f*x);
            float run=top-footY;
            float cross=sin(PI*v),lower=v*v*v;
            float draw=.98f+.021f*cu-.089f*v-.061f*takeup*lower;
            float pleat=cosf(23.2f*x+1.57f*v+.33f*sinf(3.13f*s+7.51f*v));
            float pinch=.081f*(.83f+.68f*takeup)*pleat;
            float k1=sinf(32.1f*(x-.4f*v*v)+1.69f*sinf(4.15f*v));
            float k2=sinf(39.35f*(x+.31f*v*v)+.94f*sinf(3.17f*v+1.1f*s));
            float wrinkle=(k1+k2)*(.022f+.037f*takeup)*(.23f+.77f*abs(x));
            float belly=H*(.229f+.018f*r)*full*(cross*.83f+.43f*v)*(.47f+.565f*cu);
            float wind=belly+v*(pinch+wrinkle)+luff*(.16f*cross+.88f*lower)+
                     .041f*sinf(14.1f*x-2.19f*s)*cross+.46f*jolt*lower;
            float pleatRise=.048f*(sinf(42.3f*u-6.18f*v+3.937f*s)+.43f*cosf(72*u+11*v-2.49f*s));
            wind+=lower*pleatRise*(.5f+.79f*takeup);
            if(b.rig==LENS||b.id==21){
                // Near its wet lower edge, the cloth catches on each
                // brail before the tension reaches the next panel.
                float a=(u-.018f)*8.298755f;
                float t=a-floorf(a+.5f);
                float crinkle=cosf(12.71f*t+3.18f*v+1.18f*sinf(2.44f*s+1.83f*x))*
                            (1-ss(.06f,.45f,abs(t)));
                wind+=(.026f*crinkle+.061f*sin(PI*t)*sinf(PI*t))*v*v*(.72f+takeup);
                float kick=b.rig==LENS?8.16f:60.606f;
                float knock=(s-kick)-.341f*(1.f-v)-.094f*x;
                float recoil=(s-(b.rig==LENS?8.91f:60.934f))-.28f*(1-v)+.087f*x;
                wind+=v*((b.rig==LENS?.084f:.244f)*gaussian(13.2f*knock)
                      -.098f*gaussian(16.4f*(knock-.092f))+.094f*gaussian(13.1f*recoil));
            }
            float fold=.105f*sin(PI*u*7.1f+2.3f*v)*takeup*lower+
                     .51f*luff*lower+.146f*pleat*lower*takeup;
            V head=yard(x);
            return head+e*(.5f*W*x*(draw-1.f)*v)+d*(wind+.105f)-Y*(v*run-fold);
        }
    };

    void fabric(const Canvas&c){
        int nx=b.id==1?136:quality==2?92:quality?33:16;
        int ny=b.id==1?64:quality==2?57:quality?23:9;
        int stride=nx+1;
        vector<PN> cloth((ny+1)*stride);
        V dye=b.id==22?rgb(177,89,59):b.id==6?rgb(178,149,101):
              b.id==2?rgb(216,190,150):b.id==21?rgb(219,202,165):rgb(219,201,169);
        if(b.id==10)dye=rgb(169,106,67);
        if(b.id==11)dye=rgb(144,117,77);
        if(b.id==12)dye=rgb(204,178,129);
        if(b.id==13)dye=rgb(109,106,99);
        M m(dye,SAIL,b.id,c.W,c.H,woven);
        for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
            float u=float(i)/nx,v=float(j)/ny;
            cloth[i+j*stride]={P(c.at(u,v)),V(),c.W*u,c.H*(1.f-v)};
        }
        for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
            int k=i+j*stride;
            V a=cloth[k+(i<nx)].p-cloth[k-(i>0)].p;
            V d=cloth[k+stride*(j<ny)].p-cloth[k-stride*(j>0)].p;
            cloth[k].n=un(cross(a,d));
        }
        for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
            int k=i+j*stride;
            PN a=cloth[k],d=cloth[k+1],e=cloth[k+1+stride],f=cloth[k+stride];
            g.facet(a,d,e,m);g.facet(a,e,f,m);
        }
        bool close=b.id==1;
        int lines=quality==2?8:quality?7:4;
        for(int i=0;i<=lines;i++){
            float u=mix(.018f,.982f,i/float(lines));
            V head=c.at(u,0);
            float dia=i==0||i==lines?.025f:b.id==21?.021f:.017f;
            float toSea=b.id==21||b.id==22||b.id==6?1.f:-1.f;
            auto braid=[&](float v){return c.at(u,v)+c.d*(toSea*(.03f+.023f*q4(v)));};
            int steps=quality==2?37:quality?17:8;
            twine(braid,steps,dia,(b.id==21||b.id==22)?line:hemp,close);
            if(quality){
                V top=c.yard(2*u-1);
                cord(head,top+Y*.063f,.026f,.018f,line,0,3);
                cord(top-Y*.061f,top+Y*.097f,.026f,0,line,0,2);
                for(int j=1;j<=5;j++){
                    if(quality!=2)continue;
                    float v=.167f*j+.0021f*(h(i,j,224)-.5f);
                    V p=braid(v);
                    float angle=(h(i,j,331)-.5f)*.69f;
                    V axis=un(c.e+sinf(angle)*Y);
                    V bottom=un(cross(c.d,axis));
                    V norm=un(cross(axis,bottom))*toSea;
                    // A seized brail ring turns across the running rope.
                    // Folded strap and whipping fasten it to the bolt.
                    V depth=un(norm+bottom*(.57f+.36f*h(i,j,143)));
                    float r=.029f+.007f*h(i,j,52);
                    eye(p,axis,depth,r,.0094f,copper,close?14:8);
                    if(close) {
                        V a=p-depth*r+bottom*.002f;
                        V d=c.at(u,v-.013f)+norm*.006f;
                        V e=c.at(u,v+.009f)+norm*.008f;
                        V w=axis*(.021f+.005f*h(i,j,72));
                        M tab(rgb(148,108,72),LEATHER,i*125+j);
                        g.quad(P(a-w*.67f),P(d-w),P(d+w),P(a+w*.67f),tab);
                        g.quad(P(a-w*.67f),P(e-w),P(e+w),P(a+w*.67f),tab);
                        for(int k:{-1,1}){
                            V f=d+.76f*k*w+norm*.0015f;
                            cord(a-.45f*k*w+norm*.004f,f,.0037f,0.f,white,0.f,1);
                            V lo=mix(a,e,.74f);
                            cord(lo-w,lo+w,.004f,.001f,hemp,norm*(.001f*k),2);
                        }
                        for(int k=-1;k<=1;k++)
                            eye(a+axis*(k*.0062f),norm,bottom,.0081f,.0059f,line,7);
                    }
                }
                V anchor=V(.143f*(2*u-1),rail+.13f,c.centre-.263f);
                if(i%2==0)cord(head-c.d*.104f,anchor,.016f,.143f,line,-c.d*.154f,8);
            }
        }
        twine([&](float u){return c.at(u,1)-Y*.009f;},nx,.032f,hemp,close);
        for(int side:{-1,1}){
            float u=side>0?1.f:0.f;
            twine([&](float v){return c.at(u,v);},ny,.026f,hemp,close);
            V clew=c.at(u,1);
            V tie=shell(-.695f,1,side);
            float wobble=.116f*(1.f-c.trim)*sinf(8.76f*s);
            float hang=.063f+.39f*(1.f-c.trim)+.24f*wobble;
            if(close)hang=.153f+.11f*c.takeup;
            cord(clew,tie,.035f,hang,line,X*(side*wobble),18,close);
            if(quality){
                V block=clew-Y*.153f;
                pulley(block,c.d,Y,1);
                cord(block,tie+Z*.139f,.029f,hang*1.082f,hemp,X*(side*wobble),19,close);
                V bow=shell(.651f,1,side);
                if(!close)cord(clew,bow,.022f,.214f-.107f*c.trim,line,
                  V(.29f*side,.03f,.18f),13);
            }
        }
        if(close){
            // Thread ends left after mending the foot. Lengths and the
            // point at which each tuft catches the air all differ.
            for(int i=0;i<153;i++){
                float x=.01f+.751f*h(i,1131);
                V p=c.at(x,1);float len=.013f+.058f*h(i,663);
                V d=p+V(.33f*sinf(s*9+i),-.851f,.653f*cosf(s*7+i))*len;
                g.wire(P(p),P(d),.0019f,white);
            }
        }
    }
    void streamer(V p,float scale,int tint){
        M strip(tint==3?rgb(197,146,80):rgb(149,54,28),LINEN,1517+tint);
        auto at=[&](float u,float v){
            float a=13.1f*u-7.3f*s+b.id;
            return p+V(.31f*u+.067f*sinf(a)*u,
                .083f*sinf(8*u-s*4)*u-.19f*u*sq(u)-(.278f-.134f*u)*v,
                u*1.32f+.138f*u*sinf(7*u-3*s))*scale;
        };
        int n=quality?16:6;for(int i=0;i<n;i++){
            float u=i/float(n),v=(i+1.f)/n;
            g.quad(P(at(u,0)),P(at(v,0)),P(at(v,1)),P(at(u,1)),strip);
        }
    }
    void foresail(const Canvas&c){
        // The large laden coaster has a forward-raked second mast.
        // Its little headsail catches the light below the main yard.
        V heel(0,rail,L*.367f),peak(0,L*.403f,L*.618f);
        V top(0,L*.365f,L*.612f);
        V e=un(V(.923f,0,-.428f)),d=cross(e,Y);
        float width=L*.305f,height=L*.17f;
        rod(heel,peak,.074f,spar,7,.044f);
        rod(top-e*(width*.542f),top+e*(width*.542f),.046f,spar,7,.051f);
        auto point=[&](float u,float v){
            return top+e*((u-.5f)*width*(1-.18f*v))-
                Y*((height-.23f*sinf(PI*u))*v)+d*(.54f*sinf(.9f*PI*v)*sinf(PI*u)+
                .109f*sinf(13.6f*u+2.61f*s)*v);
        };
        int n=13;
        M cloth(rgb(208,152,93),SAIL,197,width,height,woven);
        for(int i=0;i<n;i++){
            float u=i/float(n),t=(i+1.f)/n;
            for(int j=0;j<7;j++){
                float a=j/7.f,v=(j+1)/7.f;
                g.quadUV(P(point(u,a)),P(point(t,a)),P(point(t,v)),P(point(u,v)),cloth,
                   width*u,(1-v)*height,width/n,height/7);
            }
        }
        for(int k:{-1,1}){
            cord(point(.5f+.5f*k,1),shell(.573f,1,k),.024f,.063f,line);
            cord(peak,point(.5f+.5f*k,0),.019f,.036f,hemp);
            cord(top+e*(k*width*.54f),c.yard(.46f*k),.018f,.08f,line);
        }
    }
    void mast(){
        if(b.rig!=SQUARE&&b.rig!=LENS&&b.rig!=CABLED)return;
        Canvas c(b,s);
        V heel(0,rail*.55f,c.centre-.021f),head(0,c.top+.827f,c.centre-.208f);
        bool here=b.rig==LENS,rigged=b.rig!=CABLED;
        if(!rigged)head.y=c.top*.83f;
        rod(heel,head,.127f,spar,quality==2?13:quality?8:6,.065f);
        V bow(0,b.gun(.97f)+.074f,L*.489f);
        V stern(0,b.gun(-.956f)+.227f,-L*.493f);
        if(here||!rigged)cord(head-Y*.351f,bow,.032f,.11f,line,0,13,here);
        if(!here)cord(head-Y*.37f,stern,.032f,.248f,line,X*.084f,11);
        for(int side:{-1,1}){
            V p=shell(here?-.236f:-.213f,.993f,side);
            if(here&&side<0)p.x+=.521f;
            V front=shell(.276f,1.f,side);
            cord(head-Y*.437f,p,.028f,.103f,line,X*(side*.061f),13,here);
            if(quality&&!rigged)cord(head-Y*.305f,front,.022f,.09f,line,X*(side*.06f),11);
        }
        if(!rigged)return;
        V poleA=c.yard(-1.113f),poleB=c.yard(1.113f),mid=c.yard(0);
        rod(poleA,mid,.047f,spar,8,.089f);
        rod(mid,poleB,.089f,spar,8,.047f);
        bind(head-Y*.29f,head-Y*.123f,.074f,.031f,line,5);
        bind(mid-c.e*.154f,mid+c.e*.154f,.094f,.042f,hemp,7);
        for(int side:{-1,1}){
            V tip=side>0?poleB:poleA;
            V hoist=head-Y*(.14f+.026f*side);
            cord(hoist,c.yard(side*.69f),.029f,.066f,hemp,0,11);
            V back=shell(-.498f,1,side);
            cord(tip,back,.027f,.112f,line,V(side*.122f,.0f,.078f),14,here);
            if(quality){
                pulley(hoist+X*(.099f*side),X,Y,.82f);
                cord(hoist+X*(.099f*side),heel+X*(side*.24f),
                     .029f,.055f,line,V(side*.085f,0,-.12f),11);
            }
        }
        if(b.id==21||b.id==2||b.id==7||b.id==22)
            streamer(head-Y*.073f,b.id==22?.74f:1.f,b.id==22?3:2);
        if(here){
            V a=c.yard(-.183f)-Y*.11f-c.d*.19f;
            V foot=shell(.593f,1,-1);
            foot.x+=.341f;
            V tackle=mix(foot,a,.236f)+V(.039f*sinf(2.23f*s),0,-.21f);
            pulley(tackle,c.e,un(a-foot),1.14f);
            cord(a,tackle,.039f,.069f,line,0,23,true);
            cord(foot,tackle-X*.061f,.034f,.042f,hemp,0,13,true);
            cord(foot+Z*.112f,tackle+X*.039f,.029f,.036f,line,0,13,true);
        }
        fabric(c);
        if(b.id==7)foresail(c);
    }
};
}
