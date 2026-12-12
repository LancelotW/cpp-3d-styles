// Borrowed Light.  88-inch utility wagon in metres, rendered on all four contact patches.
// All parts in untransformed chassis coordinates. +Z is the road ahead, +Y up.
#include "rover.h"
#include "letters.h"
namespace {
const M rubber{V(.013,.015,.016),TIRE},rub{V(.011,.012,.013),BLK},gun{V(.093,.104,.109),METAL};
const M zinc{V(.231,.247,.237),GALVANIZED},under{V(.024,.023,.021),CHASSIS},plate{V(.013,.014,.013),PAINT};
const M steelrim{V(.557,.476,.328),RIM}, seat{V(.029,.029,.022),VELVET},glassM{V(.066,.124,.156),WINDSCREEN};
void tyre(Set&s,V p,V u,V v,V axis,float spin,int lod,bool spare=false){
    auto ring=[&](float a){return u*cosf(a)+v*sinf(a);};
    int n=lod==0?42:lod==1?24:lod==2?14:8;
    if(lod>=2){
        s.cyl(p-axis*.102,p+axis*.102,.381,rubber,n);
        if(lod==2)s.cyl(p+axis*.102,p+axis*.111,.215,steelrim,12);
        return;
    }
    // Revolve the tyre section. Raised shoulders and a very slight sidewall bulge.
    const float R[]={.194,.238,.299,.337,.359,.369,.369,.359,.337,.299,.237,.194};
    const float A[]={-.089,-.104,-.112,-.109,-.089,-.061,.061,.089,.109,.112,.109,.089};
    for(int j=0;j<11;j++){
        V q=ring(0);
        for(int i=0;i<n;i++){
            V r=ring((i+1)*2*PI/n),a=p+q*R[j]+axis*A[j],b=p+r*R[j]+axis*A[j],c=p+r*R[j+1]+axis*A[j+1],d=p+q*R[j+1]+axis*A[j+1];
            s.quad(a,b,c,d,rubber);q=r;
        }
    }
    if(lod==0){
        for(int i=0;i<37;i++)for(int j:{-1,1}){
            float a=spin+i*(2*PI/37.f)+j*.022f;V r=ring(a),t=ring(a+PI*.5f);
            V angle=unit(t+axis*(j*.272f));
            s.box(p+r*.370f+axis*(.047f*j),angle*.043f,r*.022f,unit(cross(angle,r))*.095f,rubber);
            if(i%2==1){
                V slope=unit(r+axis*(j*.83f));
                s.box(p+r*.352f+axis*(.088f*j),t*.039f,slope*.024f,unit(cross(t,slope))*.05f,rubber);
            }
        }
        for(float r:{.256f,.319f,.337f})s.hoop(p+axis*.111,u,v,r,.0025f,gun,38,4);
    }
    s.cyl(p-axis*.086,p+axis*.083,.223,steelrim,n);
    s.cyl(p+axis*.081,p+axis*.096,.189,gun,n,.176);
    s.cyl(p+axis*.098,p+axis*.117,.163,steelrim,n,.097);
    s.cyl(p+axis*.119,p+axis*.165,.071,zinc,12,.056);
    s.hoop(p+axis*.097,u,v,.211,.014,steelrim,n,5);
    for(int i=0;i<5;i++){
        float a=i*PI*.4f+spin;V q=ring(a),t=ring(a+PI*.5f);
        s.oval(p+axis*.109+q*.149,q*.027,t*.043,axis*.009,under,8);
        V k=p+axis*.115+q*.089;
        s.cyl(k,k+axis*.026,.014,lod==0?zinc:gun,6);
    }
    if(spare)s.cyl(p+axis*.167,p+axis*.191,.098,gun,12,.087);
}
void driver(Set&s,const RoverPose&o){
    float dip=o.gesture;
    V f=unit(V(.091f+.276f*dip,-.1f-.286f*dip,1)),u=unit(cross(Y,f)),v=unit(cross(f,u));
    V hip{-.367,.947,-.307};
    V neck=hip+V(.031f*dip,.508f-.048f*dip,.031f+.117f*dip);
    M wool{V(.046,.058,.056),DRIVERCLOTH},cap{V(.022,.025,.023),DRIVERCLOTH},skin{V(.223,.107,.051),FLESH};
    s.oval(mix(hip,neck,.487f),X*.231,(neck-hip)*.642,Z*.169,wool,15,9);
    s.ell(neck-Y*.092,{.257,.128,.155},wool,14);
    s.ell(neck-Y*.022,{.159,.153,.157},cap,13);
    V h=neck+v*.122+f*.044;
    s.oval(h,u*.099,v*.131,f*.117,skin,14);
    s.oval(h-f*.066+v*.047,u*.136,v*.172,f*.147,cap,16);
    s.oval(h+v*.089+f*.024,u*.107,v*.081,f*.122,M(V(.099,.084,.067),FABRIC),15);
    s.oval(h+f*.116-v*.021,u*.019,v*.034,f*.023,skin,9);
    s.oval(h-v*.097+f*.063,u*.084,v*.068,f*.084,wool,12);
    s.oval(h+v*.066+f*.094,u*.122,v*.029,f*.088,cap,13);
    V centre{-.356,1.296,.177},normal=unit(V(0,.54f,-.85f)),up=unit(V(0,.85f,.54f));
    s.hoop(centre,X,up,.186,.014,gun,24,6);
    s.cyl(centre-normal*.262,centre,.026,under,8);
    for(float a:{.231f,2.932f,4.724f})s.line(centre,centre+(X*cosf(a)+up*sinf(a))*.185,.012,gun,6);
    for(int side:{-1,1}){
        V shoulder=neck+X*(side*.181f)-Y*.081;
        V wrist=centre+X*(side*.141f)+up*(.12f+.014f*side);
        if(side>0)wrist=mix(wrist,V(-.174,1.175,.264),dip);
        V elbow=mix(wrist,shoulder,.47f)-Y*(.157f+.034f*dip)+X*(.048f*side);
        s.cyl(shoulder,elbow,.093,wool,9,.079);s.cyl(elbow,wrist,.084,wool,9,.056);
        s.ell(elbow,{.079,.078,.076},wool,9);
        s.ell(wrist,{.053,.066,.059},M(V(.056,.041,.026),FABRIC),9);
    }
}
void little(Set&s,const RoverPose&o){
    M paint{o.yellow,FLANK},roof{o.roof,ROOFSHELL},pane{V(.034,.059,.074),PANE};
    s.box({0,.798,0},{1.683,.655,3.459},paint);
    s.box({0,1.164,-.642},{1.615,.188,2.155},paint);
    s.box({0,1.169,1.051},{.954,.126,1.13},paint);
    s.box({0,1.547f,-.648f},{1.544,.579,2.089},pane);
    s.box({0,1.91,-.657f},{1.682,.173,2.286},roof);
    s.box({0,.888,1.74},{.819,.506,.03},gun);
    s.box({0,.552,1.798},{1.781,.134,.138},zinc);
    for(int j:{-1,1}){
        for(float z:{-1.59f,-.59f,.371f})s.box({j*.77f,1.55f,z},{.065,.571,.073},paint);
        for(float u:{-1.115f,1.115f})tyre(s,{.724f*j,.381f,u},Y,Z,X*j,0,o.lod);
        V a{.639f*j,.878f,1.759f};
        s.cyl(a-Z*.045,a,.097,M(mix(V(.141,.136,.107),V(21.9,14.9,7.13),o.power),LIGHT),8);
        s.box({j*.722f,.783f,-1.754f},{.131,.106,.072},M(V(1.491,.043,.009)*o.power,BRAKE));
    }
}
}
void rover(Set&s,const RoverPose&o){
    if(o.lod>=2){little(s,o);return;}
    M paint{o.yellow,FLANK},ivory{o.roof,ROOFSHELL},door{o.yellow*.976f,FLANK};
    int first=(int)s.ts.size();bool fine=o.lod==0;
    auto box=[&](float x,float y,float z,float a,float b,float c,M m){s.box({x,y,z},{a,b,c},m);};
    auto round=[&](V p,V d,float b,M m){if(fine)s.bevel(p,d,b,m);else s.box(p,d,m);};
    box(0,.467,0,1.145,.197,3.392,under);
    for(float x:{-.457f,.457f})box(x,.433,0,.087,.151,3.629,gun);
    box(0,.761,-.196,1.316,.463,3.015,paint);
    box(0,.988,-.612,1.581,.361,2.211,paint);
    box(0,.852,.794,.977,.498,1.679,under);
    // Recessed rectangular radiator surround, wire mesh and long upper scuttle.
    round({0,.894f,1.626f},{.921,.602,.142},.021,paint);
    round({0,.876f,1.704f},{.761,.486,.038},.019,rub);
    if(fine){
        for(int i=-18;i<=18;i++)box(i*.0197f,.877,1.727,.0034,.441,.006,zinc);
        for(int j=-9;j<=9;j++)box(0,.878f+j*.0234f,1.731,.727,.0034,.005,gun);
        for(int j=-4;j<=4;j++)box(j*.079f,.876,1.725,.011,.439,.009,gun);
    }
    for(float j:{-1.f,1.f}){
        box(.375f*j,.875,1.737,.021,.479,.017,zinc);
        box(0,.875f+j*.236f,1.737,.762,.019,.016,zinc);
    }
    round({0,1.145f,1.714f},{.594,.094,.053},.012,gun);
    if(fine)text3(s,"LAND ROVER",{.254f,1.166f,1.742f},-X*.508,-Y*.042,.0065f,silver,.389f);
    round({0,1.133f,.403f},{1.643,.31,.268},.026,paint);
    round({0,1.212f,1.067f},{.961,.093,1.146},.032,paint);
    s.grid([=](float u,float v){
        float x=(u-.5f)*.944f,t=(1-4*sq(u-.5f));
        return V(x,1.206f+.056f*t+.061f*(1-v)-.044f*ss(.89f,1.f,v),.49f+v*1.195f);
    },fine?23:8,9,paint);
    for(float side:{-1.f,1.f}){
        float x=.635f*side;
        // Flat wing tops and the substantially radiused opening around each tyre.
        round({x,1.024f,1.068f},{.411,.173,1.336},.034,paint);
        round({x,.849f,1.654f},{.416,.532,.152},.038,paint);
        box(x,.764,-1.624,.389,.429,.183,paint);
        V a{.639f*side,.878,1.759};
        s.cyl(a-Z*.065,a-Z*.019,.141,rub,54,.139);
        s.cyl(a-Z*.018,a-Z*.004,.123,zinc,54,.117);
        s.cyl(a-Z*.003,a+Z*.002,.108,M(V(.338,.376,.352),REFLECTOR),48);
        float L=o.power;
        V bulb=mix(V(.214,.235,.196),V(16.48,10.91,5.13),L);
        s.oval(a+Z*.008,X*.103,Y*.103,Z*.022,M(bulb,LIGHT,L,side),fine?51:18,16);
        if(fine){
            s.hoop(a+Z*.012,X,Y,.114,.009,steel,34,6);
            for(int i=0;i<5;i++){
                float g=i*PI*.4f+.141f;
                V p=a+(X*cosf(g)+Y*sinf(g))*.132;
                s.cyl(p-Z*.021,p-Z*.006,.0059,zinc,6);
            }
        }
        V mark{.774f*side,1.021f,1.728f};
        for(int i=0;i<2;i++){
            V p=mark-X*(.11f*side*i);
            s.cyl(p-Z*.024,p+Z*.011,.047,rub,29);
            V c=i?V(.613,.538,.369):V(.577,.113,.006);
            s.ell(p+Z*.014,{.039,.039,.023},M(c*(1+L*(i?1.47f:.92f)),INDICATOR,L,i),28);
        }
        for(float z0:{-1.115f,1.115f}){
            float top=z0>0?1.029f:1.118f;
            auto wheelArch=[=](float u,float v){
                float a=.227f+u*(PI-.454f);
                float z=z0+.456f*cosf(a),bottom=.381f+.474f*sinf(a);
                return V(.831f*side,mix(bottom,top,v),z);
            };
            s.grid(wheelArch,fine?21:11,1,paint);
            s.grid([=](float u,float v){return wheelArch(u,0)+X*(side*.013f*v)+Y*(.033f*v);},fine?21:11,1,zinc);
            s.grid([=](float u,float v){return wheelArch(u,0)-X*(side*.164f*v);},fine?21:11,1,under);
            V start=wheelArch(0,0),end=wheelArch(1,0);
            for(V p:{start,end}){
                float far=p.z>z0?1.f:-1.f;
                float width=z0*far>0?.138f:.052f;
                box(.794f*side,(p.y+top)*.5f,p.z+.5f*width*far,.074f,top-p.y,width,paint);
            }
            box(.74f*side,.398f,z0-.427f,.26,.376,.026,rubber);
        }
        box(.785f*side,.848,-.002,.084,.639,1.312,paint);
        box(.774f*side,1.137,-1.144,.121,.207,1.098,paint);
        // British-style exposed hinges, rain seals, steel capping and sliding windows.
        box(.83f*side,.875,-.087,.022,.643,1.061,rub);
        round({.841f*side,.883f,-.087f},{.028,.624,1.039},.011,door);
        box(.837f*side,.589,-.068,.032,.052,1.16,zinc);
        box(.849f*side,1.212,-.645,.029,.043,2.122,zinc);
        box(.817f*side,1.242,-.658,.094,.056,2.131,paint);
        box(.801f*side,1.534,-1.135,.075,.626,1.142,ivory);
        // Hollow door opening so the driver is visible through the glazing.
        for(float z:{-.585f,.405f})box(.803f*side,1.54,z,.079,.611,.059,paint);
        for(float h:{1.273f,1.809f})box(.81f*side,h,-.077,.056,.041,1.024,zinc);
        box(.806f*side,1.541,-.061,.046,.518,.034,lead);
        if(o.glass){
            for(int j:{-1,1}){
                V p{(.793f+.008f*j)*side,1.542f,-.072f+j*.24f};
                s.surf(p,Z*.236,Y*.257,M(V(.051,.105,.116),SIDEGLASS,0,side));
            }
        }
        round({.849f*side,1.538,-1.153},{.037,.448,.819},.016,rub);
        round({.87f*side,1.537,-1.153},{.012,.413,.772},.005,M(V(.028,.052,.058),PANE));
        box(.882f*side,1.537,-1.069,.018,.416,.019,zinc);
        box(.859f*side,1.086,-.438,.035,.083,.154,gun);
        box(.887f*side,1.101,-.438,.032,.026,.132,steel);
        for(float h:{.692f,1.096f}){
            box(.865f*side,h,.397,.034,.062,.142,zinc);
            V p{.887f*side,h,.429f};s.cyl(p-Y*.046,p+Y*.046,.013,gun,8);
        }
        V m{1.038f*side,1.458,.451f};
        s.line({.835f*side,1.307f,.39f},m-Y*.055,.014,zinc,6);
        round(m,{.052,.204,.145},.022,gun);
        s.oval(m-X*(side*.027f),Z*.061,Y*.091,X*.016,steel,9);
        if(fine){
            for(float z:{-.65f,-.548f,.476f,-1.647f})for(int j=0;j<6;j++){
                V b{.849f*side,.646f+j*.098f,z};
                s.cyl(b,b+X*(side*.013f),.0052,lead,6);
            }
            for(float z:{.638f,1.418f}){
                box(.479f*side,1.172,z,.032,.145,.041,gun);
                box(.481f*side,1.152,z,.043,.039,.056,zinc);
            }
            for(int j=0;j<12;j++)box(.839f*side,.986,1.243f+j*.019f,.017,.061,.0085,gun);
            box(.832f*side,1.047,-.813,.023,.127,.177,zinc);
            s.cyl({.855f*side,1.047f,-.813f},{.873f*side,1.047f,-.813f},.053,gun,15);
        }
        // Behind the screens.
        box(.367f*side,.943,-.273,.468,.179,.517,seat);
        round({.367f*side,1.202f,-.514f},{.461,.614,.156},.057,seat);
        box(.642f*side,.851,-1.717,.196,.229,.063,gun);
        for(float h:{.828f,1.041f})s.cyl({.704f*side,h,-1.726f},{.704f*side,h,-1.756f},.055,M(h<.9?V(1.98,.026,.004)*(.19f+.81f*L):V(.387,.073,.003),BRAKE,L),11);
        // Split windscreen and hinge bolts.
        V bl{side*.022f,1.303,.478f},br{side*.752f,1.303,.478f};
        V tl{side*.022f,1.822,.39f},tr{side*.752f,1.822,.39f};
        if(o.glass)s.quad(bl,br,tr,tl,glassM);
        for(float v:{0.f,1.f}){
            V b=mix(bl,br,v),t=mix(tl,tr,v);
            s.beam(b,t,v?.057f:.031f,.052f,zinc,X);
            s.beam(b+Z*.029,t+Z*.029,v?.033f:.017f,.016f,gun,X);
        }
        V p{side*.442f,1.303f,.511f};
        a=p+X*(side*.179f)+Y*.019+Z*.001;
        V b=p-X*(side*.081f)+Y*.179-Z*.026;
        s.line(a,b,.009,gun,5);
        s.line(b-X*.21,b+X*.21,.012,rub,6);
        s.cyl(a-Z*.028,a+Z*.023,.026,zinc,9);
        if(fine){
            box(side*.399f,1.25,.542,.596,.067,.019,rub);
            box(side*.399f,1.248,.556,.571,.053,.014,paint);
            for(int j:{-1,1})box(side*.399f+j*.206f,1.267,.578,.051,.029,.029,zinc);
        }
    }
    box(0,1.229,.183,1.453,.102,.433,under);
    box(0,1.297,.485,1.581,.038,.065,zinc);
    box(0,1.835,.39,1.621,.061,.091,ivory);
    box(0,1.445,-1.646,1.593,.788,.131,ivory);
    box(0,1.547,-1.723,.865,.436,.051,rub);
    box(0,1.547,-1.751,.829,.397,.019,M(V(.024,.048,.053),PANE));
    // Crown and drip rails. The roof is a shallow compound shell.
    s.grid([=](float u,float v){
        float x=(u-.5f)*1.696f;
        float y=1.981f-.023f*sq(2*u-1)-.092f*ss(.744f,1.f,abs(2*u-1))-.029f*ss(.91f,1.f,abs(2*v-1));
        return V(x,y,-1.758f+v*2.26f);
    },fine?21:11,11,ivory);
    round({0,1.871f,-.631f},{1.667,.113,2.216},.049,ivory);
    box(0,1.84,-.621,1.732,.032,2.267,rub);
    box(0,1.86,-.621,1.749,.022,2.28,zinc);
    for(int i=0;i<4;i++)box((i-1.5f)*.361f,1.979,-.641,.031,.022,1.84,ivory);
    for(float a:{-1.f,1.f})box(a*.82f,1.892,-.986,.027,.042,.939,M(V(.045,.057,.054),PANE));
    // Front valance, towing cleats and painted plate.
    round({0,.532f,1.809f},{1.797,.124,.157},.012,zinc);
    round({0,.489f,-1.72f},{1.732,.128,.141},.009,zinc);
    for(float j:{-1.f,1.f}){
        V a{.53f*j,.579,1.815};
        s.hoop(a,X,Y,.042,.013,gun,14,5);
        for(int k:{-1,1})s.cyl(a+V(.05f*k,-.058,.061),a+V(.05f*k,-.058,.086),.014,gun,6);
        s.cyl({j*.841f,.522f,1.875f},{j*.841f,.522f,1.899f},.011,gun,6);
    }
    box(0,.531,1.899,.437,.112,.018,plate);
    if(fine){
      for(float side:{-1.f,1.f}){
       for(int j:{-1,1}) s.cyl({.198f*side,.53f+j*.034f,1.904f},{.198f*side,.53f+j*.034f,1.916f},.0041f,zinc,8);
       box(side*.761f,1.876f,.498f,.043f,.016f,.047f,zinc);
       for(int j=-3;j<=3;j++){
        V p{side*.64f+j*.024f,.877f,1.78945f-j*j*.00108f};
        float h=.089f-abs(j)*.009f;
        s.line(p-Y*h,p+Y*h,.00064f,zinc,3);
       }
      }
    }
    if(fine)text3(s,"K 318",{.182f,.569f,1.911f},-X*.364,-Y*.076,.0095,white,.452f);
    tyre(s,{.115f,1.041f,-1.837f},Y,X,-Z,.101f,o.lod,true);
    if(o.driver)driver(s,o);
    // Move the sprung mass about the axle midpoint before building unsprung parts.
    auto rotate=[&](V p){return rot(rot(p,X,o.pitch),Z,o.roll);};
    V origin{0,.438f,0},dest=origin+Y*(o.lift+o.shake*.00191f);
    if(abs(o.pitch)+abs(o.roll)+abs(o.lift)+abs(o.shake)>1e-7f){
        for(int i=first;i<s.ts.size();i++){
            auto&t=s.ts[i];for(V*v:{&t.p,&t.q,&t.r})*v=rotate(*v-origin)+dest;
            for(V*v:{&t.np,&t.nq,&t.nr})*v=rotate(*v);
        }
    }
    for(int row=0;row<2;row++){
        float z=row?1.115f:-1.115f;
        V axle{0,.381f+.5f*(o.wheelLift[2*row]+o.wheelLift[2*row+1]),z};
        s.cyl(axle-X*.71,axle+X*.71,.061,under,10);
        s.ell(axle+X*.126,{.147,.108,.131},under,11);
        for(int j:{-1,1}){
            int id=row*2+(j>0);float steer=row?o.steer:0;
            V p{.73f*j,.381f+o.wheelLift[id],z},axis=rot(X,Y,steer)*j,v=rot(Z,Y,steer);
            tyre(s,p,Y,v,axis,o.rotation,o.lod);
            if(fine)for(int k=0;k<3;k++){
                V a{j*.463f,p.y+.044f+.016f*k,z};
                s.cable(a-Z*.44+Y*.054,a-Y*.051,a+Z*.44+Y*.054,.013,gun,6,4);
            }
        }
    }
}
