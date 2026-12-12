#pragma once
#include "sweep.h"
#include <array>
#include <vector>

namespace sisters {
// One set of material coordinates from the first straight-faced offer
// to the last squeeze. Corrections to the coarse warp and weft are made
// afresh at each exposure, even when the camera is seeking backwards.
struct Terry:Sweep {
    static constexpr int nu=76,nv=26,pitch=nu+1,nodes=pitch*(nv+1);
    std::array<V,nodes> change,gather;
    float carry;
    static constexpr int strips=72,row=strips+1;
    std::array<float,2*row*(nv+1)> lay;
    Pose boy;
    M dye,cream;
    explicit Terry(const Cue& c,int j):Sweep(c,j),boy(j?milo::home(c.t):Pose{}),
        dye(j?M{33,86,148,stage::WOOL}:M{201,71,56,stage::WOOL}),
        cream{255,243,213,stage::WOOL}{
        weave();
        measure();
        carry=hold(dad?108.264f:107.32f,dad?108.659f:107.727f,109.418f,109.92f,t);
        if(carry>0)feed();
    }
    V cotton(float u,float v)const{
        float x=2*u-1,w=abs(x),s=x>0?1.f:-1.f;
        V a=guide(s,w,v);
        if(w<.23f){
            float crease=ease(.23f,0.f,w);
            a+=(guide(-s,0,v)-guide(s,0,v))*(.5f*crease);
        }
        const auto&g=hand[x>0];
        float b=bell(w,g.station,.11f)*bell(v,0,.114f);
        a+=(g.actual-g.requested)*(b*(1-g.release));
        if(dad&&h.reach>0&&v<.21f&&w>g.station){
            // On the breath the rolled edges touch exactly. The lower
            // corners hang free and carry on toward his knees.
            float meet=h.reach*ease(g.station,1.f,w)*ease(.21f,0.f,v);
            V corner=h.shoulder+V{s*(.00227f+.087f*v+.085f*(1-h.reach)),.011f-drop*v,-.156f-.077f*v};
            a=mix(a,corner,meet);
        }
        return a;
    }
    float mobile(float u,float v)const{
        if(v>.26f)return 1;
        float x=2*u-1,w=abs(x);auto&g=hand[x>0];
        float lock=bell(w,g.station,.042f)*bell(v,0,.065f)*(1-g.release);
        if(dad)lock=max(lock,ease(.817f,.997f,w)*ease(.19f,0.f,v)*h.reach);
        return 1-lock;
    }
    static float smoothPlus(float a,float width){
        if(a<-.71f*width)return 0;
        if(a>.71f*width)return a;
        float b=a+.71f*width;return .25f*b*b/(.71f*width);
    }
    V outside(V q,float x,float v)const{
        if(h.t<(dad?107.805f:107.92f))return q;
        float approach=dad?ease(107.805f,108.164f,t):ease(107.92f,108.49f,t);
        float down=h.shoulder.y-q.y;
        float low=ease(0.f,dad?.53f:.40f,down);
        float neck=ease(.038f,-.045f,down);
        V b=h.shoulder;
        float rx,rz;
        if(dad){
            float curve=bell(down,.370f,.123f);
            b.x-=(.0154f-.0061f*h.hug)*low;
            b.z-=(.096f+.032f*h.bow+.024f*h.hug)*sat(down/.581f);
            rx=.214f-.0092f*low+(.012f-.014f*h.inhale)*curve;
            rz=q.z>b.z?.191f+.092f*curve-.038f*h.inhale*curve+.0135f*bell(down,.430f,.041f)
                           +.0068f*bell(t,108.174f,.132f)*curve:
                         .154f-.013f*low;
        }else{
            // Follow the little knees through the cotton. One of them
            // moves out in front when the boy leans into his sister.
            V knee=mix(boy.leg[0].knee,boy.leg[1].knee,.5f);
            V mid=mix(boy.chest.o,boy.hip.o,sat(down/.379f));
            mid=mix(mid,knee,ease(.371f,.659f,down));
            b.x=mid.x;b.z=mid.z;
            float leg=ease(.301f,.454f,down);
            rx=.123f+.011f*low+.016f*leg;
            float kneecap=ease(.383f,.628f,down);
            rz=q.z>b.z?.110f+.008f*low-.045f*kneecap:.095f+.017f*low;
        }
        rx*=1-.18f*neck;rz*=1-.12f*neck;
        V d=(q-b);d.y=0;
        float k=sqrtf(sq(d.x/rx)+sq(d.z/rz)+.0000001f);
        float delta=smoothPlus(1.02f-k,.067f)*approach;
        if(delta>0)q+=d*(delta/max(.051f,k));
        if(dad&&t>108.5f&&t<109.36f&&down<.183f&&abs(x)>.42f){
            // He lifts his elbows and the triangle between a hand and
            // the low fold comes over the top of the round shoulder.
            // Its warp turns the corner well before the bottom hem.
            float fold=x>0?h.nearWing:h.farWing;
            float ridge=ease(.164f,.087f,down)*ease(-.089f,-.017f,down);
            float crease=ease(.42f,.689f,abs(x))*hold(.112f,.214f,.47f,.645f,fold);
            float delta=q.z-h.shoulder.z;
            float side=ease(.288f,.35f,fold);
            float fore=smoothPlus(.083f-delta,.019f);
            float aft=smoothPlus(.089f+delta,.018f);
            q.z+=ridge*crease*blend(fore,-aft,side);
        }
        if(!dad&&q.y<p.hip.o.y+.04f&&q.z>b.z){
            auto&leg=p.leg[q.x>p.hip.o.x];
            float f=sat((leg.root.y-q.y)/(leg.root.y-leg.knee.y));
            V axis=mix(leg.root,leg.knee,f);
            float shin=sat((leg.knee.y-q.y)/(leg.knee.y-leg.ankle.y));
            axis=mix(axis,leg.ankle,shin);
            float radius=.061f+.026f*(1-f)-.013f*shin;
            float d=abs(axis.x-q.x),k=ease(radius+.027f,.52f*radius,d);
            float under=axis.z-radius*sqrtf(max(.19f,1-sq(d/radius)));
            q.z-=k*smoothPlus(q.z-under,.011f)*ease(p.hip.o.y+.04f,p.hip.o.y-.10f,q.y);
        }
        return q;
    }
    void weave(){
        std::array<V,nodes> goal,net;
        std::array<float,nodes> w;
        for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
            float u=i/float(nu),v=j/float(nv);int n=j*pitch+i;
            V p=cotton(u,v);
            w[n]=mobile(u,v);
            net[n]=goal[n]=mix(p,outside(p,2*u-1,v),w[n]);
        }
        float dx=length/nu,dy=drop/nv;
        // Each moving hem fans up in the direction of travel. Sum the
        // vertical component left in a yarn after its sideways excursion,
        // sharing the lift with its immediate neighbours along the weft.
        if(t>108.40f&&t<109.76f){
            std::array<float,nodes> lift{};
            for(int i=0;i<=nu;i++)for(int j=1;j<=nv;j++){
                int n=i+j*pitch;
                V d=net[n-pitch]-net[n];
                float limit=sqrtf(max(.128f*dy*dy,1.049f*dy*dy-sq(d.x)-sq(d.z)));
                float displacement=max(0.f,d.y-limit);
                lift[n]=lift[n-pitch]+displacement;
            }
            float roll=hold(108.40f,108.64f,109.31f,109.76f,t);
            if(dad)roll*=1-.445f*hold(108.578f,108.754f,108.984f,109.212f,t);
            for(int i=0;i<=nu;i++)for(int j=1;j<=nv;j++){
                int n=i+j*pitch;float sum=0,weight=0;
                for(int d=-5;d<=5;d++){
                    float a=6.f-abs(d);
                    sum+=a*lift[j*pitch+std::clamp(i+d,0,nu)];weight+=a;
                }
                net[n].y+=.861f*roll*(.56f*lift[n]+.44f*sum/weight);
            }
        }
        auto link=[&](int i,int j,float d,float strength){
            V l=net[j]-net[i];float n=dot(l,l);
            if(n<=d*d)return;
            V pull=l*((1-d/sqrtf(n))*strength/(.0003f+w[i]+w[j]));
            net[i]+=pull*w[i];net[j]-=pull*w[j];
        };
        for(int iter=0;iter<18;++iter){
            int span=iter<2?10:iter<4?5:iter<6?3:1;
            for(int y=0;y<=nv;y++)for(int x=0;x<=nu;x++){
                int i=iter&1?nu-x:x,j=iter&1?nv-y:y,n=j*pitch+i;
                if(i+span<=nu)link(n,n+span,dx*span*1.032f,.86f);
                if(j+span<=nv)link(n,n+span*pitch,dy*span*1.044f,.76f);
                if(span==1&&i<nu&&j<nv){
                    float d=sqrtf(dx*dx+dy*dy)*1.079f;
                    link(n,n+pitch+1,d,.46f);
                    link(n+1,n+pitch,d,.46f);
                }
                if((iter==6||iter==10)&&t>107.92f){
                    V a=outside(net[n],i*2.f/nu-1,j/float(nv));
                    net[n]=mix(net[n],a,w[n]*.84f);
                }
            }
        }
        for(int n=0;n<nodes;n++)change[n]=net[n]-goal[n];
    }
    V at(float u,float v)const{
        u=sat(u);v=sat(v);
        float x=u*nu,y=v*nv;
        int i=min(nu-1,int(x)),j=min(nv-1,int(y)),n=j*pitch+i;
        V slack=mix(mix(change[n],change[n+1],x-i),mix(change[n+pitch],change[n+pitch+1],x-i),y-j);
        V q=cotton(u,v);
        V result=mix(q,outside(q,2*u-1,v)+slack,mobile(u,v));
        result=mix(result,overlap(result,u>.5f?1.f:-1.f,abs(2*u-1)),mobile(u,v));
        return mix(result,outside(result,2*u-1,v),mobile(u,v));
    }
    // Set the woven bars down by length along the dressed surface. The
    // two fingertips and each rolled end retain their marked stations.
    // This sends surplus weft into the nearest fold instead of drawing
    // the blue stripes wider as they turn over a shoulder blade.
    void measure(){
        for(int wing=0;wing<2;wing++)for(int k=0;k<=nv;k++){
            float s=side(wing),v=k/float(nv),g=hand[wing].station;
            int base=(wing*(nv+1)+k)*row;
            float dist[row]={};
            V last=at(.5f,v);
            for(int a=1;a<=strips;a++){
                V q=at(.5f*(1+s*a/strips),v);
                dist[a]=dist[a-1]+len(q-last);last=q;
            }
            int lo=int(g*strips);
            float mid=blend(dist[lo],dist[lo+1],g*strips-lo);
            float lock=ease(.40f,.0f,v)*(1-hand[wing].release);
            int a=0;
            for(int n=0;n<=strips;n++){
                float w=n/float(strips);
                float length=w*dist[strips];
                float fixed=w<g?mid*w/g:blend(mid,dist[strips],(w-g)/(1-g));
                float target=blend(length,fixed,lock);
                while(a<strips-1&&dist[a+1]<target)++a;
                float position=(a+sat((target-dist[a])/max(.000001f,dist[a+1]-dist[a])))/strips;
                lay[base+n]=(n==0||n==strips)?0.f:std::clamp(position-w,-.079f,.079f);
            }
        }
    }
    V dressed(float u,float v)const{
        u=sat(u);v=sat(v);
        float x=2*u-1,w=abs(x),s=x<0?-1.f:1.f;
        int i=min(strips-1,int(w*strips)),j=min(nv-1,int(v*nv));
        int k=((x>0)*(nv+1)+j)*row+i;
        float a=w*strips-i,b=v*nv-j;
        float offset=blend(blend(lay[k],lay[k+1],a),blend(lay[k+row],lay[k+row+1],a),b);
        if(v<.135f){
            // Subtract the tiny interpolation residual at the pinch. Do
            // not stretch the material in the cells just beside a thumb.
            auto&g=hand[x>0];
            float xg=g.station*strips;
            int l=int(xg),index=(x>0)*(nv+1)*row+l;
            float slip=blend(lay[index],lay[index+1],xg-l);
            float hold=w>g.station?ease(1,g.station,w):ease(g.station-.179f,g.station,w);
            offset-=slip*hold*ease(.135f,0,v)*(1-g.release);
        }
        return at(u+.47f*s*offset,v);
    }
    // While the corner is moving fastest the loose weave is fed up
    // toward it. Work in measured cloth coordinates, always keeping the
    // first row fixed to the fingers. Lift rather than stretch the hem.
    void feed(){
        std::array<V,nodes> net;
        for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
            int n=j*pitch+i;
            gather[n]=net[n]=dressed(i/float(nu),j/float(nv));
        }
        float dx=length/nu,dy=drop/nv;
        auto pull=[&](int i,int j,float space,float follow,float strength){
            V d=net[j]-net[i];
            float q=dot(d,d);
            if(q<=space*space)return;
            V slack=d*((1-space/sqrtf(q))*strength);
            net[i]+=slack*(1-follow);net[j]-=slack*follow;
        };
        for(int pass=0;pass<(dad?24:7);pass++){
            // The last few centimetres beyond each hand are free to
            // flick. Do not let one stretched yarn drag the whole cuff.
            if(dad)for(int k=2;k>=0;--k){
                pull(k+1,k,dx*1.062f,1,.97f);
                pull(nu-k-1,nu-k,dx*1.062f,1,.97f);
            }
            for(int j=1;j<=nv;j++)for(int index=0;index<=nu;index++){
                int i=pass&1?index:nu-index,n=j*pitch+i;
                pull(n-pitch,n,dy*1.054f,(pass<2||j==1)?1.f:.86f,.92f);
                if(i<nu)pull(n,n+1,dx*1.089f,.5f,.86f);
                if(i<nu&&pass>1){
                    float d=sqrtf(dx*dx+dy*dy)*1.111f;
                    pull(n-pitch,n+1,d,j==1?1.f:.76f,.45f);
                    pull(n+1-pitch,n,d,j==1?1.f:.76f,.45f);
                }
                if(dad&&pass>2&&((pass&1)==0)&&abs(2*i-nu)>nu*.36f){
                    V q=outside(net[n],2*i/float(nu)-1,j/float(nv));
                    net[n]=mix(net[n],q,.675f);
                }
            }
        }
        for(int i=0;i<nodes;i++)gather[i]=net[i]-gather[i];
    }
    V P(float u,float v)const{
        u=sat(u);v=sat(v);
        V q=dressed(u,v);
        if(carry<=0||(!dad&&v<=0))return q;
        float x=u*nu,y=v*nv;
        int i=min(nu-1,int(x)),j=min(nv-1,int(y)),n=j*pitch+i;
        V tissue=mix(mix(gather[n],gather[n+1],x-i),mix(gather[n+pitch],gather[n+pitch+1],x-i),y-j);
        float retain=1.f;
        if(dad&&v<.04f){
            float w=abs(2*u-1),g=hand[u>.5f].station;
            retain=max(ease(0,.038f,v),ease(g,g+.026f,w));
        }
        V p=q+tissue*(carry*retain);
        return mix(p,outside(p,2*u-1,v),ease(0,.15f,v));
    }
    M colour(float u)const{
        float selvage=min(u,1-u)*length;
        if((selvage>.0195f&&selvage<.0245f)||(selvage>.03275f&&selvage<.03525f))return cream;
        int pattern=dad?13:15;
        return min(pattern-1,int(sat(u)*pattern))&1?cream:dye;
    }
    void drawSheet()const{
        const bool close=c.shot==stage::TUCK;
        milo::Bench b{close?4:3};
        int nx=(dad?13:15)*(close?13:8),ny=close?58:38;
        std::vector<float> stations;stations.reserve(nx+16);
        for(int i=0;i<=nx;i++)stations.push_back(float(i)/nx);
        for(float d:{.0195f,.0245f,.03275f,.03525f}){
            stations.push_back(d/length);stations.push_back(1-d/length);
        }
        stations.push_back(.5f*(1-hand[0].station));stations.push_back(.5f*(1+hand[1].station));
        std::sort(stations.begin(),stations.end());
        nx=int(stations.size()-1);
        b.grid(nx,ny,[&](float u,float v){
                return P(stations[min(nx,int(.5f+nx*u))],v);
            },[&](float u,float v,int i,int j){
                float here=.5f*(stations[i]+stations[i+1]);
                float ruffle=.973f+.036f*milo::randomCut(i,j,241)+.017f*milo::randomCut(j,5,73);
                float fall=1.f-.052f*ease(.91f,1.f,v);
                return colour(here)*(ruffle*fall);
            },.119f,false);
        for(int end=0;end<=1;++end){
            V previous=P(end,0);
            for(int j=1;j<=ny;j++){
                V q=P(end,float(j)/ny);
                stage::rod(previous,q,.00227f,dye*.927f,close?8:5,false);previous=q;
            }
            for(int n=0;n<3;n++){
                float u=(.0052f+n*.0034f)/length;
                float col=n==1?.78f:1.103f;
                b.seam([&](float v){return P(end?1-u:u,v);},57,.00087f,dye*col);
            }
            previous=P(0,end);
            for(int i=1;i<=nx;i++){
                V q=P(stations[i],end);
                auto m=colour(.5f*(stations[i-1]+stations[i]));
                stage::rod(previous,q,end?.00217f:.00277f,m*.971f,close?7:5,false);previous=q;
            }
        }
        // Loops at the selvedges catch the sun. They are planted by
        // material coordinate and travel with the surface into the fold.
        milo::Chisel pick(1936+h.girl);
        for(int n=0;n<(close?636:239);n++){
            float u=pick(.0005f,.9985f),v=n&1?0:1;
            V a=P(u,v),b=P(u+.00132f,v);
            V d=unit(a-P(u,v==0?.009f:.991f));
            V tip=mix(a,b,.56f)+d*pick(.0017f,.0039f);
            M yarn=colour(u)*pick(.89f,1.11f);
            stage::line(a,tip,.00057f,yarn);stage::line(tip,b,.00045f,yarn);
        }
        for(int n=0;n<(close?810:167);n++){
            float u=pick(.001f,.998f),v=pick(.001f,.995f);
            if(n%3==0)v*=.116f;
            V a=P(u,v),b=P(u+.00112f,v),d=P(u,v+.0031f)-a;
            V out=unit(cross(b-a,d));
            if(dot(out,c.eye-a)<0)out=-out;
            V loop=mix(a,b,.39f)+out*pick(.00071f,.0026f)+d*.36f;
            M yarn=colour(u)*pick(.88f,1.103f);
            stage::line(a,loop,.00047f,yarn);stage::line(loop,b,.00042f,yarn);
        }
    }
};
} // namespace sisters
