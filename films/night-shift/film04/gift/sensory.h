#pragma once
// The original socket and lens profiles from shore/hermit_face.h, with a
// new under-rim route for each eye and paired flagella on the same curve.
namespace gift {
using coenobita::perp;
using coenobita::limit;
using coenobita::Hide;
using coenobita::SOCKET;
using coenobita::JOINT;
using coenobita::GLASS;
inline void Animal::observe(int side) {
    const float j=side,delay=(side==1?.33f:0.f);
    float wake=staged(eyes,delay);
    float watch=side<0?peep:respond;
    if(cap)wake=ss(watch-(side>0?.100f:.106f),watch+.068f,s);
    const float recall=ss(.08f,.95f,out)*(cap?(.03f+.97f*ss(.211f,.494f,E.z)):1.f);
    // Independent, stop-start sweeps, with a single shared orienting reflex.
    float t=time+.16f*j;
    float orient=(noise(t*1.42f,4.f,code+13)-.5f)*.022f;
    float sideLook=(noise(t*2.06f,j,code+162)-.5f)*.021f;
    float nod=.006f*sinf(t*4.46f+j)+.010f*gait*sinf(TAU*phase+.72f*j);
    if(!small){
        float scan=pulse(s,67.105f,67.468f,68.312f,68.886f);
        float wait=pulse(s,85.437f,85.758f,86.333f,86.693f);
        orient-=.026f*scan+.03f*wait;
        nod+=.028f*scan+.021f*wait+.042f*pulse(s,69.002f,69.276f,69.445f,69.698f);
        nod-=.029f*ss(79.32f,81.67f,s)*ss(83.23f,82.453f,s);
    }else{
        orient+=.017f*pulse(s,67.44f,68.054f,68.736f,69.136f);
        nod+=.043f*pulse(s,68.967f,69.287f,69.347f,69.636f);
        nod+=.038f*recover(s)-.043f*hitch(s);
        orient+=.036f*pulse(s,85.762f,86.187f,87.352f,87.73f);
        float glance=answer(s+(j>0?.054f:-.076f));
        orient+=.016f*glance;
        nod+=(j>0?.022f:.009f)*glance;
    }
    V root=face(.046f*j,.036f,.058f);
    float pass=cap?pulse(s,watch-.102f,watch+.012f,watch+.185f,watch+.332f):0.f;
    root.y-=.011f*pass;
    V full=face((.093f+.004f*j)*j+orient+sideLook,.165f+nod+.004f*j,.119f+.007f*sinf(t*3.61f)+.010f*probe);
    V half=A+T*.096f+L*(.076f*j)+E*.106f;
    V target=mix(half,full,recall);
    if(!small&&side>0){
        // The right stalk falls back when the raised wrist nears it.
        float duck=pulse(s,72.633f,72.721f,72.801f,72.882f)
                  +pulse(s,74.421f,74.522f,74.691f,74.767f);
        target+=V(-.018f,.009f,-.092f)*duck;
    }
    if(cap){
        // The crest of a black eye first passes horizontally beneath the
        // door, then the whole articulated stalk raises it into the sun.
        float up=ss(rise-.029f,rise+.56f,s);
        float test=ss(watch-.056f,watch+.203f,s);
        float ht=.094f+.019f*test+.042f*ss(respond-.076f,respond+.042f,s)+.195f*up;
        V q=bed(c.aperture.p+F*(1.253f+.093f*test)+R*((.149f+.016f*test)*j),ht);
        target=mix(to(q),full,up);
    }
    V tucked=face(.038f*j,.023f,-.018f);
    V eye=mix(tucked,target,wake);
    if(cap&&side>0)eye.y+=.0118f*pulse(s,peep+.006f,peep+.117f,respond-.039f,respond+.012f);
    V d=un(eye-root),rot=perp(headX,d);
    V fore=un(mix(headF,T,.15f*(1-recall)));
    // Irregular, flared peduncle with a small basal socket and orange sleeve.
    berry(root,headX*.034f,headY*.033f,headF*.036f,skin(mix(ink.red,ink.rust,.58f),SOCKET,90+side),14,9);
    V heel=mix(root,eye,.19f)+headF*.005f;
    V middle=mix(root,eye,.59f)+headF*(.009f*wake)-headX*(.004f*j);
    middle.y-=.032f*pass;
    V shoulder=eye-d*.020f;
    V iris=eye+fore*.004f-d*.004f;
    pupil[side>0]=world(iris);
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
    if(cap){
        if(side<0){
            float push=.861f*pulse(s,signal-.069f,signal+.087f,signal+.163f,signal+.292f);
            sniff=max(push,ss(signal+.224f,respond+.014f,s));
        }else sniff=ss(peep+.062f,respond+.138f,s);
    }
    bool greet=(small&&side<0)||(!small&&side>0);
    if(sniff<.002f)return;
    float t=time+j*.53f;
    float whomp=1+.78f*ask+.42f*probe;
    float scan=(noise(time*2.49f,3.47f*j,code)-.5f)*1.32f;
    float quick=sinf(15.61f*t+2.22f*sinf(t*4.01f))*.22f;
    float reachTo=c.smallWeight>c.bigWeight?c.smallWeight:c.bigWeight;
    V target=to(c.smallWeight>c.bigWeight?c.tipSmall:c.tipBig);
    float sweepBack=!small&&side>0?pulse(s,71.21f,71.718f,74.849f,75.233f):0.f;
    // The scape folds under the cheek as the big hand comes up. Drive
    // the joint ahead of the bend, then let the long whip follow.
    float around=sweepBack*(1-sweepBack)*4;
    constexpr V slide(-.088f,.019f,.046f);
    V anchor=face(.079f*j,.004f,.073f)+V(-.009f,.011f,-.004f)*sweepBack;
    if(sweepBack){
        float shield=pulse(s,74.41f,74.518f,74.621f,74.713f);
        anchor+=V(-.022f,-.015f,-.012f)*shield;
    }
    V rest=face(.085f*j,.005f,.084f);
    V folding=cap?A+T*.415f+L*(j*.128f)+E*.095f:A+E*.069f+L*(j*.088f)+T*.061f;
    if(cap)folding=to(bed(c.aperture.p+F*.947f+R*(.191f*j),.057f+.076f*ss(peep,respond,s)-.017f*gaussian((s-signal+.034f)*15.f)));
    ContactGuide shield(*this);
    V hinge=mix(folding,face(.120f*j,.025f+.010f*quick,.143f),active);
    hinge=mix(rest,hinge,ss(.0f,.16f,sniff));
    float touch=greet?meeting(s):0;
    V ridge=touch>0?to(junction(s)):hinge;
    float fan=ss(79.66f,80.683f,s)*ss(83.49f,82.77f,s);
    if(touch>0)hinge+=un(ridge-hinge)*(.031f*touch);
    if(side>0){
        float raise=small?pulse(s,69.305f,69.432f,69.597f,69.73f)+hitch(s)
                         :fan;
        if(!small){
            hinge=mix(hinge,anchor+V(-.018f,-.080f,.032f),sweepBack);
        }
        hinge+=V(.027f,.067f,.009f)*raise;
    }
    hinge+=slide*around;
    hinge=shield.divert(anchor,hinge,j,.027f);
    V joint=mix(anchor,hinge,.53f)+headX*(j*.011f)-headY*.005f;
    if(cap)joint+=E*(.021f*(1-active)*ss(.0f,.20f,sniff));
    M amber=skin(mix(ink.red,ink.flame,.44f),SOCKET,126+side,.29f,.37f);
    sweep({{anchor-headF*.014f,.014f,.020f},{anchor,.017f,.019f},{joint,.010f,.013f},
           {mix(hinge,joint,.37f),.012f,.009f},{hinge,.006f,.007f}},headY,amber,12,2,.012f,.094f);
    // A two-link scape with a long annulated flagellum. Vibration travels
    // along the shaft. The final third lags the impulse and carries less mass.
    float opening=.57f+.225f*sinf(3.31f*t)+.33f*scan+.105f*quick;
    float up=.074f+.258f*sinf(t*3.0f+j*1.17f)+.23f*scan-.17f*gait;
    if(greet){
        float near=pulse(s,80.332f,81.089f,82.644f,83.043f);
        up=mix(up,(small?.162f:.715f)+.078f*sinf(8.46f*t)+.077f*quick,fan);
        opening=mix(opening,.483f+.083f*sinf(4.33f*t)+.076f*scan,near);
    }else{
        up=mix(up,-.312f+.136f*scan+.134f*sinf(4.23f*t),fan);
        opening=mix(opening,1.32f+.138f*sinf(7.15f*t),fan);
    }
    if(!small){
        opening+=.289f*pulse(s,67.131f,67.769f,68.112f,68.981f)*j;
        up+=.541f*pulse(s,69.06f,69.176f,69.361f,69.69f);
        // The sensors fan apart as he sights the seal. One rides the outer
        // flutes, the other clears the closing dactyl over the opening.
        float work=pulse(s,71.124f,71.869f,74.651f,75.006f);
        up=mix(up,(side<0?.91f:-.263f)+.131f*sinf(t*4.13f),work);
        opening=mix(opening,(side<0?.39f:1.168f)+.215f*sinf(t*3.33f),work);
    }
    if(small&&!cap)up+=.47f*pulse(s,67.263f,67.841f,68.09f,68.563f);
    if(small&&cap)up+=.23f*recover(s)-.178f*hitch(s);
    if(small&&cap&&side>0){
        float check=answer(s-.037f);
        opening=mix(opening,1.062f+.13f*wiggle(s,9.86f),check);
        up=mix(up,.397f+.106f*wiggle(s,13.26f),check);
    }
    if(!small&&side<0){
        // A final independent check before the larger animal turns away.
        float test=pulse(s,85.897f,86.337f,86.962f,87.464f);
        opening=mix(opening,.783f+.189f*sin(11.3f*s),test);
        up=mix(up,.123f+.116f*wiggle(s,10.336f),test);
    }

    opening=mix(opening,1.095f+.216f*sinf(5.52f*t),sweepBack);
    up=mix(up,-.879f+.155f*sinf(3.293f*t),sweepBack);
    opening-=1.417f*around;
    if(sweepBack>0)up-=.43f*pulse(s,74.626f,74.743f,74.821f,74.918f);
    V baseDir=un(V(j*(.62f+opening*.56f),up*.88f+.17f,1.f));
    V raised=mix(un(Z+X*(j*.59f)-Y*.078f),baseDir,active);
    if(touch>0)raised=un(mix(raised,un(ridge-hinge),.72f*touch));
    raised=un(mix(raised,un(V(-.039f,-1.12f,.217f)),sweepBack));
    raised=un(raised+slide*(12.f*around));
    V socket=hinge+raised*(ss(.0f,.22f,sniff)*.073f);
    socket=shield.divert(hinge,socket,j,.025f);
    sweep({{hinge-raised*.006f,.008f,.008f},{hinge+raised*.009f,.009f,.007f},
           {mix(hinge,socket,.64f),.0052f,.0055f},{socket,.004f,.004f}},Y,
          skin(ink.sensor,JOINT,120+side,.23f,.53f),10,2,.008f,.067f);
    berry(socket,headX*.005f,headY*.005f,headF*.006f,skin(ink.horn,JOINT,141+side),8,5);
    int count=lod==3?39:lod==2?25:16;
    float taste=0;
    if(small) taste=.88f*gaussian((s-signal-.123f)*13.1f)+.99f*gaussian((s-peep-.032f)*12.9f)
                         +.74f*gaussian((s-respond-.20f)*7.1f)+.23f*fan;
    else taste=.83f*gaussian((s-67.614f-.112f*j)*7.41f)+.83f*gaussian((s-77.323f+.097f*j)*7.83f);
    stem[side>0]=world(socket);
    V a=socket;float length=(.486f+.021f*j)*sniff;
    if(c.id==4&&side<0)length*=.783f; // a lost distal section on the old male
    V freeEnd=socket,glide=0;float drag=0;
    Bow bow(*this,socket,ridge,length,count,touch);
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
            dir=un(mix(dir,toward,.092f*reachTo));
        }
        // The distal whip carries its tangent a little beyond the point
        // which has just flexed against plastic.
        if(drag>.01f)dir=un(mix(dir,glide,.78f*drag));
        V prev=freeEnd;
        freeEnd=shield.divert(prev,prev+dir*(length/count),j,.017f);
        glide=un(freeEnd-prev);
        drag=max(.89f*drag,ss(.9999f,.985f,dot(glide,dir)));
        V b=freeEnd;
        if(touch>=.001f){
            b=mix(freeEnd,bow.position(i),touch);
            if(i==bow.part)sample[side>0]=world(b);
        }
        // The distal piece goes slack along the grains, approaching
        // tangency to the substrate with continuously changing curvature.
        float soil=-c.p.y/D+.009f;
        if(active>.16f){
            float h=b.y-soil,w=.057f;
            if(h<w) b.y=soil+sq(max(0.f,h+w))*(.25f/w);
        }
        b.y=max(b.y,soil);
        b=shield.skim(b);
        float r0=(1.f+.38f*fan+.37f*(1-active))*mix(.00343f,.00092f,w)*(.84f+.16f*sniff)*(1.f+.21f*(1-active));
        float r1=r0*(1-.12f/count);
        V col=mix(ink.dark,ink.sensor,.36f+.61f*w);
        if(i%4==1)col=mix(col,ink.bone,.28f);
        if(i>count-4)col=mix(col,ink.sensor,.52f);
        M resin(col,CHITIN,code+i,.24f,.42f);
        float key=fan*(greet?1.f:.05f)+.61f*(1-active);
        resin.e=V(.118f,.063f,.016f)*key*(.56f+.58f*w);
        if(r0*px>.50f){
            pin(a,b,r0,r1,resin,6);
        }else if(r0*px>.114f||lod>=1){
            g.wire(world(a),world(b),max(.48f/px,r0*1.82f)*D,resin);
        }
        if((i==count-1||i==count*2/5)&&brine>.123f){
            bead(mix(a,b,.51f),-Y+X*(.16f*j),b-a,.0031f*sniff,col,.87f,true);
        }
        if(small&&greet&&i==count-3&&fan>.001f){
            bead(b,-Y+X*(.17f*j),b-a,.0065f*fan,col,.89f,true);
        }
        a=b;
    }
    whip[side>0]=world(a);
    // The shorter inner antennules are bifid, with a faster beating rhythm
    // and a blunt, densely setose sensory tip.
    float flick=sin(t*13.45f+.8f*sin(t*7.17f))*whomp;
    float inner=ss(.34f,.95f,feel)*ss(.07f,.66f,eyes);
    if(cap)inner*=ss(.76f,.96f,out);
    float charge=pulse(s,71.287f,71.683f,74.505f,74.891f);
    if(!small)inner*=1-.385f*charge-.253f*pulse(s,74.341f,74.552f,74.671f,74.831f);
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

}
