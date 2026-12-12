#pragma once
#include "chisel.h"

namespace staff {
// A screen-printed enamel panel on a heavy cast foot. Each coloured
// separation has a slightly different register and thickness at the edge.
struct RulesPanel {
    Carve k;
    static constexpr float height=1.48f, width=1.16f, base=.616f;
    static constexpr float inkZ=9.119f;
    static constexpr V centre{2.94f,base+.5f*height,9.15f};
    static constexpr M blue{18,46,65,PAINT}, bermilion{202,45,32,PAINT},
                     shell{247,237,203,PAINT}, face{242,232,201,PAINT},
                     trim{35,74,87,PAINT}, under{106,80,49,BRASS};
    V point(float x,float y,float depth=0)const{return {centre.x+x,y,inkZ-depth};}
    V corner(float u,float margin,float depth)const{
        float d=u*4;int j=min(3,int(d));
        float x=j==0||j==3?1.f:-1.f,y=j<2?1.f:-1.f;
        float corner=.075f,arc=max(.009f,corner-margin);
        float a=(j+sat((d-j)*6))*pi*.5f;
        return V{centre.x+x*(width*.5f-margin-arc)+arc*cosf(a),
                 centre.y+y*(height*.5f-margin-arc)+arc*sinf(a),inkZ-depth};
    }
    void board()const{
        int cuts=k.n(3,4,7,13);
        auto outline=[&](float inset,float depth){
            std::vector<V> v;
            for(int j=0;j<4;j++)for(int h=0;h<=cuts;h++)
                v.push_back(corner((j+h/(6.f*cuts))/4.f,inset,depth));
            return v;
        };
        auto strip=[&](float ia,float da,float ib,float db,M m){
            auto a=outline(ia,da),b=outline(ib,db);
            for(size_t i=0,j=a.size()-1;i<a.size();j=i++)quad(a[j],a[i],b[i],b[j],m);
        };
        auto fill=[&](float d,float margin,M m){
            auto a=outline(margin,d);V c=point(0,centre.y,d);
            for(size_t i=0,j=a.size()-1;i<a.size();j=i++)tri(a[j],a[i],c,m);
        };
        fill(-.059f,.004f,trim*.78f);strip(.004f,-.059f,0,-.052f,trim);
        strip(0,-.052f,0,-.005f,trim*.69f);
        strip(0,-.005f,.004f,.0001f,trim);
        strip(.004f,.0001f,.013f,.0022f,trim*1.16f);
        strip(.013f,.0022f,.024f,-.0020f,trim*.80f);
        fill(-.0020f,.024f,face);
        strip(.039f,-.0011f,.044f,-.0011f,blue);
        if(k.level>1)strip(.048f,-.0010f,.0494f,-.0010f,blue*.91f);
        // Blued steel screws with a traced washer, a slot, and one chipped edge.
        for(float side:{-1.f,1.f})for(float j:{-1.f,1.f}){
            V p=point(side*.5f,centre.y+.657f*j,0);
            rod(p+Z*.0019f,p-Z*.0008f,.0155f,under,k.n(6,7,12,22),true);
            k.marble(p-Z*.0014f,{.0124f,.0124f,.0056f},X,Y,nickel,16,7);
            float a=.77f*side-.25f*j;V d=X*cosf(a)+Y*sinf(a);
            line(p-d*.0096f-Z*.0068f,p+d*.0096f-Z*.0068f,k.level<2?.0015f:.0011f,blue);
            if(k.level>1){
                line(p+d*.010f-Y*.00125f-Z*.0069f,p-d*.010f-Y*.00125f-Z*.0069f,.00039f,cream);
                k.braid(p-Y*.012f,p-Y*.026f+X*.002f,p-Y*.040f-X*.002f,p-Y*.065f,.00143f,.0002f,M(201,173,129,PAINT));
            }
        }
        if(k.level<2)return;
        auto path=outline(.019f,.0023f);
        Roller scatter(2105);
        for(int j=0;j<117;j++){
            int i=int(scatter()*path.size());V a=path[i],b=path[(i+1)%path.size()];
            V normal=unit(cross(Z,b-a));V p=mix(a,b,scatter())+normal*scatter(-.007f,.012f)-Z*.00033f;
            V h=unit(b-a)*scatter(.00015f,.0067f),r=normal*scatter(.0003f,.0029f);
            tri(p-h+r,p+h,p+h*.34f-r,scatter()<.48f?M(105,78,53,PAINT):M(235,209,167,PAINT));
        }
        for(int j=0;j<167;j++){
            V a=point(scatter(-.521f,.521f),scatter(.67f,2.024f),.00008f);
            float q=scatter(.00018f,.00108f);
            tri(a-X*q,a+Y*q*2,a+X*q,M(191,159,123,PAINT));
        }
    }
    void pedestal()const{
        V foot{centre.x,.16f,9.244f};int n=k.n(7,9,14,24);
        for(float s:{-1.f,1.f}){
            V a=foot+X*(s*.402f);
            box(a+Y*.016f,X*.081f,Y*.016f,Z*.158f,trim*.67f);
            box(a+Y*.032f,X*.074f,Y*.012f,Z*.153f,trim);
            rod(a+Y*.032f,a+Y*.096f,.063f,.038f,trim,n,true);
            rod(a+Y*.089f,a+Y*.137f,.041f,.036f,trim*.85f,n,true);
            rod(a+Y*.107f,a+Y*1.84f,.026f,.026f,trim,n,true);
            rod(a+Y*.119f,a+Y*.132f,.036f,.039f,brass,n,true);
            for(float z:{-.100f,.100f})
                rod(a+Y*.044f+Z*z,a+Y*.055f+Z*z,.013f,under,6,true);
            for(float y:{.54f,1.69f})box(a+Y*y-Z*.032f,X*.054f,Y*.036f,Z*.037f,trim);
        }
        rod(foot+X*.40f+Y*.34f,foot-X*.40f+Y*.34f,.019f,trim,n,true);
    }
    // The runner is cut in broad, tapering strokes like a municipal
    // signwriter's stencil. No borrowed font or pictogram.
    void runner()const{
        constexpr float cy=1.564f,r=.424f;
        auto p=[&](float x,float y){return point(x,cy+y,.0008f);};
        V origin=p(0,0);
        int samples=k.n(22,32,51,87);
        auto dot=[&](V o,float rad,M m,int count){
            V prev=o+X*rad;
            for(int i=1;i<=count;i++){
                float a=i*tau/count;V b=o+(X*cosf(a)+Y*sinf(a))*rad;
                tri(o,b,prev,m);prev=b;
            }
        };
        auto stroke=[&](V a,V b,float ra,float rb,M m){
            V n=unit(cross(b-a,Z));quad(a+n*ra,b+n*rb,b-n*rb,a-n*ra,m);
        };
        auto shape=[&](std::initializer_list<V> pts){
            V c{};for(V a:pts)c+=a;c=c/float(pts.size());
            V prev=*(pts.end()-1);for(V a:pts){tri(c,prev,a,blue);prev=a;}
        };
        dot(p(.121f,.211f),.060f,blue,samples/2);
        // Forward tilt. The bent rear arm breaks the diagonal of the back.
        V shoulder=p(.053f,.105f),hip=p(-.040f,-.022f);
        stroke(hip,shoulder,.059f,.056f,blue);
        dot(shoulder,.056f,blue,17);dot(hip,.058f,blue,17);
        V elbow=p(-.091f,.147f),fist=p(-.187f,.081f);
        stroke(shoulder,elbow,.033f,.023f,blue);stroke(elbow,fist,.024f,.019f,blue);
        dot(elbow,.024f,blue,12);dot(fist,.019f,blue,12);
        elbow=p(.145f,.028f);fist=p(.259f,.086f);
        stroke(shoulder,elbow,.035f,.025f,blue);stroke(elbow,fist,.025f,.020f,blue);
        dot(elbow,.025f,blue,12);dot(fist,.020f,blue,12);
        V knee=p(.090f,-.095f),heel=p(.100f,-.256f);
        stroke(hip,knee,.055f,.034f,blue);dot(knee,.034f,blue,14);
        stroke(knee,heel,.034f,.024f,blue);
        shape({p(.076f,-.241f),p(.123f,-.237f),p(.186f,-.262f),p(.185f,-.281f),p(.081f,-.281f),p(.074f,-.269f)});
        knee=p(-.145f,-.146f);heel=p(-.289f,-.116f);
        stroke(hip,knee,.050f,.033f,blue);dot(knee,.032f,blue,12);
        stroke(knee,heel,.032f,.023f,blue);
        shape({p(-.263f,-.097f),p(-.298f,-.090f),p(-.312f,-.100f),p(-.301f,-.164f),p(-.279f,-.185f),p(-.274f,-.141f)});
        auto at=[&](float f,float R){float a=tau*f;return origin+(X*cosf(a)+Y*sinf(a))*R-Z*.00087f;};
        for(int i=0;i<samples;i++){
            float a=i/float(samples),b=(i+1)/float(samples);
            quad(at(a,r),at(b,r),at(b,r-.054f),at(a,r-.054f),bermilion);
        }
        V v=unit(X*.98f-Y);
        stroke(origin-v*(r-.008f)-Z*.0012f,origin+v*(r-.008f)-Z*.0012f,.0256f,.0256f,bermilion);
    }
    void legend()const{
        // A condensed, circular-ended grotesk, laid out optically.
        constexpr char words[]="NO RUNNING";
        constexpr float widths[]={.093f,.098f,.047f,.097f,.095f,.093f,.093f,.024f,.093f,.098f};
        constexpr float kern=.0178f;
        float total=9*kern;for(float v:widths)total+=v;
        float offset=-total*.5f;
        for(int i=0;i<10;i++){
            float w=widths[i];char c=words[i];
            constexpr float b=.930f,h=.139f,t=.0225f;
            auto at=[&](float x,float y){return point(offset+x,b+y,.0011f);};
            auto block=[&](float x,float y,float l,float dy){
                rect(at(x+.5f*l,y+.5f*dy),X*(l*.5f),Y*(dy*.5f),blue);
            };
            auto arc=[&](float x,float y,float r,float start,float end,int n){
                V o=at(x,y);
                for(int j=0;j<n;j++){
                    float a=lerp(start,end,j/float(n)),d=lerp(start,end,(j+1.f)/n);
                    V q=X*cosf(a)+Y*sinf(a),s=X*cosf(d)+Y*sinf(d);
                    quad(o+q*r,o+s*r,o+s*(r-t),o+q*(r-t),blue);
                }
            };
            int n=k.n(5,7,10,17);
            if(c=='N'){
                block(0,0,t,h);block(w-t,0,t,h);
                quad(at(.000f,h),at(.024f,h),at(w,0),at(w-.024f,0),blue);
            }
            if(c=='I')block(0,0,w,h);
            if(c=='O'||c=='G'||c=='U'){
                float r=w*.5f;
                arc(r,r,r,pi,tau,n);
                if(c=='U'){
                    block(0,r,t,h-r);block(w-t,r,t,h-r);
                }else{
                    block(0,r,t,h-2*r);
                    arc(r,h-r,r,c=='O'?0:.222f,pi,n);
                    if(c=='G'){
                        block(w-t,r,t,h*.515f-r);block(r*.97f,h*.515f-t,w-r*.97f,t);
                    }
                    else block(w-t,r,t,h-2*r);
                }
            }
            if(c=='R'){
                float r=.0423f;
                block(0,0,t,h);block(t,h-t,w-r-t,t);block(t,h-2*r,w-r-t,t);
                arc(w-r,h-r,r,-pi*.5f,pi*.5f,n);
                quad(at(.036f,h-2*r+.004f),at(.063f,h-2*r+.009f),at(w+.001f,0),at(w-.026f,0),blue);
            }
            offset+=w+kern;
        }
        // Low on the panel is the Aurora sun-and-swell foundry stamp.
        constexpr float stamp=.79f;
        for(float side:{-1.f,1.f})rect(point(side*.303f,stamp,.00018f),X*.190f,Y*.0027f,trim);
        for(int j=0;j<3;j++){
            float h=stamp-.026f+.013f*j;
            k.seam([&](float t){return point(.15f*(t-.5f),h+.005f*sinf(6*pi*t),.00033f);},k.n(9,13,24,39),.0028f,trim);
        }
        for(int j=0;j<10;j++){
            float a=j*pi/10.f;
            tri(point(0,stamp+.009f,.00029f),point(.034f*cosf(a),stamp+.009f+.034f*sinf(a),.00029f),
                point(.034f*cosf(a+.315f),stamp+.009f+.034f*sinf(a+.315f),.00029f),bermilion);
        }
        for(int j=0;j<9;j++){
            float a=(j+.5f)*pi/9.f;
            V v=X*cosf(a)+Y*sinf(a),p=point(0,stamp+.009f,.00039f);
            line(p+v*.041f,p+v*.053f,.0024f,bermilion);
        }
    }
    void draw(bool front=true)const{pedestal();board();if(front){runner();legend();}}
};
} // namespace staff
