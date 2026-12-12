#pragma once
#include "sculpture.hpp"
namespace pond {
namespace limbs {
struct Legging {
    Sculpt& sc; const Life& a;
    float z,scale;
    V f,side,offset;
#ifdef POND_STUDY
    V marker[16]{};
#endif
    explicit Legging(Sculpt& ctx,int sign):sc(ctx),a(ctx.a),z(sign) {
        scale=a.size*.001f;
        offset=V(0,0,-.0044f*a.walk*cosf(a.step));
        if(a.identity<1300&&a.identity>0&&a.walk<.001f)offset.x=(.005f*a.squat-.0033f*a.thump)*(1.f-a.air);
        if(a.identity==0) {
            offset.x=(.008f*a.squat-.006f*a.thump)*(1.f-a.air);
            offset+=a.landingOffset*(1.f-a.air);
            for(auto& j:leaps){
                float u=(a.t-j.a)/(j.b-j.a),c=0;
                if(u>-.07f&&u<.12f)c=-hopCoord(u);
                else if(u>.84f&&u<1.055f)c=1.f-hopCoord(u);
                offset+=V(j.dist,0,j.drift)*(c*(1.f-a.air));
            }
        }
        if(a.push>-.04f && a.push<.052f) {
            offset=V(a.takeoff.x-a.p.x,0,a.takeoff.z-a.p.z)*(1.f-a.air);
        }
    }
    // During the turn on the road the feet come round in opposite pairs.
    // Each new stance is anchored in the ground plane. The body can continue
    // to yaw and rock without taking the pads along with it.
    float stance(bool hind) {
        float yaw=a.yaw+.086f*a.sway;
        float lift=0;
        if(a.identity==1 && a.t<77.64f)yaw=0;
        if(a.identity==0) {
            bool second=hind==(z>0);
            float t=a.t;
            float start=second?64.688f:64.352f,end=second?64.99f:64.667f;
            float replant=pulse(start+.045f,end-.050f,t);
            yaw=mix(.541f,.046f,replant);
            lift=bell(start,start+.108f,end-.148f,end,t);
            start=second?66.892f:66.65f;end=second?67.108f:66.871f;
            yaw=mix(yaw,-.044f,pulse(start+.038f,end-.047f,t));
            lift+=.54f*bell(start,start+.082f,end-.103f,end,t);
            // The first leap approaches the leaf nearly side-on. The
            // original stance faces the cars, after the cut to the mirror.
            if(a.solo==1)yaw=mix(.087f,.157f,pulse(.20f,.76f,a.bound));
        }
        f=V(cosf(yaw),0,sinf(yaw));side=V(-f.z,0,f.x);
        return lift;
    }
    V groundRay(V v)const{
        V r=f*v.x+side*v.z+V(0,v.y,0);
        return norm(V(dot(a.X,r),dot(a.Y,r),dot(a.Z,r))/a.proportions);
    }
    // The longer of the two hind strokes changes on the second leap.
    // This little torsion reveals the far ankle as the near one unloads.
    float lead()const {
        if(a.identity==0)return a.t<66.f?1.f:-.82f;
        if(a.identity==1)return -.16f;
        return .47f*sinf(a.identity*7.173f+a.t*.571f);
    }
    static V arc(V p,V around,float angle){
        V d=p-around;
        float c=cosf(angle),s=sinf(angle);
        return around+V(d.x*c+d.y*s,d.y*c-d.x*s,d.z);
    }
    // The stance phase cancels body advance. Only the returning foot
    // translates across the stone. Opposite fore/hind feet move together.
    void plant(float phase,float& reach,float& lift)const {
        float q=phase/TAU;q-=floorf(q);
        constexpr float flight=.432f;
        float swing=pulse(0,flight,q);
        reach=a.walk*(swing-q-.5f*(1-flight))*a.stride/18.f;
        lift=a.walk*bell(0,.14f,.244f,flight,q);
    }
    V rest(V p) const {
        V q=a.p+offset+(f*p.x+side*p.z+V(0,p.y,0))*scale;
        q.y+=a.floorAt(q)-a.terrain;
        return a.local(q);
    }
    V ground(V p,float height=0) const {
        V world=a.world(p);float y=a.floorAt(world)+height*scale;
        if(world.y>=y)return p;
        world.y=y;return a.local(world);
    }
    V target(V feet,V behind,float w) const {
        return ground(mix(rest(feet),behind,w),.32f);
    }
    void contact(V p,float x,float d,float opacity)const{
        if(sc.lod<=0)return;
        V v=a.world(p);float k=pulse(.019f,.001f,v.y);
        if(k>.025f)sc.s.contact(V(v.x,0,v.z),x*scale,d*scale,opacity*k);
    }
    // Intersect the two spheres swept out by a pair of bones, choosing the
    // pole on the side toward which the knee (or elbow) naturally folds.
    static V joint(V socket,V end,V pole,float upper,float lower) {
        V d=end-socket;
        float dist=std::max(.001f,len(d));
        V ray=d/dist;
        float x=(dist*dist+upper*upper-lower*lower)/(2*dist);
        x=std::clamp(x,-upper,upper);
        float y=std::sqrt(std::max(.0f,upper*upper-x*x));
        V centre=socket+ray*x;
        V bend=pole-centre;
        return centre+norm(bend-ray*dot(bend,ray))*y;
    }
    void digital(V base,V dir,V fan,float length,float weight,float size,int index,bool hind){
        auto mat=sc.material(Toe);
        float k=z*(index-1.5f);
        V up=norm(cross(fan,dir))*z;
        V curl=up*(1.7f*weight+1.3f*(.3f+.12f*k));
        V def=fan*((hind?1.98f:1.03f)*sinf(3.17f*k+.97f*z));
        auto p=[&](float t,float lift){
            V q=base+dir*(length*t)+def*std::sin(PI*t)+curl*(std::sin(TAU*t)*.31f)+up*lift;
            V v=a.world(q);
            float gap=v.y-a.floorAt(v)-(.88f-.08f*t)*size*scale;
            v.y-=std::max(0.f,gap)*pulse(.36f,1.f,t)*pulse(.33f,0.f,weight)*pulse(.004f,.0008f,a.airborne());
            return ground(a.local(v),(1.02f-.26f*t)*size);
        };
        V tip=p(1.f,-.79f-weight*1.81f), a0=p(.032f,.0f), b=p(.34f,-.10f+.48f*weight),c=p(.68f,-.42f),d=p(.89f,-.77f-.9f*weight);
        auto kx=[&](V p,float v){return Section{p,v*size,v*size};};
        if(sc.lod>0){
            sc.sweep({kx(a0,1.53f),kx(mix(a0,b,.64f),1.26f),kx(b,1.37f),kx(mix(b,c,.37f),1.07f),kx(c,1.26f),
                      kx(mix(c,d,.46f),.934f),kx(d,.86f),kx(tip,1.08f),kx(tip+dir*.74f*size,.67f),kx(tip+dir*1.04f*size,.025f)},
                     sc.q(8,6,4),sc.q(2,1,1),fan,mat);
            if(sc.lod>=2) {
                sc.sweep({kx(tip-dir*.12f*size+up*.25f,.96f),kx(tip+dir*.63f*size+up*.18f,.77f),kx(tip+dir*1.11f*size+up*.04f,.08f)},8,1,fan,sc.material(DarkToe));
            }
        } else {sc.rod(a0,b,1.35f*size,mat,4);sc.rod(b,tip,1.03f*size,mat,4);}
#ifdef POND_STUDY
        marker[(hind?11:7)+index]=a.world(tip);
#endif
        if(sc.lod>=2)contact(tip,3,2.6f,.65f);
    }
    void fore(){
        float sign=z;
        float asym=(sign<0?-2.f:1.2f);
        float w=a.air, reach=a.brace;
        float sweepPhase=reach;
        if(a.solo){
            // The two hands come free in succession. Keep them tucked
            // below the clavicle through the kick. Rotate the carpals
            // out just before the arms open to receive the load.
            float lead=z*(a.solo==2?1.f:-1.f);
            float start=(a.solo==3?.348f:.418f)-.044f*lead;
            reach=pulse(start,.91f-.026f*lead,a.bound);
            sweepPhase=pulse(start-.053f,.946f-.031f*lead,a.bound);
        }
        float step=0,tick=0;plant(a.step+(sign<0?PI:0),step,tick);
        tick+=stance(false)*.86f;
        if(sign<0)tick+=.52f*bell(-.041f,-.011f,.001f,.021f,a.landing);
        V at(17.4f,26.65f,27.95f*z);
        V elbow=rest(V(2.8f+asym+step*8.5f,15.3f-5.f*a.squat-1.86f*a.thump+tick*2.8f,
                           z*(44.85f+4.6f*a.squat+3.7f*a.thump)));
        elbow=mix(elbow,mix(V(3.4f,15.4f,z*39.6f),V(25.f,6.4f,44.6f*z),reach),w);
        V handNear(29.4f+asym*1.4f+step*18.f,4.2f+10.42f*tick+3.98f*a.drive,47.35f*z+z*2.45f*tick);
        if(sign>0 && a.landing>-.09f&&fabsf(a.p.x)<4.42f) {
            float support=std::min(20.f,std::max(0.f,a.airborne()/scale));
            handNear.y-=support*bell(-.053f,-.012f,.001f,.019f,a.landing);
        }
        float sideLead=.057f*z*w*std::sin(reach*PI);
        float reachHand=reach+sideLead;
        V foldedHand=mix(V(-11.6f,-1.16f+2.1f*z,34.5f*z),V(53.f,-4.05f,46.2f*z),reachHand);
        V foldedPad=mix(V(-17.8f,-3.62f+2.1f*z,33.6f*z),V(60.f,-9.f,47.f*z),reachHand);
        if(a.solo&&w>0){
            float lead=z*(a.solo==2?1.f:-1.f);
            float loose=sinf(PI*reach);
            V fold(5.7f+5.5f*lead,-6.9f-2.7f*lead, (40.6f+3.6f*lead)*z);
            V catchPoint(51.f+1.8f*lead,-5.2f-1.1f*lead,46.4f*z);
            V wrist=mix(fold,catchPoint,reach)+V(-.7f,-8.4f*loose,3.f*z*loose);
            float angle=mix(2.835f,.16f,sweepPhase);
            V palm=V(7.68f*cosf(angle),-7.68f*sinf(angle)-.31f,1.13f*z);
            foldedHand=wrist;
            foldedPad=wrist+palm;
        }
        V hand=target(handNear,foldedHand,w);
        V pad=target(handNear+V(7.f,-1.6f,-1.3f*z),foldedPad,w);
        if(w>.05f) {
            V draw(0,11.72f*sinf(PI*w)*a.drive,0);
            hand+=draw;pad+=draw;
            float leading=a.identity==0&&a.t>66.f?.52f:lead();
            float sweep=-.11f*z*leading*w*(1-reach);
            hand=arc(hand,at,sweep);
            pad=arc(pad,at,sweep);
        }
        if(a.identity>=1300) {
            // The clasp behind a female's foreleg.
            elbow=V(-.91f,5.33f,57.21f*z);
            hand=V(20.14f,-17.34f,54.16f*z);
            pad=V(25.9f,-23.9f,50.6f*z);
        }
        // Elbow as a bent two-link chain. Its pole starts behind the animal
        // but rotates outward when the hands pass the chest for landing.
        V pole=elbow+V(-4.14f,-.62f,4.79f*z)*(.18f+.82f*w);
        V jointTarget=joint(at,hand,pole,25.45f,28.89f);
        elbow=ground(mix(elbow,jointTarget,a.solo?.955f+.035f*w:.82f+.17f*w),6.55f);
        V wrist=norm(pad-hand);
        float distal=PI*(1.f-reachHand)*w;
        if(a.solo)distal=(2.87f-2.73f*sweepPhase)*w;
        V swing(cosf(distal),-.19f*w-.86f*sinf(distal),(-.19f+.37f*reachHand*w)*z);
        V dir=norm(swing+(groundRay(V(1,-.03f,-.11f*z))-V(1,0,-.19f*z))*(1.f-w));
        if(a.identity>=1300)dir=norm(V(.515f,-.72f,-.63f*z));
        V breadth=norm(mix(groundRay(V(0,0,z)),V(0,0,z),w));
        V fan=norm(breadth-dir*dot(dir,breadth));
        V knuckle=pad+norm(wrist+dir)*4.3f;
#ifdef POND_STUDY
        marker[0]=a.world(at);marker[1]=a.world(elbow);marker[2]=a.world(hand);
#endif
        auto mat=sc.material(Arm);
        if(sc.lod<0){
            int around=sc.lod==-1?6:sc.lod==-2?5:4;
            auto cast=[&](V x,float r){return Section{x,r,r};};
            if(sc.lod>=-2)sc.sweep({cast(at,9.5f),cast(mix(at,elbow,.58f)+V(0,1,z*1.4f),9.7f),cast(elbow,7.95f),
                       cast(mix(elbow,hand,.29f),8.36f),cast(hand,4.68f),cast(pad,3.7f),cast(knuckle+dir*2,2.17f)},around,1,V(0,0,z),mat);
            else sc.sweep({cast(at,10.5f),cast(elbow,8.61f),cast(hand,6.1f),cast(knuckle+dir*9.f,1.67f)},around,1,V(0,0,z),mat);
            if(sc.lod>=-2) {
                for(int i=-1;i<=1;i++){
                    V v=norm(dir+fan*(i*.58f)+V(0,-.15f,0)),tip=ground(pad+v*(i?16.f:21.f),.31f);
                    sc.rod(pad,tip,1.58f,sc.material(Toe),3);
                }
            }
            return;
        }
        int n=sc.q(27,16,8), detail=sc.q(4,2,1);
        V u=mix(at,elbow,.43f)+V(-.67f,.69f,1.73f*z);
        auto out=V(0,0,z);
        if(sc.lod>0){
            sc.sweep({
                {at+V(4,3,-z*5),1.2f,2.f},
                {at,9.95f,9.1f},{u,9.64f,8.86f},
                {mix(u,elbow,.67f)+V(-1.9f,.8f,.53f*z),8.2f,7.7f},
                {elbow+V(-1.48f,.25f,.31f*z),7.35f,7.06f},
                {mix(elbow,hand,.17f)+V(0,-.45f,1.02f*z),8.87f,7.96f},
                {mix(elbow,hand,.39f)+V(.05f,.21f,1.47f*z),8.3f,7.52f},
                {mix(elbow,hand,.77f)+V(0,.21f,.36f*z),5.69f,5.24f},
                {hand,4.43f,4.09f},{mix(hand,pad,.61f),3.34f,4.45f},
                {pad,2.57f,5.59f},{knuckle,2.02f,4.61f},{knuckle+dir*2.71f,.36f,1.4f}
            },n,detail,out,mat,sc.lod>=2?.38f:0.f);
        }else{
            sc.sweep({{at,9.5f,9.1f},{u,9.25f,8.f},{elbow,7.25f,6.9f},{mix(elbow,hand,.3f),8.21f,7.65f},{hand,4.81f,4.45f},{pad,2.38f,5.f},{knuckle+dir*2,.3f,3.24f}},n,1,out,mat);
        }
        if(sc.lod>0){
            // Overlapping skin at the root of the arm, and the fold inside the wrist.
            V b=norm(u-at),v=norm(cross(b,out)),q=norm(cross(v,b));
            sc.bean(at*.64f+u*.36f+V(.22f,.24f,-.5f*z),b*15.13f,v*10.33f,q*9.14f,mat,sc.q(29,18,8),.51f);
            sc.bean(pad,dir*6.36f,fan*6.94f,norm(cross(dir,fan))*2.69f,mat,sc.q(18,10,7),.15f);
        }
        contact(elbow,12,11,.78f);contact(hand,14,8.3f,.87f);contact(pad,12,11,.88f);
        for(int i=0;i<4;i++){
            constexpr float angles[]={-.92f,-.38f,.18f,.81f};
            constexpr float lengths[]={15.7f,21.f,23.2f,15.2f};
            float theta=angles[i]+asym*.046f+w*.18f*sinf(3.4f*i+z*1.3f);
            V base=pad+fan*((i-1.5f)*3.15f)+dir*(2.4f-.61f*sq(i-1.65f));
            V ray=norm(dir*cosf(theta)+fan*sinf(theta)+V(0,-.038f-.18f*w-.13f*tick,0));
            digital(base,ray,fan,lengths[i]*(1+.036f*asym),w+tick+.46f*a.drive*(1-w),i<1?.91f:1.f,i,false);
        }
    }
    // The hind foot rolls up on the ball and then onto the long toes.
    // The end of the stroke peels away from a fixed point in the puddle.
    V rollOff(V& ankle,V& toe,float kick) const {
        V current=norm(toe-ankle);
        if(a.push<0 || a.push>.12f || a.identity>=1300) return current;
        float clock=a.push/std::max(.68f,std::sqrt(a.size))*std::max(1.f,.235f/a.duration);
        if(clock>.086f)return current;
        float heel=pulse(.000f,.063f,clock),release=pulse(.019f,.069f,clock);
        float towardFlight=pulse(.048f,.082f,clock);
        float tilt=.13f+2.58f*heel;
        V direction=groundRay(V(cosf(tilt),-sinf(tilt),z*mix(.43f,-.081f,heel)));
        V segment=norm(mix(direction,current,towardFlight));
        float sweep=2.72f*pulse(.015f,.070f,clock);
        V fingers=groundRay(V(cosf(sweep),-sinf(sweep),z*mix(.421f,-.061f,release)));
        V axis=norm(mix(fingers,current,towardFlight));
        V anchor=a.takeoff+(f*(-38.6f+1.1f*z)+side*(54.8f*z)+V(0,2.39f,0))*scale;
        V ball=mix(anchor,a.world(toe),release);
        float dip=std::max(.0f,-dot(a.rotate(axis),V(0,1,0)));
        float roll=7.82f*bell(.012f,.026f,.041f,.076f,clock);
        float clearance=2.39f+roll+((26.9f+2.33f*kick)*dip+6.04f*release)*pulse(.013f,.027f,clock);
        ball.y=std::max(ball.y,a.takeoff.y+clearance*scale);
        toe=a.local(ball);
        ankle=toe-segment*(29.52f-.30f*z);
        return axis;
    }
    void rear(){
        float w=a.air, kick=clamp01(a.kick+.048f*z*sinf(PI*a.kick));
        if(a.solo)kick=clamp01(a.kick+.082f*z*lead()*sinf(PI*a.kick));
        float str=0,hike=0;plant(a.step+(z>0?PI:0),str,hike);
        hike+=stance(true);
        // The wrists catch the fall. Hocks touch a fraction later, one
        // after the other, just as the weight is coming onto the belly.
        hike+=.93f*bell(-.096f,-.013f,.019f-.008f*z,.047f-.008f*z,a.landing);
        float crouch=a.squat+.72f*a.thump;
        V hip(-43.2f,25.8f,(24.85f-2.05f*kick)*z);
        V knee=target(V(-13.3f+5.8f*str+1.9f*z,14.8f-2.7f*crouch+4.9f*hike,(45.4f+4.44f*crouch)*z),
                      mix(V(-18.4f,6.8f,z*40.9f),V(-70.2f,-1.f,z*34.f),kick)+V(0,-19.2f*sinf(PI*kick),z*4.5f*sinf(PI*kick)),w);
        V ankle=target(V(-65.6f+str*17.f+1.4f*z,5.9f+7.25f*hike,(43.2f+1.6f*crouch)*z),
                        mix(V(-71.9f,-.28f,41.5f*z),V(-118.52f,-17.6f,33.7f*z),kick)+V(1,-7.6f*sinf(PI*kick),0),w);
        V toe=target(V(-38.6f+str*17.f+1.1f*z,2.39f+9.75f*hike,(54.8f+1.6f*crouch)*z),
                      mix(V(-50.54f,-6.5f,44.2f*z),V(-146.f,-21.72f,31.76f*z),kick)+V(0,-17.f*sinf(PI*kick),0),w);
        if(w>.001f) {
            // The first camera is at the animal's left front. Let the
            // perspective open the gap instead of crossing the shins.
            float turn=(a.solo==1?.032f:.101f)*z*lead()*w*kick*pulse(.049f,.096f,a.airborne()/a.size);
            ankle=arc(ankle,hip,turn);
            knee=arc(knee,hip,turn);
            toe=arc(toe,hip,turn*1.09f);
            // As the heel lifts, the metatarsus swings in an arc through the
            // vertical. Retain its full length as the toes come back forward.
            V reach=norm(toe-ankle)*(29.52f-.30f*z);
            V ball=ankle+reach;
            V stopped=ground(ball,2.04f);
            ankle+=(stopped-ball)*w;
            toe=mix(toe,stopped,w);
        }
        if(a.identity>=1300) {
            knee=V(-11.4f,8.43f,46.f*z);
            ankle=V(-61.8f,-1.43f,41.f*z);
            toe=V(-36.5f,-7.4f,54.8f*z);
        }
        V toeDirection=rollOff(ankle,toe,kick);
        V pole=knee+V(2.4f*w,-3.31f*w,1.85f*z);
        V jointTarget=joint(hip,ankle,pole,38.44f,52.34f);
        knee=ground(mix(knee,jointTarget,a.solo?.96f+.025f*w:.818f+.15f*w),8.46f);
        V outward(0,0,z);
#ifdef POND_STUDY
        marker[3]=a.world(hip);marker[4]=a.world(knee);marker[5]=a.world(ankle);marker[6]=a.world(toe);
#endif
        auto mat=sc.material(Leg);
        V dir=norm(knee-hip),cap=hip-dir*12.8f;
        V medial=mix(hip,knee,.42f)+V(-2.6f*(1-kick),5.08f-2.5f*kick,z*5.85f);
        if(a.solo)medial+=V(0,1.73f,1.54f*z)*(a.squat+.67f*a.thump-.55f*kick);
        if(sc.lod<0){
            auto cast=[&](V x,float r){return Section{x,r,r};};
            int around=sc.lod==-1?7:sc.lod==-2?6:4;
            V calf=mix(knee,ankle,.5f)+V(0,-.71f,3.94f*z),ray=norm(toe-ankle);
            if(sc.lod>=-2){
                sc.sweep({cast(cap,6.7f),cast(hip,15.92f),cast(medial,16.48f),cast(mix(medial,knee,.66f),12.88f),
                         cast(knee,9.65f),cast(knee+dir*6.9f,3.81f)},around,1,outward,mat);
                sc.sweep({cast(knee,9.f),cast(calf,8.88f),cast(ankle,5.9f),cast(toe,4.6f),cast(toe+ray*9.f,2.8f)},around-1,1,outward,mat);
                for(int i=-1;i<=1;i++){
                    V v=norm(ray+V(.1f*i,-.22f,.41f*i*z)),tip=ground(toe+v*(i?19.f:25.f),.44f);
                    sc.rod(toe,tip,1.65f,sc.material(Toe),3);
                }
            } else {
                sc.sweep({cast(cap,10.7f),cast(medial,17.5f),cast(knee,11.8f),cast(calf,9.31f),cast(ankle,6.66f),cast(toe+ray*9.f,2.71f)},around,1,outward,mat);
            }
            return;
        }
        int n=sc.q(30,18,9), detail=sc.q(5,3,1);
        sc.sweep({
            {cap-dir*5.3f,1.2f,1.8f},{cap,10.85f,9.74f},
            {hip,15.8f,14.12f},{medial,16.31f,13.67f},
            {mix(medial,knee,.65f),13.13f,11.71f},{knee,9.4f,8.54f},
            {knee+dir*4.7f,6.6f,6.6f},{knee+dir*7.4f,.26f,.36f}
        },n,detail,outward,mat,sc.lod==2?.73f:0);
        V axis=norm(ankle-knee);
        V calf=mix(knee,ankle,.47f)+V(.63f,-.38f,z*4.1f);
        V bridge=mix(toe,ankle,.66f)+V(0,.08f,z*2.46f);
        sc.sweep({
            {knee-axis*6,1.28f,1.28f},{knee,8.37f,8.91f},
            {mix(knee,calf,.64f),9.21f,8.15f},{calf,8.01f,7.61f},
            {mix(calf,ankle,.62f),5.39f,5.87f},{ankle,5.83f,5.36f},
            {ankle+axis*3.91f,3.97f,4.76f},{ankle+axis*5.51f,.08f,.14f}
        },sc.q(25,14,8),sc.q(4,2,1),outward,mat,sc.lod>=2?.44f:0);
        V breadth=norm(mix(groundRay(V(0,0,z)),V(0,0,z),w));
        V ray=norm(toe-ankle),fan=norm(breadth-ray*dot(ray,breadth));
        sc.sweep({
            {ankle-ray*3.51f,1.58f,1.09f},{ankle,4.39f,4.56f},
            {bridge,3.65f,3.92f},{mix(bridge,toe,.67f),2.92f,4.28f},
            {toe,2.43f,5.34f},{toe+ray*5.5f,1.81f,4.47f},{toe+ray*8.6f,.24f,2.53f}
        },sc.q(22,12,7),sc.q(3,2,1),fan,mat,sc.lod>=2?.26f:0);
        contact(ankle,13,10,.88f);contact(toe,17,13,.88f);contact(calf,21,10,.83f);
        fan=norm(breadth-toeDirection*dot(toeDirection,breadth));
        if (sc.lod>0)sc.bean(toe,toeDirection*7.75f,fan*7.06f,norm(cross(toeDirection,fan))*2.7f,mat,sc.q(17,11,7));
        for(int i=0;i<5;i++){
            constexpr float angles[]={-.55f,-.29f,.04f,.33f,.76f};
            constexpr float lengths[]={13.2f,17.81f,23.9f,27.f,20.8f};
            float free=a.push>-.04f?pulse(.009f,.041f,a.push):1.f;
            float theta=angles[i]*(1-.62f*kick*free)-.11f+.035f*z;
            V base=toe+fan*((i-2)*2.71f)+toeDirection*(2.f-.68f*sq(i-2.2f));
            V d=norm(toeDirection*cosf(theta)+fan*sinf(theta)+V(0,-.036f-.11f*w*free-.1f*hike,0));
            digital(base,d,fan,lengths[i]*(1+.021f*z),w*free+hike,.94f,i,true);
        }
    }
};
inline void sculpt(Sculpt& sc){
    for(int sign:{-1,1}) {Legging g(sc,sign);g.rear();g.fore();}
}
}
}
