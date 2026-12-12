#pragma once
#include "workshop.h"

namespace summer::tele {
// The breeze travels up the boardwalk, west to east. Shop awnings bow
// between their seams. Brass spreaders continue into the corner pockets.
inline float flutter(float u,float v,float seed,float t){
    return sinf(5.33f*u-1.27f*v+seed+2.89f*t)+.31f*sinf(13.1f*u-2.43f*v+.5f*seed+4.83f*t);
}
inline void canopy(const Workshop& a,Front f,float width,float reach,float drop,int gores,M cloth,
                   float seed,int tier=0,float skirt=.193f,bool frame=true){
    int sd=tier==2?4:tier?2:1,steps=tier==2?6:tier?4:2;
    float wave=a.t;
    auto shell=[&](float x,float v){
        float along=x*gores,b=along-floorf(along);
        float slump=sinf(b*piS)*sinf(piS*v)*.018f;
        float y=-v*drop-.092f*reach*sinf(piS*v)-slump;
        y+=sinf(piS*v)*flutter(x,v,seed,wave)*.0055f;
        return f.at((x-.5f)*width,y,reach*v);
    };
    for(int i=0;i<gores;i++){
        float begin=i/float(gores),end=(i+1.f)/gores;
        M m=(i%2?fr:cloth)*(.974f+.038f*grainS(i,int(seed*100.f)));
        for(int j=0;j<steps;j++)for(int k=0;k<sd;k++){
            float x=(i+float(k)/sd)/gores,x2=(i+float(k+1)/sd)/gores;
            float v=j/float(steps),w=(j+1.f)/steps;
            quad(shell(x,v),shell(x2,v),shell(x2,w),shell(x,w),m);
        }
        int seams=tier==2?9:tier==1?5:3;
        auto hem=[&](float x,float v){
            float u=along(begin,end,x),k=sqrtf(std::max(0.f,1-sqrS(2*x-1)));
            float q=flutter(u,v,seed,wave);
            return shell(u,1)-Y*(skirt*(.59f+.41f*k)*v)
                +f.f*(v*(.013f+.031f*sinf(u*8.1f+seed)+q*.019f)) +Y*(v*.007f*q);
        };
        for(int j=0;j<seams;++j){
            float x=float(j)/seams,y=float(j+1)/seams;
            quad(hem(x,0),hem(y,0),hem(y,1),hem(x,1),m);
            if(tier>0)line(hem(x,1),hem(y,1),.0058f,fr*.95f);
        }
        if(tier>0)stringer(steps,.0035f,[&](float v){return shell(begin,v)+Y*.0024f;},m*.83f);
    }
    if(frame){
        rod(f.at(-.5f*width,-drop-.017f,reach-.023f),f.at(.5f*width,-drop-.017f,reach-.023f),.019f,salt,7);
        for(float s:{-.5f,.5f}){
            V h=f.at(s*width,-drop-.018f,reach-.017f);
            rod(f.at(s*width,-drop-.324f,.004f),h,.014f,china,6);
            rod(f.at(s*width,-.022f,.002f),h,.016f,salt,6);
            if(tier>0)rod(h-f.r*.022f,h+f.r*.022f,.030f,brass,8);
        }
    }
}
// Six- and eight-panel signal flags on cotton halyards. The cut end is
// an actual swallowtail in the cloth profile, so it also casts that shape.
inline void pennon(const Workshop& a,V start,float height,V dir,float length,float depth,
                   int flag,float seed,bool gold=true){
    V p=start+Y*height,D=unit(dir),F=cross(Y,D);
    rod(start,p,.027f,.016f,salt,8);rod(p,p+Y*.056f,.023f,brass,7);
    if(gold)egg(p+Y*.062f,{.042f,.055f,.042f},brass,X,Y,8,5);
    V o=p-Y*.09f;
    auto pt=[&](float u,float v){
        float q=flutter(u,v*.65f,seed,-a.t);
        float x=u*(length*(flag==3?1-.28f*(1-std::abs(v*2-1)):1));
        float y=-depth*v-u*(.095f+.036f*q)+.038f*sinf(2.94f*u+2.19f*a.t+seed)*u;
        return o+D*(x*(.971f+.008f*q))+Y*y+F*((.081f*q+.071f*sinf(10*u-3.1f*a.t+.6f*seed))*u);
    };
    int N=12,P=6;
    for(int i=0;i<N;i++)for(int j=0;j<P;j++){
        float x=i/float(N),X=(i+1.f)/N,y=j/float(P),Y=(j+1.f)/P;
        M col;
        switch(flag){
            case 0:col=i<4?M(44,135,93,LINEN):i<8?fr:fragola;break;
            case 1:col=j==0||j==5?limone:i<3?fr:fragola;break;
            case 2:col=((j<3)^(i<6))?skyCloth:fr;break;
            case 3:col=j<2||j>3?fragola:fr;break;
            case 4:col=(i==2||i==3||i==8||i==9)?skyCloth:limone;break;
            default:col=(i+j>=7&&i+j<=10)?fr:skyCloth;break;
        }
        quad(pt(x,y),pt(X,y),pt(X,Y),pt(x,Y),col*(.992f+.019f*grainS(i,j,flag)));
    }
    stringer(N,.005f,[&](float u){return pt(u,0);},fr);
    stringer(N,.005f,[&](float u){return pt(u,1);},fr*.90f);
    V root=start+Y*(height*.27f);
    line(o-D*.015f,root-D*.079f,.006f,fr);line(root-D*.079f,root,.013f,brass);
}
inline void sunshade(const Workshop& a,V foot,float h,float size,M accent,float angle,
                     float lean,int detail,int seed,bool base=true){
    int n=detail>1?12:detail?8:6,gores=14;
    V right=horizontal(angle),across=cross(Y,right);V axis=Y*cosf(lean)+right*sinf(lean);
    V R=right*cosf(lean)-Y*sinf(lean);
    V hinge=foot+Y*(h-size*.70f),top=hinge+axis*(size*.70f);
    if(base){
        lathe(foot,Y,X,china,{{.218f,0},{.218f,.034f},{.187f,.055f},{.122f,.062f},{.071f,.115f},
              {.048f,.122f},{.040f,.161f},{.020f,.161f}},detail?16:10);
        rod(foot+Y*.105f,foot+Y*.139f,.052f,verde,n,false);
    }
    rod(foot+Y*.068f,hinge,.023f,oak,n,false);rod(hinge,top,.021f,salt,n,false);
    rod(hinge-Y*.071f,hinge+Y*.052f,.029f,brass,n);
    rod(hinge-across*.031f,hinge+across*.031f,.012f,steel,n);
    if(detail){
        V v=foot+Y*(h*.558f);rod(v,v+Y*.093f,.028f,shine,n,false);
        rod(v+Y*.043f,v+Y*.057f,.029f,brass,n,false);
    }
    auto ray=[&](float a){return R*cosf(a)+across*sinf(a);};
    auto shell=[&](float j,float x,float b){
        float q=(j+x)*turnS/gores+.06f*seed;
        float v=sinf(piS*x);
        float shimmer=flutter(q*.53f,b,seed,a.t)*.0028f;
        float r=b*(1.f-.016f*v);
        float d=.145f*b+.242f*b*b+.038f*b*v-.026f*b*(1-b)*v+shimmer*b*b;
        return top+(ray(q)*r-axis*d)*size;
    };
    // The valance and the canopy must share the same edge vertices.
    // Otherwise, from below, a line of sky can show through the join.
    int cols=detail>1?10:detail?6:4,rows=detail>1?6:detail?4:2;
    for(int i=0;i<gores;i++){
        M color=(i%2?fr:accent)*(.978f+.036f*grainS(i,seed,36));
        for(int k=0;k<cols;k++)for(int j=0;j<rows;j++){
            float x=float(k)/cols,y=float(k+1)/cols,v=float(j)/rows,w=float(j+1)/rows;
            quad(shell(i,x,v),shell(i,y,v),shell(i,y,w),shell(i,x,w),color);
        }
        auto skirt=[&](float x,float v){
            float q=(i+x)*turnS/gores+.06f*seed;
            float b=flutter(q*.4f,.52f,seed,a.t);
            float scallop=sqrtf(std::max(0.f,1-sqrS(2*x-1)));
            return shell(i,x,1)+size*v*(ray(q)*(.019f+.013f*b)-axis*(.061f+.099f*scallop-.009f*b));
        };
        int k=cols;
        for(int l=0;l<k;l++){
            float x=l/float(k),y=(l+1.f)/k;
            quad(skirt(x,0),skirt(y,0),skirt(y,1),skirt(x,1),color*.969f);
            if(detail)line(skirt(x,1),skirt(y,1),.0068f,fr);
        }
        if(detail){
            stringer(rows,.005f,[&](float u){return shell(i,0,u)+axis*.004f;},fr);
            stringer(rows,.007f,[&](float u){return shell(i,0,u)-axis*.012f;},salt*.91f);
            V A=shell(i,0,.505f)-axis*.018f,B=top-axis*(size*.501f);
            if(detail==2)rod(A,B,.0077f,nickel,5,false);else line(A,B,.009f,salt);
            if(detail==2){
                V v=shell(i,0,1);
                rod(v-axis*.038f,v+axis*.017f,.0102f,brass,6);
                stringer(6,.006f,[&](float x){return skirt(x,.77f);},color*.84f);
            }
        }
    }
    lathe(top,axis,across,china,{{.093f,-.019f},{.087f,0},{.049f,.019f},{.037f,.029f},
                    {.037f,.062f},{.014f,.081f},{0,.082f}},detail?14:8);
    rod(top+axis*.028f,top+axis*.052f,.04f,brass,n,false);
    if(detail){
        rod(top-axis*(size*.54f),top-axis*(size*.479f),.044f,brass,n);
        rod(top-axis*(size*.028f),top-axis*(size*.12f),.039f,shine,n);
    }
}
inline void deckchair(V p,float angle,M accent,int detail,int seed){
    Front f(p,horizontal(angle));V right=f.r;
    M timber=glaze(oak,salt,.45f+.29f*grainS(seed));
    auto slat=[&](V A,V B,float w,float h,M m){
        V mid=(A+B)*.5f;
        box(mid,right*(w*.5f),(B-A)*.5f,unit(cross(right,B-A))*(h*.5f),m);
    };
    for(float s:{-1.f,1.f}){
        float x=.319f*s;
        slat(f.at(x,.032f,.64f),f.at(x,1.175f,-.535f),.042f,.041f,timber);
        slat(f.at(x+s*.041f,.041f,-.615f),f.at(x+s*.041f,.513f,.356f),.038f,.043f,timber);
        slat(f.at(x-s*.036f,.182f,-.361f),f.at(x-s*.036f,.74f,-.087f),.036f,.039f,timber*.93f);
        V h=f.at(x,.407f,.231f);
        rod(h-right*(.019f*s),h+right*(.073f*s),.023f,brass,7);
        if(detail)for(int j=0;j<3;j++)f.block(x+s*.038f,.107f+.032f*j,-.481f+.066f*j,.045f,.037f,.023f,walnut);
    }
    for(auto b:{V{.35f,.479f,0},V{-.50f,1.137f,0},V{-.594f,.076f,0}})
        rod(f.at(-.352f,b.y,b.x),f.at(.352f,b.y,b.x),.024f,timber,7);
    auto sling=[&](float x,float u){
        V A=f.at(x,1.147f,-.509f),B=f.at(x,.675f,-.228f),C=f.at(x,.082f,.044f),D=f.at(x,.49f,.35f);
        return curve(A,B,C,D,u)-Y*(sinf(u*piS)*(.024f-.26f*x*x));
    };
    int n=detail?10:5;
    for(int j=0;j<9;j++){
        float x=-.293f+.586f*j/9,d=x+.586f/9;
        for(int k=0;k<n;k++){
            float u=k/float(n),v=(k+1.f)/n;
            quad(sling(x,u),sling(d,u),sling(d,v),sling(x,v),j%2?fr:accent);
        }
    }
    if(detail)for(float x:{-.294f,.294f})stringer(n,.006f,[&](float u){return sling(x,u);},fr);
    if(seed%3==1){
        V P=f.at(.068f,.368f,.018f);V side=unit(f.f*.28f+Y),longer=unit(cross(side,right));
        disc(P,right*.196f,longer*.175f,M(230,184,116,LINEN),18);
        lathe(P,side,right,crema,{{.111f,0},{.105f,.06f},{.091f,.089f},{0,.09f}},14);
        rod(P+side*.014f,P+side*.045f,.113f,.108f,cinnabar,12,false);
    }
}
} // namespace summer::tele
