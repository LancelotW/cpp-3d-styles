#pragma once
#include "hermit_rig.h"
#include "spiralPose.h"

namespace coenobita {
inline void Animal::ocular(int side) {
    const float j=side,delay=(side==1?.33f:0.f);
    float wake=staged(eyes,delay);
    if(c.id==0&&S>73.6f&&S<76.5f){
        // A single adventurous stalk before the second one clears the lip.
        wake=ss(side<0?75.034f:75.174f,side<0?75.293f:75.487f,S);
    }
    const float recall=ss(.08f,.95f,out)*(cap?(.03f+.97f*ss(.211f,.494f,E.z)):1.f);
    // Independent, stop-start sweeps, with a single shared orienting reflex.
    float t=time+.16f*j;
    float orient=(noise(t*1.42f,4.f,code+13)-.5f)*.022f;
    float sideLook=(noise(t*2.06f,j,code+162)-.5f)*.021f;
    float nod=.006f*sinf(t*4.46f+j)+.010f*gait*sinf(TAU*phase+.72f*j);
    if(c.id==0){
        float recoil=gaussian((S-30.29f)*7.7f)+gaussian((S-68.09f)*7.5f);
        sideLook+=.016f*recoil;nod+=.014f*recoil;
    }
    V root=face(.046f*j,.036f,.058f);
    V full=face((.093f+.004f*j)*j+orient+sideLook,.165f+nod+.004f*j,.119f+.007f*sinf(t*3.61f)+.010f*probe);
    V half=cap?(A+T*(.544f+.009f*j)+L*(.092f*j)+E*.061f):(A+T*.096f+L*(.076f*j)+E*.106f);
    if(cap)half.y=max(.042f,half.y);
    V target=mix(half,full,recall);
    V tucked=face(.038f*j,.023f,-.018f);
    V eye=mix(tucked,target,wake);
    V d=un(eye-root),rot=perp(headX,d);
    V fore=un(mix(headF,T,.15f*(1-recall)));
    // Irregular, flared peduncle with a small basal socket and orange sleeve.
    berry(root,headX*.034f,headY*.033f,headF*.036f,skin(mix(ink.red,ink.rust,.58f),SOCKET,90+side),14,9);
    V heel=mix(root,eye,.19f)+headF*.005f;
    V middle=mix(root,eye,.59f)+headF*(.009f*wake)-headX*(.004f*j);
    V shoulder=eye-d*.020f;
    V iris=eye+fore*.004f-d*.004f;
    V ex=un(d*.68f+fore*.53f+headX*(.12f*j));
    V az=perp(headX,ex);
    V up=cross(ex,az);
    float w=.95f+.05f*wake;
    Hide stalk=sweep({{root-d*.014f,.017f,.018f},{heel,.025f,.027f},
                     {middle,.018f,.022f},{shoulder-d*.012f,.019f,.024f},{shoulder,.023f,.024f},
                     {eye-d*.009f,.018f,.015f}},rot,
                     skin(mix(ink.flame,rgb(209,119,63),.18f),SOCKET,93+side,.30f,.40f),20,3,.015f,.129f);
    comb(stalk,339+side,8,1.16f,2.62f,.17f,.53f,.010f,.00069f,.76f,.46f);
    dew(stalk,615+side,3,.0039f,ink.sensor,.31f,.70f);
    V base=iris-ex*.019f;
    sweep({{base-ex*.012f,.013f,.017f},{base-ex*.002f,.024f,.026f},{base+ex*.007f,.027f,.026f},{base+ex*.013f,.022f,.020f}},
          az,skin(mix(ink.dark,ink.bone,.17f),SOCKET,119+side,.30f,.60f),22,2,.013f,.025f);
    // A wet nearly black ovoid, slightly wider towards its ventral edge.
    // The real highlights come from the lens and the lighting environment.
    // A differentiable aspheric cap, slightly compressed through its
    // optical axis. The broadest part of the lens is below the equator.
    // The final latitude converges in the dorsal axis, outside the glint.
    M glass=skin(rgb(10,7,8),GLASS,122+side,.076f,.76f);
    glass.a=18;glass.b=8.5f;
    int lon=res(42),lat=res(28);
    PN prev[48],curr[48];
    for(int r=0;r<=lat;r++) {
        float v=float(r)/lat,al=PI*(v-.5f),ca=cosf(al),sa=sinf(al);
        float width=.0286f*w*(1.f-.108f*sa),depth=.0256f*w*(1.f-.065f*sa),height=.0304f*w;
        for(int i=0;i<=lon;i++){
            float a=TAU*float(i%lon)/lon,cs=cosf(a),sn=sinf(a);
            V p=iris+az*(cs*ca*width)+ex*(sn*ca*depth)+up*(sa*height);
            V n=un(az*(cs*ca/width)+ex*(sn*ca/depth)+up*((sa+.086f*ca*ca)/height));
            curr[i]={world(p),normal(n),float(i)/lon,v};
            if(i&&r){
                if(r>1)g.facet(prev[i-1],curr[i-1],prev[i],glass);
                if(r<lat)g.facet(curr[i-1],curr[i],prev[i],glass);
            }
        }
        std::copy(curr,curr+lon+1,prev);
    }
    if(lod>1){
        // A fleck of pale cuticle at the root, and the fine ocular sensilla.
        for(int i=0;i<4;i++){
            V p=stalk.p(.72f+i*.035f,(side==1?.22f:2.90f)+i*.14f);
            V v=un(az*j*.74f+ex*.32f+up*(.36f+.21f*i));
            brush(p-v*.001f,p+v*.005f,p+v*.009f+ex*.003f,.00082f,ink.bone);
        }
    }
}

inline void Animal::antenna(int side){
    float j=side,shift=side==1?.32f:0.f;
    float sniff=ss(shift,side==1?1.f:.72f,feel),active=ss(.09f,.90f,out);
    if(c.id==0&&S>=73.5f&&S<76.f){
        sniff=ss(side<0?73.885f:74.941f,side<0?74.362f:75.337f,S);
    }
    if(sniff<.002f)return;
    float t=time+j*.53f;
    float whomp=1+.78f*ask+.42f*probe;
    float scan=(noise(time*2.49f,3.47f*j,code)-.5f)*1.32f;
    float quick=sinf(15.61f*t+2.22f*sinf(t*4.01f))*.22f;
    float reachTo=c.smallWeight>c.bigWeight?c.smallWeight:c.bigWeight;
    V target=to(c.smallWeight>c.bigWeight?c.tipSmall:c.tipBig);
    V anchor=face(.079f*j,.004f,.073f);
    V rest=face(.085f*j,.005f,.084f);
    V folding=cap?A+T*.415f+L*(j*.128f)+E*.095f:A+E*.069f+L*(j*.088f)+T*.061f;
    if(cap)folding.y=max(.022f,folding.y);
    V hinge=mix(folding,face(.120f*j,.025f+.010f*quick,.143f),active);
    hinge=mix(rest,hinge,ss(.0f,.16f,sniff));
    // In the queue each right-hand whip has a different impatient rhythm.
    // The last annulus finds a named ridge on the adjoining tenant's home.
    // The scape rotates first. The elastic flagellum bows under compression.
    float touch=0;
    V ridge=hinge;
    if(side>0&&c.id<4&&S>36.85f&&S<40.84f){
        auto tap=[&](float at){
            return ss(at-.283f,at-.038f,S)*ss(at+.196f,at+.041f,S);
        };
        constexpr float times[4]={39.58f,37.429f,37.86f,40.414f};
        constexpr float again[4]={39.99f,38.914f,40.014f,0.f};
        touch=max(tap(times[c.id]),tap(again[c.id]));
        if(touch>0){
            constexpr float turns[4]={.778f,.553f,.242f,.899f};
            constexpr float angles[4]={43.f,43.f,45.f,42.f};
            ShellPose next=block(S).shells[c.id+1];
            V point=shellwork::Ring(c.id+1,turns[c.id]).point(TAU*angles[c.id]/48.f+.015f*sinf(23*S));
            ridge=to(next.at(point*next.D));
            hinge+=un(ridge-hinge)*((c.id==0?.031f:.008f)*touch);
        }
    }
    V joint=mix(anchor,hinge,.53f)+headX*(j*.011f)-headY*.005f;
    if(cap)joint+=E*(.021f*(1-active)*ss(.0f,.20f,sniff));
    M amber=skin(mix(ink.red,ink.flame,.44f),SOCKET,126+side,.29f,.37f);
    sweep({{anchor-headF*.014f,.014f,.020f},{anchor,.017f,.019f},{joint,.010f,.013f},
           {mix(hinge,joint,.37f),.012f,.009f},{hinge,.006f,.007f}},headY,amber,12,2,.012f,.094f);
    // A two-link scape with a long annulated flagellum. Vibration travels
    // along the shaft. The final third lags the impulse and carries less mass.
    float opening=.57f+.225f*sinf(3.31f*t)+.33f*scan+.105f*quick;
    float up=.074f+.258f*sinf(t*3.0f+j*1.17f)+.23f*scan-.17f*gait;
    if(!cap&&S>73.9f&&S<76.4f)up+=.20f;
    V baseDir=un(V(j*(.62f+opening*.56f),up*.88f+.17f,1.f));
    V raised=mix(un(Z+X*(j*.59f)-Y*.078f),baseDir,active);
    if(touch>0)raised=un(mix(raised,un(ridge-hinge),.72f*touch));
    V socket=hinge+raised*(ss(.0f,.22f,sniff)*.073f);
    sweep({{hinge-raised*.006f,.008f,.008f},{hinge+raised*.009f,.009f,.007f},
           {mix(hinge,socket,.64f),.0052f,.0055f},{socket,.004f,.004f}},Y,
          skin(ink.sensor,JOINT,120+side,.23f,.53f),10,2,.008f,.067f);
    berry(socket,headX*.005f,headY*.005f,headF*.006f,skin(ink.horn,JOINT,141+side),8,5);
    int count=lod==3?39:lod==2?25:16;
    float taste=0;
    if(c.id==0) taste=gaussian((S-74.49f-.097f*j)*6.4f)+gaussian((S-75.83f+.132f*j)*4.7f)+
                      .73f*gaussian((S-76.67f-.10f*j)*6.3f)+.46f*gaussian((S-59.72f-.13f*j)*4.4f);
    V a=socket;float length=(.486f+.021f*j)*sniff;
    if(c.id==4&&side<0)length*=.783f; // a lost distal section on the old male
    V freeEnd=socket,arch=0;
    if(touch>0){
        V chord=ridge-socket;
        ridge=socket+limit(chord,length*1.02f);
        float slack=max(0.f,sq(length)-len2(chord));
        arch=perp(Y+X*(.24f*sinf(8.6f*t)),un(chord))*sqrtf(.193f*slack);
    }
    for(int i=1;i<=count;i++) {
        float w=(i-.5f)/count,delay=t-.092f*w;
        float yaw=opening+.39f*sinf(delay*4.1f+.8f*j)*w+.08f*whomp*sinf(delay*10.51f+w*2);
        float pitch=up+.17f*sinf(delay*5.1f+j+3.3f*w)-.24f*w+.06f*sinf(delay*17.1f+1.9f*w);
        yaw+=taste*(.16f+.19f*w)*sin(28.17f*delay+.54f*j+2.11f*w);
        pitch+=taste*(.14f+.19f*w)*sin(33.17f*delay+1.11f*j+w);
        V dir=un(V(j*sinf(yaw),pitch,cosf(yaw)));
        V lowDir=un(V(j*(.71f+.42f*scan+.34f*w),-.046f+.29f*sinf(t*6.94f+j+3.f*w),1));
        lowDir=un(lowDir+Y*(taste*.28f*sin(delay*28.f+.73f*w)));
        dir=un(mix(lowDir,dir,active));
        if(reachTo>.05f&&len2(target-socket)>.002f) {
            V toward=un(target-socket+V(.049f*j,.038f,0));
            dir=un(mix(dir,toward,.584f*reachTo));
        }
        freeEnd+=dir*(length/count);
        V b=freeEnd;
        if(touch>0){
            float u=float(i)/count;
            b=mix(freeEnd,mix(socket,ridge,u)+arch*(4*u*(1-u)),touch);
        }
        float soil=-c.p.y/D+.014f;
        if(b.y<soil){b.y=soil;freeEnd.y=soil;}
        float r0=mix(.00343f,.00092f,w)*(.84f+.16f*sniff)*(1.f+.21f*(1-active));
        float r1=r0*(1-.12f/count);
        V col=mix(ink.dark,ink.sensor,.36f+.61f*w);
        if(i%4==1)col=mix(col,ink.bone,.28f);
        if(i>count-4)col=mix(col,ink.sensor,.52f);
        if(r0*px>.50f){
            pin(a,b,r0,r1,M(col,CHITIN,code+i,.24f,.42f),6);
        }else if(r0*px>.114f||lod>=1){
            g.wire(world(a),world(b),max(.48f/px,r0*1.82f)*D,M(col,HAIR,code+i,.38f,.23f));
        }
        if(brine>.01f&&sniff>.05f&&lod>=2){
            // Two unequal menisci creep along the annuli after the wash.
            float slide=ss(74.25f+.19f*j,76.55f+.41f*j,S);
            float addr=(j>0?.196f:.328f)+.143f*slide;
            float weight=brine*ss(.07f,.65f,sniff)*ss(78.37f+.32f*j,76.72f,S);
            for(int q=0;q<2;q++){
                float f=(addr+.301f*q)*count-(i-1);
                if(f<0||f>=1)continue;
                V p=mix(a,b,f);
                bead(p,-Y+X*(.13f*j),b-a,(q==0?.0053f:.0034f)*sqrtf(weight),col,.87f,true);
            }
        }
        a=b;
    }
    // The shorter inner antennules are bifid, with a faster beating rhythm
    // and a blunt, densely setose sensory tip.
    float flick=sin(t*13.45f+.8f*sin(t*7.17f))*whomp;
    float inner=ss(.34f,.95f,feel)*ss(.07f,.66f,eyes);
    if(cap)inner*=ss(.76f,.96f,out);
    if(inner<.01f)return;
    V base=face(.021f*j,.024f,.080f);
    V post=mix(base,face(.027f*j,.044f,.121f),inner);
    V lift=un(headX*(.22f*j)+headF*.85f+headY*(.74f+.16f*flick));
    V elbow=post+lift*(.075f*inner);
    V tip=elbow+un(headX*(.17f*j+.10f*scan)+headF+headY*(-.067f+.26f*flick))*(.057f*inner);
    M flag=skin(mix(ink.flame,rgb(192,131,48),.39f),SOCKET,165+side,.32f,.44f);
    sweep({{base,.010f,.009f},{post,.0078f,.007f},{mix(post,elbow,.47f),.005f,.0046f},
           {elbow,.0065f,.0055f},{mix(elbow,tip,.56f),.004f,.004f},{tip,.0033f,.0032f}},
           headX,flag,10,2,.010f,.18f);
    V pick=un(tip-elbow);
    for(int k:{-1,1}){
        V q=tip+(pick*.034f+headY*(k*.013f)+headX*(j*k*.009f))*inner;
        V w=q+(pick*.022f+headY*(k*.010f+.007f*flick))*inner;
        M end=M(k==1?rgb(212,128,45):rgb(170,92,34),CHITIN,code,.35f,.39f);
        pin(tip,q,.0037f,.0025f,end,6);pin(q,w,.0025f,.0005f,end,6);
        if(k==1&&lod>=2)for(int i=0;i<11;i++){
            V r=mix(tip,q,(i+.5f)/11.f);
            brush(r,r+headY*.006f+pick*.002f,r+headY*.008f+pick*.006f,.00081f,ink.bone);
        }
    }
}

inline void Animal::eat(){
    // Raised labrum and a dark cleft, bracketed by paired mandibles. The
    // animal has no exposed lips. Nearly everything one sees is the forest
    // of jointed maxillipeds and the combs at their ends.
    float pulse=c.id==0?gaussian((S-59.736f)*4.19f):0.f;
    float flare=sat(pulse+.27f*probe);
    float probeBeat=1.f+.41f*probe+.54f*pulse;
    auto baseColor=mix(ink.rust,ink.dark,.33f);
    V x=headX,y=headY,z=headF;
    V mouth=face(0,-.033f,.085f);
    berry(mouth,x*.028f,y*.033f,z*.020f,skin(ink.dark,VENTRAL,180,.34f,.36f),15,9);
    sweep({{face(0,.037f,.047f),.026f,.021f},{face(.001f,.025f,.075f),.026f,.020f},
           {face(.002f,.010f,.091f),.015f,.014f},{face(.002f,-.004f,.103f),.006f,.005f},
           {face(.001f,-.006f,.106f),.0006f,.0009f}},x,
           skin(mix(ink.red,ink.flame,.42f),JOINT,187,.28f,.43f),13,3,.017f,.088f);
    for(int j:{-1,1}){
        float d=j;
        float jaw=.0033f*sinf(18.8f*time+d*1.9f+.9f*sinf(time*3.77f));
        // Small, paired chitin ridges on the sides of the central cleft.
        V top=face(.036f*d,.009f,.069f);
        V low=face((.016f+jaw)*d,-.041f,.100f);
        auto jawbone=sweep({{top,.011f,.013f},{face(.034f*d,.001f,.082f),.015f,.012f},
                   {face(.031f*d,-.019f,.091f),.013f,.010f},{low,.008f,.007f},
                   {low-x*(d*.006f)+z*.004f,.0016f,.0021f}},
                 x,skin(baseColor,VENTRAL,190+j,.37f,.35f),12,3,.019f,.063f);
        comb(jawbone,261+j,13,PI*.5f,1.45f,.32f,.81f,.011f,.0006f,.47f,.37f);
        // The six combs have different proportions, flexion and timing.
        // In the tasting gesture the outer pair open out like wet fans.
        for(int k=0;k<3;k++){
            int seed=631+15*k+3*j;
            float swing=(12.47f+2.43f*k)*time+2.23f*d+1.8f*k;
            float beat=sinf(swing+.72f*sinf(swing*.249f)+.3f*d);
            float bend=sinf(swing*.69f+.77f+1.61f*d);
            float open=flare*(k==2?1.f:k==1?.52f:.14f);
            float reach=.0071f*beat*probeBeat+.031f*open;
            float height=.0063f*bend*probeBeat;
            float rootSide=.016f+.012f*k;
            float drift=.003f*(1.f+k)*beat;
            V joint=face(d*rootSide,-.043f-.007f*k,.065f-.002f*k);
            V elbow=face(d*(rootSide+.007f+.024f*open),-.058f-.009f*k+height,.083f+.006f*k);
            V carpus=face(d*(.013f+.009f*k+.004f*beat+.048f*open),
                          -.057f-.005f*k+height,.107f+.009f*k+reach);
            V end=face(d*(.008f+.0035f*k+drift+.088f*open),
                       -.029f+.0075f*k+height+.005f*beat+.016f*open,
                       .108f+.012f*k+.86f*reach);
            float width=.0081f+.0013f*k;
            V seat=mix(joint,elbow,.44f)+x*(d*.004f)-z*.002f;
            V bracer=mix(elbow,carpus,.59f)-y*(.0048f+.002f*k)+x*drift;
            V under=mix(ink.dark,ink.red,.28f+.11f*k);
            V amber=mix(ink.rust,ink.bone,.08f+.043f*k);
            M shoulder=skin(under,JOINT,seed,.33f,.48f);
            M flag=skin(amber,VENTRAL,seed+1,.29f,.52f);
            auto arc=sweep({{joint,width*.82f,width*.70f},{seat,width*1.13f,width*.91f},
                           {elbow,width*.77f,width*.68f},{bracer,width*.84f,width*.65f},
                           {carpus,width*.67f,width*.58f}},x,shoulder,11,3,.016f,.072f+.012f*k);
            V tilt=un(end-carpus);
            V finger=(carpus+end)*.5f+z*(.006f+.002f*k)+x*(d*.004f);
            V tip=end+tilt*(.003f+.0035f*k)-x*(.004f*d)+z*.002f;
            auto palp=sweep({{carpus-tilt*.004f,width*.64f,width*.53f},
                        {mix(carpus,finger,.29f),width*.87f,width*.76f},
                        {finger,width*.75f,width*.64f},{end,width*.51f,width*.34f},
                        {tip,.0015f,.0012f}},x,flag,11,3,.017f,.041f+.003f*k);
            comb(arc,seed+2,13,1.32f,.91f,.22f,.94f,.009f+.002f*k,.00078f,.82f,.31f);
            comb(palp,seed+4,17,1.18f,1.58f,.17f,.91f,.014f+.004f*open,.00068f,.77f,.46f);
            RNG rnd(key(seed,code,9));
            // The long setae form actual feathered edges swept across the mouth.
            int bristles=lod==3?18:lod==2?12:lod==1?7:3;
            for(int i=0;i<bristles;i++){
                float u=(i+.5f)/bristles,ang=(d>0?PI:0.f)+rnd(-.45f,.45f);
                V pos=palp.p(.17f+.76f*u,ang);
                float reach=(.011f+.003f*k+.012f*open)*rnd(.76f,1.24f);
                V tine=un(y*(.12f+.78f*u+.18f*beat)+z*(.51f+.34f*bend)-
                          x*(d*(.79f-.19f*u-.51f*open)));
                V fin=pos+tine*reach+z*(.002f*beat);
                V middle=mix(pos,fin,.57f)+z*.0017f-x*(d*.0013f);
                brush(pos,middle,fin,rnd(.00054f,.00112f),mix(ink.rust,ink.bone,rnd(.22f,.61f)),.36f);
            }
            if(k==2){
                V tuft=tip+y*(.011f+.009f*open)-x*(d*.006f)+z*.008f;
                pin(tip,tuft,.002f,.00047f,M(ink.flame,CHITIN,seed,.31f,.44f),6);
                V tail=tuft+z*.008f+y*.005f;
                brush(tuft,mix(tuft,tail,.5f)+y*.001f,tail,.0011f,mix(ink.rust,ink.bone,.56f));
            }
        }
    }
}
} // namespace coenobita
