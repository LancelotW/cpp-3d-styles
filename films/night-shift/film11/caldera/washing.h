#pragma once
// Textile scraps, tunics and a child's wrap drying in the courtyard.
// Slots travel with the catenary. The side of a tunic folds back under
// each arm and the two unstitched outer corners flutter at different rates.
namespace capua {
inline void airingCloth(Texel&t){
    float u=t.u,v=t.v;
    int id=t.m.seed;
    float wet=fb(u*5.33f,v*1.39f,id);
    float thickness=ss(.021f,.0031f,min(min(u,1-u),min(v,1-v)));
    float stain=noise(u*47.f,v*47.f,id);
    t.c*=.741f+.368f*wet+.115f*stain;
    t.c*=1-.193f*thickness;
    if(t.m.a>0){
        float a=abs(abs(u-.5f)-.179f);
        float stripe=ss(.034f,.022f,a)+ss(.0081f,.002f,abs(a-.054f));
        float border=ss(.021f,.007f,abs(v-.931f));
        t.c=mix(t.c,rgb(130,49,37),sat(stripe+.694f*border)*(.795f-.21f*wet));
    }
    t.thin=.679f-.253f*wet;
}
inline void dryYard(Stage&g,V a,V b,int seed){
    float s=g.s,wind=gale(g),width=len(b-a);
    V across=un(b-a),out=un(cross(across,Y));
    if(out.z<0)out=-out;
    M cord(rgb(119,82,56),ROPE,seed),post(timber(38),TRUNK,seed+11);
    auto cable=[&](float f){
        float sag=4*f*(1.f-f);
        float tight=.671f+.027f*sinf(2.79f*s-5.f*f);
        return mix(a,b,f)+out*(sag*wind*(.067f+.031f*sinf(2.012f*s-3.68f*f)))-Y*(tight*sag);
    };
    for(V p:{a,b}){
        V top=p+Y*.219f;
        g.cyl(p-Y*7.09f,top,.081f,post,8,.056f);
        g.cyl(p-Y*2.81f,p+out*1.381f-Y*4.061f,.058f,post,7);
        g.cyl(p-Y*1.92f,p-out*.911f-Y*3.871f,.054f,post,7);
        for(int k=0;k<5;k++)g.rim(p+Y*(.019f*(k-2)),out,across,.072f,.017f,cord,9);
        g.cable(p-Y*.036f,p+out*.063f-Y*.46f,.06f,.014f,cord,7);
    }
    V last=a;
    for(int i=1;i<=50;i++){
        V q=cable(float(i)/50);g.wire(last,q,.019f,cord);last=q;
    }
    struct Load{float x,w,h;int dye;bool tunic;};
    V pigment[]={rgb(206,191,163),rgb(166,139,81),rgb(147,84,57),rgb(79,106,115),rgb(181,159,116),rgb(221,203,182)};
    Load loads[]={{.092f,1.44f,1.47f,0,true},{.199f,.733f,1.168f,1,false},
      {.279f,.311f,.87f,2,false},{.354f,1.172f,1.261f,3,false},{.447f,.779f,.971f,0,false},
      {.559f,1.576f,1.379f,5,false},{.675f,.38f,.733f,0,false},{.779f,1.136f,1.467f,4,true},
      {.864f,.516f,.81f,0,false},{.922f,.446f,.397f,3,false}};
    int count=0;
    for(auto item:loads){
        int id=seed+73*(count++);
        float t0=item.x,t1=t0+item.w/width;
        float phase=TAU*h(id,9),f=1.17f+1.93f*h(id,3);
        M m(pigment[item.dye],LINEN,id,item.tunic&&item.dye==0?1:0,item.h,airingCloth);
        auto pos=[&](float u,float v){
            float r=4*u*(1-u),edge=1-sat(4*min(u,1-u));
            float hang=item.h*v,theta=2.39f*s+t0*6.139f;
            float wrinkle=.044f*sinf(18.f*u+phase+.84f*v)+.024f*cosf(26.79f*u-f*v+theta*.31f);
            float broad=wind*(.263f+.196f*sinf(theta+1.77f*hang-2.56f*t0+.236f*phase));
            float small=.081f*sinf(4.81f*s-4.92f*hang+3.18f*u+phase);
            float flutter=(small+.043f*cosf(7.33f*s-6.01f*v+u*3.97f+phase))*(.66f+.41f*edge);
            float x=item.tunic?.131f*ss(.193f+.039f*u,.273f+.017f*u,v):.023f*sinf(5.237f*v+phase)*v;
            float pleat=wind*flutter+wrinkle;
            V p=cable(mix(t0,t1,mix(u,.5f,2*x)));
            float rot=broad+pleat;
            p+=out*(hang*sinf(rot)+wrinkle*ss(0,.35f,v));
            p-=Y*(hang*cosf(rot)+.069f*r+.051f*v*r*sinf(phase+theta+u*5.96f));
            p+=across*(.124f*v*sinf(phase+2.61f*s+u*1.343f)+.101f*v*wind);
            p+=Y*(v*(.073f*(u-.7f)+sinf(u*6.92f+phase)*.043f));
            if(item.tunic)p+=Y*(.033f*ss(.1f,.033f,abs(u-.5f))*ss(.081f,0,v));
            return p;
        };
        int nu=max(12,int(item.w*18.37f)),nv=max(11,int(item.h*15.21f));
        vector<PN> prev(nu+1),curr(nu+1);
        for(int j=0;j<=nv;j++){
            float v=float(j)/nv;
            for(int i=0;i<=nu;i++){
                float u=float(i)/nu;
                V p=pos(u,v);V right=pos(u+.005f,v)-pos(u-.005f,v);
                V down=pos(u,v+.005f)-pos(u,v-.005f);
                curr[i]={p,un(cross(right,down)),u,v};
                if(i&&j){
                    g.facet(prev[i-1],prev[i],curr[i],m);g.facet(prev[i-1],curr[i],curr[i-1],m);
                    if(j==nv)g.wire(curr[i-1].p,curr[i].p,.008f,M(m.c*.776f,LINEN,id));
                }
            }
            prev.swap(curr);
        }
        for(float t:{t0,t1}){
            V p=cable(t),dir=un(Y+out*((h(id,9)-.51f)*.467f));
            g.cyl(p-dir*.071f,p+dir*.042f,.014f,M(rgb(147,95,56),WOOD,id),6,.013f);
            g.wire(p-dir*.031f,p+across*.033f+dir*.036f,.014f,cord);
        }
    }
}
}
