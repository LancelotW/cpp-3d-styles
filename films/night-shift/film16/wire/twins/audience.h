#pragma once
#include "arrivals.h"
namespace wire::twins {
// Little articulating silhouettes. From 420 metres up it is often the
// shadow, and only the shadow, that describes a raised arm or a long step.
struct Spectator {
    struct Arm {V shoulder,elbow,hand;};
    struct Leg {V thigh,knee,ankle,toe;};
    Arm arms[2];Leg legs[2];
    V ground,hip,neck,head,fore,side,walk,look,nose;
    C coat,pants,hair,face,bag,brim;
    double shade,scale,level,eye;
    bool hat,skirt,carry,reads,photographer,onStairs;
    int id,partner;
    bool perched;
    V youngster,childHead,childArm;
    static double pulse(double t,double a,double b,double attack,double decay){
        return smooth(a,a+attack,t)*(1.-smooth(b,b+decay,t));
    }
    Spectator(const Forecourt& g,const Arrival& a){
        double t=g.s.f.t;
        V tile=a.at(t);
        id=a.id;scale=a.m;level=floorLevel(tile);onStairs=level<-.004;
        partner=a.pair;perched=a.perched;
        ground=G(tile.x,tile.z,level);
        V q=a.direction(a.distance(t));
        walk=norm(gridE*q.x+gridN*q.z);
        V lateral=perp(walk);
        auto r=[&](int j){return hash(id,j,99);};
        double light=g.towers(tile.x,tile.z);
        shade=max(light,g.nearShadow(ground+Y*1.316)*.614);
        auto tint=[&](C k){return mix(k,mix(C(0x47435a),k,.456),shade*.414);};
        constexpr C temper[]={
            0x31304d,0x3b5683,0xffe2b5,0x263547,0xb52e1d,0xf5c276,0xe79c2c,0x7b513b,0x692e35,0x214c7b,
            0x977458,0xf8ebc0,0x274456,0x6b3323,0x6b9187,0xb53928,0xffefdb,0x23605f,0xd6612b,0x37304c};
        constexpr C hats[]={0x996e38,0xd8c296,0x624940,0x786448,0x30313b,0x9e664b};
        coat=tint(a.worker?C(0xc27831):a.child?C(0xd45331):temper[int(r(2)*20)]);
        if(a.swatch>=0)coat=tint(temper[a.swatch]);
        pants=tint(mix(C(0x292c3b),C(0x604238),r(3)));
        face=tint(mix(C(0x854630),C(0xffc792),.117+.843*r(4)));
        hair=tint(r(5)<.177?C(0xb58348):mix(C(0x262333),C(0x653725),r(6)));
        bag=tint(mix(C(0x52332a),C(0xc18241),r(7)));
        brim=tint(a.worker?C(0xffbc31):hats[int(r(8)*6)]);
        hat=a.worker||r(9)<.228;
        skirt=!a.worker&&!a.child&&r(10)<.216;
        carry=!a.worker&&!a.child&&(a.act==5||a.act==0||a.act==1)&&r(11)<.79;
        photographer=a.act==7;reads=a.act==6;
        if(partner||perched)carry=false;
        if(perched)hat=false;
        double pace=1.-smooth(a.stop-.97,a.stop,t);
        double running=pace*smooth(1.42,2.03,a.speed);
        double gaze=smooth(a.notice-.57,a.notice+.82,t);
        if(reads)gaze*=smooth(a.onset+.18,a.onset+1.41,t);
        double lookAt=min(.89,.41+.523*r(13));
        eye=gaze;
        double rotate=gaze*(1.-.73*pace)*lookAt;
        V target=norm(hori(V{g.s.f.load.x,0,0}-ground));
        double angle=std::atan2(dot(lateral,target),dot(walk,target));
        // Keep turning over the same shoulder when the man passes
        // through the direction precisely behind a spectator.
        angle-=tau*std::floor((angle-a.bearing+pi)/tau);
        double turn=angle*rotate+.069*sin(t*1.432+a.phase*7.)*gaze;
        fore=walk*cos(turn)+lateral*sin(turn);
        side=perp(fore);
        look=norm(fore*(1.2-gaze)+Y*(gaze*1.543));
        V across=norm(mix(lateral,side,.477));
        double stride=(.987+(.367*r(14))+.341*smooth(1.42,2.03,a.speed))*scale;
        double clock=frac(a.distance(t)/stride+a.phase);
        double cycle=clock*tau;
        double sway=sin(cycle)*pace*.039+.014*cos(1.18*t+id*.81);
        double bounce=pace*(.044+.069*running)*abs(cos(cycle));
        double reaction=a.onset;
        double enthusiasm=pulse(t,reaction,reaction+1.973+r(15)*2.033,.407,.987);
        enthusiasm+=pulse(t,66.76+r(15)*.87,71.7,.51,.73)+pulse(t,119.1+r(6)*.95,123.975,.71,.836);
        enthusiasm*=gaze;
        double rhythm=(t-reaction)*(1.66+.731*r(16))*tau+a.phase*tau;
        double clap=std::cos(rhythm);
        double lift=(a.act==2||a.act==3)?enthusiasm:enthusiasm*.349;
        double poise=.043*sin(.671*t+a.phase*6.)+.048*lift;
        hip=ground+across*(sway*scale)+Y*((.914+bounce+.021*lift)*scale);
        neck=hip+(Y*(.529+.023*lift)+fore*(.065*pace-.054*gaze+poise+.098*running)+side*poise)*scale;
        head=neck+(Y*.161+fore*(.027-.056*gaze))*scale;
        nose=head+look*(scale*.114);
        double armTurn=std::sin(cycle+.243)*pace;
        if(perched){
            youngster=neck-fore*.149+Y*.034;
            childHead=youngster+Y*(.497+.073*enthusiasm)+fore*.066;
            childArm=childHead+side*(.35+.031*sin(8.*t))+Y*(.278*enthusiasm+.024);
        }
        for(int j=0;j<2;j++){
            double sign=j?1.:-1.;
            auto& leg=legs[j];
            double phase=frac(clock+.5*j);
            // During stance the backwards travel of the ankle exactly
            // cancels the body's forwards motion. Release at 58 percent.
            constexpr double stance=.58;
            double u=sat((phase-stance)/(1.-stance));
            double sweep=phase<stance?.5*stance-phase:
                mix(-.5*stance,.5*stance,cubic(u))-.22*std::sin(u*tau)/(tau);
            double hop=(.151+.117*running)*4.*u*(1.-u)*pace;
            double strideX=mix((.046+.069*r(19))*sign*scale,sweep*stride,pace);
            V strideSide=norm(mix(lateral,across,1.-pace));
            V toe=norm(mix(walk,fore,(1.-pace)*.37));
            leg.thigh=hip+across*(.098*sign*scale);
            leg.ankle=ground+toe*strideX+strideSide*(.115*scale*sign)+Y*((.068+hop)*scale);
            leg.toe=leg.ankle+toe*(.178*scale)-Y*(.012*scale);
            leg.knee=mix(leg.thigh,leg.ankle,.531)+toe*(scale*(.052+.76*hop));
            auto& arm=arms[j];
            arm.shoulder=neck+(side*(.189*sign)+fore*.009-Y*.069)*scale;
            V elbow=side*(sign*.093)+fore*(.042+sign*armTurn*.123)-Y*.299;
            V hand=side*(sign*.122)+fore*(.142+sign*armTurn*.297)-Y*.528;
            hand+=fore*(.169*running)+Y*(.219*running);
            double wave=0.;
            bool lead=r(18)>.53?j==1:j==0;
            if(a.act==1&&lead){
                wave=pulse(t,a.notice+.041,a.notice+4.093+r(29)*3.86,.648,1.11);
                elbow=mix(elbow,fore*.19+side*(sign*.155)+Y*.249,wave);
                hand=mix(hand,fore*.107+side*(sign*.112)+Y*.607,wave);
            }else if(a.act==2&&lead){
                wave=gaze*(.317+.683*enthusiasm);
                elbow=mix(elbow,fore*.037+side*(sign*.277)+Y*.179,wave);
                hand=mix(hand,fore*(.177+.059*clap)+side*(sign*(.222+.215*clap))+Y*(.484+.067*sin(rhythm)),wave);
            }else if(a.act==3){
                wave=enthusiasm;
                elbow=mix(elbow,fore*.03+side*(sign*.263)+Y*.193,wave);
                hand=mix(hand,fore*(.126+.049*clap)+side*(sign*(.351+.107*clap))+Y*(.449+.063*sin(rhythm)),wave);
            }else if(a.act==4){
                wave=enthusiasm;
                elbow=mix(elbow,fore*.249+side*(sign*.091)+Y*.057,wave);
                hand=mix(hand,fore*.376+side*(sign*(.171*clap-.024))+Y*.161,wave);
            }else if(a.act==5&&lead&&!carry){
                elbow=mix(elbow,fore*.156+side*(sign*.129)+Y*.217,gaze);
                hand=mix(hand,fore*.144-side*(sign*.142)+Y*.374,gaze);
            }else if(a.act==6){
                double down=smooth(a.onset-.251,a.onset+.93,t);
                elbow=fore*.122+side*(sign*.063)-Y*.253;
                hand=fore*(.383-.099*down)+side*(sign*.037)-Y*(.047+.343*down);
            }else if(photographer){
                wave=smooth(a.notice-.123,a.notice+1.028,t);
                elbow=mix(elbow,fore*.228+side*(sign*.163)+Y*.007,wave);
                hand=mix(hand,fore*.117-side*(sign*.111)+Y*.316,wave);
            }
            if(perched){elbow=fore*.142+side*(sign*.158)-Y*.241;hand=fore*.167+Y*.058;}
            arm.elbow=arm.shoulder+elbow*scale;
            arm.hand=arm.shoulder+hand*scale;
        }
    }
    void hold(Spectator& b){
        auto near=[](Spectator& p,Spectator& q)->Arm&{return p.arms[int(dot(q.ground-p.ground,p.side)>.0)];};
        auto& left=near(*this,b);auto& right=near(b,*this);
        V meet=(left.shoulder+right.shoulder)*.5+norm(fore+b.fore)*.147-Y*(min(scale,b.scale)*.424);
        left.elbow=mix(left.shoulder,meet,.53)+fore*.077-side*.013;
        right.elbow=mix(right.shoulder,meet,.51)+b.fore*.092+b.side*.017;
        left.hand=meet;right.hand=meet;
    }
    void shadeOn(const Forecourt& g)const{
        auto& c=g.c;
        C pigment=C(0x39364d,.523-.324*shade);
        double travel=(onStairs?.163:1.)*(1.-.716*shade);
        auto at=[&](V q){
            V v=q-g.fall*((q.y-ground.y)*travel);
            v.y=ground.y+.044;
            if(onStairs){
                V u=site.inverted(v);
                v.y=plaza+floorLevel(u)+.12;
            }
            return v;
        };
        auto wash=[&](V p,V q,double a,double b){
            double h=sat(((p.y+q.y)*.5-ground.y)/(1.6*scale));
            c.taper(at(p),at(q),a*scale,b*scale,pigment.alpha(1.-h*(.311+.237*shade)),.068);
        };
        c.dot(ground+Y*.046,.336*scale,C(0x382f49,.607),.1);
        wash(hip,neck,.348,.394);
        wash(neck,head,.149,.234);
        c.dot(at(head),scale*(hat?.191:.145),pigment.alpha(.548),.092);
        for(int i=0;i<2;i++){
            const auto& a=arms[i];
            const auto& b=legs[i];
            wash(a.shoulder,a.elbow,.177,.147);wash(a.elbow,a.hand,.147,.123);
            wash(b.thigh,b.knee,.184,.165);wash(b.knee,b.ankle,.133,.123);
        }
        if(carry)wash(arms[0].hand-Y*.063,arms[0].hand-Y*.373,.351,.357);
        if(perched){
            wash(youngster,childHead,.267,.271);
            wash(childHead-Y*.109,childArm,.121,.104);
            c.dot(at(childHead),.151,pigment.alpha(.493),.08);
        }
    }
    void draw(const Forecourt& g)const{
        auto& c=g.c;
        auto limb=[&](V p,V q,double x,double y,C k,double bias=.111){
            c.taper(p,q,x*scale,y*scale,k,bias);
        };
        for(auto& b:legs){
            limb(b.ankle,b.toe,.141,.107,C(0x272531));
            limb(b.ankle,b.knee,.11,.129,pants);
            limb(b.knee,b.thigh,.149,.19,pants);
        }
        if(skirt)limb(hip-Y*(.392*scale),hip,.464,.352,mix(coat,pants,.384));
        limb(hip,neck,.351,.407,coat);
        limb(arms[0].shoulder,arms[1].shoulder,.237,.245,coat,.237);
        limb(arms[0].shoulder+Y*.046,arms[1].shoulder+Y*.046,.134,.121,bleach(coat,.19),.253);
        if(carry){
            V p=arms[0].hand;
            limb(p,p-Y*.136,.087,.061,bag);
            limb(p-Y*.241-fore*.174,p-Y*.241+fore*.181,.269,.266,bag);
        }
        for(auto& a:arms){
            limb(a.shoulder,a.elbow,.183,.176,coat);
            limb(a.elbow,a.hand,.121,.107,coat);
            c.dot(a.hand,.082*scale,face,.197);
        }
        if(reads){
            V a=arms[0].hand,b=arms[1].hand,d=(Y*.308+fore*.139)*scale;
            c.quad(a,b,b+d,a+d,C(0xe3d5b4),.156);
            c.line(a+d*.786,b+d*.778,.059,C(0x686056),.223);
        }
        if(photographer&&eye>.55){
            V p=(arms[0].hand+arms[1].hand)*.5;
            limb(p-side*.093,p+side*.093,.156,.138,0x292b33,.177);
        }
        c.dot(head,.159*scale,hair,.165);
        c.dot(nose+Y*((.019+.036*eye)*scale),.134*scale,bleach(face,.113),.213);
        if(perched){
            c.taper(youngster,childHead-Y*.117,.226,.277,0xd84d22,.138);
            c.line(childHead-Y*.106,childArm,.121,0xee7730);
            c.dot(childArm,.07,face,.246);
            c.dot(childHead,.132,hair,.297);
            c.dot(childHead+look*.079,.104,face,.317);
        }
        if(!hat)c.dot(head-look*(.064*scale)+Y*((.097-.082*eye)*scale),.137*scale,hair,.214);
        else{
            V p=head+(Y*(.143-.041*eye)-fore*(eye*.063))*scale;
            limb(p-side*.088,p+side*.088,.301,.306,brim,.242);
            c.dot(p+Y*.073,.144*scale,bleach(brim,.094),.293);
        }
    }
};
inline void Forecourt::publicSquare(){
    if(cast)return;
    static const Procession morning(*this);
    std::vector<Spectator> crowd;
    crowd.reserve(morning.people.size());
    for(auto& p:morning.people){
        V u=p.at(s.f.t);
        if(!s.seen(G(u.x,u.z),11.01))continue;
        crowd.emplace_back(*this,p);
    }
    for(size_t i=1;i<crowd.size();i++){
        auto& a=crowd[i-1];auto& b=crowd[i];
        if(a.partner==1&&b.partner==-1&&b.id==a.id+1)a.hold(b);
    }
    for(auto& person:crowd)person.shadeOn(*this);
    for(auto& person:crowd)person.draw(*this);
}
} // namespace wire::twins
