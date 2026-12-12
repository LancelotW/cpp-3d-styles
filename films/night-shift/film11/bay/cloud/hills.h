#pragma once
#include "air.h"

namespace vesuvio {
// The coast before the collapse. All relief is built in metres. The
// converging ridges are eroded in a warped polar field, so on a long
// slope a little gully near the rim becomes a whole valley below.
struct Relief {
    static constexpr int width=1760,height=1280;
    static constexpr float step=7.5f,west=-6020.f,south=-815.f;
    Mask ground;
    Pic vegetation;
    static float edge(float x){
        float q=abs(x),d=max(0.f,q-495.f);
        return mix(0.f,90.f+174.f*sinf(x*.0019f)+82.f*sinf(x*.0043f)+80.f*(fb(.003f*x,10,81)-.5f),ss(0,570,d))+.039f*d;
    }
    static float scallop(float a,float b,int k){
        return 1.f-abs(2.f*noise(a,b,k)-1.f);
    }
    static float contour(float x,float z,float& wear,float& woods,float& rough){
        float north=z-edge(x);
        if(north<0){wear=woods=rough=0;return max(-35.f,.094f*north);}
        float X=(x-980.f),Z=(z-6550.f);
        float r=sqrtf(X*X+.93f*Z*Z);
        float inv=1.f/(170.f+r);
        float a=X*inv,b=Z*inv;
        float w1=fb(x*.000882f,z*.000882f,481)-.5f;
        float w2=fb(x*.00162f,z*.00162f,1039)-.5f;
        float low=fb(x*.000542f,z*.000542f,44)-.5f;
        float u=(a+.152f*w1-.062f*w2)*7.6f+2.14f;
        float v=(b+.21f*low+.115f*w2)*7.6f+9.8f;
        float spur=scallop(u,v,151);
        float furrow=scallop(u*2.97f+w1*.83f,v*2.97f+w2,290);
        float crack=scallop(u*7.38f+w2,v*7.38f,210);
        float thread=fb(x*.019f,z*.019f,221)-.5f;
        float forest=fb(x*.00421f,z*.00421f,78)-.5f;
        float mantle=ss(0,1260,r)*ss(6450,2430,r);
        float shoulder=clippedPower(1.f-r/7650.f);
        float h=1533.f*shoulder;
        float left=gaussian((X+2130.f)/1780.f)*gaussian((Z-164.f)/2060.f);
        float spurL=gaussian((X+1020.f)/1020.f)*gaussian((Z+310.f)/2220.f);
        float east=gaussian((X-2120.f)/2220.f)*gaussian((Z-360.f)/1830.f);
        h+=213.f*left+91.f*spurL+136.f*east;
        h+=ss(0.f,460.f,r)*(1.f-.84f*ss(3100.f,6680.f,r))*(124.f*low+110.f*w1+49.f*w2);
        h+=mantle*(98.f*(spur-.69f)+53.f*(furrow-.69f)+20.f*(crack-.71f));
        h+=ss(16.f,410.f,r)*(31.f*forest+10.f*thread)*(.43f+.76f*mantle);
        h+=ss(0.f,390.f,r)*ss(1190.f,495.f,r)*(.74f*54.f*spur+12.f*crack+29.f*w2);
        h-=69.f*gaussian(r/112.f);
        h+=225.f*gaussian((X-4327.f)/1010.f)*gaussian((Z+1934.f)/1713.f);
        h+=313.f*gaussian((X+4778.f)/1614.f)*gaussian((Z+600.f)/2530.f);
        h+=ss(3900.f,6300.f,r)*(18.f+164.f*sq(low+.27f)+40.f*w2);
        float beach=8.4f+.098f*(north-12.f)+15.f*w2+7.f*forest;
        float seam=ss(416.f,1460.f,north);
        h=mix(beach,h,seam);
        // Short cliffs at the littoral soften inland into patterned,
        // sloping fields. Trees change both the surface and the skyline.
        h*=ss(-6.f,125.f,north);
        float leaf=ss(-.171f,.164f,forest+.67f*w2+.32f*thread);
        woods=leaf*ss(1380.f,834.f,h-71.f*thread);
        float crown=noise(x*.114f,z*.114f,536);
        h+=woods*(2.2f+6.1f*crown+3.9f*thread);
        wear=spur*.49f+furrow*.28f+.16f*crack+.20f*low+.16f*forest;
        rough=.55f*thread+.28f*w2+.26f*forest+.22f*(crown-.5f);
        return h*max(ss(348.f,458.f,z),ss(372.f,492.f,abs(x)));
    }
    static inline float clippedPower(float x){x=max(0.f,x);return x*(.162f+.838f*x);}
    Relief():ground(width,height),vegetation(width,height){
        for(int j=0;j<height;j++)for(int i=0;i<width;i++){
            float x=west+i*step,z=south+j*step;
            float wear,woods,rough;
            float y=contour(x,z,wear,woods,rough);
            ground(i,j)=y;vegetation(i,j)={wear,woods,rough};
        }
    }
    inline float at(float x,float z)const{return ground.sample((x-west)/step,(z-south)/step);}
    static inline V fields(float x,float z,float y,V detail,V n,float grain){
        float leaf=detail.y;
        float mul=clip(1.f+1.62f*detail.z+.28f*grain,.41f,1.54f);
        V bare=mix(V(.162f,.135f,.111f),V(.274f,.204f,.149f),sat(detail.x+grain*.19f));
        V oak=mix(V(.088f,.111f,.063f),V(.046f,.078f,.041f),leaf);
        V body=mix(oak,bare,sat(ss(703.f,1365.f,y-grain*92.f-244.f*(leaf-.5f))+.54f*ss(.91f,.61f,n.y)));
        if(y<672.f&&n.y>.79f){
            float u=x*.0109f+z*.00527f+1.3f*detail.x;
            float v=z*.0169f-x*.00784f+.4f*detail.x;
            float plot=h(floorf(u),floorf(v),8173);
            V grass=mix(V(.13f,.130f,.057f),V(.264f,.195f,.091f),plot);
            float row=.83f+.17f*ss(.09f,.39f,tooth(v*7.91f));
            float crop=ss(582.f,89.f,y)*ss(.84f,.24f,leaf)*ss(.08f,.44f,plot)*(.73f+.27f*ss(.01f,.08f,min(tooth(u),tooth(v))));
            body=mix(body,grass*row,crop);
        }
        return body*mul;
    }
    inline V shade(const Day& day,float x,float z,float y,float distance,V dir)const{
        float u=(x-west)/step,v=(z-south)/step;
        V detail=vegetation.sample(u,v);
        V n=un(V(ground.sample(u-1,v)-ground.sample(u+1,v),2.f*step,ground.sample(u,v-1)-ground.sample(u,v+1)));
        float grain=noise(.317f*x,.317f*z,52)-.5f;
        float sun=dot(n,day.sun);
        float occlusion=0.f,ambient=0.f;
        for(float k:{21.f,65.f,173.f,472.f,1050.f}){
            float y1=at(x+day.sun.x*k,z+day.sun.z*k);
            float rise=(y1-y)/k;
            occlusion=max(occlusion,rise-day.sun.y+.095f);
            ambient+=max(0.f,rise);
        }
        float penumbra=ss(.16f,.015f,occlusion);
        V earth=fields(x,z,y,detail,n,grain);
        float ao=clip(1.02f-.079f*ambient,.53f,1.f);
        V light=day.direct*(penumbra*max(0.f,sun+.077f*grain))+
            day.ambient*(ao*(.451f+.515f*n.y+.206f*(detail.x-.53f)));
        V slope=earth*light;
        float atmospheric=day.airCoeff*distance*(1.02f-.48f*sat(y/1710.f));
        if(day.shot==COAST){
            float glint=ss(.012f,.31f,sun+.19f*grain)*penumbra;
            float ridge=ss(.39f,.841f,detail.x+.284f*detail.z);
            float vine=ss(1150.f,390.f,y);
            float lace=fb(.0127f*x,.0163f*z,839);
            float edge=ss(.31f,.693f,lace+.872f*detail.z);
            V straw=V(.261f,.155f,.062f)*(.45f+.55f*ridge);
            V green=V(.122f,.138f,.061f)*(.36f+.64f*edge);
            V reflected=mix(straw,green,vine);
            slope+=reflected*(.89f-.324f*vine)*(.239f+.384f*ridge+.426f*glint)*(.46f+.46f*glint+.22f*edge);
            slope*=V(1.f,.997f,.96f)*(.934f+.14f*edge);
            atmospheric*=.86f;
        }
        float trans=expf(-atmospheric);
        float forward=sat(dot(dir,day.sun));
        V air=day.aerial*(.93f-.21f*sat(y/1410.f))+day.direct*(.183f*q8(forward));
        return mix(air,slope,trans);
    }
};
inline const Relief& slopes(){static Relief r;return r;}

struct Shore {
    // Cylindrical elevation in slope units. Each spoke walks away from
    // the eye, retaining the first occluder of each vertical footprint.
    float angle=0,half=1,scale=1,low=-.061f,eyeLevel=0;
    int nx=0,ny=0;
    Pic light;
    Mask distance;
    vector<float>height;
    static float rangeHeight(float x,float z,int k){
        return .036f*(.17f+fb(13.f*x,13.f*z,k)+.31f*fb(53.f*x,53.f*z,k+4)+.166f*fb(172.f*x,172.f*z,k+37));
    }
    static float islands(float a,float x,float z,int k){
        float q=0;
        if(k==0){
            q=.94f*gaussian((a-2.216f)/.398f)+.96f*gaussian((a-1.648f)/.390f)+.43f*gaussian((a-2.89f)/.083f);
            return q*(rangeHeight(x,z,53)+.011f+.023f*gaussian((a-1.73f)/.257f))*(1.f-.30f*gaussian((a-1.97f)/.14f));
        }
        q=.84f*gaussian((a-2.13f)/.195f)+1.05f*gaussian((a-1.565f)/.391f)+.59f*gaussian((a-2.967f)/.107f);
        return q*(rangeHeight(x,z,480)*.852f+.013f);
    }
    explicit Shore(const Day& day){
        const Camera& c=day.cam;
        V eye=c.p;eyeLevel=eye.y;
        angle=atan2f(c.f.x,c.f.z);
        half=.061f;
        for(float a:{0.f,float(c.w)})for(float b:{0.f,float(c.h)}){
            V d=c.ray(a,b);
            float az=atan2f(d.x*c.f.z-d.z*c.f.x,d.z*c.f.z+d.x*c.f.x);
            half=max(half,abs(az)+.124f);
        }
        half=max(half,.794f);
        scale=clip(c.F*1.25f,675.f,2470.f);
        nx=2+int(2*half*scale);ny=int((.321f-low)*scale)+3;
        half=.5f*(nx-1)/scale;
        light=Pic(nx,ny);distance=Mask(nx,ny);height.resize(nx);
        const Relief* land=day.shot==TERRACE?nullptr:&slopes();
        for(int i=0;i<nx;i++){
            float a=angle-half+i/scale;
            float x=sinf(a),z=cosf(a);
            float skyline=-.061f,prior=-1e3f;
            int row=0;
            if(land&&(z>0.f||abs(x)>.90f)){
                float near=std::min(z>0.f?(342.f-eye.z)/z:1e6f,((x<0.f?-361.f:361.f)-eye.x)/(x<0.f?min(x,-.0001f):max(x,.0001f)));
                float far=std::min(z>.001f?(8350.f-eye.z)/z:1e5f,((x<0.f?-5900.f:6900.f)-eye.x)/(x<0.f?min(x,-.0001f):max(x,.0001f)));
                float previous=near;
                for(float d=max(120.f,near);d<far;d+=3.1f+d*.00079f){
                    float px=eye.x+x*d,pz=eye.z+z*d;
                    if(pz<-790.f)break;
                    float h=land->at(px,pz);
                    float tangent=(h-eye.y)/d;
                    if(tangent>skyline&&h>.002f){
                        float edge=(tangent-low)*scale;
                        int end=min(ny-1,int(ceilf(edge)));
                        if(prior<-100.f)prior=tangent;
                        for(;row<=end;row++){
                            float y=row/scale+low;
                            float u=sat((y-prior)/max(1e-7f,tangent-prior));
                            float r=mix(previous,d,u);
                            float py=max(.01f,eye.y+y*r);
                            V dir=un(V(x,y,z));
                            float dist=r*sqrtf(1.f+y*y);
                            light(i,row)=land->shade(day,eye.x+x*r,eye.z+z*r,py,dist,dir);distance(i,row)=dist;
                        }
                        skyline=tangent;
                    }
                    previous=d;prior=tangent;
                }
            }
            // A pair of longer headlands beyond the opening of the gulf.
            for(int k=1;k>=0;k--){
                float silhouette=islands(a,x,z,k);
                if(silhouette<.00022f)continue;
                int end=min(ny-1,int(ceilf((silhouette-low)*scale)));
                if(silhouette>skyline){
                    for(;row<=end;row++){
                        float y=row/scale+low;
                        float mist=ss(.0f,silhouette,y);
                        V mistLight=day.aerial*(.795f+.146f*(1.f-mist)+.09f*fb(x*42.f+11.f*y,z*42.f,579));
                        if(day.shot==RUN){
                            float slot=gaussian((a-1.86f)*1.69f)*(.6f+.4f*ss(56.9f,58.4f,day.time));
                            mistLight+=V(.212f,.099f,.035f)*(slot*ss(64.67f,59.84f,day.time)*(.57f+.43f*mist));
                        }
                        float under=sat(dot(V(x,y,z),day.sun));
                        mistLight+=day.direct*(.147f*q8(under));
                        float relief=fb(x*82.f+9.f*y,z*82.f+46.f*y,216)-.48f;
                        light(i,row)=mistLight*((k==1?.846f:1.025f)+relief*.114f*mist);
                        if(silhouette<.0049f)light(i,row)=mix(day.horizon*.893f,light(i,row),ss(0,.0049f,silhouette));distance(i,row)=(k==1?14390.f:23800.f);
                    }
                    skyline=silhouette;
                }
            }
            height[i]=max(-2.f,(skyline-low)*scale);
        }
    }
    inline float local(V d)const{
        float a=atan2f(d.x,d.z)-angle;
        if(a>PI)a-=TAU;
        if(a<-PI)a+=TAU;
        return (a+half)*scale;
    }
    inline V trace(V d,V sky,float* depth=nullptr)const{
        if(d.y>.315f)return sky;
        float u=local(d);
        if(u<.001f||u>nx-1.001f)return sky;
        float v=(d.y/sqrtf(max(.02f,1.f-d.y*d.y))-low)*scale;
        if(v<0.f||v>ny-1.001f)return sky;
        int a=u;
        float b=u-a;
        float va=height[a],vb=height[a+1];
        float A=sat(.5f+va-v)*(1-b),B=sat(.5f+vb-v)*b;
        if(A+B<.001f)return sky;
        int r=int(v);float q=v-r;
        int k=r*nx+a;
        V ca=mix(light[k],light[k+nx],q),cb=mix(light[k+1],light[k+nx+1],q);
        if(d.y<.0001f){
            A*=sat(.51f+scale*(d.y+eyeLevel/max(1.f,distance[k])));
            B*=sat(.51f+scale*(d.y+eyeLevel/max(1.f,distance[k+1])));
        }
        if(depth&&A+B>.5f)*depth=(A*distance[k]+B*distance[k+1])/(A+B);
        return ca*A+cb*B+sky*(1.f-A-B);
    }
};
}
