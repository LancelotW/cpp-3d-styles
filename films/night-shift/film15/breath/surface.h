#pragma once
#include "orbit.h"
namespace vigil {

// Project the refraction of a changing sea onto a plane in front of the
// animal. Points on the eyelid, the globe and the small matter in the water
// all look up flux on this plane by going back towards the same sun.
struct Caustics {
    struct Wave{float dx,dy,k,phase,power;};
    Grid<float> flux,soft;
    static constexpr int W=492,H=434;
    float sx,sy,t;
    V sun;
    Caustics(const Exposure&e):flux(W,H),soft(W,H),sx(e.sun.x/e.sun.z),sy(e.sun.y/e.sun.z),t(e.t),sun(e.sun){
        vector<Wave> sea;
        auto wave=[&](float lambda,float angle,float strength,float phi,float speed){
            float k=tau/lambda;
            sea.push_back({cosf(angle),sinf(angle),k,phi-speed*t*sqrtf(k*9810.f)*.223f,strength/k});
        };
        wave(589.f, .33f,.379f, .239f, .88f);
        wave(470.f,2.14f,.451f,1.921f,1.015f);
        wave(296.f,1.12f,.517f,-.336f,.91f);
        wave(263.f,2.92f,.569f,-2.21f,1.144f);
        wave(168.f,1.94f,.433f,-.974f,.923f);
        wave(136.f,-.74f,.38f,1.411f,-.87f);
        wave(111.f, .33f,.389f,-.439f,1.12f);
        wave(96.f,1.33f,.323f, .899f, .913f);
        wave(74.4f,2.49f,.32f,2.107f,1.041f);
        wave(58.2f,.33f,.278f,1.492f,.917f);
        wave(42.6f,1.71f,.275f,.824f,.931f);
        wave(34.1f,2.64f,.221f,2.274f,1.023f);
        wave(22.2f,1.89f,.126f,.741f,1.021f);
        // Successive rays differ by a fixed phase increment. Accumulate
        // the ray sheet by scanline, in its original order through folds.
        constexpr int pad=93,nx=W+pad*2,ny=H+pad*2;
        vector<float> dx(nx),dy(nx);
        for(int j=0;j<ny;j++){
            float y=j-H*.5f-pad;
            std::fill(dx.begin(),dx.end(),0);std::fill(dy.begin(),dy.end(),0);
            for(auto wave:sea){
                float shift=-wave.dx*(nx*.5f)+wave.dy*y;
                float cyc=wave.k*1.45f*shift+wave.phase;
                float delta=wave.k*1.45f*wave.dx;
                float a=sinf(cyc),b=cosf(cyc);
                float c=cosf(delta),s=sinf(delta);
                float vx=wave.power*wave.dx/1.45f,vy=wave.power*wave.dy/1.45f;
                for(int i=0;i<nx;i++){
                    dx[i]+=vx*a;dy[i]+=vy*a;
                    float r=a*c+b*s;b=b*c-a*s;a=r;
                }
            }
            for(int i=0;i<nx;i++){
                float x0=i-pad+dx[i],y0=j-pad+dy[i];
                if(x0<0||y0<0||x0>=W-1||y0>=H-1)continue;
                int x1=int(x0),y1=int(y0);
                float a=x0-x1,b=y0-y1;
                auto* p=flux.a.data()+y1*W+x1;
                p[0]+=(1-a)*(1-b);p[1]+=a*(1-b);p[W]+=(1-a)*b;p[W+1]+=a*b;
            }
        }
        auto blur=[](const Grid<float>&src,int d){
            Grid<float> q(W,H),out(W,H);
            float f=1.f/(2*d+1);
            for(int j=0;j<H;j++){
                float sum=0;
                for(int i=-d;i<=d;i++)sum+=src.edge(i,j);
                for(int i=0;i<W;i++){q(i,j)=sum*f;sum+=src.edge(i+d+1,j)-src.edge(i-d,j);}
            }
            for(int i=0;i<W;i++){
                float sum=0;
                for(int j=-d;j<=d;j++)sum+=q.edge(i,j);
                for(int j=0;j<H;j++){out(i,j)=sum*f;sum+=q.edge(i,j+d+1)-q.edge(i,j-d);}
            }
            return out;
        };
        flux=blur(blur(flux,2),3);
        soft=blur(blur(flux,8),9);
    }
    inline float light(V p)const{
        float x=(p.x-(p.z-33)*sx),y=(p.y-(p.z-33)*sy);
        float a=x/1.45f+W*.5f,b=y/1.45f+H*.5f;
        float fine=flux.get(a,b),smooth=soft.get(a,b);
        float energy=.494f*fine+.506f*smooth;
        float streak=x+.228f*y+14.f*sinf(y*.021f+.51f*t)+4.44f*sinf(y*.052f-.86f*t);
        float large=bell((streak-62.f+18.1f*t+13*sinf(.77f*t))/49.f);
        float swash=bell((streak+132.f-31.f*t)/34.f);
        float clouds=.42f+.56f*large+.43f*swash;
        float fade=1.f-.75f*step(7.692f,9.863f,t);
        float incident=fade*(.064f+.65f*clouds*energy*sqrtf(.067f+energy));
        // A finite solar disc spreads the sharpest folds of the ray sheet.
        if(incident>4.36f)incident=4.36f+9.7f*(1-expf((4.36f-incident)/9.7f));
        return incident;
    }
    // Reflected rays hit an angular image of the rippled upper boundary.
    // Out-of-window directions turn back into blue water. The small
    // highlights are transmitted fragments of sun, broken by capillary waves.
    inline V window(V r,float roughness)const{
        float y=r.y;
        if(y<.094f)return V(.006f,.032f,.051f);
        // An angular coordinate expands towards the window boundary.
        // Break the sky through the slopes of long waves and short ripples.
        float h=1.f/max(.366f,y);
        float x=(r.x+.146f*r.z)*h,z=(r.z-.146f*r.x)*h;
        float tide=fb(2.48f*x+.32f*t,3.3f*z-.461f*t+11.7f);
        float swell=fb(3.21f*x+1.4f*z-.521f*t,5.71f*z+.421f*t+.84f*tide+71.3f);
        float ripple=n(7.04f*x+.65f*t+1.32f*swell,17.27f*z+.845f*t+1.18f*tide);
        float chop=n(21.47f*x-.95f*t+.614f*ripple,36.17f*z+1.37f*t+.391f*swell);
        float crease=.46f*tide+.302f*swell+.178f*ripple+.127f*chop;
        float sx=.149f*swell+.067f*ripple+.026f*chop;
        float sz=.201f*tide-.148f*swell+.076f*ripple-.053f*chop;
        float up=y+r.x*sx+r.z*sz;
        float sky=step(.646f-roughness,.703f+roughness,up);
        V blue=lerp(V(.008f,.032f,.049f),V(.064f,.21f,.283f),step(.25f,.684f,y));
        V high=lerp(V(.174f,.483f,.672f),V(.922f,1.36f,1.511f),step(-.43f,.34f,crease));
        float streak=.38f*swell-.236f*tide+.36f*ripple+.264f*chop;
        float part=step(-.21f,.207f,streak);
        V q=norm(r+V(.616f*sx,-.282f*(up-y),.614f*sz));
        float alignment=min(0.f,dot(q,sun)-1.f);
        float halo=expf(alignment*17.8f);
        float rim=expf(alignment*118.f);
        float point=expf(alignment*532.f);
        float wash=(.36f+.78f*part)*halo;
        float flashes=rim*(.62f+2.3f*part)+point*(3.83f+5.24f*part);
        return lerp(blue,high,sky)+V(1.035f,1.204f,1.223f)*((wash+flashes)*(.119f+.881f*sky));
    }
};

struct Shade {
    // R is visibility towards the sun. G is diffuse openness. B measures
    // light reaching the top of the pocket, for the reflection in the globe.
    Grid<V> field;
    static constexpr int scale=3;
    Shade(const Casting& body):field((body.w+scale-1)/scale,(body.h+scale-1)/scale){
        auto& cam=body.e.cam;auto& src=body.image;
        int w=field.w,h=field.h;Grid<float> depths(w,h);
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            depths(i,j)=src.edge(i*scale+1,j*scale+1).z;
        }
        V l=body.e.sun;
        float lz=dot(cam.forward,l),lx=dot(cam.right,l),ly=-dot(cam.up,l),f=cam.f/scale;
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            float d=depths(i,j);
            float cx=lx-(i+.5f-.5f*w)*lz/f,cy=ly-(j+.5f-.5f*h)*lz/f;
            float slope=-3.f,ceiling=-3.f;
            for(float t:{.532f,1.16f,1.97f,3.02f,4.51f,6.35f,8.57f,11.94f,15.74f,20.51f,26.7f,36.1f,49.7f,66.9f}){
                float k=f*t/max(2.f,d+lz*t);
                float delta=d+lz*t-depths.get(i+cx*k,j+cy*k);
                slope=max(slope,(delta-.21f)/t);
                if(t>2.3f)ceiling=max(ceiling,(d-depths.get(i+.13f*k,j-.88f*k)-.33f)/t);
            }
            float occ=0;
            for(float dist:{1.72f,5.06f,13.27f,31.f}){
                float k=f*dist/d;
                float dx=2*d-depths.get(i+k,j)-depths.get(i-k,j);
                float dy=2*d-depths.get(i,j+k)-depths.get(i,j-k);
                float xa=cap((dx-.09f)/(1.36f*dist)),ya=cap((dy-.09f)/(1.36f*dist));
                occ+=xa+ya;
            }
            float vis=step(.134f,-.132f,slope);
            field(i,j)={vis,expf(-.451f*occ),step(1.31f,.007f,ceiling)};
        }
    }
    V at(int i,int j)const{return field.get((i-1.f)/scale,(j-1.f)/scale);}
};
} // namespace vigil
