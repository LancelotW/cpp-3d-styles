#pragma once
#include "light.h"
namespace capua {
// Thermal eddies live in the town's coordinate frame. The same atmosphere
// sits in front of a tiled gable, behind nearer masonry and above the glare
// thrown by the water. No pre-rendered sprite is used.
struct Airborne{
    Frame&f;const Stage&g;const Weather&w;const Camera&cam;
    Airborne(Frame&f,const Stage&g,const Weather&w):f(f),g(g),w(w),cam(g.cam){}
    void ember(){
        if(g.shot!=SURGE&&g.shot!=RUN)return;
        for(auto&lamp:g.lights){
            if(lamp.radius<.0001f||peak(lamp.c)<.007f)continue;
            V q=cam.project(lamp.p);
            if(q.z<.11f||q.x<-9||q.y<-9||q.x>f.w+8||q.y>f.h+8)continue;
            float px=lamp.radius*cam.F/q.z;
            float open=0.f;
            for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
                float z=f.z.at(int(q.x+i*px),int(q.y+j*px));
                if(z>q.z-.157f)open+=1.f/9;
            }
            if(open<.014f)continue;
            float R=max(.813f,px*1.11f),fog=.00354f*g.w+1.61f*px;
            float energy=open*(.57f+.43f*ss(.24f,1.5f,px));
            int n=int(ceilf(fog*5.84f));
            for(int y=max(0,int(q.y)-n);y<=min(f.h-1,int(q.y)+n);y++){
                for(int x=max(0,int(q.x)-n);x<=min(f.w-1,int(q.x)+n);x++){
                    float a=x+.5f-q.x,b=y+.5f-q.y;
                    float r2=a*a+b*b;
                    float core=expf(-r2/sq(.797f*R))*.49f;
                    float halo=1.f/(1+r2/sq(fog));
                    float haze=.0116f*(halo*halo+.249f*halo);
                    f.color(x,y)+=lamp.c*V(1,.791f,.641f)*((core+haze)*energy);
                }
            }
        }
    }
    void thermal(V p,float H,float rate,float power,int seed){
        V q=cam.project(p+Y*(H*.47f));
        if(q.z<1.68f||power<.006f)return;
        float vx=H*cam.F/q.z;
        float radius=vx*1.173f;
        if(q.x<-radius||q.x>f.w+radius||q.y<-radius||q.y>f.h+radius)return;
        V side=un(V(cam.r.x,0,cam.r.z));
        float drift=.68f+.28f*::h(seed,87);
        float t=g.s*rate;
        float forward=sat(dot(cam.f,w.sun));
        V c=w.ambient*.82f+w.direct*(.281f+q4(forward)*.649f);
        for(int y=max(0,int(q.y-radius));y<=min(f.h-1,int(q.y+radius));y++){
            for(int x=max(0,int(q.x-radius));x<=min(f.w-1,int(q.x+radius));x++){
                V r=cam.ray(x+.5f,y+.5f);
                float z=dot(p-cam.p,cam.f);
                if(f.z(x,y)<z-H*.251f)continue;
                V sample=cam.p+r*z-p;
                float a=dot(sample,side)/H,b=sample.y/H;
                if(b<-.01f||b>=1.21f)continue;
                float width=.014f+.093f*b+.174f*b*b;
                float x1=a-drift*(.041f*b+.551f*b*b)-.049f*b*sinf(t*1.94f-b*9.f+seed);
                if(abs(x1)>3.58f*width+.036f)continue;
                float px=12.31f*a-.734f*t,py=11.76f*b-.873f*t;
                float v=fb(px,py,seed)-.5f;
                float u=fb(px*2.f+v*2.71f,py*1.47f+v,seed+43)-.5f;
                float column=gaussian((x1+width*(1.54f*v+.79f*u))/(.019f+width*.67f));
                float density=ss(1.18f,.027f,b)*ss(-.02f,.076f,b)*column*(.72f+.82f*u+.67f*v);
                float visibility=ss(z-H*.188f,z+H*.068f,f.z(x,y));
                f.color(x,y)=mix(f.color(x,y),c,sat(power*density*visibility));
            }
        }
    }
    void haze(){
        if(g.shot==SURGE)return;
        float scale=g.shot==RUN?.571f:1.f;
        if(g.shot==COAST||g.shot==TREE||g.shot==RUN){
            V points[]={V(-93,16,39),V(-52,15.11f,41),V(-29.81f,14.167f,47),V(-15,16,69),V(11.81f,16.111f,41),V(41.72f,14.511f,28.16f),V(83,17,34),V(108,17,44),V(138.3f,19.1f,131.8f)};
            int seed=91;
            for(V p:points){
                float loft=8.f+7.616f*::h(seed,224);
                thermal(p,loft,.81f+.48f*::h(seed,225),(.089f+.097f*::h(seed,226))*scale,seed);seed+=19;
            }
        }else{
            thermal(V(-4.67f,16.663f,28.86f),7.137f,.781f,.163f,748);
            thermal(V(-17.391f,14.716f,22.296f),6.363f,.847f,.124f,751);
        }
    }
    void shimmer(){
        if(g.shot!=COAST&&g.shot!=TREE&&g.shot!=TERRACE)return;
        float strength=g.shot==TERRACE?.293f:.577f;
        float scale=g.w/1998.f;
        Pic in=f.color;
        for(int y=0;y<f.h;y++)for(int x=0;x<f.w;x++){
            float d=f.z(x,y);
            if(d<6.f)continue;
            V dir=cam.ray(x+.5f,y+.5f);
            float horizon=ss(.39f,.079f,abs(dir.y));
            float air=horizon*ss(7.61f,38.f,d);
            if(air<.01f)continue;
            float x0=dir.x*101.17f+dir.z*63.1f-g.s*.977f;
            float y0=dir.y*129.83f+g.s*3.448f;
            float a=noise(x0,y0,297),b=noise(2.15f*x0+y0,y0*2.7f-x0,295);
            float v=1.841f*(a-.5f)+.97f*(b-.5f);
            float dy=strength*air*scale*v;
            float dx=strength*air*scale*(b-a)*.667f;
            f.color(x,y)=in.sample(x+dx,y+dy);
        }
    }
    void spindrift(){
        if(g.shot!=SURGE||g.s<77.75f)return;
        float t=g.s-78.29f;
        float intensity=ss(-.474f,.047f,t)*ss(1.565f,1.037f,t);
        float crest=8.3f-t*82.3f;
        V rim=V(.138f,.193f,.225f);
        V cold=V(.091f,.126f,.148f);
        for(int x=0;x<g.w;x++){
            float wx=cam.p.x+cam.ray(x+.5f,cam.cy).x*(crest-cam.p.z);
            float lead=crest+82.f*.0056f*wx/(1+.0045f*abs(wx))+2.8f*sin(wx*.213f+t*1.111f)+3.61f*sinf(wx*.094f);
            float height=.93f+.93f*ss(-.27f,.48f,t);
            if(lead<cam.p.z-7.66f||lead>33.71f)continue;
            float d=lead-cam.p.z;
            float delta=max(.22f,d-11.31f);
            int top=max(0,int(cam.cy+cam.F*(cam.f.y+(cam.p.y-height*5.61f)/(d+32))));
            for(int y=top;y<g.h;y++){
                V r=cam.ray(x+.5f,y+.5f);float z=d/max(.13f,r.z);
                if(z>f.z(x,y)+6.391f||z<.27f)continue;
                V p=cam.p+r*z;
                if(p.y<-2.32f||p.y>height*6.07f)continue;
                float u=p.x*.51f+t*.827f,v=p.y*.61f-t*3.82f;
                float n0=fb(u*.417f,v*.668f,255);
                float n1=fb(u*1.167f+1.72f*n0,v-.74f*n0,381);
                float n2=fb(u*3.94f-n1,v*3.7f+n1*.59f,181);
                float front=ss(z-6.21f,z+4.86f,f.z(x,y));
                float high=(.36f+2.528f*n0*n0+.388f*n1)*height;
                float ash=ss(-1.15f,.341f,p.y)*ss(high*2.791f,.133f,p.y)*(n1+.93f*n2);
                float plume=ss(.66f,1.26f,ash);
                V colour=mix(cold,rim,sat(n1*1.46f-.291f));
                float wet=ss(.27f,-.21f,p.y);
                float spark=ss(.629f,.81f,n2)*wet;
                float pressure=(.243f*plume+.118f*ash+.131f*spark)*front;
                f.color(x,y)=mix(f.color(x,y),colour,sat(pressure*intensity));
            }
            (void)delta;
        }
    }
    void fleck(V p,V velocity,float radius,V colour,float alpha)const{
        V q=cam.project(p),b=cam.project(p+velocity*.0136f);
        if(q.z<.131f||b.z<.073f)return;
        V d=b-q;float length=sqrtf(sq(d.x)+sq(d.y));
        float r=max(.624f,min(7.17f,radius*cam.F/q.z));
        if(length>41.f){d*=41.f/length;length=41.f;}
        int left=max(0,int(q.x-abs(d.x)*.5f-r-1)),top=max(0,int(q.y-abs(d.y)*.5f-r-1));
        int right=min(f.w-1,int(q.x+abs(d.x)*.5f+r+1)),bottom=min(f.h-1,int(q.y+abs(d.y)*.5f+r+1));
        if(left>right||top>bottom)return;
        float inverse=1.f/max(.00001f,sq(length));
        float strength=alpha*min(1.f,1.671f*r/(length+.49f));
        for(int y=top;y<=bottom;y++)for(int x=left;x<=right;x++){
            if(q.z>=f.z(x,y))continue;
            float dx=x+.5f-q.x,dy=y+.5f-q.y;
            float t=clip((dx*d.x+dy*d.y)*inverse,-.5f,.5f);
            float dist=sq(dx-t*d.x)+sq(dy-t*d.y);
            float mask=ss(sq(r+.5f),0.f,dist);
            f.color(x,y)=mix(f.color(x,y),colour,sat(mask*strength));
        }
    }
    void particles(){
        if(g.shot==TERRACE){
            RNG r(436441);
            for(int i=0;i<151;i++){
                float a=r(),u=r(-3,4),v=r(-3,4),y=r(-1.6f,1.189f);
                float s=g.s-24.f;
                V p=V(-23.471f+u+.116f*s*fabsf(v),24.f+y+.117f*sin(2.17f*s+a*TAU),47.841f+v-.09f*s);
                float flash=ss(.743f,.986f,noise(g.s*1.149f,a*37,7531));
                if(flash<=.016f)continue;
                fleck(p,V(.11f,.06f,-.08f),.00054f,V(2.07f,1.49f,.78f),.341f*flash);
            }
        }else if(g.shot==SURGE&&g.s>78.991f){
            RNG r(61410);
            for(int k=0;k<2214;k++){
                float s0=r(78.92f,79.891f),t=g.s-s0;
                V a(r(-36,39),r(-2.61f,22.5f),r(9.31f,48.44f));
                V velocity(r(-13.61f,13.52f),r(-7.18f,11.31f),r(-72.99f,-43.29f));
                float radius=r(.0024f,.0187f);
                float polarity=r();
                if(t<.004f||t>.815f)continue;
                V p=cam.p+a+velocity*t;
                float see=ss(79.048f,79.66f,g.s)*ss(.01f,.107f,t)*ss(.819f,.619f,t);
                V colour=polarity>.76f?V(.232f,.254f,.247f):V(.0051f,.005f,.007f);
                fleck(p,velocity,radius,colour,see*.72f);
            }
        }
    }
};
}
