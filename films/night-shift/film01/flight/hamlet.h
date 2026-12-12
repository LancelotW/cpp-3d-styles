#pragma once
#include "island.h"
inline float coastEdge(float z){
    return -304.f-151.f*(noise(z*.0027f,3,261)-.44f)-78.f*(fb(z*.00871f,8,452)-.5f)+39.f*(noise(z*.032f,2,918)-.55f);
}
#include "skerries.h"
struct Settlement{
    Stage&g;const Action&act;
    void house(V p,float yaw,float w,float h,float l,int seed,bool powered){
        Axis tr(p,yaw);Unit b{g,tr};
        RNG r(seed);
        V paint[]={rgb(120,39,41),rgb(164,81,51),rgb(202,160,85),rgb(43,85,97),rgb(201,197,165),rgb(90,116,118),rgb(96,122,123)};
        M wall(paint[r.i(7)],SIDING,seed),roof(rgb(67,75,87),ROOFS,seed,r(.14f,.78f)),trim(rgb(205,201,181)),smoke(rgb(39,42,46));
        float a=r(.265f,.46f)*w;
        b.box(V(0,h*.5f-1.32f,0),V(w,h+2.64f,l),wall);
        for(float d:{-1.f,1.f}){
            float z=d*l*.5f;
            b.tri({-.5f*w,h,z},{.5f*w,h,z},{0,h+a,z},wall);
            b.quad({0,h+a+.11f,-l*.5f-.34f},{0,h+a+.11f,l*.5f+.34f},{d*(.5f*w+.32f),h-.105f,l*.5f+.34f},{d*(.5f*w+.32f),h-.105f,-l*.5f-.34f},roof);
            b.line({d*(.5f*w+.32f),h-.133f,l*.5f+.34f},{d*(.5f*w+.32f),h-.133f,-l*.5f-.34f},.154f,trim);
        }
        b.box({w*.23f,h+a,2.1f},{.41f,1.47f,.54f},smoke);
        int rows=h>4.5f?2:1;
        for(int f=0;f<4;f++){
            float d=(f&1)?1:-1;
            V outward=(f<2?X:Z)*d,right=cross(Y,outward);
            float half=.5f*(f<2?w:l),side=f<2?l:w;
            if(dot(g.cam.p-p,tr.rot(outward))<half)continue;
            int n=max(1,int(side*.328f));float u=side/n;
            for(int k=0;k<n;k++)for(int j=0;j<rows;j++){
                V q=outward*(half+.03f)+right*((k+.487f)*u-.5f*side)+Y*(h-1.37f-2.43f*j);
                bool on=(powered&&r.test(.533f))||r.test(.003f);
                V light=on?mix(V(1,.382f,.133f),V(1,.698f,.42f),r())*r(.27f,1.43f):V(.005f,.012f,.02f);
                b.face(q,right*1.42f,Y*1.57f,trim);b.face(q+outward*.037f,right*1.294f,Y*1.40f,M(0,LIGHT,0,0,0,light));
                if(on)b.dotlight(q+outward*.071f,light*2.841f,.301f,.71f);
            }
        }
    }
    void fishing(){
        bool on=act.take==HORIZON;
        HarbourWorks town{g,on};town.coast();town.street();
        for(int k=0;k<6;k++)for(int i=0;i<214;i++)for(int d:{-1,1}){
            RNG r(81741+i*37+k*846+d*34605);
            float z=-3363.f+20.07f*i+6.07f*d+r(-3.06f,3.06f);
            float x=laneX(z,k)+d*r(10.1f,16.13f);
            float density=noise(z*.00231f,k*.164f,167);
            if(x>coastEdge(z)-12.f||r()>.48f+.43f*ss(.27f,.76f,density)-.065f*k||
                (k>0&&noise(z*.00162f,k*1.41f,519)<.236f+.056f*k))continue;
            V p(x,terraceAt(x,z),z);
            if(!g.visible(p,23.f))continue;
            float w=r(6.56f,10.311f),h=r.test(.642f)?r(3.18f,4.32f):r(5.22f,6.826f),l=r(9.671f,14.154f);
            float yaw=atan2f(laneX(z+8.f,k)-laneX(z-8.f,k),16.f)+r(-.18f,.18f);
            if(r.test(.23f))yaw+=PI*.5f;
            house(p-Y*.336f,yaw,w,h,l,r.word()&0x7fffffff,on);
            town.drive(p+Y*.512f,town.lanePt(k,z+r(-3.9f,3.9f),0,.421f),r(2.11f,4.22f),r.word());
            if(r.test(.274f))house(p+V(-d*4.51f,.038f,6.91f),yaw,3.24f,2.321f,4.22f,r.word()&0x7fffffff,false);
        }
    }
    void runway(){
        float end=781.f;
        for(int j=-18;j<144;j++){
            float z=j*6.f;
            if(!g.visible({0,0,z},205.f))continue;
            for(int i=-20;i<20;i++){
                float x=i*9.f;
                auto pt=[&](float x,float z){
                    float d=min(min(124-abs(x-.03f*z),z+63.f),end-z);
                    float outside=ss(21,78,abs(x));
                    float elev=(noise(x*.018f,z*.032f,53)-.69f)*4.2f*outside;
                    float cliff=(noise(x*.091f,z*.14f,123)-.5f)*18.f+38.f*(noise(x*.0151f,z*.0123f,63)-.5f);
                    return V(x,elev-22.5f*ss(3.f,-23.86f,d+cliff),z);
                };
                V p=pt(x,z),q=pt(x+9,z),r=pt(x+9,z+6),s=pt(x,z+6);
                g.quad(p,q,r,s,M(rgb(123,146,158),GROUND,135));
            }
        }
        for(int d:{-1,1}){
            for(int j=-3;j<301;j++){
                float z=j*2.61f;
                if(d==1&&z>335&&z<453)continue;
                if(!g.visible({d*16.f,.12f,z},14.5f))continue;
                for(int i=0;i<8;i++){
                    auto pt=[&](int k,int j){
                        float z=j*2.61f+noise(k,j,24)*.726f;
                        float x=d*(15.81f+.91f*k+noise(2,z*.217f,873)*.96f);
                        float h=(.173f+.74f*fb(x*.762f,z*.441f,89))*ss(.5f,2.32f,k)*ss(7.3f,3.67f,k);
                        return V(x,h-.046f,z);
                    };
                    g.quad(pt(i,j),pt(i+1,j),pt(i+1,j+1),pt(i,j+1),M(rgb(158,180,196),ICE,47));
                }
            }
            for(int i=0;i<28;i++){
                V p(12.28f*d,.184f,i*28.f);
                g.box(p,V(.053f,.367f,.053f),M(rgb(159,111,30)));
                g.ell(p+Y*.18f,V(.067f,.084f,.067f),M(rgb(113,125,126)),8);
            }
        }
        house({46.f,.08f,429.4f},-.071f,12.26f,5.48f,26.7f,1946,false);
        house({59.8f,.01f,392.1f},.017f,17.4f,6.5f,28.5f,412,false);
        for(int i=0;i<14;i++){
            float x=61.f+74.f*h(i,74),z=213.f+i*31.f;
            house({x,-.6f,z},.73f*h(i,51),9.7f,5.21f,14.f,7354+i,false);
        }
    }
};
inline V atlantic(V dir,V p,float d,float t){
    float k=p.x*.74f+p.z*.68f,l=p.z*.74f-p.x*.68f;
    float z1=fb(k*.021f-t*.09f,l*.0041f,418);
    float z2=fb(k*.121f-t*.39f,l*.064f+z1*1.1f,241);
    float fine=noise(k*.611f-t*.85f,l*.27f+z2*2.9f,813);
    float swell=(z1-.47f)*.58f+(z2-.48f)*.62f+(fine-.5f)*.248f*ss(2200,126,d);
    float elevation=abs(dir.y)+swell*.21f;
    float west=ss(.43f,.97f,dot(dir,V(-.56f,0,-.83f)));
    float glint=ss(.26f,.0f,elevation)*(.17f+.39f*west);
    V c=mix(rgb(19,33,51),rgb(103,139,160),sat(.286f+swell*.86f));
    V rim=mix(rgb(146,164,174),rgb(199,160,146),west);
    c=mix(c,rim,glint);
    c+=rim*(ss(.21f,.40f,swell)*(.39f+.43f*west));
    if(d<1730){
        float chop=noise(k*1.087f-t*1.14f,l*.359f+z2*3.31f,479);
        float riffle=noise(k*2.126f-t*2.78f,l*.899f-z1*4.15f,915);
        float face=.54f*chop+.29f*riffle+.17f*z2;
        float shoal=p.x-coastEdge(p.z);
        float roll=ss(21.3f,3.f,abs(shoal-4.1f-5.4f*noise(p.z*.56f,t*.67f,179)));
        float foam=ss(.642f,.87f,.71f*face+.23f*fine+.26f*roll);
        c*=.78f+.27f*face+.11f*z1;
        c+=rgb(130,156,176)*foam*(.28f+.66f*roll)*ss(1610,338,d);
        if(shoal<132.f&&shoal>0){
            float z0=p.z+.024f*shoal*(chop-.5f);
            float light=ss(.732f,.941f,noise(z0*.156f,6.81f,111));
            c+=V(.417f,.178f,.054f)*(light*ss(.579f,.782f,face)*ss(124,18,shoal));
        }
    }
    return mix(c,rim,ss(700,4220,d)*.65f);
}
