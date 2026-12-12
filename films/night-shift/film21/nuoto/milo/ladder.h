#pragma once
#include "embrace.h"
namespace milo {
constexpr float rungHeight(int k){return .16f+k*.3075f;}
constexpr int climbFrame(int k){
    constexpr int ticks[]={646,659,672,685,699,714,730,746,762,777,791};
    return ticks[std::clamp(k-24,0,10)];
}
inline int downFrame(int k){
    if(k==32)return 1266;
    if(k<0)return 1883;
    return 1290+int(.5f+(31-k)*580.f/31.f);
}
inline Basis rung(int k,int i){
    float s=side(i);
    Basis a=place({-15.30f,rungHeight(k),s*(.082f+(i?.002f:0.f))},1.72f*s,-8.63f);
    // Tangent to the cylinder at the pads of the metatarsals.
    a.o+=a.u*.01774f-a.f*.091f;
    return a;
}
inline Basis steppedOff(int i){
    return place({i?-15.681f:-15.719f,.16f,i?.087f:-.086f},i?4.f:-9.f);
}
inline Plant climbFoot(float f,int i,bool down){
    float s=side(i);
    int k=down?(i?32:31):(i?26:27);
    if(down){
        if(f<1256)return deckFoot(f,i);
        while(k>=0&&downFrame(k)<=f)k-=2;
        if(k< -1)return {steppedOff(i)};
    }else{
        while(k<=34&&climbFrame(k)<=f)k+=2;
        if(k>34)return deckFoot(f,i);
    }
    auto hold=[&](int n){
        if(!down){
            if(n>=33)return flat(promenade[n-33]);
            return rung(n,i);
        }
        if(n>=33)return flat(promenade[n==34?28:29]);
        if(n<=0)return steppedOff(i);
        return rung(n,i);
    };
    Basis a=hold(k+(down?2:-2)),b=hold(k);
    float begin=down?(k==32?1256.f:k==31?1278.f:float(downFrame(k+1))+.7f):float(climbFrame(k-1))+.55f;
    float end=down?float(downFrame(k)):float(climbFrame(k));
    if(f<=begin)return {a};
    float u=sat((f-begin)/(end-begin));
    float swing=step(0,.16f,u)*step(1,.81f,u);
    float arc0=sinf(u*pi);
    float at=step(.073f,.928f,u),lift=arc0;
    Basis leg=between(a,b,at);
    leg.o.z+=.028f*s*arc0;
    leg.o.x-=.162f*ramp(0,.234f,.69f,1,u);
    // Clear the departing rung before dropping the heel. At the other
    // end of this arc the ball of the foot comes over the next bar and
    // presses it down. Neither transfer asks the toes to pass through
    // the nickel. The two steps at the lip have their own arcs below.
    leg.o.y=blend(a.o.y,b.o.y,down?step(.144f,.914f,u):step(.047f,.789f,u))+
          .029f*arc(0,.321f,u)+.028f*arc(.665f,1,u);
    leg=leg.pitch((down?-14.f:-8.f)*ramp(.08f,.46f,.54f,.923f,u));
    if(!down&&k==33){
        leg.o.x=blend(a.o.x,b.o.x,step(.37f,.937f,u))-.148f*ramp(0,.24f,.35f,.65f,u);
        leg.o.y=blend(a.o.y,b.o.y,step(.025f,.591f,u))+.111f*ramp(.24f,.526f,.73f,1,u)+.011f*arc(0,.24f,u);
        leg=between(a,b,at).at(leg.o).pitch(-7*arc0);
    }
    if(!down&&k==34){
        leg.o=mix(a.o,b.o,at)+V{-.042f,.096f,.013f*s}*arc0;
        leg=between(a,b,at).at(leg.o).pitch(-12*arc0);
    }
    if(down&&k==32){
        leg=place(mix(a.o,b.o,at)+V{-.002f,.094f,.054f}*arc0,blend(99.f,1.72f,at),blend(0,-8.63f,at));
    }
    if(down&&k==31){
        leg.o.x=blend(a.o.x,b.o.x,step(0,.479f,u))-.154f*ramp(.1f,.39f,.81f,1,u);
        leg.o.y=blend(a.o.y,b.o.y,step(.327f,.893f,u))+.121f*ramp(0,.242f,.397f,.65f,u)+.032f*arc(.693f,1,u);
        leg=between(a,b,at).at(leg.o).pitch(-9*arc0);
    }
    if(down&&k<=0){
        leg.o.x=blend(a.o.x,b.o.x,step(0,.63f,u))-.043f*arc0;
        leg.o.y=blend(a.o.y,b.o.y,step(.122f,.999f,u))+.039f*ramp(0,.183f,.22f,.5f,u)+.009f*arc(.77f,1,u)+.0082f*arc(0,.204f,u);
        leg=between(a,b,at).at(leg.o).pitch(-19*arc0);
    }
    return {leg,1-swing,lift};
}
// A climber turns the thigh out, keeping the knee on the near side of
// each succeeding rung. The locus of the bent knee is a circle normal
// to the hip-to-ankle line. Trim its forward arc against the ladder.
inline void clearSteel(Leg& l,int i){
    float engage=step(10.126f,9.966f,l.ankle.y)*step(-15.221f,-15.332f,l.ankle.x);
    if(engage<=0)return;
    V n=safe(l.ankle-l.root),pivot=l.root+n*dot(n,l.knee-l.root);
    float radius=len(l.knee-pivot);
    V axis=project(X,n),outward=unit(cross(axis,n));
    if(outward.z*side(i)<0)outward=-outward;
    float prefer=.971f;
    float bound=(-15.371f-pivot.x)/max(.001f,radius*axis.x);
    float diff=max(0.f,.148f-abs(bound-prefer));
    float c0=std::clamp(min(prefer,bound)-diff*diff/(4*.148f),-.99f,.999f);
    V turned=axis*c0+outward*sqrtf(1-c0*c0);
    l.knee=pivot+safe(mix(safe(l.knee-pivot),turned,engage))*radius;
}
inline void holdRail(Pose&p,int i,float railY,float amount,float moving){
    if(amount<=0)return;
    auto&m=p.m();auto&a=p.arm[i];
    float s=side(i);
    // Reach around from the inside of the uprights where they emerge
    // from the tower. On the open ladder let each passing bar ease the
    // thumb away from the far side of the steel.
    float top=step(-.167f,.162f,a.root.x+15.30f)*step(10.045f,10.53f,railY);
    float edge=ramp(9.412f,9.735f,10.04f,10.352f,railY);
    float round=rad*(28.f*edge+92.f*top);
    float c=cosf(round),v=sinf(round);
    V normal=unit(V{.73f*c+.72f*v,0,(-.72f*c+.73f*v)*s});
    V tangent=unit(V{.72f*c-.73f*v,0,(.73f*c+.72f*v)*s});
    V centre{-15.30f,railY,.38f*s};
    V heel=normal*(.039f+.006f*moving)+tangent*.044f+Y*.007f;
    V target=centre-heel;
    V clear=-normal*.077f-tangent*.048f-Y*.016f;
    V wrist=mix(a.wrist,target+clear,step(.0f,.775f,amount))-clear*step(.45f,.97f,amount);
    float apron=ramp(9.206f,9.541f,10.107f,10.489f,railY);
    float unhook=apron*moving*step(.64f,.998f,amount);
    wrist-=X*(.085f*unhook);
    // Swing the elbow around the line to the moving wrist. On stepping
    // through the opening the elbow travels from behind the shoulder to
    // its front, without ever folding up through a singular pole.
    V ray=safe(wrist-a.root);
    V back=project(-X,ray),below=s*safe(cross(X,ray));
    // He brings the elbow level with his wrist while passing the thick
    // plate. A vertical elbow here would wrench the hand sideways.
    float swivel=amount*(.565f+1.974f*top-.40f*edge);
    V pole=back*cosf(swivel)+below*sinf(swivel);
    // Open, rotate, then seat the heel of the hand. The fingers open
    // relative to the travelling wrist so they cannot be pulled long
    // or detach during a release.
    float orient=step(.01f,.583f,amount);
    V axis=safe(cross(a.dir,tangent));
    float bend=acosf(std::clamp(dot(a.dir,tangent),-1.f,1.f))/rad;
    V flat=rot(a.palm,axis,bend);
    float twist=atan2f(dot(cross(flat,normal),tangent),dot(flat,normal))/rad;
    V dir=rot(a.dir,axis,bend*orient);
    V palm=rot(rot(a.palm,axis,bend*orient),dir,twist*orient);
    a.grasp=step(.583f,.826f,amount)*(1-.41f*unhook);
    a.open=max({step(.992f,.735f,amount),sqrtf(step(0,.237f,unhook)),edge});
    float nearRung=rungHeight(std::clamp(int(roundf((railY+.021f-.16f)/.3075f)),1,32));
    a.pass=step(.094f,.043f,abs(nearRung-railY-.021f))*(1-edge);
    elbow(a,m,wrist,pole,dir,palm,blend(a.curl,.405f-.23f*unhook,amount),.17f,amount>.995f);
    a.rail=a.wrist+heel;
}
inline Pose ladder(float t,bool down){
    Pose p;p.t=t;float f=t*24;
    auto&m=p.m();
    Plant feet[]={climbFoot(f,0,down),climbFoot(f,1,down)};
    int k=down?32:25;
    if(down){while(k>0&&downFrame(k-1)<=f)--k;}
    else{while(k<32&&climbFrame(k+1)<=f)++k;}
    float u=down?sat((f-downFrame(k))/float(downFrame(k-1)-downFrame(k))):
                 sat((f-climbFrame(k))/float(climbFrame(k+1)-climbFrame(k)));
    float w=u-.032f*sinf(tau*u);
    float stance=(k%2?-1.f:1.f),hold=stance*sinf(pi*u);
    float cycle=pi*(k+(down?-u:u));
    float px=-15.609f-.018f*cosf(2*cycle)+.004f*hold;
    float py=(down?rungHeight(k)-.3075f*w:rungHeight(k-1)+.3075f*w)+.585f;
    float pz=.023f*hold;
    float fold=15.f+2.37f*cosf(2*cycle),head=down?-18.5f:14.f;
    float toDeck=down?0:step(756,783,f);
    float offDeck=down?step(1244,1290,f):0;
    float bottom=down?step(1848,1883,f):0;
    float yaw=0,roll=.87f*hold;
    Pose deck;
    if(!down&&f>748){
        px=score(f,{{748,-15.627f},{761,-15.566f,.009f},{777,-15.257f,.027f},{791,-14.8955f,.031f},{800,-14.513f,.052f}});
        py=blend(py,10.607f,step(762,777,f));
        if(f>=777)py=10.608f-.018f*sq(cosf(pi*(f-777)/14.f));
        fold=blend(fold,5.f,toDeck);
        head=score(f,{{748,14.f},{758,3.2f},{772,-19.4f},{782,-4.5f},{791,4.19f}});
        pz=blend(pz,-.013f,toDeck);
        if(f>=777)deck=onBoard(t);
    }
    if(down&&f<1290){
        deck=onBoard(t);
        px=score(f,{{1240,-14.406f,-.068f},{1248,-14.8435f,-.040f},{1256,-15.162f,-.017f},{1266,-15.253f,-.008f},
           {1277,-15.309f,-.008f},{1290,-15.627f,-.012f}});
        py=score(f,{{1240,10.584f},{1256,10.580f},{1266,10.579f},{1278,10.569f},{1290,10.2775f,-.013f}});
        pz=blend(deck.hip.o.z,0,step(1252,1275,f));
        yaw=score(f,{{1240,179},{1248,80,-9},{1257,5},{1268,0}});
        fold=score(f,{{1240,6},{1255,4},{1264,12},{1276,17},{1290,17.37f}});
        head=score(f,{{1240,-21},{1258,-29},{1268,-17},{1274,-11},{1285,-24},{1290,-18.5f}});
    }
    if(down&&f>=1848){
        px=blend(px,-15.70f,step(1851,1883,f));
        py=score(f,{{1848,1.119f,-.016f},{1851,1.0525f,-.013f},{1865,.863f,-.018f},
             {1870,.766f,-.011f},{1873,.744f},{1883,.77f}});
        pz=blend(pz,.005f,bottom);
        fold=score(f,{{1848,15},{1866,17.44f},{1874,13},{1883,6}});
        head=score(f,{{1848,-18.5f},{1867,-27.6f},{1876,-18},{1883,-7}});
    }
    p.hip=place({px,py,pz},yaw,-fold*.24f,roll);
    fitLegs(p,feet,.0016f);
    for(int i=0;i<2;i++){
        auto&l=p.leg[i];
        float tight=feet[i].load;
        if(i&&down)tight*=step(1256,1266,f)*step(1870,1851,f);
        if(!i&&down)tight*=step(1278,1290,f)*step(1883,1870,f);
        if(!down)tight*=step(i?791:777,i?777:762,f);
        l.grip=.79f*tight;l.fan=.15f*tight+.18f*feet[i].swing;
    }
    float ropeDown=(down?1.f:-1.f);
    float twist=2.88f*hold*ropeDown;
    p.chest=place(p.hip.o,yaw+twist,-fold,roll*1.63f);
    p.chest.o+=p.chest.u*(m.shoulder-m.hip);
    float headYaw=-1.05f*hold;
    if(down)headYaw+=score(f,{{1242,100},{1256,4},{1273,2},{1285,-11},{1293,0},{1847,0},{1860,-8},{1874,-12},{1883,-29}});
    else headYaw+=score(f,{{674,-4},{707,2},{738,-3},{765,-4},{780,-3},{791,0}});
    attachNeck(p,place({},headYaw,head+1.21f*hold,-.7f*hold));
    float amount=0;
    if(down&&f<1260)amount=step(1260,1240,f);
    if(!down&&f>=777)amount=step(777,791,f);
    if(amount>0){
        p.hip=between(p.hip,deck.hip,amount);
        fitLegs(p,feet,.00115f);
        p.chest=between(p.chest,deck.chest,amount);
        p.head=between(p.head,deck.head,amount);
    }
    for(int i=0;i<2;i++)clearSteel(p.leg[i],i);
    for(int i=0;i<2;i++){
        float s=side(i),am=1;
        if(down)am=step(i?1245:1250,i?1257:1265,f)*step(i?1886:1882,i?1873:1870,f);
        else am=step(i?787:781,i?774:767,f);
        // Fix one hand in space while his weight passes it. The other
        // travels two rungs, closing a little ahead of the foot. The
        // spacing puts each thumb just below a horizontal support.
        auto gripAt=[](int k){return min(10.751f,rungHeight(k+3)-.085f);};
        int advance=down?-1:1;
        bool transfer=i!=(k&1);
        float railY=transfer?blend(gripAt(k-advance),gripAt(k+advance),step(.041f,.928f,u)):gripAt(k);
        float moving=transfer?ramp(.003f,.159f,.819f,.984f,u):0;
        if(!down&&f>762)railY=blend(railY,10.746f,step(762,777,f));
        if(down&&f<1290)moving*=step(1275,1290,f);
        if(down&&f<1300)railY=blend(10.754f-.004f*s,railY,step(1275,1300,f));
        if(down&&f>1850)railY=blend(railY,1.102f-.072f*s,bottom);
        railY=min(10.751f,railY);
        standArm(p,i,down?9.f:-19.f,5,15,.29f,.26f);
        if(amount>0){
            auto&a=p.arm[i];auto&d=deck.arm[i];
            a.root=mix(a.root,d.root,amount);a.elbow=mix(a.elbow,d.elbow,amount);
            a.wrist=mix(a.wrist,d.wrist,amount);
            a.elbow=hinge(a.root,a.wrist,a.elbow-a.root,m.upper,m.lower);
            freeHand(a,mix(a.dir,d.dir,amount),mix(a.palm,d.palm,amount),blend(a.curl,d.curl,amount),.25f);
        }
        holdRail(p,i,railY,am,moving);
    }
    p.act.rise=down?(-.48f+.31f*bottom):(.48f-.79f*ramp(753,764,778,791,f));
    p.act.across=down?(-.12f-.66f*step(1872,1882,f)):-.08f;
    p.act.worry=.23f;p.act.ask=.17f;p.act.uneven=.16f;
    p.act.lower=.16f;p.act.purse=.34f;p.act.part=.14f+.1f*hold;
    p.act.blink=max({gauss(t,29.743f,.071f),gauss(t,31.66f,.08f),gauss(t,52.11f,.089f),gauss(t,77.957f,.069f)});
    p.act.breath=.48f-.25f*cosf(cycle*1.12f);
    return p;
}
// First both soles, then a look. He lets go with his right hand last in
// the turn, takes exactly two steps and is in the place of his sisters.
inline Pose arrival(float t){
    if(t*24<=1883)return ladder(t,true);
    Pose p;p.t=t;auto&m=p.m();
    Pose end=embrace(80.75f);
    float f=t*24;
    Plant feet[2];
    float first=step(1884,1897,f),second=step(1897,1908,f);
    for(int i=0;i<2;i++){
        Basis a=steppedOff(i),b=end.leg[i].foot;
        // Keep the heel of the outside foot where it landed as he
        // turns on it. His inside leg can swing clear behind him.
        float w=i?second:first,lift=sinf(w*pi);
        float baseYaw=i?4.f-114.f*first:-9.f;
        V pivot=a(0,0,-.029f)+place({},baseYaw).f*.029f;
        V point=mix(pivot,b.o,w);
        point.x+=lift*(i?.052f:-.029f);point.z+=lift*(i?-.141f:-.059f);
        point.y+=.044f*lift;
        float yaw=blend(baseYaw,i?-176.f:-184.f,w);
        feet[i]={rollFoot(point,yaw,-5*lift),1-lift,lift};
    }
    float back=step(1893,1915,f);
    float shift=score(f,{{1883,0},{1890,.167f,.04f},{1898,.536f,.042f},{1908,1}});
    float x=blend(-15.70f,-15.94f,shift),z=.005f-.064f*arc(1883,1908,f);
    float yaw=score(f,{{1883,0},{1890,-56,-11},{1899,-143,-6},{1908,-180}});
    p.hip=place({x,.789f-.019f*arc(1883,1908,f)-.018f*step(1890,1883,f),z},yaw);
    fitLegs(p,feet,.0012f);
    p.chest=place(p.hip.o,score(f,{{1883,0},{1891,-86,-14},{1899,-162,-4},{1907,-180}}),
                  -6+6*back,-.86f*arc(1883,1908,f));
    p.chest.o+=p.chest.u*(m.shoulder-m.hip);
    float headYaw=score(f,{{1883,-29,-4},{1888,-75,-15},{1897,-176,-3},{1902,-186},{1918,-181.7f}});
    float pitch=score(f,{{1883,-7},{1892,2},{1902,12},{1912,10.4f},{1928,12.9f}});
    attachNeck(p,place({},headYaw,pitch,-3.6f*arc(1883,1908,f)));
    for(int i=0;i<2;i++){
        float s=side(i);
        standArm(p,i,9.f-17.f*first+.66f*s+9.88f*arc(1883,1908,f)*s,5+10*arc(1883,1908,f),15,.28f,.23f);
        if(i)holdRail(p,i,1.03f,step(1886,1873,f),.41f);
    }
    float arrive=step(1900,1924,f);
    p.hip=between(p.hip,end.hip,arrive);
    p.chest=between(p.chest,end.chest,arrive);
    p.head=between(p.head,end.head,arrive);
    for(int i=0;i<2;i++){
        auto&a=p.arm[i];auto&d=end.arm[i];
        a.root=mix(a.root,d.root,arrive);a.elbow=mix(a.elbow,d.elbow,arrive);
        a.wrist=mix(a.wrist,d.wrist,arrive);
        a.elbow=hinge(a.root,a.wrist,a.elbow-a.root,m.upper,m.lower);
        freeHand(a,mix(a.dir,d.dir,arrive),mix(a.palm,d.palm,arrive),blend(a.curl,d.curl,arrive),.21f);
    }
    auto&a=p.act;
    a.across=score(f,{{1883,-.78f},{1890,-.86f},{1898,.07f},{1909,-.09f},{1927,0}});
    a.rise=score(f,{{1883,-.163f},{1888,.154f},{1894,.72f},{1905,.39f},{1925,end.act.rise}});
    a.ask=.17f+.34f*ramp(1890,1903,1915,1936,f);
    a.uneven=.16f+.24f*arc(1883,1937,f);
    a.blink=gauss(f,1890.52f,1.47f)+gauss(f,1919.44f,1.68f);
    a.worry=.23f+.12f*ramp(1898,1906,1915,1932,f);
    a.part=.14f+.17f*arc(1898,1930,f);a.purse=.34f-.19f*back;
    a.aperture=.98f+.13f*arc(1891,1936,f);
    return p;
}
} // namespace milo
