#pragma once
#include "scene.h"
constexpr float waterY=-14.85f;
struct Crags{
    struct Range{
        V dir,along;
        float pitch,offset,rawPower,H,base,lo,hi;
        int seed,nu,nv;
        float spacing;
        struct Site{V p;float snow,shade;};
        vector<Site> mesh;
        Site& at(int i,int j){return mesh[i+j*(nu+1)];}
        Range(V dir,float pitch,float offset,float power,float H,float base,float lo,float hi,int seed,float spacing):
             dir(dir),along(cross(dir,Y)),pitch(pitch),offset(offset),rawPower(power),H(H),base(base),lo(lo),hi(hi),seed(seed),spacing(spacing){
            nu=int((hi-lo)/spacing);nv=int(power/spacing);
            mesh.resize((nu+1)*(nv+1));
            for(int i=0;i<=nu;i++){
                float a=mix(lo,hi,i/float(nu)),s=(a+offset)/H;
                float root=(fb(s*.817f,2.73f,seed)*.653f+noise(s*.386f,1,seed)*.65f-.65f)*power*.66f;
                float top=.79f+.75f*(noise(s*.952f,2,seed)-.52f)+.69f*(noise(s*1.735f,5,seed)-.5f)+.34f*(fb(s*3.71f,6.6f,seed)-.5f);
                float edge=(fb(s*1.3f,7,seed)-.45f)*power*.234f;
                for(int j=0;j<=nv;j++){
                    float d=j/float(nv);
                    float q=.958f*d+.023f+(.39f*(fb(s*1.53f,d*1.61f,seed+95)-.45f)+.11f*(fb(s*3.19f,d*4.1f,seed+31)-.53f))*(.11f+.84f*d);
                    float foot=ss(-.117f,1.06f,q);
                    float slope=.43f*q+.57f*foot;
                    // Striated rock spurs diverge as they approach the fjord.
                    float warp=s+.424f*(noise(1.26f*s+1.3f,1.94f*d,seed+44)-.41f)+.097f*(noise(s*4.98f,d*1.87f,seed+24)-.5f);
                    float crag=0,amp=.143f;
                    float x=warp*2.15f,y=d*1.275f;
                    for(int o=0;o<6;o++){
                        float n=noise(x,y,seed+o*9);
                        crag+=(.27f-abs(n*1.56f-.78f))*amp;
                        float X=x*1.94f-y*.47f;y=y*2.077f+x*.41f;x=X+1.87f;amp*=.543f;
                    }
                    float g=fb(warp*3.814f-d*2.229f,2.47f*d,seed+833)-.5f;
                    float ledge=ss(.47f,.56f,noise(warp*2.743f+d*.21f,d*3.52f,seed+31))-.49f;
                    float rise=max(-.24f,top*slope+(crag*1.51f+g*.288f+ledge*.083f)*(.42f+.71f*ss(.04f,.66f,d)));
                    float height=base+H*rise;
                    if(dir.z>.9f){
                        float channel=ss(70,1176,abs(a+H*.129f));
                        height=base+H*rise*(.496f+.504f*channel);
                    }
                    if(j==0)height=min(height,waterY-15.f);
                    float rock=ss(.1f,.36f,d);
                    V p=along*a+dir*(pitch+power*d+mix(root,edge,d))+Y*height;
                    float acc=(-crag*1.46f+g*.13f+.031f*(noise(warp*32.f,d*26.f,seed+71)-.5f))*rock;
                    at(i,j)={p,acc,0};
                }
            }
            for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
                V u=at(min(i+1,nu),j).p-at(max(0,i-1),j).p;
                V v=at(i,min(nv,j+1)).p-at(i,max(0,j-1)).p;
                V n=un(cross(u,v));if(n.y<0)n=-n;
                auto& pt=at(i,j);
                float topness=ss(-60,650,pt.p.y);
                float shade=dot(n,un(V(-.152f,.317f,-.933f)));
                float ao=0;
                for(int step=1;step<=32;step*=2){
                    float rim=(at(min(i+step,nu),j).p.y+at(max(i-step,0),j).p.y-pt.p.y*2)/float(step*spacing);
                    ao+=clip(rim,-1.23f,1.23f);
                }
                pt.snow+=.544f*n.y+.08f*topness-.368f+.056f*ao;
                pt.shade=clip(.15f+.24f*n.y+.39f*max(-.43f,shade)+.04f*topness-.041f*ao,-.051f,1.2f);
            }
        }
        void paint(Stage&g){
            V eye=g.cam.p;
            M m(V(1),ROCK,seed);
            for(int jj=0;jj<nv;jj+=10)for(int ii=0;ii<nu;ii+=12){
                int endi=min(nu,ii+12),endj=min(nv,jj+10);
                if(!g.visible(at((endi+ii)/2,(endj+jj)/2).p,42.f*spacing))continue;
                for(int j=jj;j<endj;j++)for(int i=ii;i<endi;++i){
                    auto a=at(i,j),b=at(i+1,j),c=at(i+1,j+1),d=at(i,j+1);
                    Node q[]={{a.p,a.snow,a.shade},{b.p,b.snow,b.shade},{c.p,c.snow,c.shade},{d.p,d.snow,d.shade}};
                    g.poly(q,4,m,1,1,Y);
                }
            }
        }
    };
    vector<Range> chain;
    Crags(){
        chain.reserve(9);
        // Range fronts face the water. Each summit and its channels are distinct geometry.
        chain.emplace_back(-X,4040,1743,1875,1370,-67,-6450,6300,608,11.9f);
        chain.emplace_back(-X,1510,2011,1950,978,-114,-4600,4650,97,6.36f);
        chain.emplace_back(-X,589,4417,1175,331,-46,-3800,3400,357,5.72f);
        chain.emplace_back(Z,3558,177,2110,1090,-98,-5300,5600,443,9.3f);
        chain.emplace_back(Z,2281,-276,1278,608,-87,-3410,3780,330,7.8f);
        chain.emplace_back(X,1750,728,1920,684,-55,-3200,4700,725,9.1f);
        chain.emplace_back(-Z,5036,667,1130,575,-27,-5200,4700,744,11.41f);
    }
    void paint(Stage&g){for(auto&b:chain)b.paint(g);}
};
inline V rockColor(V p,float snow,float light,float z,int seed){
    float x=p.z*.853f+p.x*.67f,y=p.y;
    float A=fb(x*.044f,y*.052f+.017f*x,seed+71);
    float B=noise(x*.161f-y*.137f,y*.259f+x*.087f,seed+33);
    float strata=noise(x*.029f-y*.061f,y*.321f-x*.11f,seed+11);
    float speckle=clip(1.f-z*.000135f,.21f,1.f)*(noise(x*.73f,y*.795f,seed+96)-.5f);
    float chip=(B-.45f)*.081f+(A-.516f)*.31f+(strata-.5f)*.104f+speckle*.091f;
    float white=ss(.032f,.103f,snow+chip+ss(-41,520,p.y)*.007f);
    float bright=clip(light+chip*.49f,0,1.18f);
    V rock=mix(rgb(22,28,41),rgb(79,83,94),bright*.81f)*(1.f+chip*1.7f+speckle*.31f);
    V ice=mix(rgb(64,83,113),rgb(174,193,201),bright*.832f)*(1.f+.63f*chip);
    V c=mix(rock,ice,white);
    float wet=ss(.43f,.88f,bright)*ss(82,780,p.y);
    c+=rgb(236,145,102)*(wet*(.072f+.19f*white));
    return c;
}
inline V skyColor(V dir,float s){
    float y=max(0.f,dir.y),x=dir.x,z=dir.z;
    float bearing=atan2f(x,z);
    V dawn=un(V(-.646f,.016f,-.769f));
    float west=ss(-.28f,1.f,dot(dir,dawn));
    float glow=ss(.84f,1.f,dot(dir,dawn));
    float k=1.f/(.21f+y);
    float u=x*k+.0017f*s,v=z*k-.0027f*s;
    float heavy=fb(u*1.41f,v*1.287f,163);
    float wrinkle=fb(u*5.38f+heavy*1.9f,v*4.17f+heavy*.73f,619);
    float tear=fb(u*15.16f+heavy*3.74f,v*14.62f,514);
    float falloff=.53f*heavy+.29f*wrinkle+.18f*tear;
    float cloud=ss(.384f,.63f,falloff+.12f*ss(.02f,.314f,y)-.087f*ss(.113f,.0f,y));
    V air=mix(rgb(160,185,191),rgb(52,75,105),ss(-.013f,.46f,y));
    float ribbon=expf(-y*(10.4f+falloff*2.6f));
    air+=rgb(106,98,94)*(.26f*ribbon);
    air=mix(air,mix(rgb(193,164,154),rgb(252,178,128),glow),west*ribbon*.91f);
    air+=rgb(255,181,129)*glow*(.68f+1.28f*expf(-sq(y*27.41f)))*ribbon;
    V shade=mix(rgb(114,132,151),rgb(38,53,75),ss(.36f,.80f,falloff+.077f*y));
    shade=mix(shade,rgb(163,156,151),.42f*west*ribbon);
    V vapor=mix(air,shade,cloud);
    vapor+=rgb(150,186,199)*((wrinkle-.49f)*.119f+(tear-.5f)*.048f);
    return vapor;
}
inline V hazy(V c,float depth,V p,V dir,float s){
    float fog=1-expf(-max(0.f,depth-48.f)*.000149f);
    float shore=expf(-sq((p.y-97.f)*.00516f));
    float f=fb(p.x*.0024f+p.z*.0047f+s*.011f,p.y*.0083f,913);
    float wisp=ss(.44f,.77f,f)*(.08f+.40f*shore)*ss(0,1640,depth);
    fog+=(1-fog)*(.25f*shore*ss(80,3400,depth)+wisp);
    V mist=mix(rgb(88,118,150),rgb(137,132,141),ss(.45f,.98f,dot(dir,V(-.7f,0,-.714f))));
    mist=mix(mist,rgb(65,83,113),ss(.021f,.426f,dir.y)*.67f);
    return mix(c,mist,sat(fog));
}
