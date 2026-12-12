#pragma once
#include "timing.hpp"
namespace actor {
// Metres. Screen x to the right, y down. The origin is the ground under
// the translating body reference. Index zero is his right, nearest the lens.
struct Pose {
    double x=0,top=0,speed=0,clock=0,front=0,local=0;
    Pt hip,eye,head,chest,knee[2],sole[2],palm[2],toe[2],shoulder[2];
    Pt ankle[2],thigh[2],heel[2],elbow[2],wrist[2],clavicle,nape,base;
    bool contact[2]={},victor=false;
    double pitch[2]={},grip[2]={},hand[2]={},strike[2]={},clearance[2]={};
    double lean=0,chin=0,phase=0,wind=0,pain=0,breathe=0,look=0,brace=0,turn=0;
    double release=0,focus=0,shock=0,up=0,stall=0,blink=0;
    // Signed depth displacements. An elbow moves away from the ribs, the
    // hand then travels back towards the centre line as it comes up.
    double armDepth[2]{},foreDepth[2]{},reachIn[2]{};
};
namespace motion {
// The far hand meets the top face, a little back from the bevel. The
// designer of the passage and the arm solve use this same physical mark.
constexpr double railHeight=.943, railTouch=53.20, railRelease=54.40;
inline double railMark(){return pos(railTouch)+.579;}
inline Pt joint(Pt a,Pt d,double up,double down,int direction){
    Pt q=d-a;double n=std::min(up+down-.0005,std::max(std::abs(up-down)+.001,q.length()));
    double along=(sq(up)-sq(down)+n*n)/(2*n);
    double h=std::sqrt(std::max(.0,sq(up)-along*along));
    return a+q.unit()*along+q.unit().perp()*(direction*h);
}
inline void boot(Pose&p,double t,int i,const Contact& curr,const Contact& next){
    double clock=pos(t,p.victor),move=step(.54,2.2,p.speed);
    double place=curr.plant,angle=0,high=0;
    double downPitch=p.victor?-.131:(i?-.174:-.079)*(.62+.38*move);
    double roll=p.victor?1.064:(i?.819:.436)*(.4+.60*move);
    if(!p.victor&&curr.t==49.114)roll=.391;
    p.contact[i]=t<=curr.off;
    p.strike[i]=t-curr.t;
    if(p.contact[i]){
        double f=cap((t-curr.t)/(curr.off-curr.t));
        angle=downPitch*(1-step(.0,.208,f))+roll*step(i?.44:.61,1.,f);
        if(!p.victor&&curr.t==49.114)angle=.253-.083*step(.0,.31,f)+.221*step(.55,1.,f);
    }else{
        double u=cap((t-curr.off)/(next.t-curr.off));
        double f=step(0.,1.,u);
        place=mix(curr.plant,next.plant,f);
        double sway=std::sin(pi*u);
        double high0=p.victor?.279:((i?.151:.081)*(.33+.67*move));
        high=high0*sway*(.18+.82*sway)*(1.+.37*std::cos(pi*u));
        angle=mix(roll,downPitch,step(.26,.92,u))+(p.victor?.29:i?.214:.159)*bump(u,0,.67);
        if(!i&&!p.victor&&curr.t==48.30){
            // He takes the weight straight off his right knee. The toe
            // checks the ground behind the other foot before trusting it.
            high=.096*sway*(.78+.22*sway);
            angle=mix(roll,.253,step(.26,1,u))+.14*seq(u,.03,.29,.38,.84);
            place=mix(curr.plant,next.plant,step(.0,.946,u))-.128*sway*sway;
        }
        if(!i&&!p.victor&&curr.t==52.965){
            // Clear the supporting ankle in silhouette. The heel comes
            // back first; the toes hang, then search forward for the floor.
            high=.032*bump(u,0,1)+.054*seq(u,.025,.245,.70,.94);
            angle=mix(roll,.547,step(0,.26,u))-(.547-downPitch)*step(.67,1,u);
            place=mix(curr.plant,next.plant,step(.48,1,u))-.226*seq(u,0,.38,.465,.88);
        }
    }
    p.pitch[i]=angle;p.clearance[i]=high;
    double contactPivot=angle<0?-.055:.167;
    double freePivot=mix(-.055,.167,step(-.119,.167,angle));
    Pt pivot={mix(contactPivot,freePivot,step(.012,.039,high)),0};
    p.sole[i]=Pt{place-clock,-high}+pivot-rot(pivot,angle);
    auto sole=[&](double x,double y){return p.sole[i]+rot({x,y},angle);};
    p.ankle[i]=sole(0,-.083);p.heel[i]=sole(-.055,0);p.toe[i]=sole(.167,0);
    p.clearance[i]=-std::max(p.heel[i].y,p.toe[i].y);
}
inline Pose solve(double t,bool fast){
    Pose p;p.clock=t;p.victor=fast;p.speed=velocity(t,fast);
    auto& hits=contacts(fast);
    int k=0;while(k+1<(int)hits.size()&&hits[k+1].t<=t)++k;
    k=std::min((int)hits.size()-3,std::max(1,k));
    auto c=hits[k];double part=cap((t-c.t)/(hits[k+1].t-c.t));
    double r=pi*(c.foot+part);p.phase=r;
    double fastness=step(.64,2.25,p.speed);
    double wobble=.5*std::sin(3.38*t)+.31*std::sin(5.71*t)+.19*std::sin(1.232*t);
    // Load arrives through the foot. The dip of the pelvis and the
    // softer, later expression of effort travel on different clocks.
    double dip=0,effortOnFace=0;
    for(int n=std::max(k-1,0);n<=k+1;++n){
        auto& h=hits[n];double z=h.t,next=hits[n+1].t;
        double forward=fast?.078:(h.foot?.146:.118);
        double start=fast?.064:(h.foot?.057:.071);
        double peak=fast?.081:(h.foot?.046:.06);
        double release=std::max(z+forward+.08,next-(fast?.069:.051));
        double a=seq(t,z-start,z+forward,z+forward+.005,release);
        dip+=peak*a;
        effortOnFace+=seq(t,z-.052,z+forward+.013,z+forward+.033,release+.04)*(h.foot?.19:.59);
    }
    double plunge=seq(t,48.26,48.62,48.77,50.12);
    double catchwall=seq(t,52.81,53.19,54.27,54.98);
    double rest=seq(t,railTouch,53.58,53.79,54.27);
    double tend=seq(t,48.45,48.77,49.01,49.54);
    p.shock=plunge;p.stall=catchwall;p.brace=seq(t,52.61,railTouch,railRelease,55.03);
    p.release=step(82.36,84.92,t);
    p.up=seq(t,71.34,72.08,82.19,84.38);
    p.focus=seq(t,71.19,71.48,82.18,83.46);
    p.breathe=.67*std::sin(t*5.61+.21*std::sin(t*2.))+ .33*std::sin(t*3.21+.91);
    p.wind=wobble;
    p.pain=fast?0.:(effortOnFace+.079*wobble+plunge*.56+catchwall*.28);
    for(int i=0;i<2;++i){int h=k-((c.foot==i)?0:1);boot(p,t,i,hits[h],hits[h+2]);}
    // Center of mass falls after impact and rises before the toe releases.
    // Actual ankle reach bounds the arc where a shoe is carrying the load.
    double hipH=(fast?.929:.908)-dip*(.52+.48*fastness)+.0041*wobble;
    hipH+=-.085*plunge-.018*tend-.038*catchwall-.024*rest-.018*p.release;
    p.hip={.006*std::sin(2*r-.66)+.014*plunge,0};
    p.turn=std::cos(r-.27)*(.77+.23*fastness);
    for(int i=0;i<2;++i){
        p.thigh[i]={p.hip.x+(i?-1.:1.)*.024*p.turn,0};
        if(!p.contact[i]){
            // The foot is now free. Pull the heel up and in if necessary,
            // rather than dragging the hips down in the flight phase.
            Pt v=p.ankle[i]-Pt{p.thigh[i].x,-hipH};
            double len=v.length(),margin=fast?.051:.034;
            double start=.889-margin;
            auto& cur=hits[k-(c.foot==i?0:1)];
            auto& to=hits[k+2-(c.foot==i?0:1)];
            double u=cap((t-cur.off)/(to.t-cur.off));
            double ease=seq(u,0,.083,.894,1.);
            if(len>start){
                double dest=start+margin*std::tanh((len-start)/margin);
                Pt delta=v*((dest/len-1.)*ease);
                p.sole[i]=p.sole[i]+delta;p.ankle[i]=p.ankle[i]+delta;
                p.heel[i]=p.heel[i]+delta;p.toe[i]=p.toe[i]+delta;
                p.clearance[i]-=delta.y;
            }
        }
        double dx=p.ankle[i].x-p.thigh[i].x;
        hipH=std::min(hipH,std::sqrt(std::max(.20,sq(.893)-dx*dx))-p.ankle[i].y);
    }
    p.hip.y=-hipH;
    for(int i=0;i<2;++i){
        p.thigh[i].y=p.hip.y+(i?-.006:.006)*p.pain;
        p.knee[i]=joint(p.thigh[i],p.ankle[i],.449,.451,-1);
    }
    p.lean=(fast?.173:.158)+.025*p.breathe+.009*std::sin(2*r-.89)+.018*wobble;
    p.lean+=.049*p.pain+.167*plunge+.106*catchwall-.084*p.up+.094*p.release;
    // The foot fails first. He folds over the thigh late, then a second
    // time onto his palm. His head hangs for a beat after the hips rise.
    p.lean+=.224*tend+.134*rest+.035*catchwall;
    if(fast)p.lean+=.118*seq(t,1.18,1.43,1.5,1.96)-.069*step(1.54,2.61,t)-.058*seq(t,1.81,2.21,2.72,3.7);
    p.chin=(fast?.012:.188)+.021*wobble+.029*std::sin(2*r-1.18)+.107*p.pain;
    p.chin+=.21*plunge+.096*catchwall-.215*p.up+.11*p.release-.08*seq(t,56.18,57.02,58.7,60.1);
    if(fast)p.chin-=.13*seq(t,1.47,1.91,2.65,3.41);
    if(!fast){
        // A slight nod trails each loading of the hips. When he hears the
        // spectators his eyes answer first. The neck follows a moment later.
        double listen=seq(t,71.34,71.96,72.64,74.28);
        double check=seq(t,40.34,40.82,40.96,41.62);
        double lower=seq(t,48.48,48.90,49.15,49.78)+seq(t,53.15,53.47,53.78,54.32);
        p.chin-=.029+.028*std::sin(2*r-1.18);
        p.chin+=.018*std::sin(2*r-1.81)+.036*check+.081*lower-.041*listen;
        p.chin+=.176*seq(t,48.55,48.89,49.12,49.59)+.202*seq(t,53.23,53.68,53.86,54.22)
                -.117*seq(t,53.96,54.29,54.53,54.92);
        double alert=seq(t,71.23,71.42,72.22,72.86);
        p.chin=mix(p.chin,.141-.221*step(71.39,72.05,t)+.004*p.breathe,.78*alert);
    }
    p.look=.13+.09*wobble+.58*p.focus-.34*catchwall;
    p.base=p.hip+rot({0,-.038},p.lean);
    p.clavicle=p.hip+rot({.015+.004*wobble,-.494-.011*p.breathe+.01*p.pain},p.lean);
    p.nape=p.clavicle+rot({-.022,-.051},p.lean);
    p.chest=p.hip+rot({.06+.004*p.breathe,-.366},p.lean);
    p.front=(p.hip+rot({.133+.007*p.breathe,-.383},p.lean)).x;
    p.head=p.clavicle+rot({.058+.009*p.pain,-.154+.005*p.breathe+.009*p.pain-.011*p.up},p.lean);
    if(!fast){
        p.head=p.head+rot({.006+.004*p.breathe-.011*p.focus,
                            .006+.001*std::sin(2*r-.95)},p.lean);
        // Neck extensors partly absorb the vertical impulse. The crowd
        // draws his attention away from the ground on the next load.
        double still=seq(t,71.25,71.52,72.11,72.72);
        double brace=step(.15,.96,p.stall+p.shock);
        p.head.y-=(.24+.26*still)*(dip-.022)*(1.-.7*brace);
        p.head.x+=.0058*std::sin(2*r-2.4)-.0045*still;
        p.head.y=mix(p.head.y,-1.505-.023*p.up,.29*still);
    }
    p.eye=p.head+rot({.058,-.012},p.chin);
    p.top=(p.head+rot({.004,-.120},p.chin)).y;
    for(int i=0;i<2;++i){
        double side=i?-1.:1.;
        double u=std::cos(r-.31)*side;
        double power=fast?1.16:(.49+.51*fastness)*(1.-.60*catchwall-.29*plunge);
        if(!fast)power*=.953+side*.039+.046*std::sin(3.38*t+.62*side)+.043*p.up;
        p.shoulder[i]=p.clavicle+rot({-.026-.047*p.turn*side,.011+side*.011*std::sin(r-.38)-.013*p.pain*side},p.lean);
        double recede=0.;
        if(!fast){
            // Only the lateral end of the clavicle swings. Let the whole
            // arm settle fractionally later than the ribs after a footfall.
            double lead=std::cos(r-.23)*side;
            double drop=.011+.008*std::sin(r-.58)*side+.007*std::sin(2*r-1.08);
            drop+=.004*p.breathe-.008*p.pain*side+.007*catchwall+.011*p.release;
            // As his left shoulder comes round, the front of the vest
            // turns towards us. Show the leading upper arm above the bib.
            // Keep the ledge solve and its frame of first contact fixed.
            double swing=(1.-.49*plunge)*(1.-catchwall)*(1.-p.release);
            double around=i?step(-.19,.88,-lead)*swing:0.;
            recede=i?step(-.12,.81,lead)*swing:0.;
            p.shoulder[i]=p.clavicle+rot({-.032-.032*lead-.006*p.breathe+.047*around-.027*recede,drop-.004*around},p.lean);
        }
        double upper=-.253-(.683*u+.12*std::sin(r-.19)*side)*power+.06*wobble;
        upper+=.078*side*plunge-.12*catchwall-.021*side;
        double elbow=upper+2.136+.116*u*power-.079*p.pain-.402*plunge-.56*catchwall-.51*p.release;
        elbow+=.036*std::sin(r-.4)*side+.024*p.breathe;
        double wrist=elbow-.136-.091*std::cos(r+.67*side)-.23*p.release;
        wrist+=.041*std::sin(t*4.119+side*.61)-.096*seq(t,48.36,48.88,49.43,50.4);
        if(!fast){
            // Slow the reversals, leaving the wrist and elbow to articulate
            // independently. The far hand trails the near one very slightly.
            double late=std::cos(r-(i?.51:.45))*side;
            double recoil=std::sin(r-.20)*side;
            upper=-.224-(.706*late+.036*recoil)*power+.043*wobble-.016*side;
            upper+=.077*side*plunge-.114*catchwall-.032*p.pain*side;
            if(i)upper+=.083*step(-.2,.76,-late)*power;
            elbow=1.902-.533*power*std::cos(r-.61)*side-.051*recoil;
            elbow+=.045*wobble+.044*p.breathe-.065*p.pain-.379*plunge-.53*catchwall-.54*p.release;
            wrist=elbow-.174-.11*std::sin(r-.62)*side-.162*p.release;
            wrist+=.063*std::sin(t*3.73+side*.68)-.095*seq(t,48.36,48.88,49.43,50.4);
        }
        p.grip[i]=cap(.55+.19*std::cos(r+.57)*side+.16*p.pain-.24*p.up-.18*p.release);
        if(!fast){
            double uncurl=seq(t,71.3+.09*i,71.9+.09*i,72.38+.08*i,73.21+.11*i);
            p.grip[i]=cap(.516+.128*std::cos(r-.33)*side+.09*p.pain-.093*p.up-.23*p.release+.059*std::sin(t*3.93+side)-.149*uncurl);
            wrist-=.063*uncurl;
        }
        auto gesture=[&](double weight,double upperArm,double forearm,double hand,double grip){
            upper=mix(upper,upperArm,weight);elbow=mix(elbow,forearm,weight);
            wrist=mix(wrist,hand,weight);p.grip[i]=mix(p.grip[i],grip,weight);
        };
        if(fast){
            // There is one jubilant release, and only at the first line.
            double reach=seq(t,1.443,2.16,2.68,3.76);
            double wave=.077*std::sin(7.2*t)+.036*std::cos(12.*t);
            p.grip[i]=.46+.17*u;
            if(i){
                gesture(reach,1.94+wave,2.801+.64*wave,2.854+1.7*wave,.055);
                p.shoulder[i].y-=.028*reach;
            }else gesture(reach,-1.073+.18*u,-.16-.15*u,-.398-.23*u,.099);
        }else{
            if(i)gesture(seq(t,48.31,48.531,48.658,49.17),.55+.12*wobble,1.63,1.38,.079);
            else{
                gesture(seq(t,48.30,48.535,48.65,49.704),-.66,.56,.32,.122);
                gesture(seq(t,53.035,53.539,54.039,54.584),-.43,.813,.39,.23);
            }
            // After the line the wrists let go one after the other. He
            // keeps moving, though the hands have stopped driving him.
            double tired=step(i?83.193:82.941,i?84.893:84.51,t);
            gesture(tired,-.235-.287*u,.526-.326*u,.277-.306*u,.206+.07*u);
        }
        double frontal=step(-.77,.45,upper);
        double sweep=(1.-p.release)*(1.-(i?p.brace:0.));
        if(!fast){
            p.armDepth[i]=side*(.041+.013*frontal+.005*std::sin(r-.82)*side)*sweep;
            // A relaxed arm does not travel on rails beside the body. On
            // the return his left wrist turns in behind his lower ribs.
            p.foreDepth[i]=-side*(.031+.079*frontal+.011*std::sin(r-.35)*side+.103*recede)*sweep;
            p.reachIn[i]=(.061+.105*frontal+.036*p.grip[i]+.117*recede)*sweep;
            if(i){
                // Turn his left shoulder into the wall. The rail lies away
                // from the camera, so the forearm recedes in depth while
                // the elbow stays clear of his ribs under load.
                double load=seq(t,52.77,53.19,54.39,54.86);
                p.shoulder[i]=p.shoulder[i]+rot({.063,-.005},p.lean)*load;
                p.armDepth[i]-=.047*load;
                p.foreDepth[i]-=.148*load;
            }
        }
        double humerus=std::sqrt(sq(.303)-sq(p.armDepth[i]));
        double radius=std::sqrt(sq(.257)-sq(p.foreDepth[i]));
        auto a=p.shoulder[i],b=a+down(upper,humerus),d=b+down(elbow,radius);
        if(i==0&&!fast&&tend>0){
            // He reaches for the bad knee, checking the movement on the
            // thigh. Let the fingertips lead out, without stretching bones.
            Pt goal=p.knee[i]+Pt{-.020,-.156};
            Pt v=goal-a;
            double span=humerus+radius-.021;
            if(v.length()>span)goal=a+v.unit()*span;
            d=mix(d,goal,tend);b=joint(a,d,humerus,radius,1);
            wrist=mix(wrist,.285+.042*p.wind,tend);
            p.grip[i]=mix(p.grip[i],.057,tend);
        }
        if(i==1&&!fast){
            double palmX=railMark()-pos(t);
            Pt target={palmX-.077,-railHeight-.036};
            d=mix(d,target,p.brace);
            // Raise the hand clear of the lip on both the approach and
            // the push away, keeping the centre of the hold motionless.
            d.y-=.072*seq(t,52.86,53.046,53.073,railTouch)
                +.065*seq(t,railRelease,54.576,54.76,55.018);
            b=joint(a,d,humerus,radius,1);wrist=mix(wrist,pi*.5,p.brace);
            p.grip[i]*=1.-p.brace;
        }
        p.elbow[i]=b;p.wrist[i]=d;p.hand[i]=wrist;
        p.palm[i]=d+down(wrist,.077*(1.-p.reachIn[i]))+Pt{0,.036}*(i?p.brace:0.);
    }
    for(double when:{1.83,3.62,23.71,27.16,28.901,31.37,35.28,37.72,40.65,42.46,46.58,48.5,49.31,51.14,53.61,56.31,59.214,62.19,66.74,69.41,71.237,73.75,75.85,79.37,81.32,82.57,84.66}){
        p.blink=std::max(p.blink,seq(t,when-.052,when,when+.026,when+.107));
    }
    return p;
}
}
inline Pose sample(const std::string& shot,double seconds){
    bool fast=shot=="full";double start=motion::clockStart(shot),now=start+seconds;
    auto p=motion::solve(now,fast);p.x=motion::pos(now,fast)-motion::pos(start,fast);p.local=seconds;
    return p;
}
}
