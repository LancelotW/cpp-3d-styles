#pragma once
#include "weather.h"
#include "raster.h"

namespace baylight {
// The near map tracks a complete camera move without swimming across the scene.
// Its outer penumbra blends into the same sun's wide projection.
struct Summer {
    SunMap wide,near,waterBounce;
    bool returnLight=false;
    static constexpr int skyCount=11;
    std::array<SunMap,skyCount> dome;
    V loft=V(-22.217f,23.922f,48.062f);
    bool booth=false;
    bool close=false;
    Summer(const Stage&g,const Weather&w){
        V sun=w.sun;
        V anchor=g.shot==RUN?V(25,4,-12):V(9,13,24);
        float span=g.shot==TERRACE?108:g.shot==TREE?162:343;
        if(g.shot==TERRACE)anchor=V(-17,15,19);
        int res=g.w>=1450?(g.shot==SURGE?2496:2880):1932;
        wide.init(anchor,sun,span,res,g);
        returnLight=g.shot==COAST||g.shot==SURGE||g.shot==RUN||g.shot==TREE;
        if(returnLight){
            V direction=g.shot==SURGE?un(V(-.71f,.361f,-.551f)):un(V(-.688f,.431f,-.694f));
            waterBounce.init(anchor,direction,g.shot==TREE?113.f:245.f,res*13/24,g);
        }
        booth=g.shot==TERRACE;
        if(booth){
            Stage tiny(g.cam,g.s,g.shot,g.t,66000);
            for(const auto&t:g.faces)if(len2(t.a.p-loft)<17||len2(t.b.p-loft)<17||len2(t.c.p-loft)<17)tiny.faces.push_back(t);
            int i=0;
            for(auto&map:dome){
                float elevation=(i+.371f)/skyCount,angle=2.3999632f*i;
                V d=horizon(angle)*sqrtf(max(.0f,1-sq(elevation)))+Y*elevation;
                map.init(loft,d,3.85f,g.w>=1500?718:518,tiny);
                i++;
            }
        }
        close=g.shot!=SURGE;
        if(!close)return;
        V mid=g.shot==TERRACE?V(-23.4f,24,47.7f):g.shot==TREE?V(-4.1f,21.4f,27.6f):
              g.shot==RUN?V(-15,5,-9):V(-45,5,-119);
        float size=g.shot==TERRACE?8.4f:g.shot==TREE?17.f:g.shot==RUN?61.f:44.f;
        near.init(mid,sun,size,g.w>=1450?1872:1358,g);
    }
    inline float daylight(V p,V n)const{
        if(!booth||len2(p-loft)>3.62f)return 1;
        float sum=.111f,weight=.141f;
        for(const auto&map:dome){
            float c=dot(n,map.f);
            if(c>0){sum+=c*map.cast(p,n);weight+=c;}
        }
        return sum/weight;
    }
    inline float cast(V p,V n)const{
        if(close){
            V q=near.project(p);
            float edge=max(abs(q.x-near.size*.5f),abs(q.y-near.size*.5f))/near.size;
            if(edge<.49f){
                float a=near.cast(p,n,true);if(edge<.445f)return a;
                return mix(a,wide.cast(p,n,false),ss(.445f,.49f,edge));
            }
        }
        return wide.cast(p,n,false);
    }
};
inline const Summer* summer=nullptr;
struct TileLights{
    static constexpr int tile=32;
    int stride,rows;
    vector<vector<Fixture>> grid;
    vector<vector<Contact>> feet;
    TileLights(const Stage&g){
        stride=(g.w+31)/tile;rows=(g.h+31)/tile;grid.resize(stride*rows);
        feet.resize(stride*rows);
        for(auto&q:g.contacts){
            float radius=2.04f*q.span;
            if(!g.visible(q.p,radius))continue;
            V proj=g.cam.project(q.p);
            float width=radius*g.cam.F/max(.001f,proj.z-radius);
            int x0=0,x1=stride-1,y0=0,y1=rows-1;
            if(proj.z>radius*1.11f){
                x0=max(0,int((proj.x-width)/tile));x1=min(stride-1,int((proj.x+width)/tile));
                y0=max(0,int((proj.y-width)/tile));y1=min(rows-1,int((proj.y+width)/tile));
            }
            for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++)feet[i+j*stride].push_back(q);
        }
        for(auto&l:g.lights){
            float r=l.range;
            if(r<=.01f||!g.visible(l.p,r*1.39f))continue;
            V q=g.cam.project(l.p);
            int x0=0,x1=stride-1,y0=0,y1=rows-1;
            if(q.z>r*1.2f){
                float width=r*g.cam.F/(q.z-r)*1.42f;
                x0=max(0,int((q.x-width)/tile));
                y0=max(0,int((q.y-width)/tile));
                x1=min(x1,int((q.x+width)/tile));y1=min(y1,int((q.y+width)/tile));
            }
            for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++)grid[i+j*stride].push_back(l);
        }
    }
    inline const vector<Fixture>& get(int x,int y)const{return grid[x/tile+(y/tile)*stride];}
    inline float weight(V p,int x,int y)const{
        float access=1.f;
        for(const auto&q:feet[x/tile+(y/tile)*stride]){
            V d=p-q.p;
            float a=(sq(d.x)+sq(d.z))/sq(q.span)+sq(d.y*q.invHeight);
            if(a<3.661f)access*=1-q.amount*ss(3.661f,.318f,a);
        }
        return max(.047f,access);
    }
};
inline float highlight(float u,float f){float b=1+max(.0f,1-u)*f;return 1/(b*b);}
struct Surface {
    const Stage&g;const Weather&w;TileLights lamps;
    const Raster&raster;
    int samples;
    float strength;
    Surface(const Stage&g,const Weather&w,const Raster&r):g(g),w(w),lamps(g),raster(r),samples(r.cam.w/g.cam.w){
        strength=peak(w.direct);
    }
    // Measure the solid angle lost to nearby wedges of geometry. Tests stay
    // in camera space so a painted wall does not cast onto its own plaster.
    inline float access(V n,int x,int y,float z,float px)const{
        V N{dot(n,g.cam.r),-dot(n,g.cam.u),dot(n,g.cam.f)};
        float slope=(N.z+N.x*(x+.5f-g.cam.cx)/g.cam.F+N.y*(y+.5f-g.cam.cy)/g.cam.F);
        float scale=min(1.f,.63f/max(.002f,px*14.f));
        float between=0;
        constexpr int holes=12;
        constexpr float dx[holes]={1.3f,-2.54f,.5f,3.42f,-4.3f,4.5f,-6.6f,7.2f,-8.4f,18.41f,3.4f,-20.f};
        constexpr float dy[holes]={1.94f,.86f,-2.71f,-2.21f,-3.42f,4.86f,5.1f,-6.3f,-10.9f,3.9f,13.57f,5.5f};
        for(int i=0;i<holes;i++){
            int sx=std::clamp(int((x+.5f+dx[i]*scale)*samples),0,raster.cam.w-1);
            int sy=std::clamp(int((y+.5f+dy[i]*scale)*samples),0,raster.cam.h-1);
            float iz=raster.image(sx,sy).iz;if(iz<=0)continue;
            float zz=1/iz,d=zz-z;
            float a=((sx+.5f)/samples-(x+.5f))*zz/g.cam.F,b=((sy+.5f)/samples-(y+.5f))*zz/g.cam.F;
            float q=d*d+a*a+b*b;
            float cos=(a*N.x+b*N.y+d*slope-px*.31f)/sqrtf(max(1e-10f,q));
            float R=min(2.1f,max(.118f,px*27.f));
            between+=sat(cos)*sat(1-q/(R*R));
        }
        return max(.186f,1-1.97f/holes*between);
    }
    inline V surface(const FilmTri&tri,V p,float u,float v,V view,float z,float px,int x,int y)const{
        M m=tri.m;if(m.k==LUMEN)return m.c;
        float a=1-u-v;
        V n=un(tri.a.n*a+tri.b.n*u+tri.c.n*v);
        if(dot(n,view)<0)n=-n;
        float U=tri.a.u*a+tri.b.u*u+tri.c.u*v;
        float T=tri.a.v*a+tri.b.v*u+tri.c.v*v;
        Texel t{p,n,view,m.c,U,T,px,g.s,m};
        float incidence=sat(dot(n,view));
        float x0=p.x+.483f*p.z,y0=p.y+.493f*p.z;
        float sky=1,ground=1;
        if(m.k==PLASTER||m.k==PAINT||m.k==MARBLE){
            float w=abs(n.y)>.6f?p.z:p.y,s=abs(n.x)>.7f?p.z:p.x;
            float streak=fb(s*.733f,w*.43f,m.seed);
            float tooth=noise(s*6.54f,w*4.067f,m.seed+13);
            float colour=fb(s*1.53f+.28f*tooth,w*.184f,m.seed+67);
            float near=ss(.17f,.021f,px);
            float grain=noise(s*17.71f,w*19.861f,m.seed);
            float dry=.72f+.24f*streak+.22f*colour+.096f*(tooth-.5f)+near*.118f*(grain-.51f);
            if(m.k!=MARBLE){
                float rot=.22f*tooth+.14f*grain+.64f*streak;
                float patch=ss(.653f,.783f,rot);
                if(m.k==PAINT&&m.seed==92&&px<.014f){
                    // Lime showing through hairline cracks in the red intonaco.
                    float scale=fb(8.51f*s+streak,6.73f*w+.91f*grain,m.seed);
                    float fine=noise(57.9f*s,72.16f*w,643),rub=fb(25.11f*s+scale,61.7f*w,m.seed);
                    float split=1-sat(abs(.532f-fb(4.36f*s+.051f*scale,3.22f*w+.081f*rub,13))*63.f);
                    float wear=rot+.243f*(scale-.5f)+.164f*(fine-.5f)+.242f*(rub-.5f);
                    patch=ss(.686f,.781f,wear)+.382f*ss(.266f,.722f,streak)*split;
                    dry*=1-.121f*split;
                }
                V aged=rgb(153,113,79)*(.45f+.65f*tooth);
                if(m.k==PAINT)aged=rgb(202,177,138)*(.7f+tooth*.3f);
                t.c=mix(t.c,aged,.81f*patch);
                if(m.b>0){
                    float rim=ss(.01f,.34f,m.b-T)*ss(.01f,.28f,T);
                    float wash=ss(.15f,1.24f,T+.43f*(streak-.5f));
                    dry*=(.691f+.309f*rim)*(.713f+.287f*wash);
                }
                if(px<.014f){
                    float sand=noise(213*s,228*w,71),peb=fb(37.57f*s,38.38f*w,m.seed+399);
                    dry*=.714f+.239f*sand+.327f*peb;
                    t.n+=V(peb-.5f,sand-.5f,tooth-.5f)*.187f;
                }
            }else{
                float vein=sin(7.74f*w+2.33f*s+8*streak);
                dry*=1-.24f*ss(-.84f,-1.f,vein);
                t.rough=.351f;
            }
            t.c*=dry;t.n+=V(tooth-.5f,grain-.5f,colour-.5f)*(.081f*near);
        }else if(m.k==ASHLAR||m.k==BRICK){
            float wa=abs(n.y)>.58f?p.z:p.y,sa=abs(n.x)>.7f?p.z:p.x;
            float dirt=fb(sa*.472f,wa*.89f,451),grain=noise(sa*15.4f,wa*12.9f,m.seed);
            float S=sa+.023f*grain+.069f*dirt,W=wa+.021f*dirt+.018f*grain;
            if(m.a==1){S=(sa*.731f-wa*.682f)+.012f*grain;W=(sa*.682f+wa*.731f)+.014f*dirt;}
            float height=m.k==BRICK?.082f:m.a==1?.148f:m.a==2?.22f:.324f;
            float width=m.k==BRICK?.32f:m.a==1?.149f:m.a==2?.39f:.632f;
            W/=height;int row=int(floorf(W));
            S=S/width+(m.a==1?0:.5f*(row&1)+.611f*h(row,m.seed));
            int block=int(floorf(S));
            float tone=h(block,row,m.seed),red=h(block,row,m.seed+1);
            float hs=(.5f-tooth(S))*width,hw=(.5f-tooth(W))*height;
            float joint=min(hs,hw);
            float aa=max(.003f,.52f*px);
            float mortar=ss(.006f+aa,.002f-aa,joint-.003f*grain)*ss(height*.89f,height*.34f,px);
            V mortarcolor=m.k==BRICK?rgb(179,142,105):rgb(128,108,90);
            float shade=.763f+.43f*tone+.195f*(red-.5f);
            V base=t.c*V(.93f+.163f*red,1,1.118f-.199f*red)*shade;
            t.c=mix(base,mortarcolor,mortar*.74f);
            t.c*=.628f+.372f*dirt+.331f*grain;
            if(n.y<.6f&&p.z<22&&p.y<4.61f)t.c*=.52f+.48f*ss(1.54f,4.21f,p.y-1.13f*dirt);
            float side=ss(.04f,.004f,joint)*ss(.112f,.009f,px);
            t.n+=V(grain-.53f,(fr(W)-.5f)*.98f,red-.5f)*(.074f+.48f*side);
        }else if(m.k==ROOF){
            // Tegulae beneath convex imbrices, their cover rolls narrowing
            // toward the crest. Each baked seam has its own firing colour.
            float S=U/(m.a>0?m.a:.356f),T1=T/.516f;
            float e=noise(U*5.41f,T*4.427f,m.seed);
            S+=.026f*(e-.5f);T1+=.071f*(noise(U*1.73f,T*1.101f,m.seed)-.5f);
            float tube=fr(S)-.5f,lip=fr(T1);
            int si=floorf(S),ti=floorf(T1);
            float albedo=h(si,ti,m.seed),edge=h(si,ti,m.seed+1);
            float wash=fb(p.x*.37f,p.z*.34f,m.seed);
            float seam=m.b>0?0:ss(.169f,.138f,abs(tube));
            float aa=max(.011f,px/.516f);
            float cover=ss(.069f+aa,.009f-aa,abs(lip-.055f));
            float relief=ss(.217f,.047f,px);
            float damp=ss(.317f,.126f,abs(tube));
            float diff=(1-.21f*damp)*(1-.457f*cover);
            float old=noise(p.x*.779f,p.z*.917f,m.seed+213);
            float patina=.681f+.419f*wash+.197f*old+.188f*(e-.5f);
            float hand=.774f+.484f*albedo;
            t.c*=V(1.116f-.147f*edge,.833f+.258f*edge,.791f+.369f*edge)*patina*mix(1.f,diff*hand,relief);
            V right=un(tri.b.p-tri.a.p);
            if(abs(tri.b.v-tri.a.v)>.0003f)right=un(tri.b.p-tri.c.p);
            t.n+=right*(tube*9.18f*seam*relief)+V(e-.5f,0,wash-.5f)*.141f;
            t.rough=.657f+.083f*wash;
        }else if(m.k==SOIL||m.k==ROCK){
            float d=fb(p.x*.298f,p.z*.348f+p.y*.93f,413);
            float ripple=fb(p.x*2.11f,p.z*2.62f+p.y*2.01f,441);
            float spray=noise(p.x*13.91f,p.z*16.32f+p.y*21.94f,415);
            float damp=ss(1.04f,.17f,p.y+.14f*ripple+.186f*d);
            if(m.k==SOIL){
                float scallop=ss(.48f,.11f,p.y+.074f*d);
                t.c*=V(.43f+.82f*d+.41f*ripple,.46f+.68f*d+.52f*ripple,.58f+.61f*d+.47f*ripple);
                t.c*=.63f+.68f*spray;
                t.c*=1-.47f*damp;
                t.rough=.66f-.45f*scallop;
                t.n+=V(spray-.5f,0,ripple-.5f)*.42f;
            }else{
                t.c*=.424f+.47f*d+.453f*ripple+.337f*spray;
                t.c*=1-.371f*damp;t.rough=.78f-.367f*damp;
                if(m.a==7.f){
                    float layer=fb(p.x*1.03f,p.y*6.1f,471);
                    float patina=fb(p.x*3.71f,p.y*2.37f,473);
                    float salt=ss(.63f,.85f,layer+.28f*(spray-.5f));
                    t.c=t.c*(.521f+.751f*layer+.273f*patina)+V(.057f,.049f,.036f)*salt;
                    t.c*=.731f+.269f*ss(1.49f,4.f,p.y+(.641f*patina));
                    t.n+=V(spray-.5f,layer-.5f,patina-.5f)*.49f;
                }
                t.n+=V(d-.5f,ripple-.5f,spray-.5f)*.319f;
            }
        }else if(m.k==LINEN||m.k==SAIL){
            float warp=ss(.0051f,.00043f,px);
            float fine=(.5f+.5f*sinf(U*1710.f))*(.5f+.5f*sinf(T*1431.f));
            float grain=noise(x0*62.4f,y0*68.71f,m.seed);
            t.c*=.91f+noise(U*6.31f,T*9.12f,m.seed)*.15f+.214f*(grain-.5f)*warp;
            t.c*=1+warp*.23f*(fine-.245f);
            t.thin=m.k==LINEN?.47f:.285f;t.rough=.81f;
        }else if(m.k==WOOD||m.k==PLANK||m.k==TRUNK||m.k==REED||m.k==ROPE){
            float along=m.k==TRUNK?p.y:U,across=m.k==TRUNK?p.x+p.z:T;
            float grain=fb(along*1.72f,across*19.31f,m.seed);
            float grain2=noise(along*7.4f,across*161.63f+grain*3.71f,m.seed);
            float ripple=.89f+.52f*(grain-.5f)+.346f*(grain2-.5f)*ss(.06f,.006f,px);
            if(px<.019f){
                float age=fb(along*3.04f,across*3.68f,m.seed);
                float ink=ss(.64f,.81f,age);
                float whorl=sinf((grain*8.3f+across*13.25f+1.95f*age)*TAU);
                ripple*=1+.13f*whorl*ss(.023f,.0016f,px)-.218f*ink;
                t.n+=V(whorl,age-.56f,grain-.5f)*.097f;
            }
            t.c*=ripple;t.rough=m.k==TRUNK?.85f:.56f;
        }else if(m.k==LEAF||m.k==FEATHER||m.k==STRAW||m.k==TWIG){
            t.thin=m.k==TWIG?.132f:m.k==LEAF?.238f:.314f;t.rough=m.k==TWIG?.961f:.631f;
            t.c*=.923f+.16f*noise(x0*7.42f,y0*9.81f,m.seed);
        }else if(m.k==BRONZE||m.k==IRON){
            float tarnish=fb(x0*16,y0*16,m.seed);
            float a=noise(x0*135,y0*146,m.seed);
            float rust=ss(.351f,.8f,tarnish+.174f*a);
            t.c=mix(t.c,m.k==BRONZE?rgb(71,105,77):rgb(87,47,33),rust*.79f);
            t.rough=.203f+.292f*rust;t.metal=1-rust*.82f;
            t.n+=V(a-.5f,tarnish-.5f,noise(x0*41,y0*46,m.seed)-.5f)*.193f;
        }else if(m.k==POTTERY||m.k==TILE){
            float pot=fb(x0*8.4f,y0*8.8f,m.seed);
            float grog=noise(x0*196.47f,y0*239.16f,m.seed);
            t.c*=.796f+.371f*pot+.278f*(grog-.5f)*ss(.017f,.001f,px);
            t.n+=V(pot-.5f,grog-.5f,noise(x0*81.54f,y0*87.117f,64)-.5f)*.125f;
            t.rough=m.k==POTTERY?.526f:.679f+.077f*pot;
            if(m.k==TILE&&m.a>0){
                float burn=ss(.94f,.72f,abs(U*2.f-1.f));
                float rim=ss(.067f,.009f,T);
                float edge=1-ss(.0f,.044f,m.b-T);
                t.c*=.763f+.218f*burn+.216f*rim-.311f*edge+.139f*(grog-.5f);
            }
        }else if(m.k==INTERIOR||m.k==WINDOW){
            float k=m.a>0?m.a:1.f;
            sky=.245f*k;ground=.418f*k;
            if(m.k==INTERIOR&&p.y<8.44f&&p.z>11.8f&&p.z<20.42f){
                float rebound=1.04f*expf(-.77f*max(.0f,p.z-12.f));
                float texture=.71f+.43f*fb(x0*3.27f,y0*3.41f,m.seed)+.491f*noise(x0*8.1f,y0*7.82f,m.seed+9);
                sky+=rebound*.94f;ground+=rebound*1.28f;
                float courses=(p.y+.011f*texture)/.193f;
                float joints=(p.z+.016f*texture)/.394f+.49f*(int(floorf(courses))&1);
                float stone=.7f+.581f*h(int(floorf(joints)),int(floorf(courses)),m.seed);
                float mortar=ss(.028f,.0f,min((.5f-tooth(courses))*.193f,(.5f-tooth(joints))*.394f));
                float variation=mix(stone,.611f,mortar);
                t.c*=texture*variation;
                t.c*=.673f+.327f*ss(1.764f,2.84f,p.y+.14f*(texture-1));
                t.e+=t.c*w.ambient*(.117f*rebound);
                t.n+=V(noise(x0*4,y0*7,713)-.5f,stone-.91f,texture-.97f)*.238f;
            }
            if(m.k==WINDOW&&m.b<=0){
                float u=U,v=T;
                float angle=h(m.seed,37);
                float fold=ss(.537f,.827f,h(m.seed,62));
                float curtain=ss(.632f,.785f,v-.277f*(u-.5f)-.015f*sinf(21.314f*u+angle*9.13f));
                float edge=ss(.09f,.306f,v)*ss(.96f,.47f,v)*ss(.018f,.174f,min(u,1-u));
                float back=.9f+.45f*noise(7.31f*u,4.358f*v,m.seed);
                t.c*=.673f+edge*back;
                t.e+=w.ambient*rgb(129,112,89)*(.089f*edge+fold*.461f*curtain)*back;
            }
            if(m.k==WINDOW&&m.b>0){
                // Lamplight strikes a dusty back wall, past one jamb. A
                // cool edge at the sill and a shutter break up the opening.
                float sign=h(m.seed,78)<.5f?1:-1;
                float a=.5f+(U-.5f)*sign;
                float lamp=.09f+.67f*h(m.seed,53);
                float y=.215f+.47f*h(m.seed,28);
                float radial=sq((a-lamp)*2.071f)+sq((T-y)*2.961f);
                float jamb=ss(.013f,.174f,a)*ss(1.f,.947f,a);
                float head=ss(.957f,.623f,T);
                float room=(.187f+.571f*head+.31f*sq(1-a));
                float spot=1.f/(1+radial);
                float flicker=.91f+.13f*noise(13*U,7*T,m.seed);
                float blind=ss(.697f,.832f,a+.053f*(T-.5f));
                float sill=.114f*ss(.111f,.021f,T);
                V shade=V(1.f,.318f,.058f)*(.257f*room+.361f*spot);
                if(h(m.seed,353)<.513f)shade*=1-.671f*blind;
                if(h(m.seed,128)<.331f){
                    float curtain=ss(.471f,.928f,T+.27f*(a-.5f)+.041f*sin(a*TAU*3.63f));
                    shade*=1-.766f*curtain;
                }
                float spark=expf(-63.f*radial)*head;
                t.e=(shade*(.54f+.529f*jamb)*flicker+V(1.f,.59f,.17f)*(sill+.58f*spark))*m.b;
            }
        }else if(m.k==GLASS||m.k==PITCH){t.rough=.214f;t.c*=.7f;}
        if(m.paint)m.paint(t);
        n=un(t.n);
        float face=dot(n,w.sun);
        float visible=sunshine(p,n);
        if(g.shot==TREE)visible*=.061f+.939f*w.shadow(p);
        float occlusion=m.k==TWIG||m.k==LEAF||m.k==FEATHER?1.f:access(n,x,y,z,px);
        if(!g.contacts.empty()&&p.y<25.1f&&p.z>-.7f)occlusion*=lamps.weight(p,x,y);
        float facing=sat(face),back=sat(-face)*t.thin;
        float contact=.696f+.304f*occlusion;
        const bool close=summer->booth&&len2(p-summer->loft)<3.62f;
        const float openness=close?summer->daylight(p,n):1.f;
        float ceiling=close?.136f+.864f*openness:1.f;
        float pale=ss(-.94f,1.f,n.y);
        float outdoor=close?.58f:.83f;
        V tone=w.ambient*(.064f+.888f*pale)*sky*ceiling*outdoor;
        V reflect=w.direct*V(.073f,.049f,.029f)*(.974f-.733f*n.y)*ground;
        if(close){
            // Light from the bay lives under the striped canopy. It is brighter
            // on the rim than on the camera face of the curved pottery.
            float sea=sat(dot(n,V(.418f,.42f,-.821f)));
            float awning=sat(dot(n,V(-.846f,.39f,.276f)));
            tone+=w.ambient*(sea*.589f+.127f*awning)*ceiling;
            reflect*=.579f;
        }
        if(summer->returnLight&&p.z>-.321f&&p.z<163.f&&m.k!=WINDOW&&m.k!=INTERIOR){
            const auto&map=summer->waterBounce;
            float side=sat(dot(n,map.f));
            float strength=side*side*map.cast(p,n,false)*ss(151.f,21.f,p.z);
            reflect+=w.direct*V(.276f,.234f,.211f)*strength;
        }
        if(p.y<12&&p.z<18&&m.k!=WINDOW&&m.k!=INTERIOR){
            float d=max(.0f,1-p.y*.071f)*sat((15-p.z)*.14f);
            float ripple=noise(p.x*1.83f+g.s*.59f,p.y*3.8f+g.s*.79f,376);
            reflect+=w.direct*V(.092f,.155f,.151f)*d*(.23f+.87f*ripple);
        }
        if(close)reflect*=.497f+.503f*openness;
        V irradiance=(tone+reflect)*(occlusion*(1-.4f*t.metal));
        if(m.k==LINEN||m.k==LEAF||m.k==SAIL)irradiance+=w.ambient*(.134f+.194f*(1-incidence));
        V out=t.c*(irradiance+w.direct*visible*(facing*(1-.832f*t.metal)+back)*contact);
        float rough=max(.084f,t.rough);
        float grazing=q4(1-sat(dot(n,view)));
        if(visible>.014f&&facing>0){
            V H=un(w.sun+view);
            float nr=sat(dot(n,H));
            float s2=q4(rough);
            float d=s2/(PI*sq(max(.00002f,1-(1-s2)*nr*nr)));
            float k=sq(rough+1)*.125f;
            float g1=facing/((1-k)*facing+k),g2=1/((1-k)*incidence+k);
            V fr=mix(V(.025f),t.c,t.metal);
            fr+= (V(1)-fr)*q4(1-sat(dot(H,view)));
            // Sun that skims an unglazed roof breaks into a broad muted
            // reflection. Avoid treating coarse clay like glossy bronze.
            float clear=(m.k==ROOF||m.k==TILE)?.371f:1.f;
            out+=w.direct*fr*(.613f*d*g1*g2*visible*contact*clear);
        }
        if(t.metal>.01f||rough<.36f){
            V r=n*(2*dot(n,view))-view;
            V env=mix(V(.136f,.082f,.048f)*strength,w.ambient*1.71f,ss(-.26f,.31f,r.y));
            if(close){
                float coast=ss(-.31f,.17f,-r.z)*ss(-.12f,.29f,r.y);
                float shutter=ss(-.88f,-.33f,-r.x)*.77f+.23f;
                float stripe=.56f+.44f*sin(15.3f*r.x+5.2f*r.z);
                float shore=gaussian((r.y-.12f)*6.61f);
                env*=.278f+.721f*openness;
                env+=V(.712f,.814f,.834f)*(coast*shutter*(.42f+stripe*.63f));
                env+=V(1.33f,.987f,.471f)*(shore*(.22f+.71f*stripe));
            }
            V fr=mix(V(.023f+grazing*.25f),t.c,t.metal);
            out+=env*fr*(occlusion*(1.18f-rough)*(.19f+.81f*openness));
        }
        if(!g.lights.empty()){
            for(const Fixture&f:lamps.get(x,y)){
                V delta=f.p-p;float q=len2(delta),s=sq(f.range);if(q>=s)continue;
                V to=un(delta);float cone=f.spread<=-1?1:ss(f.spread,1.f,-dot(f.d,to));
                float scatter=cone*sq(1-q/s)/(q+.113f);
                out+=t.c*f.c*(scatter*(.103f+.897f*sat(dot(to,n)))*(.439f+.561f*occlusion));
            }
        }
        if(g.shot==SURGE)out*=w.surge->crush(p);
        return out+t.e;
    }
};
}
inline float sunshine(V p,V normal){return baylight::summer?baylight::summer->cast(p,normal):1.f;}
