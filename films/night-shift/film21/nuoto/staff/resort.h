#pragma once
#include "regulars.h"

namespace staff::tribuna {
inline void Spectator::faceAndHair()const{
    h.face();
    const auto& q=h.q;float b=h.p.scale;
    V r=q.x*b,u=q.y*b,z=q.z*b;
    auto f=[&](float x,float y,float depth){return h.place({x,y,depth});};
    auto style=who.hair;
    bool scarf=style==SCARF||style==KERCHIEF;
    bool formal=style==PANAMA||style==BOATER;
    bool bob=style==BOB||style==COILS||style==KNOT;
    M dyeHair=scarf?trim:hair;
    float curl=style==COILS?.019f:bob?.012f:.004f;
    auto hairEdge=[&](float a){
        float c=cosf(a),s=sinf(a);
        float y=.033f+.081f*c-.046f*bell(c,.78f,.30f)+.010f*sin(3*a+phase);
        if(!lady)y+=.004f+.009f*c;
        if(style==BARE)y=.009f+.084f*c+.005f*sinf(5*a+phase);
        if(style==BOB||style==COILS)y-=.065f*sstep(.71f,.15f,c);
        if(style==PIXIE)y-=.033f*bell(c,.09f,.48f);
        if(style==KNOT)y+=.011f*s;
        if(scarf)y=-.013f+.099f*c;
        return min(.139f,y);
    };
    auto scalp=[&](float a,float v){
        float crown=style==BARE?.072f-.0171f*cosf(a)+.006f*sinf(5*a+phase):.1413f;
        float y=lerp(hairEdge(a),crown,v);
        float lobe=sinf(8*a+3.76f*v+phase);
        float brim=(.0108f+curl+.0041f*lobe)*sstep(1.f,.67f,v);
        if(style==BARE)brim*=.76f*sstep(.0f,.19f,v);
        V p=h.shell(a,y,brim);
        return p+u*((style==BARE?.001f:.0096f+curl+.0071f*cosf(3*a+phase)*(1-v))*v);
    };
    float a0=style==BARE?1.134f:0;
    k.field(k.n(10,14,21,28),k.n(4,5,7,11),
      [&](float t,float v){return scalp(lerp(a0,tau-a0,t),v);},
      [&](float a,float v,int i,int j){
          float colour=scarf&&j==2&&i%2?.81f:.89f+.17f*speck(i,j/2,id);
          return dyeHair*colour;
      },.19f,!a0);
    if(style==BARE&&k.level){
        // Grey tufts over both ears and three optimistic strands across
        // the crown. There is no plug of hair on top of a bald head.
        for(float s:{-1.f,1.f}){
            V tuft=h.shell(1.325f*s,.039f,.0084f);
            k.marble(tuft,V(.015f,.028f,.037f)*b,r,u,hair,14,8);
            for(int i=0;i<5;i++){
                float t=.038f+.0072f*i;
                V a=h.shell(s*1.063f,t,.002f),c=h.shell(s*1.99f,t-.023f,.012f);
                k.braid(a,h.shell(s*1.228f,t+.014f,.019f),
                        h.shell(s*1.764f,t+.009f,.021f),c,.00291f*b,.0012f*b,hair*(1+.071f*i),5);
            }
        }
        for(int i=0;i<3;i++){
            float d=i*.005f;
            k.braid(f(.095f,.085f-d,.051f),f(.088f,.135f,.041f+d),
                    f(.028f,.152f,.031f+d),f(-.023f,.130f,.031f+d),.00168f*b,.00092f*b,hair,8);
        }
    }
    if(style==WAVE||style==PIXIE||style==KNOT||style==BOB){
        float sign=id%2?1.f:-1.f;
        auto wave=[&](float a,float height){
            return f((a-.5f)*.191f*sign,.076f+.025f*sinf(pi*(a+.13f))+.013f*a+height,
                       .097f-.036f*sq(a*2-1)+.009f*(1-a));
        };
        k.tube({{wave(0,-.007f),.006f*b},{wave(.16f,0),.021f*b,.019f*b},
            {wave(.41f,.004f),.027f*b,.026f*b},{wave(.68f,0),.022f*b,.023f*b},
            {wave(.84f,-.015f),.014f*b,.009f*b},{wave(1,-.030f),.001f*b}},
            q.y,hair,k.level?20:13,1,.051f,.21f);
        if(k.level)for(int j=0;j<4;j++){
            float d=(j-1.5f)*.008f;
            k.braid(wave(.08f,d)+z*.013f,wave(.33f,d+.021f)+z*.031f,
                    wave(.70f,d+.009f)+z*.028f,wave(.94f,d-.023f)+z*.008f,.0016f,.00043f,hair*1.26f,5);
        }
    }
    if(style==COILS||style==BOB||style==KNOT){
        if(style==KNOT){
            k.marble(f(.003f,.117f,-.103f),V(.073f,.056f,.064f)*b,r,u,hair,15,11);
            k.ring(f(.003f,.104f,-.089f),r*.059f,z*.051f,.007f*b,trim,12);
        }else{
            int per=style==COILS?5:3;
            for(float s:{-1.f,1.f})for(int i=0;i<per;i++){
                float a=lerp(.5f,2.71f,i/(per-1.f))*s;
                float y=hairEdge(a)+.008f;
                V origin=h.shell(a,y,.014f);
                float radius=style==COILS?.033f:.037f;
                k.marble(origin,V(radius,radius*1.14f,radius*.91f)*b,r,u,hair*(.94f+.15f*speck(i,12,id)),12,7);
            }
        }
    }
    if(scarf){
        V knot=style==KERCHIEF?f(.060f,.134f,.055f):f(.076f,-.102f,.033f);
        k.marble(knot,V(.026f,.019f,.023f)*b,r,u,trim,12,8);
        for(float s:{-1.f,1.f}){
            V p=knot+r*s*.048f+u*(style==KERCHIEF?.028f:-.039f);
            k.tube({{knot,.011f*b},{mix(knot,p,.64f)+z*.009f,.021f*b,.009f*b},
                    {p,.012f*b,.006f*b},{p+r*.018f*s-u*.007f,.0004f*b}},
                    q.y,trim,12,1,.071f,.14f);
        }
        if(style==SCARF)for(float s:{-1.f,1.f}){
            k.braid(f(s*.114f,.032f,.016f),f(s*.140f,-.028f,.023f),
                f(s*.098f,-.131f,.119f),f(.055f,-.123f,.098f),.0121f*b,.0084f*b,trim,7);
        }
    }
    if(style==FLOPPY||formal||style==CLOCHE||style==CAP||style==VISOR){
        float radius=style==FLOPPY?.238f:formal?.174f:style==CLOCHE?.155f:.134f;
        float high=style==CLOCHE?.127f:style==FLOPPY?.092f:formal?.100f:.105f;
        float low=style==CLOCHE?.048f:style==FLOPPY?.086f:.071f;
        M straw=style==CLOCHE?trim:style==CAP?(id%2?coat:snow):style==VISOR?trim:
                  M(225,190,123,LINEN)*(1+.045f*cosf(phase));
        M ribbon=style==CLOCHE?coat:style==FLOPPY?trim:formal?navy:poppy;
        bool baseball=style==VISOR||style==CAP;
        auto rim=[&](float t,float v){
            float a=baseball?(2*t-1)*1.22f:tau*t;
            float x=lerp(.115f,radius,v),depth=lerp(.108f,baseball?.191f:radius,v);
            float drape=(style==FLOPPY?.017f:style==CLOCHE?.007f:.002f)*sinf(a*3+phase);
            float slope=(style==FLOPPY?-.023f:style==CLOCHE?-.032f:baseball?-.018f:-.007f);
            return f(sinf(a)*x,low+v*(drape+slope)+.011f*sinf(a+phase),cosf(a)*depth);
        };
        k.plane(k.n(13,19,24,32),k.n(2,3,5,6),rim,straw,.137f,!baseball);
        k.seam([&](float v){return rim(v,1.f);},k.n(14,19,28,36),.00361f*b,ribbon);
        if(style!=VISOR){
            k.plane(k.n(11,15,19,24),k.n(4,5,7,9),[&](float t,float v){
                float a=t*tau;
                float v1=style==CLOCHE||style==CAP?cosf(v*.5f*pi):1-.074f*v-.919f*sstep(.73f,1,v);
                float m=.136f*v1*(1-.073f*sstep(.09f,.67f,v));
                float top=low+high*(style==CLOCHE||style==CAP?sinf(v*pi*.5f):v);
                if(style==CAP)top+=.005f*sinf(6*a+.37f)*sinf(v*pi);
                return f(m*sinf(a),top+.008f*sinf(a+phase)*(1-v),m*cosf(a));
            },straw,.12f,true,.044f);
        }
        k.plane(k.n(11,15,19,24),1,[&](float t,float v){
            float a=t*tau,rad=style==VISOR?.135f-.004f*v:.140f-.0021f*v;
            return f(rad*sinf(a),low+.0012f+.0204f*v+.008f*sinf(a+phase)*(1-.131f*v),rad*cosf(a));
        },ribbon,.077f,true);
        if(style==CAP&&k.level){
            k.marble(f(0,low+high+.001f,0),V(.011f,.005f,.011f)*b,r,u,ribbon,12,7);
            for(int j=0;j<4;j++){
                float a=j*pi*.5f;
                k.seam([&](float t){
                    float m=.1377f*cosf(t*pi*.5f)*(1-.073f*sstep(.09f,.67f,t));
                    return f(m*sinf(a),low+high*sinf(t*pi*.5f)+.008f*sinf(a+phase)*(1-t)+
                         .005f*sinf(6*a+.37f)*sinf(t*pi)+.0012f,m*cosf(a));
                },6,.00147f*b,straw*.74f);
            }
        }
        if(style==FLOPPY||style==CLOCHE)
            for(float s:{-1.f,1.f})
                k.marble(f(-.135f,.094f,s*.023f-.018f),V(.012f,.019f,.031f)*b,u,z,ribbon,11,7);
        if(k.level&&style==FLOPPY)for(float v:{.25f,.621f,.86f})
            k.seam([&](float t){return rim(t,v)+u*.001f;},22,.00097f*b,straw*.77f);
    }
    if(who.glasses){
        bool dark=who.glasses==3;M frame=who.glasses==1?brass:M(66,41,31,LEATHER);
        for(float s:{-1.f,1.f}){
            V p=f(.052f*s,-.002f,.117f),x=unit(q.x-q.z*.235f*s+q.y*(dark?.167f*s:0));
            float w=(dark?.046f:.039f)*b,y=(dark?.0264f:.030f)*b;
            if(dark)k.marble(p,{w,y,.0051f*b},x,q.y,M(39,52,54,GLASS),12,9);
            k.ring(p,x*w,q.y*y,(who.glasses==1?.0022f:.0048f)*b,frame,k.n(9,13,17,23));
            V corner=p+x*(s*w);
            k.braid(corner,corner+r*(.021f*s),f(s*.124f,.006f,.043f),f(s*.119f,.005f,-.017f),
                   .0044f*b,.0022f*b,frame,5);
            if(dark){
                tri(corner-q.y*.007f*b,corner+r*(.013f*s)+u*.025f,corner-r*(.026f*s)+u*.024f,frame);
                line(corner-r*(.021f*s)+u*.009f+z*.003f,corner-r*(.034f*s)+u*.014f+z*.005f,.0017f*b,cream);
            }
        }
        k.braid(f(-.017f,.001f,.123f),f(-.009f,.008f,.148f),f(.009f,.008f,.148f),f(.017f,.001f,.123f),
               .00291f*b,.00291f*b,frame,5);
    }
    if(lady&&!child){
        for(float s:{-1.f,1.f}){
            V button=f(.122f*s,-.065f,-.001f);M gold=id%2?gild:snow;
            k.marble(button,V(.008f,.0091f,.009f)*b,r,u,gold,10,8);
        }
        k.seam([&](float t){float x=(t-.5f)*.077f;return h.at(x,h.mouth(x)-.0024f,.0054f);},8,.0036f*b,M(151,47,35,PAINT));
    }else if(!child&&(aged||id%5==1)){
        for(float s:{-1.f,1.f}){
            auto stripe=[&](float u){return h.at((.005f+.058f*u)*s,-.078f-.0064f*sinf(pi*u)-.0061f*u,.0056f);};
            k.braid(stripe(0),stripe(.32f),stripe(.71f),stripe(1),.0099f*b,.0037f*b,hair,6);
        }
    }
}
inline V Spectator::clothPoint(float a,float y,float margin)const{
    static constexpr V chest[]={
        {.155f,.112f,.112f},{.161f,.118f,.103f},{.142f,.118f,.094f},
        {.141f,.116f,.100f},{.147f,.121f,.102f},{.160f,.131f,.106f},
        {.177f,.143f,.117f},{.190f,.130f,.106f},{.201f,.113f,.091f},
        {.177f,.094f,.081f},{.087f,.071f,.068f},{.051f,.057f,.056f}
    };
    float s=sinf(a),d=cosf(a);
    V shape=through(chest,12,(y+.052f)/.554f);
    float nip=(lady?.021f:.005f)*bell(y,.128f,.084f);
    float detail=.0034f*sinf(8*a+31*y)*bell(y,.185f,.154f);
    float shapeFront=lady?.019f*bell(y,.307f,.067f)*bell(abs(s),.5f,.47f):.013f*bell(y,.167f,.146f)*(aged?1.f:.31f);
    float r=margin+detail;
    return body((shape.x-nip+r)*s,y,(d>0?shape.y+shapeFront+r:shape.z+r)*d+.014f*sstep(.29f,.47f,y));
}
inline void Spectator::dressTop()const{
    Fabric f=who.cut;
    bool frock=f==SUNDRESS||f==SHIFT,tailored=f==SUIT||f==COAT;
    bool tucked=!dress&&f!=SUIT&&f!=DUNGAREES;
    auto yoke=[&](float u,float v,float offset){
        float a=tau*u;
        float drop=frock?.096f:f==POLO?.028f:.012f;
        float top=.495f-drop*powf(max(0.f,cosf(a)),5.f);
        return clothPoint(a,lerp(tucked?.048f:-.042f,top,v),offset);
    };
    int nx=k.n(9,13,18,24),ny=k.n(9,12,16,22);
    k.field(nx,ny,[&](float u,float v){return yoke(u,v,0);},[&](float u,float v,int i,int j){
        M tone=coat;
        if(f==BAND&&j%2==1)tone=trim;
        if(f==RESORT&&i%3==0)tone=dye(coat,trim,.71f);
        if(f==KNIT&&j>ny-4)tone=dye(coat,trim,.16f);
        return tone*(.979f+.045f*speck(i,j,100+id));
    },.113f,true);
    V n=body(0,.403f,.019f),j=h.q(0,-.078f*h.p.scale,-.019f*h.p.scale);
    k.tube({{n,.072f*w,.079f*g},{mix(n,j,.31f),.071f*w,.070f*g},
       {mix(n,j,.66f),.059f*w,.064f*g},{j,.074f*w,.071f*g}},jacket.x,skin*.95f,16,1,.014f,.18f);
    if(frock||f==KNIT||f==BAND){
        k.seam([&](float t){return yoke(t,.997f,.0028f);},k.n(10,16,22,31),.0067f*g,trim);
        if(k.level&&frock){
            for(int i=0;i<9;i++){
                float a=lerp(-.49f,.49f,i/8.f);
                k.marble(clothPoint(a,.366f+.061f*sq(a/.49f),.005f),V(.0061f,.0061f,.0061f)*g,
                       jacket.x,jacket.y,M(247,228,189,IVORY),8,5);
            }
        }
        if(f==SUNDRESS&&(id%3!=1)){
            int n=k.level?16:7;
            for(int i=0;i<n;i++){
                float a=lerp(-1.32f,1.32f,speck(i,202,id)),y=lerp(.15f,.384f,speck(i,245,id));
                V p=clothPoint(a,y,.0061f);
                V dx=(jacket.x*cosf(a)-jacket.z*sinf(a))*.0082f*w,dy=jacket.y*.0079f*g;
                quad(p-dx,p+dy,p+dx,p-dy,trim);
            }
        }
    }
    if(tailored||f==LINEN_OPEN||f==POLO||f==RESORT){
        // Pin the linen insert and the two halves of the collar to the
        // actual chest. The visible points are cut on a bias, with a small
        // roll standing away from the shirt and a thread of piping.
        auto front=[&](float a,float y,float off=.0097f){return clothPoint(a,y,off);};
        M lining=tailored?M(240,230,197,LINEN):skin;
        M lapel=tailored?coat*.84f:f==POLO?trim:coat*1.07f;
        float plunge=f==POLO?.348f:tailored?.207f:.313f;
        float edge=tailored?.47f:.39f;
        k.plane(k.n(3,5,6,7),k.n(5,8,9,11),[&](float u,float v){
            return front((u*2-1)*(.015f+edge*v),lerp(plunge,.478f,v));
        },lining,.088f);
        for(float s:{-1.f,1.f}){
            if(tailored){
                auto turnback=[&](float u,float v){
                    float start=.004f+.285f*v,end=.026f+.662f*v;
                    float a=lerp(start,end,u);
                    float y=lerp(.185f,.391f,v)-u*.011f*v;
                    float rise=.017f+.0032f*sinf(u*pi)+.0032f*u;
                    return front(s*a,y,rise);
                };
                k.plane(3,k.n(4,6,7,9),turnback,lapel,.109f);
                k.seam([&](float v){return turnback(.024f,v)+jacket.z*.0011f;},
                       k.n(4,7,9,12),.00212f*g,coat*1.25f);
                if(k.level&&s>0){
                    V p=front(.787f,.312f,.010f);
                    V dx=unit(jacket.x*.751f-jacket.z*.659f),dy=jacket.y;
                    tri(p-dx*.029f,p+dy*.025f-dx*.004f,p+dx*.028f,snow);
                    tri(p-dx*.012f,p+dy*.021f+dx*.0162f,p+dx*.031f,trim);
                    line(p-dx*.039f,p+dx*.038f,.0034f*g,coat*.78f);
                }
            }
            auto collar=[&](float u,float v){
                float width=tailored?.689f:.635f;
                float from=lerp(tailored?.229f:.468f,.087f,v);
                float to=lerp(width,.529f,v);
                float a=lerp(from,to,u);
                float low=tailored?.405f-.007f*u:.341f+.065f*u;
                float y=lerp(low,.458f+.012f*u,v);
                float thickness=(tailored?.022f:.016f)+.0041f*sinf(pi*u)-.0037f*v;
                return front(s*a,y,thickness);
            };
            k.plane(3,k.n(3,5,6,7),collar,lapel,.061f);
            k.seam([&](float v){return collar(.017f,v)+jacket.z*.0013f;},
                    k.n(3,5,7,9),.0019f*g,tailored?coat*1.11f:lapel*.79f);
            if(tailored)line(collar(.381f,0),collar(1.f,0),.0019f*g,coat*.681f);
        }
        if(f==SUIT||f==COAT){
            M stock=f==COAT?dye(trim,snow,.39f):trim;
            V knot=front(0,.427f,.023f);
            k.marble(knot,{.018f*w,.019f*g,.010f*g},jacket.x,jacket.y,stock,16,9);
            k.plane(3,k.n(4,6,8,10),[&](float u,float v){
                float r=lerp(.122f,.055f,v);
                return front((u*2-1)*r,.222f+.202f*v-.018f*(1-v)*sinf(pi*u),
                             .0178f+.0021f*sinf(pi*u));
            },stock,.068f);
        }
        if(k.level){
            for(int j=0;j<(tailored?2:3);j++){
                float y=.135f+.051f*j;
                k.marble(front(.037f,y,.009f),V(.0064f,.0066f,.0045f)*g,jacket.x,jacket.y,tailored?brass:snow,9,6);
            }
            if(!tailored)k.seam([&](float v){return front(.112f,.103f+.203f*v,.0057f);},
                              7,.0016f,coat*.74f);
        }
    }
    if(f==DUNGAREES){
        k.plane(5,5,[&](float u,float v){return clothPoint((u*2-1)*.97f,.019f+.277f*v,.007f);},cloth);
        for(float s:{-1.f,1.f}){
            k.plane(2,5,[&](float u,float v){return clothPoint((.60f+.31f*v+.210f*(u-.5f))*s,.275f+.191f*v,.008f);},cloth);
            k.marble(clothPoint(.629f*s,.281f,.011f),V(.011f,.011f,.006f)*g,jacket.x,jacket.y,gild,10,6);
        }
    }
    if(tucked){
        M leather=who.bottom==INK?M(89,53,36,LEATHER):M(102,60,36,LEATHER);
        k.tube({{lap(0,-.067f,-.004f),.116f*w,.076f*g},
                {lap(0,-.016f,.003f),.160f*w,.115f*g},
                {body(0,.049f,.003f),.156f*w,.133f*g},
                {body(0,.081f,.001f),.151f*w,.122f*g}},
                jacket.x,cloth,22,1,.033f,.153f);
        k.plane(k.n(9,14,18,24),2,[&](float u,float v){
            return clothPoint(tau*u,.068f+.028f*v,.0121f);
        },leather,.061f,true);
        if(k.level){
            V p=clothPoint(-.025f,.082f,.018f);
            rect(p,jacket.x*.023f*w,jacket.y*.013f*g,brass);
            rect(p+jacket.z*.002f,jacket.x*.017f*w,jacket.y*.009f*g,leather);
        }
    }
    if(dress||f==DUNGAREES){
        M ribbon=f==DUNGAREES?cloth:trim;
        k.plane(k.n(10,16,18,24),2,[&](float u,float v){
            return clothPoint(tau*u,.073f+.043f*v,.0109f);
        },ribbon,.063f,true);
        V clasp=clothPoint(.054f,.095f,.018f);
        box(clasp,jacket.x*(.024f*w),jacket.y*(.018f*g),jacket.z*.0037f,brass);
        if(k.level){
            rect(clasp+jacket.z*.004f,jacket.x*(.0171f*w),jacket.y*(.011f*g),ribbon);
            line(clasp+jacket.z*.0044f,clasp+jacket.z*.0044f+jacket.x*.019f*w,.00226f*g,gild);
            for(float s:{-1.f,1.f})
                k.seam([&](float v){return clothPoint(.69f*s,.075f+.04f*v,.014f);},3,.0037f*g,coat);
        }
    }
}
} // namespace staff::tribuna
