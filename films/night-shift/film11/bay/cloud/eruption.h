#pragma once
#include "bank.h"

namespace vesuvio {
// Each advancing roll carries smaller eddies from its sheltered underside
// over the crown. Their angular velocity depends on the roll's own size.
inline void knot(Bank& v,V p,V r,int id,float angle,float ax,float az,int branches=5,float power=1.f){
    v.ball(p,r,ax,az,power);
    RNG rand(1532477u+U(id)*319123u);
    for(int j=0;j<branches;j++){
        float a=(j+rand(-.29f,.29f))*(TAU/branches)+angle;
        float b=rand(-.78f,.91f);
        float v0=sqrtf(1.f-b*b);
        V n(v0*cosf(a),b,v0*sinf(a));
        float phi=angle*.637f+rand(-.5f,.5f);
        float c=cosf(phi),s=sinf(phi);
        n=V(n.x,c*n.y+s*n.z,c*n.z-s*n.y);
        V u=n*r*rand(.711f,.972f);u.x+=ax*u.y;u.z+=az*u.y;
        V d=r*(rand(.37f,.661f));
        V q=p+u;
        v.ball(q,d,ax+rand(-.36f,.36f),az+rand(-.26f,.26f),power*.95f);
        if(rand.test(.76f)){
            V a(n.y,-n.z,n.x);
            v.ball(q+(a*.64f+n*.47f)*d,d*rand(.466f,.67f),ax,az,power*.843f);
        }
    }
}
inline float rise(float age){
    float k=ss(3.9f,6.f,age);
    float q=max(0.f,age-4.15f);
    float d=age<=4.15f?age:4.15f+1.594f*(1.f-expf(-q*.62735f));
    return 1462.f+658.f*d+46.f*k;
}
inline void pine(Bank& v){
    float s=v.clock-.369f;
    if(s<-.048f)return;
    float lead=ss(-.048f,.447f,s);
    for(int i=0;i<66;i++){
        float birth=i*.154f,age=s-birth;
        if(age<-.15f)break;
        age=max(0.f,age);
        float a=i*2.399963f,phi=age*1.17f+a;
        float wave=.79f+.268f*sin(.97f*i+1.5f)+.087f*cosf(1.239f*i);
        float cup=ss(2.86f,5.637f,age),spread=ss(4.1f,8.94f,age);
        float y=rise(age);
        float drift=13.66f*age*age+50.f*age-61.f*sinf(age*2.6f);
        float sway=24.f+41.f*age;
        float x=980.f+drift*.84f+sway*(.19f*cosf(a)+.271f*sinf(phi)-.31f);
        float z=6550.f+.27f*drift+sway*(.258f*sinf(a)-.12f*cosf(phi));
        float radius=(152.f+42.5f*age+10.4f*sq(min(age,5.55f)))*(1.f+.22f*(wave-.73f));
        float taper=1.f-.2f*spread;
        V core(x,y+54.f*wave,z);
        V scale(radius*.94f,radius*(1.52f-.64f*cup),radius*.90f);
        float weight=(i<2?lead:ss(0.f,.237f,age))*taper;
        weight*=i%3==0?1.f:ss(5.7f,5.02f,age);
        if(i==0||age<5.7f||i%3==0){
            v.ball(core,scale,.054f+.173f*cosf(phi),.135f*sinf(a),weight);
        }
        // Shear tongues around the faster, ash-rich central jet.
        float sleeve=weight*ss(5.54f,4.71f,age);
        if(sleeve>.001f){
            float curl=age*1.12f;
            V outward(cosf(a),0,sinf(a));
            float dr=(.776f+.315f*sinf(curl+.65f*i))*radius*wave;
            V p=core+outward*dr+Y*(.146f*radius*cosf(curl+.65f*i));
            V r(radius*.57f,radius*(.828f+.24f*wave),radius*.545f);
            knot(v,p,r,700+i,curl, .21f+.336f*outward.x,.198f*outward.z,4,sleeve);
            // Tiny shreds of the outer veil fall back down, then vanish.
            if(i%3!=1){
                V dry=core-outward*radius*(.84f+.128f*cosf(phi*2.f))-Y*(.42f*radius);
                v.ball(dry,r*V(.49f,1.28f,.52f),-.16f*outward.x,-.088f*outward.z,.716f*sleeve);
            }
        }
    }
    // A horseshoe of warm, buoyant heads overshoots the level of spreading.
    // The eastern part gathers speed downwind and unrolls a second shoulder.
    float top=rise(max(0.f,s));
    float cap=ss(3.29f,7.87f,s),late=ss(6.22f,9.98f,s);
    for(int j=0;j<28;j++){
        RNG gen(7283+83741u*j);
        float birth=.018f+gen(.0f,.89f)+(j>17?.54f:.0f);
        float age=s-birth;
        float power=ss(1.67f,3.47f,age);
        if(power<.001f)continue;
        float a=(j+gen(-.28f,.28f))*TAU/17.2f;
        float advance=ss(3.12f,8.69f,age);
        float stratum=j<17?1.f:gen(.27f,.626f);
        float bend=gen(-.27f,.35f);
        float radial=stratum*gen(.72f,1.10f);
        float current=41.f*s+17.8f*sq(s)-36.f*sq(max(0.f,s-6.01f));
        float dx=cosf(a+bend*advance),dz=sinf(a+bend*advance);
        float reach=radial*(219.f+2689.f*advance+241.f*late);
        float x=989.f+current+dx*reach*(dx>0?1.14f:1.047f);
        float z=6550.f+current*.39f+dz*reach*.612f+.132f*max(0.f,dx)*reach;
        float roll=1.318f*age+gen(0,TAU);
        float y=rise(age)+advance*(357.f+gen(-421.f,343.f)-652.f*sq(radial)+.103f*reach*dz);
        y+=sin(roll)*advance*178.f-138.f*advance*max(0.f,dx);
        float size=gen(.73f,1.11f)*(196.f+287.f*power+493.f*advance);
        V r(size*(1.f+.182f*advance),size*(.97f-.308f*radial+.074f*dz),size*.857f);
        V p(x,y,z);
        knot(v,p,r,2102+j,.57f*roll,.22f*dx+gen(-.33f,.44f),.202f*dz,6,power);
        if(j%4!=2&&advance>.002f){
            V deep=p+V(dx*r.x*.216f,-r.y*.632f-radial*199.f,dz*r.z*.19f);
            knot(v,deep,r*V(.674f,.639f,.691f),3447+j,-roll*.53f,-.6f*dx,-.37f*dz,4,.871f*advance);
        }
    }
    if(cap>.001f){
        for(int i=0;i<7;i++){
            float a=2.39996f*i;
            V p(936.f+514.f*cap+late*290.f+cosf(a)*643.f*cap,
                top+(367.f+313.f*sinf(.761f*i+.61f*s))*cap+439.f*late,
                6650.f+234.f*cap+sinf(a)*530.f*cap);
            V r=V(757.f,787.f,681.f)*(.51f+.45f*cap+.16f*sinf(a+1.f));
            knot(v,p,r,4227+i,.71f*s,.12f,.1f,7,.966f*cap);
        }
    }
    // Several eccentric plumes open around the lip of the vent. Their
    // caps peel back into a slower, ash-rich surface layer on the shoulder.
    for(int i=0;i<13;i++){
        RNG gen(77133+1351*i);
        float birth=gen(.285f,3.12f);
        float age=s-birth;if(age<0)continue;
        float a=gen(0,TAU);
        float warm=ss(0.f,1.334f,age);
        float u=ss(0.f,6.248f,age);
        float twist=.71f*s+.75f*i;
        float radius=gen(81.f,168.f)*(.75f+.24f*u+.15f*sinf(twist));
        float r=warm*(93.f+u*gen(212.f,627.f));
        V q(980.f+r*cosf(a)+147.f*warm,1514.f+warm*(212.f+.37f*radius)-.243f*r+43.f*sinf(twist),6550.f+.76f*r*sinf(a));
        knot(v,q,V(radius*1.31f,radius*1.08f,radius),5447+i,twist,.4f,.07f,4,warm*.821f);
    }
    // A stream of finer material is carried to the right, out over the
    // lower land. It sheds wisps on the underside of the advancing canopy.
    for(int i=0;i<26;i++){
        RNG g(170801+731*i);
        float born=4.2f+g(0.f,3.71f),age=s-born;if(age<=0)continue;
        float w=ss(.03f,.98f,age),adv=ss(.15f,5.34f,age);
        float size=g(91.f,284.f)*(.83f+.19f*adv);
        float x=1096.f+age*g(476.f,913.f);
        float y=rise(s*.98f)+g(-823.f,-280.f)-g(109.f,440.f)*adv+124.f*sinf(.85f*s+i);
        float z=g(6060.f,7980.f)+164.f*age;
        v.ball(V(x,y,z),V(size*1.5f,size*.94f,size),-.75f,.041f,.628f*w);
    }
    // The first two hundred metres of the discharge are narrower, darker,
    // and surrounded by a quilt of low, re-entrained summit ash.
    for(int i=0;i<22;i++){
        float a=i*2.39996f;
        float width=ss(.34f,1.73f+.208f*i,s);
        if(width==0)continue;
        float r=width*(173.f+21.4f*i);
        float x=980.f+cosf(a)*r,z=6550.f+sinf(a)*r*.71f;
        float y=1534.f-.277f*r+41.f*sinf(1.8f*s+a);
        float size=62.f+96.f*width;
        v.ball(V(x,y,z),V(size*1.39f,size*1.08f,size),.1f*cosf(a),.13f*sinf(a),.825f*width);
    }
}
// By the time of the second cut the same material has spread kilometres
// downwind. Over the boats we see its shaded ceiling and its eroding edge.
inline void downwind(Bank& v){
    float s=v.clock;
    for(int i=0;i<12;i++)for(int j=0;j<6;j++){
        int id=i*15+j;
        RNG g(33613+id*3329);
        float z=14280.f-i*1774.f-.5f*j*782.f+g(-600,600)-s*(733.f+g(-72,92));
        float dx=9600+j*1980.f+g(-370,370)+511*s;
        float lip=ss(1300.f,-6200.f,z+590.f*s);
        float droop=2.f*h(i,j,4841)-1.f;
        float y=5580.f+g(-411,510)-128.f*s+122.f*j+lip*(248.f+197.f*j);
        y+=384.f*cosf(i*.92f-.36f*s)+327.f*sinf(j+1.214f*i+s*.73f);
        V r(2304.f,1828.f+343.f*droop,2371.f);
        r*=g(.86f,1.28f);
        knot(v,V(dx,y,z),r,6300+id,.35f*s+id,-.162f,-.31f,3);
        if(i<7&&j<4&&g.test(.628f)){
            V q(dx+g(-780,780),y-1451.f,z+g(-670,670));
            v.ball(q,r*V(.478f,.846f,.361f),.36f,-.24f,.788f);
        }
    }
}
inline float groundHeight(float z){
    return .098f*max(z-12.f,0.f)+8.4f*ss(-7.f,21.f,z);
}
inline float wrack(float x,float s){
    return 14.12f*sinf(.0207f*x+.81f+.193f*s)+7.9f*sinf(.0412f*x+.88f-.338f*s)
        +2.98f*cosf(x*.1184f+s*.711f)+x*(.073f+.406f/(1.f+.0045f*abs(x)))+.000121f*x*x;
}
inline void current(Bank& v){
    float s=v.clock;
    for(int i=-7;i<=6;i++){
        RNG g(U(2468143+i*44441));
        float x=i*104.f+g(-25,25);
        float z=v.front+286.f+wrack(x,s)+g(-37,29);
        float bank=.986f-.37f*ss(-375.f,-741.f,x);
        float y=groundHeight(z)+bank*(g(86,145)+17.f*sinf(.927f*s+i));
        float a=g(0,TAU)+s*.267f;
        V size(g(125,192),g(103,168)*bank,g(139,198));
        knot(v,V(x,y,z),size,7600+i,a,g(-.38f,.38f),g(-.28f,.35f),5);
        V tip(x+g(-50,47),y+bank*(55.f+29.f*sinf(.744f*s+i)),z+g(13,114));
        knot(v,tip,size*g(.50f,.88f),7750+i,a+.4f,-.13f,.49f,4);
    }
    for(int i=-11;i<=10;i++){
        RNG g(U(882094+i*39349));
        float a=s*g(.386f,.61f)+g(0,TAU);
        float x=i*57.17f+g(-17,17)+s*1.89f+5.28f*cosf(a);
        float r=g(38.f,67.f)+5.21f*sinf(a);
        float z=v.front+wrack(x,s)+g(53,89)+.56f*r+12.4f*cosf(a);
        float y=groundHeight(z)+r*g(.706f,1.29f)+12.26f*sinf(a);
        V size(r*g(1.f,1.6f),r*g(1.05f,1.648f),r*g(1.06f,1.34f));
        V p(x,y,z);
        knot(v,p,size,7884+i,a,-.067f+.18f*sinf(a),.13f+.242f*cosf(a),7);
        V shelf=p+V(g(-25,25),-r*.58f,-r*.58f);
        knot(v,shelf,size*V(.82f,.62f,.78f),8045+i,-a,.23f,.21f,5);
    }
    // A succession of lobes at the toe, soft enough for the waterline
    // and the row of fire-lit chambers to show through at first contact.
    for(int i=-26;i<=25;i++){
        RNG g(U(456132+i*11383));
        float a=s*g(.618f,1.218f)+g(0,TAU);
        float x=i*23.18f+g(-9,9)+2.22f*s+3.43f*cosf(a);
        float reach=wrack(x,s);
        float r=g(11.f,24.f)*(1.f+.16f*sinf(a));
        float z=v.front+reach+g(15,30)+r*.42f+6.4f*cosf(a);
        float y=groundHeight(z)+r*g(.36f,1.f)+r*.179f*sinf(a);
        V size(r*g(1.21f,1.94f),r*g(1.08f,1.64f),r*g(1.08f,1.43f));
        knot(v,V(x,y,z),size,8300+i,-a,g(-.362f,.28f),.038f+.426f*sinf(a),4);
        V bed(x+g(-7,7),groundHeight(z)-.31f,z+13.f);
        v.ball(bed,V(27.f,18.45f,41.f),.087f,.21f);
        if(z<54.f){
            float contact=ss(53.f,13.f,z);
            V foam(x,3.82f+3.6f*sinf(a),z-16.f-8.f*cosf(a*.681f));
            knot(v,foam,V(15.4f,10.7f,15.9f),8540+i,.83f*a,.07f,.59f,3,.69f*contact);
        }
    }
}
}
