#pragma once
#include "ground.h"
namespace wire::twins {
inline void Forecourt::roofs(){
    constexpr double five=31.456,six=27.516;
    // Woven roof membrane, extracted air, telephone and power rooms.
    // The little pairs of fans sit below fixed crossbars.
    auto train=[&](Basis a,int count,int seed){
        double step=3.846,first=-.5*step*(count-1);
        box(a,{0,.153,0},{step*count+.512,.304,4.305},0x514f59,.83,.47);
        for(int j=0;j<count;j++){
            double x=first+step*j;
            bool moving=hash(j,seed)<.673;
            C k=mix(C(0x928875),C(0xb9bfaa),hash(j,seed));
            box(a,{x,1.051,0},{3.421,1.581,3.676},k,.83,.64);
            box(a,{x,1.849,0},{3.569,.106,3.78},add(k,12.),.67,.643);
            if(cast||!s.seen(a.p(x,2.,0.),4.3))continue;
            V p=a.p(x,1.926,0.);
            s.plate(p,a.u*1.361,a.w*1.361,0x323444,18,.029);
            for(int i=0;i<5;i++){
                double phi=i*tau/5.+(moving?1.726*s.f.t+seed:.0);
                C tint=moving?C(0x687479):C(0x89776c);
                V v=p+radial(phi)*.29,w=p+radial(phi+.29)*1.186;
                c.taper(v+Y*.017,w+Y*.023,.203,.47,tint,.169);
            }
            for(int d:{-1,1}){
                V v=norm(a.u+a.w*d)*1.312;
                c.line(p+v+Y*.071,p-v+Y*.071,.062,0x9b917d,.234);
            }
            c.dot(p+Y*.071,.215,0xb0a693,.241);
        }
        for(int j:{-1,1})line(a.p(first-1.843,1.067,2.078*j),a.p(1.881-first,1.067,2.078*j),.194,0x636363);
    };
    auto boxRoom=[&](Basis a,double w,double d,double h,int seed){
        C wall=mix(C(0x776961),C(0xaca090),hash(seed));
        box(a,{0,h*.5,0},{w,h,d},wall,.84,.563);
        box(a,{0,h+.071,0},{w+.297,.18,d+.306},add(wall,-6.),.76,.712);
        box(a,{-.211*w,h+.342,-.241*d},{.24*w,.528,.283*d},C(0xb3a589),.94,.53);
        for(int j=0;j<3;j++){
            double x=.21*w+(j-1)*.138*w;
            box(a,{x,h+.449,.127*d},{.103*w,.724,.421*d},0xc2b990,.93,.466);
            if(!cast)for(int i=0;i<3;i++)
                c.line(a.p(x-.049*w,h+.829,.127*d+(i-1)*.097*d),a.p(x+.049*w,h+.829,.127*d+(i-1)*.097*d),.129,C(0x535765),.11);
        }
        if(!cast){
            for(double x=-.5*w+.316;x<.5*w-.166;x+=.853)
                c.line(a.p(x,h+.183,-.5*d),a.p(x,h+.183,.5*d),.074,C(0x5f6064,.632),.112);
            for(int i=0;i<8;i++)c.line(a.p(-.309*w,h*.527+i*.13,-.501*d),a.p(-.043*w,h*.527+i*.13,-.501*d),.076,C(0x474452));
        }
    };
    auto tank=[&](Basis a,double r,double h){
        box(a,{0,.128,0},{r*2.34,.261,r*2.34},0x474556,.78,.584);
        if(cast){
            solid(a,{0,.5*h,0},{r*1.779,h,r*1.779});return;
        }
        s.tube(a.p(0,.19),a.p(0,h),r,0x797673,15);
        s.plate(a.p(0,h+.083),a.u*r,a.w*r,0xb3a18b,17);
        s.plate(a.p(0,h+.123),a.u*(r*.58),a.w*(r*.58),0x6e6967,14);
        line(a.p(0,h),a.p(0,h+.376),.33,0xaaa595);
    };
    auto posts=[&](Basis a,double w,double d,int seed){
        R r(seed,1);
        for(int i=0;i<13;i++){
            int side=r.sign();
            double x=r(-.45,.45)*w,z=(.5*d-1.787)*side;
            Basis b=a.off(x,0,z);
            box(b,{0,.11,0},{.892,.226,.892},0x514e51,.881,.384);
            if(i%4)line(b.p(0,.16),b.p(0,.959),.361,0x5f6263);
            else box(b,{0,.45,0},{1.266,.833,.91},0xb0a797,.867,.439);
        }
        for(int j:{-1,1}){
            V a0=a.p(-.399*w,.326,j*(.5*d-2.812)),a1=a0+a.u*.802*w;
            line(a0,a1,.141,0x594f4e);
            line(a0+a.w*.226,a1+a.w*.226,.084,0xb5a382);
            if(!cast)for(int i=0;i<=12;i++){
                V p=mix(a0,a1,i/12.);
                line(p-a.w*.132,p+a.w*.365,.107,0x554d4d);
            }
        }
    };
    auto aerial=[&](Basis a,double h){
        line(a.p(),a.p(0,h),.178,C(0x584d51));
        for(int i=0;i<3;i++){
            line(a.p(0,.8*h),a.p()+radial(i*tau/3.)*3.692,.041,0x524c48);
            line(a.p(-1.17,h-.319*i),a.p(1.17,h-.319*i),.103,0xb99c70);
        }
        if(!cast)c.dot(a.p(0,h+.088),.16,0xcc5535);
    };
    posts(gridAxis(96.31,80.31,five,pi*.5),61.8,31.85,254);
    posts(gridAxis(46.49,96.88,five),66.2,31.05,402);
    posts(gridAxis(-54.82,97.,six),79.2,30.87,486);
    boxRoom(gridAxis(96.73,80.67,five,pi*.5),17.43,11.4,4.13,177);
    boxRoom(gridAxis(34.76,96.76,five),14.71,9.705,3.81,221);
    boxRoom(gridAxis(-44.87,95.83,six),22.67,12.36,4.48,607);
    boxRoom(gridAxis(-77.09,98.91,six),9.52,6.34,3.61,614);
    train(gridAxis(96.55,58.91,five),4,271);
    train(gridAxis(89.30,98.33,five,pi*.5),3,277);
    train(gridAxis(100.05,98.33,five,pi*.5),3,280);
    train(gridAxis(60.55,91.49,five),5,247);
    train(gridAxis(60.55,98.58,five),5,289);
    train(gridAxis(-66.87,91.96,six),4,356);
    train(gridAxis(-24.27,95.81,six,pi*.5),4,361);
    for(int i=0;i<3;i++){
        tank(gridAxis(104.211,69.91+i*4.487,five),1.226,2.672);
        tank(gridAxis(21.53,90.84+i*5.236,five),1.337,2.247);
        tank(gridAxis(-84.83,90.37+i*5.518,six),1.672,3.44);
    }
    for(int j=0;j<2;j++){
        box(gridAxis(59.34,95.13+7.206*j,five),{0,.723,0},{35.71,.874,.746},0x817970,.84,.41);
        box(gridAxis(95.47,63.821+2.657*j,five),{0,.813,0},{13.99,1.014,1.156},0x9d9891,.83,.498);
        box(gridAxis(-27.,95.11+3.513*j,six),{0,.99,0},{19.66,1.611,1.081},0xab9883,.83,.52);
    }
    aerial(gridAxis(78.83,92.15,five),7.693);
    aerial(gridAxis(-59.6,100.24,six),6.73);
}
inline void Forecourt::skeleton(){
    // The southern office block is still being built. Two successive
    // levels of brick-coloured steel, a deck and waiting stacks of cladding.
    constexpr double floor=23.248,shelf=4.104,top=8.208;
    constexpr C mill=0x74453d,rust=0xad6341,vivid=0xda7d42;
    auto frame=[&](Basis b,double width,double length,int nx,int nz,int seed){
        double dx=width/nx,dz=length/nz;
        auto p=[&](double i,double j,double h=0.){return b.p(i*dx,h,j*dz);};
        for(int i=0;i<=nx;i++)for(int j=0;j<=nz;j++){
            double y=top+.39+.269*hash(i,j,494);
            V v=p(i,j);
            C k=mix(mill,rust,hash(i,j,seed));
            box(b,{i*dx,.5*y,j*dz},{.356,y,.371},k,.878,.39);
            if(!cast)c.dot(v+Y*y,.188,C(0xf5af66),.157);
            for(double h:{shelf,top}){
                V at=p(i,j,h);
                if(i<nx){
                    beam(at,p(i+1,j,h),.266,.376,k,.359);
                    if(!cast)c.line(at+Y*.195,p(i+1,j,h+.195),.098,C(0xfad689,.89),.214);
                }
                if(j<nz)beam(at,p(i,j+1,h),.273,.434,mill,.41);
            }
            if(i==nx||j==nz)continue;
            bool deck=seed==415?j<8:i>1;
            C plank=mix(C(0xc69665),C(0xa89985),hash(i,j,seed+3));
            if(deck){
                box(b,{(i+.5)*dx,shelf+.048,(j+.5)*dz},{dx-.076,.217,dz-.076},plank,.89,.173);
                if(!cast)for(int k=1;k<=6;k++){
                    V start=p(i+k/7.,j,shelf+.167);
                    c.line(start,start+b.w*dz,.077,C(0x7a644b,.794),.144);
                }
            }
            double cover=hash(i,j,seed);
            for(double h:{shelf,top}){
                for(int k=1;k<4;k++){
                    V start=p(i+k*.25,j,h);
                    beam(start,start+b.w*dz,.179,.241,rust,.163);
                }
            }
            if(cover<.315&&deck)box(b,{(i+.5)*dx,top+.128,(j+.5)*dz},{dx-.356,.243,dz-.208},0xb49b75,.813,.318);
            if((i==0&&j%3==1)||(j==0&&i%3==1))for(int k=0;k<2;k++){
                V a=p(i,j,k*shelf);
                V v=i==0?b.w*dz:b.u*dx;
                line(a,a+v+Y*shelf,.134,rust);line(a+v,a+Y*shelf,.122,mill);
            }
        }
        for(int i=0;i<4;i++){
            int edge=i%2?nz:nx;
            V a=p((i==1||i==2)?nx:0,(i>=2)?nz:0,top+.243);
            V d=i%2==0?b.u*dx:b.w*dz;
            if(i>=2)d=-d;
            line(a+Y*.793,a+d*edge+Y*.793,.111,vivid);
            line(a+Y*.323,a+d*edge+Y*.323,.078,0xd5934d);
            for(int j=0;j<edge;j++)for(int k=0;k<3;k++){
                V q=a+d*(j+k/3.);
                line(q,q+Y*.93,.089,0x745341);
            }
        }
    };
    frame(gridAxis(82.063,-94.221,floor),29.802,106.484,3,12,415);
    frame(gridAxis(13.55,-94.164,floor),68.516,11.917,8,1,432);
    R r(152,23);
    for(int i=0;i<24;i++){
        double u=r(17.,72.),v=r(-92.35,-83.17);
        Basis b=gridAxis(u,v,floor+.091);
        double level=i%3?.569:.893;
        box(b,{0,level*.5,0},{4.21,level,1.556},i%3?C(0x91694e):C(0x999a8d),.786,.325);
        for(double z:{-.961,.961})line(b.p(z,level,-.748),b.p(z,level,.748),.103,0x534846);
    }
    // A stiff-leg hoist with low slung gold jib.
    Basis a=gridAxis(44.,-88.643,floor+top+.267,-.332);
    C yellow=0xd59937,iron=0x634646;
    box(a,{0,.589,0},{4.51,1.133,3.226},C(0x6b5b4a),.719,.55);
    box(a,{-1.064,1.98,.118},{2.511,1.975,2.338},yellow,.845,.43);
    line(a.p(-.24,1.2),a.p(-.24,8.46),.289,iron);
    for(int i:{-1,1}){
        line(a.p(-4.77,.0,2.38*i),a.p(-.241,8.367),.139,0x835844);
        line(a.p(.46,1.38,.446*i),a.p(12.96,10.298,.227*i),.181,yellow);
        line(a.p(.46,2.283,.446*i),a.p(12.96,10.82,.227*i),.148,yellow);
    }
    for(int i=0;i<=16;i++){
        double t=i/16.;
        V p=a.p(mix(.46,12.96,t),mix(1.38,10.298,t),mix(.446,.227,t));
        line(p,p-a.w*mix(.892,.454,t)+Y*(i%2?.51:.0),.118,yellow);
    }
    line(a.p(-.24,8.46),a.p(12.96,10.82),.067,0x433841);
    line(a.p(12.96,10.82),a.p(12.96,6.11),.072,0x514954);
    if(!cast)c.dot(a.p(12.96,6.11),.194,yellow);
}
} // namespace wire::twins
