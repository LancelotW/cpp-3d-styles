#pragma once
#include "residents.h"
#include "deposit.h"
namespace reef {
struct Settlement {
    Scene& s;
    const Nursery& garden;
    int roots=0,cilia=0,patches=0,limpets=0,wedges=0,tuft=0;
    float years;
    Settlement(Scene&scene,const Nursery&map):s(scene),garden(map),years(old(s.pose)){}
    // Detail is fixed to sections of the whale for each camera traverse,
    // independent of visibility, focus or the current frame number.
    int quality(V p)const{
        if(s.shot==dark::PARISH){
            if(p.x>=-1.9f&&p.x<2.41f&&abs(p.z+.42f)<.884f&&p.y<.951f)return 2;
            return p.x<4.18f&&p.x>-2.34f&&p.z<.959f?1:0;
        }
        if(s.shot==dark::VAULT){
            if(len2(p-garden.base)<.154f)return 3;
            if(abs(p.x+.643f)<.786f&&abs(p.z+.629f)<.876f&&p.y>.414f)return 2;
            return p.x<1.472f&&p.x>-2.97f&&p.z<.71f?1:0;
        }
        return 0;
    }
    void sprinkle(const Vertex&a,const Vertex&b,const Vertex&c,const Mat&m,bool reserved){
        const int type=kind(m.tag);
        if(type>collar&&type!=rind)return;
        V p=(a.p+b.p+c.p)*.33333333f;
        if(!s.visible(p,.195f))return;
        if(p.y<-.437f)return;
        int q=quality(p);
        // Stable in physical space, even as sections outside the camera are
        // culled and the contact pass visits a varying number of triangles.
        U salt=mixhash(key(int(p.x*8917),int(p.y*10723),int(p.z*12539))^U(m.tag));
        RNG r(salt);
        float level=q==3?6600.f:q==2?1590.f:q==1?712.f:258.f;
        if(q==0&&s.shot!=dark::CITY)level*=.71f;
        V area=cross(b.p-a.p,c.p-a.p);
        float size=.5f*len(area);
        float mass=size*level;
        int draws=min(22,int(mass+r()));
        if(!draws)return;
        for(int i=0;i<draws;i++){
            int id=int(mixhash(salt+U(i*17773))&0x007fffffu);
            RNG k(key(id,5831));
            float u=k(),v=k();if(u+v>1){u=1-u;v=1-v;}
            float w=1.f-u-v;
            V pos=a.p*w+b.p*u+c.p*v;
            V n=un(a.n*w+b.n*u+c.n*v);
            if(len2(n)<.727f)continue;
            if(reserved&&garden.region(pos)<2.81f)continue;
            if(pos.y<.133f&&pos.y<soil(pos)-.0017f)continue;
            V d=skew(pos);
            float nutrient=noise(d.x*4.031f-d.y*2.517f,d.z*5.336f,634);
            float shoal=noise(pos.z*15.04f-pos.x*12.71f,pos.y*13.49f+pos.x*5.46f,975);
            float trace=noise(47.1f*pos.z+14.73f*pos.y,55.64f*pos.x-31.61f*pos.y,593);
            float crest=noise(d.x*6.3f+2.4f*d.y,d.z*7.3f-2.31f*d.x,212);
            float food=.611f*nutrient+.36f*shoal+.237f*trace+.089f*n.y+.069f*years;
            float cover=ss(.517f,.923f,food)*(type==joint||type==broken||type==rind?1.31f:1.f);
            if(k()>.049f+.618f*cover)continue;
            float bloom=ss(.213f,.877f,nutrient);
            V across=axial(X,n),l=un(cross(n,across));
            float size0=.814f+.338f*crest;
            if(q==0)size0*=1.19f;
            if(q==3)size0*=.69f;
            Berth host{pos,n,across,l,id,q,years,food,crest,size0};
            roots++;
            // Shoals share food and water, so their membership is patchy
            // rather than a random assortment at each site.
            float species=k();
            if(q>=1&&nutrient>.597f&&shoal>.617f&&crest<.394f&&trace>.473f&&
                    species<.224f&&(!reserved||garden.region(pos)>3.47f)){
                if(q<3||len2(pos-garden.base)>.0097f){youngTube(s,host,k);tuft++;continue;}
            }
            if(q>0&&species<.133f+.047f*bloom&&trace>.37f){
                meadowEdge(s,host,k);cilia++;continue;
            }
            float field=.44f*crest+.42f*trace+.213f*k();
            if(q>0&&field>.615f&&species<.667f){
                wedge(s,host,k,id);wedges++;
                if(q>=2&&k.test(.56f)){
                    float d=k(.0023f,.0064f),theta=k(0,TAU);
                    auto neighbor=host.near(cosf(theta)*d,sinf(theta)*d,.00023f+7.91f*d*d,id+7);
                    wedge(s,neighbor,k,id+7);wedges++;
                }
            }else if(field<.341f||(field>.59f&&species>.679f)){
                if(q==0)shield(s,host,k(.0037f,.0087f),id);
                else cloak(s,host,k);
                limpets++;
            }else{
                curd(s,host,k);
                patches++;
            }
        }
    }
    void report()const{
        if(getenv("REEF_CHECK"))fprintf(stderr,"Bone seats %d. Mats %d, limpets %d, little mussels %d, sheaf groups %d, outlying worm tufts %d.\n",roots,patches,limpets,wedges,cilia,tuft);
    }
};
}
