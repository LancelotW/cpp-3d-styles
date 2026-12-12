#pragma once
namespace foil {
// A flat seal at each end meets an asymmetric, air-filled pillow.
// Both skins share the outline, even at the point of maximum pressure.
inline V bagPoint(float u,float v,float crush,bool front){
    float x=u*2-1,y=v*2-1,ax=fabsf(x),ay=fabsf(y),sgn=front?1.f:-1.f;
    float corner=ss(.77f,.98f,ax),edge=ss(.66f,.99f,ay),pinch=ss(.34f,.96f,x)*gauss((v-.607f)*5.7f);
    float weld=ss(.872f,.919f,ay);
    float brim=ss(.967f,1.f,ay),delta=ss(.0f,1.f,crush);
    float t=1.f-ax*ax*ax*ax;
    float h=sat(1.f-powf(ay/.901f,5.4f));
    float inflation=sqrtf(max(.0f,t*h));
    float rim=sinf(v*pi)*sinf(v*pi);
    float X=x*(74.15f-5.35f*rim-1.13f*sinf(6.65f*v+1.16f))
           +1.67f*sinf(v*9.7f)+.89f*sinf(v*23+x*2)+corner*(.43f*sinf(v*62)+1.1f*sinf(v*36+x*3.f));
    float Y=y*109.32f+1.36f*sinf(4.25f*u+.77f)+edge*(1.24f*sinf(u*10.1f)+.69f*sinf(24.64f*u+2.61f*y))
           +brim*(.79f*zig(46.f*u)+.22f*sinf(133.f*u));
    X-=delta*pinch*(9.3f+3.33f*sinf(34*v)+1.64f*sinf(19*v));
    Y+=delta*pinch*(3.25f*sinf(34*v+2.76f*x)-4.77f);
    float bend=3.4f*sinf(u*4+v*5)+weld*(1.7f*sinf(11*u+2.4f*y)+.92f*sinf(22*u+y));
    bend+=corner*(1.21f*sinf(27.f*v-2.f*x)+.46f*sinf(42.f*v));
    bend+=delta*pinch*(4.5f*sinf(23*v-.49f)-4.2f);
    float border=.5f*(1.f-ay),tuck=ss(.049f,.083f,border)*ss(.277f,.09f,border);
    float cornerBuckle=0;
    if(border<.28f){
        // The surplus along the top and bottom seals has nowhere to go except
        // into oblique darts. The stress dies out towards the printed centre.
        for(int i=0;i<6;i++){
            float start=(i+.38f+.20f*sinf(2.5f*i+4*y))*(1.f/6.f);
            float run=(.67f-start*1.20f)+.17f*cosf(i*3.14f+sgn);
            float z=border-.048f;
            float centre=start+z*(run+.18f*sinf(17.3f*z+i))+z*.16f*delta;
            float breadth=.009f+.042f*z+.003f*sinf(i*5.3f);
            float df=(u-centre)/breadth;
            float lips=crest(df)-.8f*crest(df-1.43f);
            cornerBuckle+=(1.f-.52f*gauss((start-.5f)/.23f))*lips*tuck;
        }
    }
    float free=sinf(pi*u)*sinf(pi*v);
    X+=free*(.74f*sinf(11.4f*v+17.7f*u)+delta*2.74f*sinf(20.1f*v-9.4f*u));
    Y+=free*(.58f*sinf(21.8f*u+v*4.36f)+delta*1.49f*sinf(22.4f*u+3.98f*v));
    float ck=crushed(u*8.2f+v*1.7f+sgn,v*9.2f-u*3.12f+delta*pinch*.49f);
    float rumple=crushed(u*14.23f+v*2+sgn,v*17.4f+u*4.4f+pinch*delta*.63f);
    float bound=.23f+1.54f*corner+1.2f*edge+2.43f*pinch*delta;
    float w=1.2f*sinf(4.65f*u-8.45f*v)+.74f*sinf(u*8.3f+v*15.4f)+bound*(ck*4.23f+rumple*1.86f);
    // Ridges propagate away from a grip in competing directions.
    for(int i=0;i<5;i++){
        float s=i*.83f;
        float line=v-(.432f+.055f*i)-(1-u)*(.85f-.423f*i)+.021f*sin(11*u+s);
        float width=.019f+.0068f*cosf(s*8.f)+.022f*(1.f-u);
        w+=(1.f+4.f*delta)*ss(.20f,.91f,u)*(crest(line/width)-.85f*crest((line+width*1.44f)/width));
    }
    w+=cornerBuckle*4.71f;
    w+=delta*free*1.86f*sinf(17.f*u+19.f*v+.64f*ck);
    float crimp=zig(u*92.f)*.137f+.08f*sinf(v*2*pi*85.f);
    float Z=bend+sgn*(inflation*(33.4f+w-10.8f*pinch*delta)+.24f+crimp*weld+.48f*gauss((border-.041f)*254.f));
    return V(X,Y,Z);
}
inline void bag(World&w,float crush){
    for(bool front:{true,false}){
        auto&m=w.grid(184,206,CRISPS,[&](float u,float v){
            V pos=bagPoint(u,v,crush,front);
            return Vertex(pos,hex(0x048451),.82f,1.f);
        },!front);
        uvmap(m,front?1.f:-1.f);
    }
    // Rolled foil thickness at the four common margins.
    for(int k=0;k<4;k++){
        auto&m=w.grid(k&1?206:184,2,CRISPS,[&](float v,float amount){
            float x=k&1?float(k>1):v,y=k&1?v:float(k>1);
            V p=mix(bagPoint(x,y,crush,false),bagPoint(x,y,crush,true),amount);
            V dir(float((k&1)?2*x-1:0),float((k&1)?0:2*y-1));
            return Vertex(p+dir*(.075f*sinf(amount*pi)),hex(0x063d2f),.92f,.76f);
        },k>1);
        uvmap(m,-1.f);
    }
}
}
