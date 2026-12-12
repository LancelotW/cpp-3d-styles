#pragma once
#include "saltwork.h"

namespace littoral {
struct Hull:Stores{
    using Stores::Stores;
    V shell(float q,float a,int side)const{
        q=clip(q,-1,1);
        float draft=.172f*B;
        float y=mix(-draft,b.gun(q),a);
        float beam=b.beam(q);
        float widen=.053f+.957f*sinf((.059f+.941f*a)*1.687f);
        float z=.50f*L*q*(.879f+.121f*a);
        return {side*beam*widen,y,z};
    }
    void plankRun(float lo,float hi,float lip,int side,M m,int samples){
        auto section=[&](float q){
            V a=shell(q,lo,side),d=shell(q,hi,side);
            V tangent=(shell(q+.006f,hi,side)-shell(q-.006f,hi,side));
            V n=un(cross(d-a,tangent))*side;
            float cut=lip+.0025f*sinf(17*q+m.seed*.937f);
            return std::make_pair(PN{P(a+n*cut),D(n),q*L*.53f,lo*rail},
                                  PN{P(d+n*cut),D(n),q*L*.53f,hi*rail});
        };
        auto last=section(-1);
        for(int i=1;i<=samples;i++){
            auto pair=section(sinf((i/float(samples)-.5f)*PI));
            g.facet(last.first,pair.first,pair.second,m);
            g.facet(last.first,pair.second,last.second,m);
            last=pair;
        }
    }
    void sheer(int side,int n){
        RNG rnd(key(372,b.id,side));
        bool small=b.rig==PULLING;
        int boards=small?7:9;
        V wood=rgb(107,61,34);
        V paint=b.id==20?rgb(149,53,25):b.id==21?rgb(48,85,81):
            b.id==22?rgb(122,44,25):b.id%3==1?rgb(162,64,41):rgb(57,80,81);
        for(int i=0;i<boards;i++){
            float lo=i/float(boards),hi=(i+1.f)/boards;
            float v=rnd(.78f,1.24f);
            V c=(i<2?rgb(54,40,30):i==boards-1?paint:i==boards-2?rgb(126,83,47):wood);
            c*=V(v,v*.97f+.03f,v*.91f+.09f);
            M board(c,PLANK,b.id*137+i*26,0,0,timber);
            plankRun(lo,hi,.0f,side,board,n);
            if(i>1&&quality)
                plankRun(hi-.0068f,hi+.001f,.0078f,side,M(rgb(49,33,21),PITCH,i+11),n);
        }
        plankRun(.831f,.849f,.009f,side,M(rgb(193,161,99),PLANK,77),n);
        plankRun(.949f,.964f,.0087f,side,M(rgb(184,143,89),PLANK,221),n);
        V cap0=shell(-1,1,side);
        for(int i=1;i<=n;i++){
            float q=sinf((i/float(n)-.5f)*PI);
            V cap1=shell(q,1,side);
            V u=X*(side*.069f);
            V a=cap0+Y*.021f,d=cap1+Y*.021f;
            g.quadUV(P(a+u*.518f),P(d+u*.518f),P(d-u),P(a-u),spar,cap0.z,0,cap1.z-cap0.z,.11f);
            g.quadUV(P(a+u*.518f-Y*.082f),P(d+u*.518f-Y*.082f),P(d+u*.518f),P(a+u*.518f),
                     oak,cap0.z,.05f,cap1.z-cap0.z,.082f);
            if(quality)g.quad(P(a-u-Y*.084f),P(d-u-Y*.084f),P(d-u),P(a-u),oak);
            cap0=cap1;
        }
        if(quality>0)for(int i=-6;i<=6;i++){
            float q=i*.144f;
            V upper=shell(q,.954f,side),lower=shell(q,.52f,side);
            V c=(upper+lower)*.5f-X*(side*.073f);
            plank(c,X*.083f,upper-lower,Z*.067f,oak);
            if(quality==2){
                V nail=shell(q,.892f,side);
                rod(nail-X*(side*.021f),nail+X*(side*.035f),.016f,iron,5);
            }
        }
        // A rubbing strake casts a shadow against the thinner planking.
        if(quality)for(float h:{.756f,.784f}){
            M m=h<.78f?oak:pin;
            twine([&](float u){return shell(sinf((u-.5f)*PI),h,side)+X*(.027f*side);},
                  n,h<.78f?.056f:.018f,m);
        }
    }
    void stem(int end){
        V a=shell(end,.038f,1),d=shell(end,1,1);
        a.x=d.x=0;
        float scale=clip(L/11.f,.6f,1.39f);
        bool high=end<0&&b.rig!=PULLING;
        V u=d+V(0,(high?.447f:.311f)*scale,(high?-.091f:.095f)*scale);
        V k=d+V(0,(high?.82f:.465f)*scale,(high?-.023f:.108f)*scale);
        V c=k+V(0,.137f*scale,(high?.203f:.115f)*scale);
        if(b.rig==PULLING&&end==1){k.y-=.188f;c.y-=.191f;}
        rod(a,d,.143f*scale,oak,8,.11f*scale);
        rod(d,u,.118f*scale,oak,8,.101f*scale);
        rod(u,k,.105f*scale,oak,8,.098f*scale);
        rod(k,c,.097f*scale,spar,8,.066f*scale);
        if(quality){
            bind(d+(u-d)*.147f,u-(u-d)*.26f,.122f*scale,.024f*scale,hemp,5);
            rod(c-Y*.019f,c+Y*.041f,.074f*scale,copper,7,.049f*scale);
            if(high){
                for(int side:{-1,1})cord(c-X*(side*.035f)-Y*.02f,
                    shell(-.673f,1,side),.029f,.054f,line,0,8);
            }
        }
    }
    void buildHull(){
        int n=quality==2?49:quality?27:15;
        for(int side:{-1,1})sheer(side,n);
        for(int end:{-1,1})stem(end);
        // Open thwarts on the pulling boat. Coasters have a short foredeck
        // and working floorboards, leaving the interior in mottled shade.
        float deck=b.rig==PULLING?.185f:.59f;
        int count=quality==2?24:10;
        for(int i=0;i<count;i++){
            float a=-.931f+1.858f*i/count,d=-.931f+1.858f*(i+1.f)/count;
            V A=shell(a,deck,1),B=shell(d,deck,1);
            A.x=b.beam(a)*.956f;B.x=b.beam(d)*.956f;
            V C=B,D=A;C.x=-C.x;D.x=-D.x;
            M pl(rgb(92,61,38)*(.71f+.29f*h(i,b.id)),PLANK,b.id+i);
            g.quad(P(A),P(B),P(C),P(D),pl);
        }
        float seat=b.rig==PULLING?.43f:.84f;
        for(int j=-3;j<=3;j++){
            float q=j*.226f;
            if(b.rig==PULLING)q=j*.267f-.022f;
            if(abs(q)>.88f)continue;
            float z=L*q*.5f+(b.rig==PULLING?.124f:0.f);
            plank({0,seat,z},X*(1.87f*b.beam(q)),Y*.079f,Z*.261f,spar);
        }
        apron();
        for(int side:{-1,1})for(float t:{-.62f,.57f,.759f}){
            V p=shell(t,1,side)-X*(side*.082f);
            rod(p-Y*.126f,p+Y*.206f,.056f,oak,7,.046f);
            rod(p+Y*.159f-Z*.132f,p+Y*.159f+Z*.132f,.036f,spar,7);
            if(quality==2)bind(p+Y*.045f,p+Y*.107f,.052f,.021f,line,3);
        }
        if(b.speed<.25f){
            V a=P(0,b.gun(1)+.17f,.5f*L);
            V tether(a.x+1.36f,beach(a.x+1.36f,1.68f)+.085f,1.68f);
            if(a.z<.38f)g.cable(a,tether,.317f,.027f,line,8);
        }
    }
    void cargo(){
        if(b.rig==PULLING||b.rig==LUGGAGE)return;
        store();
        int nx=quality?16:6,nz=quality?15:7;
        auto tarp=[&](float u,float v){
            float a=sin(PI*u),w=sin(PI*v);
            float r=.025f*sinf(46*u+.26f*v+s*1.74f)+.018f*sinf(9*u-34*v);
            return V((u-.5f)*1.87f,rail*.786f+.514f*(a*.61f+w*.39f)+r,
              (-.371f+v*.215f)*L);
        };
        M m(b.id%2?rgb(139,90,53):rgb(151,129,96),LINEN,426);
        for(int i=0;i<nx;i++)for(int j=0;j<nz;j++){
            float a=i/float(nx),c=(i+1.f)/nx,d=j/float(nz),e=(j+1.f)/nz;
            g.quadUV(P(tarp(a,d)),P(tarp(c,d)),P(tarp(c,e)),P(tarp(a,e)),m,
               a*1.84f,d*L*.214f,1.84f/nx,L*.214f/nz);
        }
        if(quality)for(float v:{.16f,.47f,.81f}){
            twine([&](float t){return tarp(t,v)+Y*.011f;},16,.029f,line);
        }
    }
    void fenders(){
        if(!quality)return;
        for(int side:{-1,1}){
            int count=b.rig==PULLING?1:2;
            for(int i=0;i<count;i++){
                float t=i?.451f:-.513f;
                V p=shell(t,.815f,side)+X*(side*.139f);
                p.z+=.033f*sinf(s*2.8f+i+side);
                float a=.047f*cosf(s*1.93f+side);
                V d(.742f*a,.388f,.042f);
                rod(p-d*.5f,p+d*.5f,.093f,hemp,9,.08f);
                cord(shell(t,1,side),p+d*.5f,.022f,.041f,line);
                for(float j:{-.31f,.31f})rod(p+d*j-Y*.021f,p+d*j+Y*.021f,.098f,line,8);
            }
        }
    }
    V helm()const{
        int side=b.rig==PULLING?1:-1;
        V pin=shell(-.682f,.98f,side)+X*(side*.086f);
        V d=un(V(.28f*side,-.61f,-.84f+.037f*sinf(1.92f*s)));
        return pin-d*1.036f;
    }
    void tiller(){
        if(b.rig!=SQUARE&&b.rig!=PULLING)return;
        int side=b.rig==PULLING?1:-1;
        V pin=shell(-.682f,.98f,side)+X*(side*.086f);
        V d=un(V(.28f*side,-.61f,-.84f+.037f*sinf(1.92f*s)));
        float reach=rail*2.264f;
        V a=pin-d*1.036f,p=pin+d*(.67f*reach),q=pin+d*reach;
        rod(a,p,.052f,spar,7,.062f);
        V width=un(cross(d,X));
        plank((p+q)*.5f,X*.069f,width*.318f,q-p,oak);
        rod(a,a-X*((b.rig==PULLING?.83f:1.625f)*side),.038f,oak,7);
        cord(pin-X*.193f,pin+X*.195f,.036f,.067f,line);
    }
};
}
