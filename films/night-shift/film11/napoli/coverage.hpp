#pragma once
#include "optics.hpp"
namespace salone {
// A four-location coverage negative. Rasterise at twice the frequency
// on each axis but run the material and lighting only once for each
// contiguous part of a triangle in a pixel. Nearest-edge fragments
// belong to the moving silhouette, so keep their depth for the iris.
inline void fourStops(const Scene& s,const Lens& lens,const Plate& plate,const Electrics& rig,Negative& f){
    const auto& c=s.cam;
    float inv=1/c.focal;
    const auto& g=plate.opaque;
    // Deeply defocused interiors subtend many pixels on the negative.
    // Evaluate at the centre of a small patch only while every sample
    // belongs to that face. Each edge retains all four contributions.
    // The shutter, focus and depth tests still operate at camera resolution.
    struct Bin { int face=-2, row=-2; V value; };
    std::vector<Bin> two((f.w+1)/2),four((f.w+3)/4);
    const float aperture=.5f*lens.iris*c.focal;

    const int w=f.w,h=f.h,stride=plate.w;
    V dx=c.r*(.25f*inv),dy=c.u*(-.25f*inv);
    V rayDeltas[4]={-dx-dy,dx-dy,-dx+dy,dx+dy};
    for(int y=0,k=0;y<h;y++){
        V left=c.f+c.u*((h*.5f-y-.5f)*inv);
        for(int x=0;x<w;x++,k++){
            int i=2*(x+stride*y);
            const Fragment& a=g[i],&b=g[i+1],&d=g[i+stride],&e=g[i+stride+1];
            V ray=left+c.r*((x+.5f-w*.5f)*inv);
            int id=0,mask=0;V speed,light,edge;
            float behind=0;
            float z=180000.f,nearest=0;
            auto develop=[&](Fragment r,V path){
                if(r.id<0)return sky(s,norm(path));
                const auto& face=s.tris[r.id];
                Hit hit=plate.hit(face,r,path,x,y);hit.pixel*=2;
                return rig.develop(s,plate,hit,face.m);
            };
            if(a.id==b.id&&b.id==d.id&&d.id==e.id){
                nearest=(a.iz+b.iz+d.iz+e.iz)*.25f;
                float focus=lens.inverseFocus((x+.5f-c.w*.5f)*inv);
                float blur=aperture*std::abs(nearest-focus);
                if(a.id>=0){
                    z=1/nearest;
                    const auto& tri=s.tris[a.id];id=tri.object;speed=tri.velocity;
                }
                bool reuse=false;
                if(blur>5.47f){
                    int patch=blur>15.7f?4:2;
                    int h=x/patch,r=y/patch;
                    auto& box=patch==2?two[h]:four[h];
                    if(box.row==r&&box.face==a.id){
                        light=box.value;
                        reuse=true;
                    }else if(x+1<w&&y+1<f.h){
                        int X=h*patch,Y=r*patch;
                        int sx=std::min(2*w-1,2*X+patch-1),sy=std::min(2*f.h-1,2*Y+patch-1);
                        auto& centre=g[sx+sy*stride];
                        if(centre.id==a.id){
                            V sight=ray+dx*(float(2*sx-4*x-1))+dy*(float(2*sy-4*y-1));
                            light=develop(centre,sight);
                            box={a.id,r,light};reuse=true;
                        }
                    }
                }
                if(!reuse){
                    if(a.id<0)light=sky(s,norm(ray));
                    else{
                        Fragment r{nearest,
                            (a.u*a.iz+b.u*b.iz+d.u*d.iz+e.u*e.iz)*(.25f*z),
                            (a.v*a.iz+b.v*b.iz+d.v*d.iz+e.v*e.iz)*(.25f*z),a.id};
                        light=develop(r,ray);
                    }
                }
            }else{
                const Fragment* all[]={&a,&b,&d,&e};
                int used=0,best=-1;
                for(int j=0;j<4;j++){
                    if(used&(1<<j))continue;
                    const auto& r=*all[j];int n=1;
                    V offset=rayDeltas[j];
                    float iz=r.iz,u=r.u*iz,v=r.v*iz;
                    for(int m=j+1;m<4;m++){
                        const auto& t=*all[m];
                        if(t.id!=r.id)continue;
                        used|=1<<m;n++;offset+=rayDeltas[m];
                        iz+=t.iz;u+=t.u*t.iz;v+=t.v*t.iz;
                    }
                    if(r.id<0){light+=sky(s,norm(ray))*n;continue;}
                    float weight=1.f/n;
                    Fragment q{iz*weight,u/iz,v/iz,r.id};
                    V value=develop(q,ray+offset*weight);
                    light+=value*n;
                    int object=s.tris[r.id].object;
                    if(object>=51&&object<=54){edge+=value*n;mask+=n;}
                    else behind=std::max(behind,q.iz);
                    // A narrow strap can cover a single sampling location.
                    // Keep its depth in front of a distant defocused wall.
                    bool inFront=q.iz>1.088f*nearest;
                    bool samePlane=q.iz*1.088f>=nearest;
                    if(inFront||(samePlane&&(n>best||(n==best&&q.iz>nearest)))){
                        best=n;nearest=q.iz;z=1/nearest;
                        const auto& tri=s.tris[q.id];id=tri.object;speed=tri.velocity;
                    }
                }
                light*=.25f;
            }
            f.image.a[k]=light;f.depth[k]=z;f.object[k]=std::clamp(id,0,255);
            Motion m=rate(lens,f,c.p+ray*z,speed,nearest,x,y);
            if(mask>0&&mask<4&&behind<.74f*nearest){
                float open=smooth(2.84f,.32f,m.blur)*smooth(16.f,.85f,sq(m.dx)+sq(m.dy));
                if(open>0)f.silhouettes.push_back({k,edge/float(mask),mask*.25f,open});
            }
            f.motion[k]=m;
        }
    }
}
}
