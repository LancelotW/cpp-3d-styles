#pragma once
#include "tower.h"
namespace summer {
namespace bordo {
constexpr M terra{228,193,161,MATTE}, albicocca{227,173,132,MATTE}, grigio{170,151,127,MATTE};
constexpr M pietra{234,215,184,MATTE}, onice{239,220,194,IVORY};
// Aggregate is embedded in the top course. A chipped stone has a sawn
// edge, a split edge and sometimes a paler vein, all in the same plane.
// Use the tile address as seed so flecks stay fixed under the moving shoes.
inline void aggregate(const Workshop& a,V tile,int i,int j,M ground,float k){
    Tin die(385+3929*i-7823*j);
    constexpr M bone{251,238,211,MATTE},siena{160,105,75,MATTE},asfalto{100,97,89,MATTE};
    // Outside the closest plane the larger chips resolve as a single sliver.
    int pieces=k>740.f?121:k>555.f?48:12;
    for(int u=0;u<pieces;u++){
        unsigned cell=(u*69+53)%121;
        float dx=(cell%11+die.r(.22f,.78f))/22.f-.25f;
        float dz=(cell/11+die.r(.22f,.78f))/22.f-.25f;
        V p=tile+V{dx,.00012f,dz};
        float radius=die.r(.0016f,.0068f)*(u%12==0?1.46f:1.f);
        V wide=horizontal(die.r(0,piS))*radius,across=cross(Y,wide)*die.r(.28f,.907f);
        float col=die.r(),light=die.r(.37f,.91f),dice=die.r();
        if(!a.sees(p,.013f,.11f))continue;
        M gem=col<.069f?asfalto:col<.329f?siena:col<.612f?grigio:bone;
        M m=glaze(ground,gem,light*(col<.4f?.676f:.995f));
        V A=p-wide+across*.213f,B=p+across+wide*(dice-.57f);
        V C=p+wide-across*.076f,D=p+wide*(.725f-dice*.43f)-across;
        tri(A,B,C,m);
        if(radius<.0022f)continue;
        tri(C,D,A,glaze(m,bone,.066f));
        if(dice>.538f)tri(D,p-wide*.581f-across*.76f,A,m*.966f);
    }
}
inline void waterline(const Workshop& a,V origin,V tangent,V out,int n,int orientation){
    auto p=[&](float u,float y,float v){return origin+tangent*u+out*v+Y*y;};
    auto sq=[&](float a,float b,float x,float y,float X,float Y,M m){
        quad(p(a,y,x),p(b,y,x),p(b,Y,X),p(a,Y,X),m);
    };
    // A rolled glazed bullnose. The inboard vertical surface starts on
    // the precise wave datum, for registration with the diving-bath tiles.
    float w=.25f*n;
    for(int j=0;j<n;j+=10){
        float l=.25f*j,r=std::min(w,l+2.5f);
        sq(l,r,0,0,0,.126f,ice*.82f);sq(l,r,0,.126f,.034f,.16f,china*.87f);
        sq(l,r,.034f,.157f,.50f,.157f,cement);
        sq(l,r,.319f,.158f,.452f,.158f,M(81,104,99,MATTE));
    }
    for(int i=0;i<n;++i){
        float u=i*.25f,j=u+.25f;V centre=p(u+.125f,.1f,.25f);
        if(!a.sees(centre,.39f,.24f)&&a.c.shot!=DEEP)continue;
        // The focus pull in TOES resolves these gratings just as the
        // lens widens. Keep all five slats through the entire move.
        bool close=a.c.shot==TOES||a.px(centre)>134.f;
        float gap=close?.0021f:.0031f;
        float A=u+gap,B=j-gap;
        M m=glaze(china,onice,grainS(i,1703,orientation))*(.969f+.047f*grainS(i,1707,orientation));
        M inlay=(i%10==9||i%10==0)?navy:ottanio;
        sq(A,B,-.00027f,.00002f,-.00027f,.025f,inlay);
        sq(A,B,-.00027f,.025f,-.00027f,.040f,miele);
        sq(A,B,-.00027f,.040f,-.00027f,.126f,m);
        for(int k=0;k<(close?5:3);k++){
            float a=.5f*piS*k/(close?5:3),b=.5f*piS*(k+1)/(close?5:3);
            sq(A,B,.034f-.034f*cosf(a),.126f+.034f*sinf(a),.034f-.034f*cosf(b),.126f+.034f*sinf(b),m);
        }
        sq(A,B,.034f,.16f,.312f,.16f,m);
        sq(A,B,.312f,.16f,.321f,.158f,nickel);
        sq(A,B,.451f,.16f,.50f,.16f,inlay);
        if(close){
            for(int k=0;k<5;k++)sq(A+.012f,B-.012f,.201f+.018f*k,.16021f,.205f+.018f*k,.16021f,cement*.992f);
            sq(A,B,.055f,.16029f,.066f,.16029f,glaze(inlay,m,.40f));
        }
        // Alternating pairs of measuring tiles, like the stripes at
        // the foot of the pier. Every 2.5 metres a glazed lozenge.
        if(i%10==0||i%10==9){
            float ux=i%10==0?u:j;
            float dir=i%10==0?1:-1;
            tri(p(ux+gap*dir,.1604f,.065f),p(ux+gap*dir,.1604f,.284f),p(ux+.118f*dir,.1604f,.176f),navy);
            tri(p(ux+gap*dir,.1606f,.127f),p(ux+gap*dir,.1606f,.224f),p(ux+.052f*dir,.1606f,.176f),miele);
        }else if(i%2==0)sq(A,A+.013f,.092f,.1603f,.174f,.1603f,ottanio);
        int d=close?5:4;
        for(int k=0;k<d;k++){
            float c=u+k*.25f/d;
            sq(c+.003f,c+.25f/d-.007f,.321f,.16f,.451f,.16f,close?china:salt);
        }
    }
}
// Horizontal border string set with Indian red, turquoise and white
// ceramic triangles. The diamond repeats at the joints of the large tiles.
inline void border(V start,V tangent,V out,int n){
    auto p=[&](float d,float k,float h=.1605f){return start+tangent*d+out*k+Y*h;};
    float width=n*.5f;
    auto st=[&](float a,float b,M col){
        for(int k=0;k<n;k+=4){float l=k*.5f,r=std::min(width,l+2);quad(p(l,a),p(l,b),p(r,b),p(r,a),col);}
    };
    st(0,.010f,cinnabar);st(.022f,.061f,crema);st(.061f,.087f,china);st(.087f,.107f,ottanio);
    for(int i=0;i<n;i++){
        float d=.5f*i+.25f;
        quad(p(d-.104f,.046f,.1609f),p(d,.089f,.1609f),p(d+.104f,.046f,.1609f),p(d,.004f,.1609f),corallo);
        quad(p(d-.042f,.046f,.1611f),p(d,.066f,.1611f),p(d+.042f,.046f,.1611f),p(d,.026f,.1611f),edge);
    }
}
inline void medallion(V p,float size,V right,V up){
    rect(p,right*size,up*size,ottanio);
    rect(p+Y*.0002f,(right+up)*(size*.47f),(right-up)*(size*.47f),onice);
    for(int j=0;j<4;j++){
        float a=j*piS*.5f;V A=right*cosf(a)+up*sinf(a),B=cross(Y,A);
        V r=p+Y*.0004f;
        tri(r+B*(size*.18f),r-B*(size*.18f),r+A*(size*.77f),j%2?corallo:miele);
    }
}
inline void railing(const Workshop& a){
    for(float s:{-1.f,1.f}){
        float x=10+.414f*s;V u{x,0,6.10f},e{x,.16f,7.06f};
        bool close=a.px(e)>158;int n=close?16:9,d=close?12:7;
        V A{x,.792f,6.10f},B{x,1.039f,6.40f},C{x,1.09f,6.795f},D{x,.868f,7.06f};
        rod(u,A,.031f,nickel,n,false);
        pipe(d,n,.031f,[&](float v){return curve(A,A+Y*.16f,B-V(0,.019f,.152f),B,v);},X,nickel);
        rod(B,C,.031f,nickel,n,false);
        pipe(d,n,.031f,[&](float v){return curve(C,C+V(0,.02f,.16f),D+Y*.143f,D,v);},X,nickel);
        rod(D,e,.031f,nickel,n,false);
        trampolino::anchor(e,Y,X,1.63f,close);
        rod(e+Y*.11f,e+Y*.151f,.033f,shine,n,false);
        for(int i=0;i<4;i++){
            float v=i*.04f;rod(A-Y*(.043f+v),A-Y*(.036f+v),.0315f,steel,n,false);
        }
    }
}
} // namespace bordo
inline void Workshop::stairs()const{
    if(!casting({0,.8f,12.76f},5.2f))return;
    for(int row=0;row<4;row++){
        float z=11.50f+.81f*row,y=.16f+.30f*row;
        if(row>0)pan({0,(.154f+y)*.5f,z},7.50f,y-.154f,.81f,warm);
        if(row>0)pan({0,y-.033f,z-.004f},7.54f,.066f,.819f,salt);
        if(row>0){
            pan({0,y-.065f,z-.411f},7.499f,.018f,.016f,ottanio);
            for(int i=-6;i<=6;i++){
                rect({i*.5625f,y-.176f,z-.4055f},X*.003f,Y*.103f,bordo::grigio);
            }
        }
        for(int s:{-1,1}){
            for(int j=0;j<2;++j){
                float x=s*4.142f,k=z+(j-.5f)*.405f,h=y+j*.15f;
                if(row==3&&j)h=y;
                if(h>.161f){
                    pan({x,(.155f+h)*.5f,k},.744f,h-.155f,.405f,lime);
                    pan({x,h-.017f,k-.008f},.751f,.034f,.413f,edge);
                    pan({x,h-.032f,k-.216f},.751f,.025f,.007f,verde);
                }
                if(row||j)for(int kk=0;kk<3;kk++)rect({x,h+.0004f,k-.186f+kk*.025f},X*.37f,Z*.005f,cement);
            }
        }
    }
    // A low kickboard along the reverse and handrail returns with
    // their supports outside the spectator positions.
    pan({0,.684f,14.396f},9.04f,1.052f,.121f,salt);
    pan({0,1.209f,14.396f},9.11f,.048f,.154f,ottanio);
    for(float s:{-1.f,1.f}){
        float x=4.512f*s;
        V p{x,1.036f,11.314f},q{x,1.986f,13.924f};
        rod(p,q,.025f,china,9);
        for(int k=0;k<4;++k){
            V a=mix(p,q,k/3.f);rod(a,V{x,.16f,a.z},.021f,nickel,8,false);
        }
        rod(q,{x,q.y,14.397f},.025f,china,9);rod({x,q.y,14.397f},{x,1.226f,14.397f},.022f,nickel,8);
    }
    rod({-4.51f,1.986f,14.397f},{4.51f,1.986f,14.397f},.025f,china,10);
    for(int i=-3;i<4;i++)rod({i*1.12f,1.986f,14.397f},{i*1.12f,1.226f,14.397f},.019f,nickel,8,false);
}
inline void Workshop::tiles()const{
    // The ground plane has a true 25 x 12.5 m hole. One grid registers
    // the laid square tiles for the overhead, the race and the shoe inserts.
    constexpr float y=.16f;
    auto floor=[&](float x,float z,int nx,int nz){
        V origin(x,y,z);
        for(int a=0;a<nx;a+=6)for(int b=0;b<nz;b+=6){
            V r=X*(std::min(6,nx-a)*.25f),s=Z*(std::min(6,nz-b)*.25f);
            rect(origin+V{a*.5f,-.0031f,b*.5f}+r+s,r,s,bordo::grigio);
        }
        for(int i=0;i<nx;i++)for(int j=0;j<nz;j++){
            V p=origin+V{.25f+i*.50f,0,.25f+j*.50f};
            if(!sees(p,.39f,.21f))continue;
            int I=int(floorf(p.x*2)),J=int(floorf(p.z*2));
            float r=grainS(I,J,41),d=grainS((I+100)/4,(J+100)/4,74);
            bool near=(std::abs(p.x)<13.6f&&std::abs(p.z)<7.32f);
            bool deepLane=p.x< -15.04f&&p.x> -18.1f, longLane=p.z>7.25f&&p.z<9.2f;
            M m=glaze(bordo::terra,bordo::pietra,.26f+.44f*r+.14f*d)*(.949f+.056f*grainS(I,J,723));
            if(near)m=glaze(m,bordo::albicocca,.54f);
            else if(deepLane||longLane)m=glaze(m,bordo::pietra,.37f);
            if(((I+88)%6==0||(J+85)%6==0)&&!near)m=m*.986f;
            constexpr float gap=.0026f;
            rect(p,X*(.25f-gap),Z*(.25f-gap),m);
            if(((I+48)%4==0&&(J+41)%4==0)&&!near){
                V q=p+V{.249f,.00051f,.249f};
                rect(q,(X+Z)*.0375f,(X-Z)*.0375f,glaze(bordo::albicocca,russet,.24f));
                rect(q+Y*.00024f,(X+Z)*.023f,(X-Z)*.023f,bordo::pietra);
            }
            // Lay fine aggregate along the path photographed at shoe
            // height. Binding detail to the physical walk keeps the grout
            // and individual chips stable through a moving rack of focus.
            bool insert=(c.shot==PATENT||c.shot==ARRIVAL)&&p.x< -13.74f
                        &&p.x> -18.76f&&p.z> -2.75f&&p.z<7.125f;
            bool chase=(c.shot==BAND||c.shot==GAIT||c.shot==RUN)
                       &&p.z>6.31f&&p.z<11.3f;
            bool exit=c.shot==READY&&p.x>6.7f&&p.x<13.3f&&p.z<11.7f&&p.z>5.76f;
            if(!(insert||chase||exit)||!sees(p,.39f))continue;
            for(float s:{-1.f,1.f}){
                strip(p+X*(s*(.25f-gap)),p+X*(s*.25f)-Y*.0031f,Z*(.25f-gap),m*.958f);
                strip(p+Z*(s*(.25f-gap)),p+Z*(s*.25f)-Y*.0031f,X*(.25f-gap),m*.973f);
            }
            if(insert||exit){
                float density=exit?410.f:p.x< -15.125f?875.f:600.f;
                bordo::aggregate(*this,p,I,J,m,density);
            }
        }
    };
    floor(-23,-15.75f,92,18);floor(-23,6.75f,92,27);
    floor(-23,-6.75f,20,27);floor(13,-6.75f,20,27);
    for(float s:{-1.f,1.f}){
        bordo::waterline(*this,{-12.5f,0,s*6.25f},X,Z*s,100,s>0?1:2);
        bordo::waterline(*this,{12.5f*s,0,-6.25f},Z,X*s,50,s>0?3:4);
        if(c.shot!=DEEP){
            bordo::border({-13.f,0,6.81f*s},X,Z*s,52);
            bordo::border({13.06f*s,0,-6.75f},Z,X*s,27);
        }
        for(float l:{-1.f,1.f}){
            V p{12.75f*s,.16f,6.50f*l};
            rect(p,X*.25f,Z*.25f,bordo::onice);
            bordo::medallion(p+Y*.0005f,.222f,X,Z);
        }
    }
    bordo::railing(*this);
}
} // namespace summer
