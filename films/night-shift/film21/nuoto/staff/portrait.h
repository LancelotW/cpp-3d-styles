#pragma once
#include "chisel.h"

namespace staff {
struct Paintbox {
    M base{194,119,75,SKIN}, blush{186,77,49,SKIN}, dark{117,56,37,SKIN},
      pale{230,166,108,SKIN}, hair{58,42,33,HAIR};
    float breadth=1.f, length=1.f, jaw=1.f, hook=1.f, cheeks=1.f, age=1.f;
    float scale=1.f,youth=0;
};
struct Regard {
    float x=0,y=0,blink=0,brow=0,disapprove=0,purse=0,breath=0,smile=0;
};
struct Head {
    Carve k;
    Frame q;
    Paintbox p;
    Regard e;
    // Horizontal calipers measured from the line of the eye. The jaw
    // has a long, flat shelf, a pinched cleft and distinctly uneven jowls.
    static constexpr V shape[]={
       {.003f,.090f,.080f},{.034f,.113f,.043f},{.061f,.125f,.008f},
       {.082f,.124f,-.029f},{.093f,.111f,-.045f},{.096f,.109f,-.062f},
       {.099f,.113f,-.075f},{.102f,.115f,-.091f},{.106f,.114f,-.102f},
       {.110f,.112f,-.111f},{.116f,.112f,-.119f},{.122f,.111f,-.124f},
       {.124f,.104f,-.127f},{.122f,.103f,-.126f},{.123f,.108f,-.124f},
       {.125f,.112f,-.122f},{.124f,.113f,-.119f},{.122f,.109f,-.114f},
       {.118f,.104f,-.107f},{.110f,.093f,-.098f},{.097f,.079f,-.086f},
       {.077f,.060f,-.067f},{.048f,.036f,-.046f},{.002f,-.003f,-.007f}
    };
    static constexpr float bottom=-.1675f, top=.1416f;
    V section(float y)const{
        V s=through(shape,int(sizeof(shape)/sizeof(*shape)),(y-bottom)/(top-bottom));
        s.x*=lerp(p.jaw,1.f,sstep(-.147f,-.034f,y));
        // Keep the ears and brow line. Pull the chin back into the round of
        // a child's cheek, and soften the transition into the lower lip.
        float soft=p.youth*sstep(-.059f,-.146f,y);
        s.y-=.024f*soft;
        s.x+=.0061f*soft*bell(y,-.098f,.035f);
        return s;
    }
    float mouth(float x)const{
        float u=x/.044f;
        return -.0907f+.0079f*p.youth-.0047f*sq(u)*e.disapprove+(.0067f+.0051f*p.youth)*sq(u)*e.smile
               +.0011f*sinf(x*131.f)-.0015f*bell(x,.0007f,.006f)+.00095f*u;
    }
    float centre(float y)const{return -.0016f*sinf(31*y+.37f)-.0009f*sinf(63*y-.23f);}
    float carve(float x,float y)const{
        float a=abs(x),side=x<0?-1.f:1.f,eye=a-.051f-.00085f*side;
        float z=-.016f*bell(eye,.000f,.0345f)*bell(y,-.0015f,.0188f);
        z+=.0107f*bell(eye,-.003f,.040f)*bell(y,.025f+eye*.217f,.014f);
        z+=.007f*bell(a,.016f,.012f)*bell(y,.036f,.026f);
        z-=.009f*bell(a,.109f,.021f)*bell(y,.004f,.028f);
        z+=.0137f*p.cheeks*bell(a,.068f,.032f)*bell(y,-.030f-eye*.099f,.026f);
        z-=(.0136f*p.age-.005f*e.breath)*bell(a,.078f,.023f)*bell(y,-.078f,.031f);
        z+=.014f*e.breath*bell(a,.055f,.035f)*bell(y,-.067f,.032f);
        z-=.0043f*bell(a,.039f,.035f)*bell(y,-.121f,.015f);
        z-=.0033f*bell(a,.005f,.0065f)*bell(y,-.144f,.016f);
        z+=.0045f*bell(a,.020f,.022f)*bell(y,-.139f,.018f);
        // A single off-axis ridge runs from the glabella to a broad,
        // sunburned point, with a scrolled edge above the two nostrils.
        float centre=.0021f*sinf(40*y)+.00065f;
        float form=curve(y,{{-.082f,0},{-.075f,.005f},{-.0675f,.046f},{-.062f,.063f},
                         {-.053f,.068f},{-.043f,.062f},{-.025f,.051f},{-.003f,.036f},
                         {.014f,.022f},{.033f,.008f},{.052f,0}});
        float width=.0156f+.0065f*bell(y,-.056f,.0183f)+.0047f*bell(y,.021f,.021f);
        z+=p.hook*form*bell(x,centre,width);
        z+=.0186f*(1-.45f*p.youth)*bell(abs(x+.0012f),.024f,.0101f)*bell(y,-.057f,.0107f);
        z-=.0049f*bell(abs(x+.0012f),.033f,.004f)*bell(y,-.060f,.0138f);
        z+=.003f*bell(a,.0063f,.0032f)*bell(y,-.078f,.012f);
        float groove=abs(x+.001f)-(.032f-.36f*(y+.062f)+.005f*bell(y,-.082f,.017f));
        z-=.0061f*p.age*bell(groove,0,.0047f)*bell(y,-.085f,.026f);
        float d=y-mouth(x);
        z+=.0055f*bell(d,.0041f,.0037f)*bell(x,0,.033f);
        z+=.0098f*bell(d,-.0056f,.0057f)*bell(x,.000f,.030f);
        z-=.0035f*bell(d,-.0153f,.0051f)*bell(x,0,.026f);
        z+=e.purse*.0123f*bell(x,0,.023f)*bell(d,0,.012f);
        z+=.00073f*sinf(102*x+17*y)*sinf(28*x-32*y+.89f)+.00026f*sinf(331*x+40*y)*cosf(171*y+63*x);
        return z;
    }
    V model(float x,float y,float z=0)const{
        V s=section(y);float sinA=sat((x-centre(y))/s.x,-.99992f,.99992f);
        float t=sqrtf(max(0.f,1.f-sinA*sinA));
        return {x,y,lerp(s.z,s.y,.5f+.5f*t)+sstep(.015f,.69f,t)*carve(x,y)+z};
    }
    V place(V v)const{
        v.y+=.018f*p.youth*sstep(-.064f,-.169f,v.y);
        return q(v*V(p.breadth,p.length,1.f)*p.scale);
    }
    V at(float x,float y,float z=0)const{return place(model(x,y,z));}
    V lips()const{return at(-.0002f,mouth(0),.0007f);}
    float theta(float u)const{float a=(2*u-1)*pi;return a-.52f*sinf(a);}
    float height(float v)const{return lerp(bottom,top,v)+.010f*sinf(tau*v);}
    V shell(float a,float y,float margin=0)const{
        V s=section(y);float b=cosf(a),x=centre(y)+s.x*sinf(a);
        float z=lerp(s.z,s.y,.5f+.5f*b);
        if(b>.015f)z+=sstep(.015f,.69f,b)*carve(x,y);
        return place({x+margin*sinf(a),y,z+margin*b});
    }
    M skinAt(float x,float y,float a)const{
        float f=sstep(.05f,.74f,cosf(a)),d=abs(x);
        V col=p.base.rgb;
        col=mix(col,p.pale.rgb,.47f*bell(x,0,.10f)*bell(y,.064f,.055f));
        col=mix(col,p.dark.rgb,.34f*bell(y,-.129f,.045f));
        col=mix(col,p.blush.rgb,.62f*bell(d,.066f,.040f)*bell(y,-.036f,.032f));
        col=mix(col,p.blush.rgb,.81f*f*bell(x,-.001f,.030f)*bell(y,-.057f,.019f));
        col=mix(col,p.pale.rgb,.45f*f*bell(x,-.001f,.012f)*bell(y,-.017f,.034f));
        col=mix(col,p.dark.rgb,.60f*f*bell(d,.050f,.038f)*bell(y,-.001f,.023f));
        col=mix(col,p.dark.rgb,.33f*f*bell(d,.079f,.027f)*bell(y,-.075f,.032f));
        V whisker=mix(col,V(77,84,79),.32f*min(p.age,1.f));
        col=mix(col,whisker,.82f*f*sstep(-.091f,-.139f,y));
        col=mix(col,p.pale.rgb,.27f*bell(d,.016f,.024f)*bell(y,-.141f,.012f));
        col+=V(3.6f,3.2f,2.7f)*sinf(x*317+y*57+1.65f*sinf(x*27+y*61));
        return M(col*(x<0?.99f:1.008f),SKIN);
    }
    void block()const{
        k.field(k.n(10,22,45,136),k.n(9,17,33,103),
            [&](float u,float v){return shell(theta(u),height(v));},
            [&](float u,float v,int i,int j){
                float a=theta(u),y=height(v),x=centre(y)+section(y).x*sinf(a);
                return skinAt(x,y,a)*(.982f+.036f*speck(i,j,32));
            },.19f,true);
    }
    void eyelids(int side)const;
    void ears(int side)const;
    void brush()const;
    void face()const{
        block();brush();
        for(int j:{-1,1}){eyelids(j);ears(j);}
    }
};
inline void Head::eyelids(int side)const{
    float s=side;
    float lift=e.brow*(s<0?1.f:.06f);
    float half=s<0?.0304f:.0297f,x0=.0507f+.0014f*s,y0=.00020f+.00104f*s;
    float open=(1-e.blink)*(.97f-.23f*e.disapprove+.19f*lift+.18f*p.youth);
    float irisX=s*x0+.0128f*e.x-.0021f*s,irisY=y0+.0061f*e.y+.0004f;
    auto margin=[&](float u){
        float w=u*2-1;float arch=powf(max(0.f,1-w*w),.66f);
        float y=y0+w*(.0019f+.0034f*e.disapprove)+.0007f*arch;
        return V(s*(x0+half*w),y+(.0109f+.0025f*lift+.002f*w)*open*arch,y-(.0096f*open+.0008f)*arch);
    };
    auto glass=[&](float x,float y){
        float u=(x*s-x0)/half,b=(y-y0)/.0211f;V f=model(x,y);
        float z=lerp(.107f,.082f,.5f*u+.5f)+.0101f*(1-u*u)-.0078f*b*b;
        float lens=.00217f*bell(x,irisX,.0108f)*bell(y,irisY,.0108f);
        return place({x,y,max(f.z+.0012f,z)+lens});
    };
    auto pos=[&](float u,float v){
        V g=margin(u);float y=lerp(g.z,g.y,v);
        return glass(g.x,y);
    };
    if(k.level>=2){
        k.field(k.n(7,12,26,54),k.n(3,5,9,19),pos,[&](float u,float v,int i,int j){
            V f=margin(u);float y=lerp(f.z,f.y,v);
            float x=(f.x-irisX)/.01175f,r=(y-irisY)/.0127f;
            float d=sqrtf(x*x+r*r);
            float oc=.67f+.33f*sstep(1,.67f,v)*sstep(-.04f,.15f,v);
            if(d>1.04f)return M(V(233,215,178)*oc*(1-.25f*sq(u*2-1)),IVORY);
            if(d>.934f)return M(37,34,23,PAINT);
            if(d<.581f)return M(15,12,11,PAINT);
            float ring=.52f+.25f*sinf(43*atan2f(x,r))+.18f*speck(i,j,9);
            return M(mix(V(52,44,28),V(142,110,60),ring*oc),LACQUER);
        },.014f,false);
    }else if(k.level==1){
        k.plane(8,3,pos,M(228,212,179,IVORY));
        if(open>.075f){
            // Trim the iris against both moving eyelids. An ellipse perched
            // above the enamel would disappear abruptly halfway into a blink.
            k.field(9,2,[&](float u,float v){
                float a=tau*u,r=lerp(.00006f,.0117f,v);
                float x=irisX+cosf(a)*r,y=irisY+sinf(a)*r*1.08f;
                V b=margin(sat(.5f+.5f*(s*x-x0)/half));
                y=sat(y,b.z,b.y);
                return glass(x,y)+q.z*.00149f*p.scale;
            },[](float u,float v,int,int){
                return v<.5f?M(20,16,13,PAINT):M(61,44,29,LACQUER)*(.86f+.23f*cosf(tau*u));
            },.027f,true);
            float x=irisX-.0034f,y=irisY+.0034f;
            V b=margin(.5f+.5f*(s*x-x0)/half);
            if(y<b.y-.0004f&&y>b.z+.001f){
                V o=glass(x,y)+q.z*.0026f*p.scale;
                rect(o,q.x*.0018f*p.scale,q.y*.0017f*p.scale,M(255,246,220,IVORY));
            }
        }
    }else{
        k.plane(6,2,pos,M(216,196,162,IVORY));
        if(open>.42f)k.marble(glass(irisX,irisY),{.010f*p.scale,.0109f*p.scale*open,.0032f*p.scale},q.x,q.y,M(35,24,17,PAINT),12,9);
    }
    for(int j:{-1,1}){
        auto folded=[&](float u,float v){
            V m=margin(u);float y=j>0?m.y:m.z;
            float arch=powf(max(0.f,sinf(pi*u)),.50f);
            V start=glass(m.x,y)+q.z*(.00085f*p.scale);
            float x=m.x+.0048f*s*(u*2-1);
            float next=y+j*((j>0?.019f:.014f)*arch+.0022f);
            V end=at(x,next,-.0017f);
            V ridge=mix(start,end,.36f)+q.z*p.scale*((j>0?.0068f:.0046f)*arch+.0002f);
            return cubic(start,ridge,mix(start,end,.81f)+q.z*(.00041f*arch*p.scale),end,v);
        };
        if(k.level>=2){
            k.field(k.face(32),k.face(7,3),folded,[&](float u,float v,int i,int j2){
                return dye(p.dark,p.base,.16f+.81f*sstep(.05f,.72f,v))*(.98f+.047f*speck(i,j2,98));
            },.14f);
        }
        k.seam([&](float u){return folded(u,.019f)+q.z*.00029f;},k.face(27,6),p.scale*(j>0?.00136f:.00078f),j>0?M(61,33,25,PAINT):p.dark);
        if(k.level==3){
            k.seam([&](float u){return folded(.13f+.71f*u,.24f);},21,.00046f,p.pale);
            if(j<0){
                auto pouch=[&](float u,float lift){
                    float x=s*(x0-.0287f+.061f*u);
                    float y=y0-.0126f-.0112f*sinf(pi*(.08f+.84f*u))+.0029f*u+lift;
                    return at(x,y,.0007f);
                };
                k.seam([&](float u){return pouch(u,0);},18,.00071f,dye(p.dark,p.blush,.3f));
                k.seam([&](float u){return pouch(.10f+.62f*u,.0021f);},15,.00063f,p.pale);
            }
        }
    }
    if(k.level>=2&&open>.30f){
        float x=irisX-.0038f,y=irisY+.0026f;
        V bounds=margin(.5f+.5f*(s*x-x0)/half);
        if(y<bounds.y-.001f&&y>bounds.z+.001f){
            k.marble(glass(x,y)+q.z*.00069f,V(.00176f,.00163f,.0009f)*p.scale,q.x,q.y,M(255,236,202,IVORY),8,5);
        }
    }
    // The two brows are separate dyed pieces of horsehair. Only the
    // sign-side arch rises. On the last hold it sits above a hard stare.
    auto eyebrow=[&](float u,float h=0.f){
        float x=s*(.012f+.091f*u);
        float y=.020f+.0142f*u+.009f*sinf(u*pi)+.0016f*s-.0111f*sstep(.59f,1.f,u);
        y+=lift*(.009f+.011f*sinf(pi*u)+.0044f*u)-.0086f*e.disapprove*(1-u)+h;
        y+=p.youth*(.009f*(1-u)+.0015f*sinf(u*pi));
        return at(x,y,.0041f+.0014f*sinf(pi*u));
    };
    if(k.level<2){
        k.braid(eyebrow(0),eyebrow(.22f),eyebrow(.53f),eyebrow(1),
                (.0067f-.0021f*p.youth)*p.scale,.0024f*p.scale,p.hair,6);
        return;
    }
    float g=p.scale;
    k.tube({{eyebrow(.0f),g*.0024f,g*.0025f},{eyebrow(.092f),g*.0081f,g*.0082f},
      {eyebrow(.22f),.0091f*g,.0084f*g},{eyebrow(.46f),.0077f*g,.0071f*g},
      {eyebrow(.70f),.0069f*g,.007f*g},{eyebrow(.88f),.004f*g,.003f*g},
      {eyebrow(1),.0004f*g,.0005f*g}},q.y,p.hair*.88f,13,3,.04f,.22f);
    Roller t(8170+side);
    int count=k.n(0,0,8,74);
    for(int i=0;i<count;i++){
        float u=t(.021f,.907f),w=t(-.0066f,.0058f)*(1-u*.54f),h=t(.0034f,.008f);
        V a=eyebrow(u,w)+q.z*t(.0037f,.0079f)*g;
        V b=eyebrow(min(1.f,u+t(.065f,.18f)),w+.25f*h)+q.z*t(.0042f,.0093f)*g;
        M col=dye(p.hair,M(194,168,126,HAIR),sq(t())*.63f);
        k.braid(a,mix(a,b,.33f)+q.y*(h*g),mix(a,b,.67f)+q.y*(.59f*h*g),b,t(.00034f,.00085f)*g,.00014f,col,4);
    }
}
inline void Head::ears(int side)const{
    float s=side,g=p.scale;
    V a=unit(q.x*s*.81f-q.z*.63f),b=q.y,h=unit(q.x*s*.63f+q.z*.81f);
    V root=place({s*.119f,-.024f,-.011f});
    auto atEar=[&](float x,float y,float z){return root+(a*(x+.15f*y)+b*(y+.009f*x*s)+h*z)*g;};
    k.marble(root-h*.005f*g,V(.027f,.0437f,.014f)*g,a,b,dye(p.base,p.blush,.46f),22,13);
    if(k.level<2)return;
    auto carve=[&](float u,float v){
        float t=tau*u,sy=sinf(t),cx=cosf(t);
        float z=.0055f+.0111f*bell(v,.78f,.159f)-.010f*bell(v,.24f,.32f)-.0128f*sstep(.84f,1.f,v);
        return atEar((.027f+.0036f*sy)*v*cx,.044f*v*sy,z+.0013f*v*sinf(4*t)+.0036f*v*sy);
    };
    k.field(k.face(33),k.face(11),carve,[&](float,float v,int i,int j){
        return dye(p.dark,dye(p.base,p.blush,.31f),sstep(.1f,.86f,v))*(.97f+.07f*speck(i,j,37));
    },.19f,true);
    k.marble(atEar(-.006f,-.003f,.005f),V(.0081f,.0116f,.0043f)*g,a,b,p.dark*.64f,12,8);
    k.tube({{atEar(-.010f,-.021f,.005f),.0032f*g},{atEar(.003f,-.018f,.010f),.0055f*g},
             {atEar(.009f,-.009f,.010f),.0043f*g},{atEar(.007f,.006f,.009f),.0036f*g},
             {atEar(-.002f,.017f,.011f),.0028f*g},{atEar(-.006f,.029f,.011f),.0007f*g}},
             h,dye(p.base,p.blush,.22f),11,2,.02f,.17f);
    k.marble(atEar(-.012f,-.007f,.010f),V(.0065f,.0098f,.0064f)*g,a,b,p.base,13,9);
    k.marble(atEar(-.002f,-.035f,.004f),V(.012f,.0128f,.009f)*g,a,b,dye(p.base,p.blush,.36f),14,9);
}
inline void Head::brush()const{
    const float g=p.scale;
    for(int side:{-1,1}){
        float s=side;
        auto flank=[&](float u,float v){
            float x=s*(.011f+.0178f*u)-.0014f;
            float y=-.064f+.0045f*sinf((.87f*u+.04f)*pi)+.00059f*s;
            return at(x,y+.00252f*v*sqrtf(max(0.f,sinf(pi*u))),.0017f);
        };
        k.plane(k.face(12,5),k.face(4,2),[&](float u,float v){return flank(u,2*v-1);},p.dark*.50f,.11f);
        if(k.level<2)continue;
        k.seam([&](float u){return flank(u,.98f);},k.face(12),.00061f*g,p.blush);
        k.seam([&](float u){return flank(u,-1.03f);},k.face(12),.00041f*g,p.pale);
        auto fold=[&](float u,float margin){
            float y=-.058f-.050f*u,x=(.030f+.0176f*u+.0061f*sinf(u*2.62f))*s+margin;
            return at(x,y,.00091f);
        };
        if(p.age>.5f)k.seam([&](float u){return fold(.23f+.68f*u,0);},k.face(17),.00068f*g,dye(p.dark,p.base,.24f));
        if(k.level<3)continue;
        k.seam([&](float u){return fold(.38f+.42f*u,.0023f*s);},11,.00039f*g,p.pale);
        for(int j=0;j<3;j++){
            k.seam([&](float u){
                return at(s*(.081f+.025f*u+j*.0011f),-.0021f-j*.0025f-.011f*u+.0078f*u*j,.00066f);
            },9,.00046f,dye(p.dark,p.base,.34f));
        }
    }
    auto lip=[&](float u,float v){
        float x=(u-.5f)*(.088f-.034f*e.purse)-.00106f;
        float w=sqrtf(max(0.f,sinf(pi*u)));
        return at(x,mouth(x)+v*w,k.level==1?.0034f:.0018f);
    };
    if(k.level>=2){
        k.plane(k.face(32),k.face(6,3),[&](float u,float v){return lip(u,.0009f+.0058f*v);},dye(p.dark,p.blush,.53f),.21f);
        k.plane(k.face(32),k.face(6,3),[&](float u,float v){return lip(u,-.00071f-.0063f*v);},dye(p.blush,p.base,.39f),.15f);
    }
    k.plane(k.face(34,7),k.face(4,2),[&](float u,float v){
        return lip(u,(v-.5f)*((k.level==1?.0054f:.0033f)+.008f*e.purse));
    },M(69,31,24,PAINT),.18f);
    if(k.level<3)return;
    k.seam([&](float u){return lip(.26f+.39f*u,-.0057f);},17,.00048f,p.pale);
    for(int j=0;j<3;j++){
        auto worry=[&](float u,float dh){
            float x=(u-.5f)*(.092f+.014f*j);
            float y=.059f+.0082f*j+.003f*cosf(43*x+.34f*j)+.00091f*sinf(131*x-.44f*j);
            return at(x,y+dh,.00077f);
        };
        k.seam([&](float u){return worry(u,0);},21,.00043f,dye(p.base,p.dark,.44f));
        k.seam([&](float u){return worry(.18f+.51f*u,-.00131f);},15,.00032f,p.pale);
    }
    // The flecks are attached to the carved positive. No random numbers
    // depend on the animation clock, even on the turning cheek.
    Roller t(7049);
    for(int i=0;i<247;i++){
        float x=t(-.111f,.113f),y=t(-.149f,.083f);
        if(abs(x)>.9f*section(y).x||abs(x)<.021f||abs(y)<.024f)continue;
        float h=t(.0008f,.004f);V a=at(x,y,.00091f);
        M colour=dye(p.dark,p.pale,t(.10f,.87f));
        if(y<-.105f)colour=dye(M(66,58,52,PAINT),p.base,t(.29f,.84f));
        line(a,at(x+.25f*h,y+h,.00091f),t(.00018f,.00048f),colour);
    }
    for(int j=0;j<46;j++){
        float x=(j%2?-1.f:1.f)*t(.045f,.094f),y=t(-.066f,-.024f);
        V a=at(x,y,.00092f);
        float r=t(.00034f,.00131f);
        tri(a-q.y*r,a+q.x*(r*1.31f)+q.y*r,a-q.x*r,dye(p.dark,p.blush,t(.21f,.94f)));
    }
}
} // namespace staff
