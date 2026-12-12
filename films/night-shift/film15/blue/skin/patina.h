#pragma once
namespace cetus {

// A few healed groups of score lines. These are physical coordinates on
// the moving hide. Smooth edge filtering keeps a millimetre-wide streak
// from sparkling as it becomes smaller than a sample at the camera.
struct Wear{
    float salt=0,coal=0,burnished=0,relief=0;
};
struct Strokes{
    float x,y,px,warp,grain;
    float operator()(float ax,float ay,float bx,float by,float bow,
                  float width,float opacity,int count=1,float spacing=0)const{
        float pad=abs(bow)+width*2+abs(spacing)*count+px;
        if(x<min(ax,bx)-pad||x>max(ax,bx)+pad||y<min(ay,by)-pad||y>max(ay,by)+pad)return 0;
        float dx=bx-ax,dy=by-ay,l=sqrtf(dx*dx+dy*dy);
        float q=((x-ax)*dx+(y-ay)*dy)/(l*l);
        if(q<-.051f||q>1.036f)return 0;
        float v=((y-ay)*dx-(x-ax)*dy)/l;
        v-=bow*(4*q*(1-q))+.0034f*warp+.00134f*grain;
        float mask=0;
        for(int i=0;i<count;i++){
            float d=v-spacing*i*(1+.134f*q+.029f*i)-.00129f*cosf(13.1f*q+4.f*i);
            float t=q+.051f*i;
            float fade=ss(-.021f,.127f,t)*ss(.994f,.716f,t);
            float w=width*(1+.20f*sinf(17.8f*q+i*1.71f)+.38f*warp)*(.57f+.43f*fade);
            float a=sqrtf(w*w+px*px*.648f);
            float f=ss(a*1.6f,a*.25f,abs(d))*w/a;
            mask=max(mask,f*fade*(.71f+.23f*cosf(i*4.39f)+.15f*grain));
        }
        return mask*opacity;
    }
};
// A healed attachment leaves an incomplete pigment ring. The old animal
// carries both pale mineral rings and blue-black melanised impressions.
inline void spots(Wear&w,float u,float v,float size,int seed,float chance,
                  float pixel,float broken,float grit,bool pale){
    if(pixel>size*.221f)return;
    float x=u/size,y=v/size;
    int i=int(floorf(x)),j=int(floorf(y));
    U code=key(i,j,seed);
    if(hash(code)>chance)return;
    float dx=x-i-.221f-.554f*hash(code+11);
    float dy=y-j-.224f-.553f*hash(code+51);
    if(abs(dx)>.206f||abs(dy)>.206f)return;
    float radius=.042f+.138f*sq(hash(code+841));
    float ax=dx/radius,ay=(dy+dx*(.567f*hash(code+7)-.286f))/radius;
    ay*=.858f+.689f*hash(code+439);
    float rr=ax*ax+ay*ay;
    if(rr>2.62f)return;
    float d=sqrtf(rr)+.347f*broken+.193f*grit;
    float lod=ss(2.91f,.249f,pixel/(radius*size));
    float strength=(.24f+.76f*sq(hash(code+91)))*lod;
    float rim=ss(.473f,.096f,abs(d-.931f));
    float centre=ss(1.015f,.537f,d);
    float relic=strength*rim*ss(-.231f,.462f,broken+.71f*grit+.105f);
    float pit=strength*centre;
    w.salt=max(w.salt,pale?relic*.407f:relic*.223f);
    w.coal=max(w.coal,pit*(pale?.618f:.29f)+.283f*relic);
    w.relief+=strength*(rim*.24f-centre*.107f);
}
inline Wear weather(Part part,V q,int side,const Pose&p,int seed,float u,float v,
                    float pixel,float field,float wrinkle,float coast,float grain,float pore){
    Wear w;
    float age=p.mode==CALF?.146f:p.live()?.41f:1.f;
    float warp=(coast-.5f)+.64f*(wrinkle-.5f);
    float fleck=grain-.5f+.51f*(pore-.5f);
    float small=ss(.013f,.0011f,pixel);
    if(part==WING){
        float s=q.x,d=q.y;
        float wind=ss(.307f,.634f,s)*ss(.29f,.028f,d);
        float bleached=ss(.127f,.535f,s)*ss(.421f,.031f,d);
        float scar=ss(.571f,.732f,.329f*wrinkle+.338f*coast+.213f*grain+.12f*pore);
        float spot=ss(.585f,.751f,.481f*coast+.367f*grain+.152f*pore);
        float salt=ss(.49f,.668f,.59f*coast+.41f*wrinkle);
        // Leathery creases and colonies of dark freckles between knobs.
        float bruise=ss(.486f,.751f,.327f*field+.397f*wrinkle+.276f*coast);
        float around=ss(.246f,.017f,d)*(.67f+.33f*bell((s-.57f)/.106f));
        w.coal=.556f*bleached*scar+.37f*bleached*spot+.183f*bruise+
               .351f*around*salt+.173f*wind*ss(.525f,.87f,pore)*small;
        w.burnished=wind*(.41f+.46f*salt+.18f*small*spot)*(.599f+.43f*coast);
        float mottled=.321f+.564f*bleached;
        spots(w,u+.317f,v-.743f,.127f,seed+136,mottled*.8f,pixel,warp,fleck,true);
        if(small>.0f)spots(w,u+.641f,v+.311f,.049f,seed+548,mottled*.689f,pixel,warp,fleck,true);
        if(!p.live()&&s>.327f&&s<.866f){
            Strokes mark={s*4.31f,v,pixel,warp,fleck};
            float heals=mark(1.843f,-.052f,2.181f,.115f,.018f,.0038f,.438f,3,.0171f);
            heals+=mark(2.353f,.231f,2.631f,-.026f,-.021f,.0022f,.568f,2,.0141f);
            heals+=mark(2.591f,.071f,2.809f,.087f,.017f,.0041f,.395f);
            heals+=mark(2.882f,-.151f,3.319f,.066f,.012f,.0039f,.572f,3,.022f);
            w.coal+=heals;
        }else if(p.mode==MOTHER&&side>0){
            Strokes grazed={s*4.31f,v,pixel,warp,fleck};
            w.coal+=grazed(1.327f,-.418f,1.993f,-.591f,-.071f,.0073f,.63f,2,.022f);
            w.coal+=grazed(3.187f,-.031f,3.513f,.196f,.013f,.0047f,.44f);
        }
    }else if(part==TAIL){
        float s=q.x,achord=q.y;
        float wound=side<0&&!p.live()?bell((s-.718f)/.053f)*ss(.573f,.966f,achord):0;
        Strokes rake={s*2.46f,achord*1.23f,pixel,warp,fleck};
        if(side<0&&!p.live()){
            w.salt+=rake(.617f,.883f,.786f,1.296f,.027f,.0061f,.488f,3,.034f)*(.396f+.62f*grain);
            w.salt+=rake(1.718f,1.261f,1.532f,.873f,-.017f,.0061f,.614f,2,.0174f);
        }else if(!p.live()){
            w.salt+=rake(1.418f,.897f,1.047f,1.275f,.019f,.0034f,.243f);
        }
        w.salt+=wound*(.21f+.51f*ss(.225f,.754f,coast));
        w.burnished=.427f*ss(.744f,.996f,achord);
        spots(w,u,v,.156f,seed+194,.37f,pixel,warp,fleck,false);
    }else if(part==HIDE||part==KNOB||part==LID||part==SEAM){
        float x=q.x,a=abs(q.y);
        float snout=ss(-2.214f,-4.796f,x)*ss(.463f,1.478f,a)*ss(2.376f,1.817f,a);
        float mantle=ss(-3.746f,-2.498f,x)*ss(2.281f,1.362f,x)*ss(2.521f,1.359f,a);
        float pocket=ss(.334f,.638f,.406f*field+.594f*wrinkle);
        float abundance=.102f+.443f*snout+.23f*mantle;
        spots(w,u+.142f,v-.156f,.203f,seed+187,abundance*(.44f+.61f*pocket),pixel,warp,fleck,false);
        if(small>0)spots(w,u-.573f,v+.367f,.068f,seed+477,abundance*.371f,pixel,warp,fleck,false);
        Strokes marks={x,a,pixel,warp,fleck};
        float score=0;
        if(p.live()){
            if(p.mode==MOTHER){
                if(side>0)score+=marks(-2.721f,1.86f,-1.771f,1.367f,.061f,.008f,.49f,2,.039f);
                else score+=marks(1.282f,1.64f,1.791f,1.294f,-.041f,.012f,.567f);
            }
        }else if(x<-2.33f){
            if(side<0){
                score+=marks(-3.826f,1.125f,-3.381f,1.338f,.031f,.0038f,.209f,2,.022f);
                score+=marks(-3.337f,1.521f,-3.51f,1.346f,-.021f,.0025f,.146f);
                score+=marks(-3.171f,1.307f,-3.021f,1.353f,.014f,.0027f,.12f);
                score+=marks(-2.857f,1.227f,-2.663f,1.541f,.023f,.0033f,.191f);
                score+=marks(-5.584f,1.06f,-4.791f,1.411f,-.037f,.008f,.387f,2,.032f);
            }
            score+=marks(-5.994f,1.247f,-5.417f,1.328f,.019f,.0033f,.472f,2,.023f);
            score+=marks(-4.92f,1.272f,-4.612f,1.064f,.037f,.0043f,.463f);
            score+=marks(-4.229f,1.749f,-3.584f,1.847f,-.018f,.0059f,.247f,2,.038f);
            score+=marks(-6.22f,.835f,-5.467f,.462f,-.161f,.008f,.47f);
            float edge=ss(.176f,.042f,abs(a-1.77f))*ss(-3.074f,-4.567f,x);
            w.burnished=edge*.431f;
        }else{
            score+=marks(-1.882f,1.084f,-.751f,1.261f,-.037f,.0055f,.345f,2,.044f);
            score+=marks(-1.173f,1.37f,-.841f,1.131f,.029f,.011f,.234f);
            score+=marks(-.337f,.794f,.029f,.947f,.018f,.0047f,.417f,3,.027f);
            score+=marks(.376f,1.317f,1.457f,1.054f,.083f,.0064f,.324f);
            score+=marks(1.084f,1.161f,1.368f,1.059f,.022f,.0037f,.37f);
            score+=marks(2.421f,1.47f,3.087f,1.104f,.063f,.0061f,.353f,2,.063f);
        }
        w.salt+=score*(.22f+.43f*grain+.28f*coast)*(.24f+.73f*ss(.338f,.634f,coast+.276f*fleck));
        w.relief-=score*.185f;
        float chalk=ss(.631f,.79f,.56f*coast+.247f*grain+.193f*wrinkle);
        w.salt+=chalk*(.071f+.179f*snout+.096f*mantle)*(.34f+small*.66f);
        float eye=bell((x+3.076f)/.496f)*bell((a-1.504f)/.279f);
        w.salt*=1.f-.561f*eye;
        w.coal+=eye*.052f+.171f*snout*ss(.744f,.884f,pore)*small;
    }
    w.salt*=age;
    w.coal*=age;
    w.burnished*=age;
    w.relief*=age;
    return w;
}
}
