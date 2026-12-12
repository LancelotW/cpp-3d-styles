#pragma once
#include "sculpture.hpp"
namespace pond {
namespace body {
// Transverse stations: length, half breadth, dorsal height, ventral height,
// and the cheek or lip break. The last five stations describe the muzzle.
inline constexpr Section stations[]={
 {{-66.2f, .04f,26.1f},26.0f,26.05f},
 {{-62.8f,14.2f,34.8f},14.1f,23.7f},
 {{-53.2f,26.1f,42.6f}, 7.0f,23.0f},
 {{-39.0f,34.4f,49.6f}, 3.7f,24.7f},
 {{-25.4f,38.6f,52.1f}, 3.2f,24.8f},
 {{ -8.8f,40.4f,51.9f}, 4.4f,25.7f},
 {{  6.8f,38.5f,50.6f}, 7.7f,27.6f},
 {{ 19.9f,36.3f,49.8f},11.3f,30.9f},
 {{ 32.3f,35.1f,51.1f},13.2f,30.8f},
 {{ 42.8f,32.9f,51.3f},15.1f,31.1f},
 {{ 51.4f,29.6f,49.8f},17.9f,32.2f},
 {{ 57.7f,24.8f,46.9f},20.6f,32.9f},
 {{ 62.3f,20.3f,44.4f},23.5f,33.4f},
 {{ 65.9f,13.8f,41.0f},27.4f,33.9f},
 {{ 67.9f, 7.4f,38.4f},31.4f,34.3f},
 {{ 68.7f, .05f,35.0f},34.8f,34.9f}
};
inline V model(const Life& a,float station,float theta,bool detailed) {
    Section st=sample(stations,16,station);
    const float x=st.a.x,w=st.a.y, top=st.a.z, bottom=st.r;
    float yMid=mix(st.b,mouth(x),pulse(11,24,x));
    float c=cosf(theta),sn=sinf(theta),ss=fabsf(sn),side=sn>=0?1.f:-1.f;
    float z=w*signPow(sn,.932f);
    float hi=pulse(-.14f,.4f,c), head=pulse(4.f,28.f,x),back=pulse(35.f,13.f,x);
    float height=signPow(c,c>0?.974f:.80f)*(c>0?top-yMid:yMid-bottom);
    float y=yMid+height;
    float xOut=x, yOut=y, zOut=z;
    if(c>.001f) {
        float orbit=puff((x-39.7f)*.077f)*puff((fabsf(z)-17.4f)*.122f);
        float crest=puff((fabsf(z)-.62f*w-1.37f*sinf(.17f*x))*.24f)*puff((x+9.f)/49.f);
        float sac=puff((x-12.1f)*.054f)*puff((fabsf(z)-.735f*w)*.17f);
        yOut+=hi*(8.7f*orbit+2.1f*crest+4.5f*sac+.56f*sinf(.15f*x+.5f*sn));
        zOut+=side*hi*(.56f*crest+1.3f*sac);
        yOut-=hi*(.71f+.34f*sinf(.17f*x))*puff(z/2.7f)*back;
        float wrinkle=puff((x-8.f+3.1f*sn)/2.6f);
        yOut-=hi*(.61f*wrinkle);
    }
    if(x>12.f) {
        float k=pulse(12,26,x);
        float incision=-1.09f*puff(height/.67f)+.36f*puff((height-1.48f)/.96f)-.15f*puff((height+1.81f)/.73f);
        float delta=k*incision*(1.f-.36f*pulse(66.4f,68.7f,x));
        zOut+=side*delta*std::min(1.f,ss*1.5f);
        xOut+=delta*pulse(45,69,x);
        float cheek=puff((height-4.2f)*.232f)*puff((x-38.f)/18.f);
        zOut+=side*1.2f*cheek;
        float lower=pulse(0,-7,height);
        xOut-=1.65f*lower*pulse(34,65,x);
        float flute=puff((x-55.f)*.096f)*puff((fabsf(z)-14.8f)*.209f)*hi;
        yOut+=flute*1.0f;
    }
    // Refill of the gular sac moves skin across the throat and out at the sides.
    float throat=puff((x-37.2f)*.047f)*pulse(.10f,-.64f,c);
    float breath=(1.8f*a.breathe+6.4f*a.call)*throat;
    yOut-=breath; xOut+=breath*.43f; zOut+=breath*.37f*sn;
    zOut+=sn*(.82f*a.breathe+2.26f*a.squat+1.4f*a.thump-1.6f*a.flight)*puff(x/37.f);
    yOut+=hi*back*(a.breathe*.61f+a.squat*1.4f+.94f*a.thump-a.flight*2.1f);
    yOut+=.58f*sn*puff((x+20.f)/26.f);zOut+=.79f*sinf(x*.09f)*pulse(-64.f,-54.f,x)*back;
    // The loose apron of skin that continues from the flank onto the
    // humerus and hip. Two shallow wrinkles turn underneath the chin.
    float v=puff((x-19.f-5.7f*c)/3.6f)*pulse(.3f,.92f,ss);
    zOut-=v*side*.61f;
    float root=pulse(.54f,.90f,ss);
    if(root>.002f){
        float shoulder=puff((x-10.7f+.18f*(yOut-22.f))*.088f)*puff((yOut-23.1f)*.097f);
        float hip=puff((x+38.6f-.19f*(yOut-25.f))*.064f)*puff((yOut-23.4f)*.073f);
        float scapula=(1.74f-.36f*a.flight+.62f*a.thump)*shoulder;
        float lumbar=(2.16f+.42f*a.kick-.24f*a.gather)*hip;
        float wrinkle=x-16.1f+.52f*(yOut-23.6f)+.57f*std::sin(yOut*.53f);
        float seam=1.1f*puff((wrinkle+2.3f)/1.96f)-.81f*puff(wrinkle/1.25f);
        float fillet=.48f*seam*puff((yOut-22.f)/10.2f);
        zOut+=side*root*(scapula+lumbar+fillet);
    }
    // The tympanum is a tensioned oval in the cheek, with a folded rim.
    if (x>16.f && x<34 && yOut>30.f && yOut<48.f && fabsf(zOut)>21.f) {
        float r=std::sqrt(sq((x-25.24f-(yOut-39.47f)*.19f)/5.51f)+sq((yOut-39.47f)/4.88f));
        float drum=.37f*puff((r-.89f)*7.1f)-.29f*puff((r-.37f)*1.8f);
        zOut+=side*drum;
    }
    V p(xOut,yOut,zOut);
    if(detailed) {
        float skin=wart(p+V(a.identity*43.f,0,0));
        float scale=(.21f+.84f*pulse(-.54f,.25f,c))*(1-.72f*pulse(36,65,x))*(1.f-.65f*head*puff(height/3.f));
        p+=norm(V(.92f*(pulse(43,68,x)-pulse(-41,-66,x)),c,sn))*(skin*scale);
    }
    if(c<0&&a.airborne()<.027f){
        V world=a.world(p);
        float yWorld=(world.y-a.floorAt(world))*1000.f/a.size;
        p.y+=std::max(.13f-yWorld,0.f)*.985f;
    }
    return p;
}
inline void trunk(Sculpt& sc){
    int v=sc.q(204,84,34),u=sc.q(216,84,32);
    sc.mesh(u,v,true,false,sc.material(Hide),[&](float s,float t){
        return model(sc.a,t*15.f,TAU*s,sc.lod>=1);
    });
}
inline V eyePoint(const Socket& e,float lon,int upper,float v){
    float b=e.aperture(lon,upper);
    float d=upper>0?1.75f:1.62f;
    float theta=b+(upper*d)*v;
    float edge=std::pow(std::max(.001f,cosf(lon)),.65f);
    float thick=.36f+.41f*puff((v-.105f)*19.f)+.37f*puff((v-.29f)*10.f)
               +.24f*puff((v-.46f)*13.f)-.16f*puff((v-.185f)*23.f);
    float bone=upper>0?1.39f*edge*puff((v-.48f)*3.56f):.47f*edge*puff((v-.40f)*3.5f);
    V p=e.at(lon,theta,8.79f+thick+bone);
    p+=e.H*(sinf(lon)*(1.8f*v));
    if(upper<0) p+=V(0,-4.3f,0)*pulse(.48f,1,v);
    if(upper>0) p-=e.F*(2.8f*pulse(.58f,1,v))+e.U*(4.6f*pulse(.53f,1,v));
    return p;
}
inline void eye(Sculpt& sc,int side) {
    Socket e(sc.a,side);
    int around=sc.q(54,32,15);
    const float span=PI*.5f-.0003f;
    sc.mesh(around,sc.q(32,16,8),false,false,sc.material(side>0?OrbitR:OrbitL),[&](float x,float y){
        float lon=(2*x-1)*span;
        float b=mix(e.aperture(lon,-1)-.011f,e.aperture(lon,1)+.011f,y);
        return e.at(lon,b,8.89f);
    });
    for(int half:{1,-1}){
        sc.mesh(around,sc.q(21,13,6),false,false,sc.material(half>0?Brow:Lid),[&](float u,float v){
            float lon=(2*u-1)*span;
            V p=eyePoint(e,lon,half,v);
            if(sc.lod>0)p+=norm(p-e.c)*(.46f*pulse(.05f,.45f,v)*wart(p));
            return p;
        });
        if(sc.lod>0) {
            sc.mesh(around,8,false,true,sc.material(Crease),[&](float u,float v){
                float lon=(2*u-1)*span,lat=e.aperture(lon,half),angle=TAU*v;
                float radius=(half>0?.234f:.178f)*(.34f+.66f*cosf(lon));
                V across=e.U*cosf(lat)-e.F*sinf(lat);
                return e.at(lon,lat,9.03f+radius*cosf(angle))+across*(radius*sinf(angle));
            });
        }
    }
    // Pterion and supraorbital fold, merging into the parotoid.
    sc.bean(e.c-e.F*4.8f-e.U*3.72f,e.H*14.67f,e.U*12.91f,e.F*10.5f,sc.material(Brow),sc.q(37,26,14),sc.lod>0?.67f:0);
}
inline void gland(Sculpt& sc,int side){
    float z=side;
    auto gland=sc.material(Gland);
    V X=norm(V(1,.082f,-.144f*z)),Z=norm(V(.09f,.59f,z)),Y=norm(cross(Z,X))*z;Z=norm(cross(X,Y))*z;
    sc.bean(V(13.f,44.03f,24.65f*z),X*19.1f,Y*9.46f,Z*7.91f,gland,sc.q(45,25,13),sc.lod?.93f:0.f);
    if(sc.lod==0)return;
    // Nostrils are an opening below a rolled crescent of skin.
    V point=model(sc.a,11.5f,.58f*z,true);
    V out=norm(V(.55f,.728f,.397f*z));
    V fore=norm(V(.76f,-.65f,.073f*z)),along=norm(cross(out,fore))*z;
    sc.mesh(sc.q(36,18,9),sc.q(15,9,4),true,false,sc.material(Snout),[&](float u,float v){
        float th=TAU*u;
        float r=.064f+v*.945f;
        float h=.13f+.66f*puff((r-.48f)*4.9f)-.54f*pulse(.49f,1.f,r)-.23f*cosf(th)*puff((r-.48f)*5.f);
        return point+fore*(2.2f*r*cosf(th))+along*(1.7f*r*sinf(th))+out*h;
    });
    sc.bean(point+out*.36f,fore*.86f,along*.59f,out*.26f,sc.material(Naris),sc.q(20,10,7));
}
inline void sculpt(Sculpt& sc) {
    if(sc.lod<0) {
        int u=sc.lod==-1?20:sc.lod==-2?14:10;
        int v=sc.lod==-1?18:sc.lod==-2?12:10;
        sc.mesh(u,v,true,false,sc.material(Hide),[&](float s,float t){
            return model(sc.a,t*15.f,TAU*s,false);
        });
        for(int sign:{-1,1}){
            Socket e(sc.a,sign);
            V o=e.c-e.F*2.96f;
            if(sc.lod>=-2){
                sc.bean(o-e.U*2.1f,e.H*13.79f,e.U*11.91f,e.F*10.51f,sc.material(Brow),sc.lod==-1?10:7);
                sc.bean(e.c+e.F*3.77f,e.H*8.76f,e.U*(7.1f-3.51f*e.blink),e.F*5.38f,sc.material(sign>0?OrbitR:OrbitL),sc.lod==-1?9:6);
            }else{
                sc.bean(o-e.U*1.4f,e.H*12.5f,e.U*12.1f,e.F*12.14f,sc.material(Brow),5);
            }
        }
        return;
    }
    trunk(sc);
    for(int s:{-1,1}) {gland(sc,s);eye(sc,s);}
}
}
}
