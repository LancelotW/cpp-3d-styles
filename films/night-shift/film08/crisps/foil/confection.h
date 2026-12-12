#pragma once
// One slit rectangle of dyed film. In its rest pose it laps itself by 2.7 mm.
// Its paper coordinates survive unfolding, pinching, yielding and the final pull.
namespace foil {
inline float signedPow(float a,float k){return copysignf(powf(fabsf(a),k),a);}
inline float zig(float phase){return 1.f-4.f*fabsf(frac(phase)-.5f);}
inline float crest(float d){return 1.f/(1.f+d*d);}

// Broken, ruled planes. The slopes of the triangles change at fold lines.
inline float crushed(float x,float y){
    int i=floorf(x),j=floorf(y);float u=x-i,v=y-j;
    float a=grainHash(i,j),b=grainHash(i+1,j),c=grainHash(i,j+1),d=grainHash(i+1,j+1);
    if(grainHash(i+49,j)>.5f){
        return (u+v<1 ? a+u*(b-a)+v*(c-a) : d+(1-u)*(c-d)+(1-v)*(b-d))-.5f;
    }
    return (u>v ? a+(b-a)*u+(d-b)*v : a+(c-a)*v+(d-c)*u)-.5f;
}
inline void uvmap(Surface&m,float third){
    for(int j=0;j<=m.ny;j++)for(int i=0;i<=m.nx;i++){
        int k=j*(1+m.nx)+i;
        m.v[k].rest=V(float(i)/m.nx,float(j)/m.ny,third);
        m.v[k].warp=(m.v[k+(i<m.nx)].p-m.v[k-(i>0)].p).unit();
    }
}

// Thin pressure seam on the equator, dished faces left by an old brass mould.
inline void sweet(World&w,const Pose&p){
    auto&m=w.grid(116,84,TOFFEE,[&](float u,float v){
        float lat=pi*(v-.5f),a=u*2*pi;
        float r=powf(max(.000001f,cosf(lat)),.78f),h=signedPow(sinf(lat),.64f);
        float lip=gauss(lat/.04f),dimple=gauss(r/.58f),roll=gauss((r-.844f)/.048f);
        float mark=sin(3*a+.54f)*.009f+sinf(5*a)*.005f;
        float edge=r*(1+mark+.009f*lip);
        V point(9.0f*signedPow(cosf(a),.888f)*edge,
                6.5f*signedPow(sinf(a),.888f)*edge,
                5.5f*h*(1-.067f*dimple+.021f*roll+.0085f*sinf(4*a)*r*r));
        float fleck=fb(point.x*.95f+point.z*.26f,point.y*1.2f);
        point.z+=.062f*fleck;
        return Vertex(p.sweetCentre+point.rotx(p.roll),
            mix(hex(0xf5a016),hex(0xffca38),.46f+fleck),.42f+.24f*roll,1-.06f*lip);
    });
    // Linear local coordinates allow the optical tint to stay in the glass at any pose.
    for(auto&x:m.v){
        x.rest=(x.p-p.sweetCentre).rotx(-p.roll);
        // The optical shader needs the mould normal before the candy has rolled.
        x.color=x.n.rotx(-p.roll);x.warp=V(1,0,0);
    }
}

inline Vertex form(const Pose&p,float u,float v){
    float x=(u-.5f)*54.f, d=fabsf(x),s=x<0?-1.f:1.f;
    const bool right=s>0;
    V clamp=right?p.R:p.L;
    float turn=right?p.twistR:p.twistL,op=sat(right?p.openR:p.openL);
    float grip=sat(right?p.gripR:p.gripL);
    float crush=sat(p.crush),tick=right?p.tick:0;
    float side=ss(-5.75f,5.75f,x)*2-1;
    float anchor=ss(7.65f,18.f,d),flare=ss(18,27,d),waist=ss(7.45f,12.4f,d);
    float knot=ss(7.4f,12.6f,d)*ss(18.f,12.6f,d);
    float neck=ss(7.4f,13.7f,d)*ss(21.f,15.1f,d);
    float collar=ss(12.4f,18.f,d)*ss(24.1f,18.f,d);
    float wing=ss(12.4f,18.f,d), fan=ss(15.5f,27.f,d);
    float relaxed=(1-grip)*collar;
    float loose=.69f*op+.31f*op*op;
    float gather=grip*collar;
    float reveal=ss(.0f,.975f,p.unveil+.076f*p.unveil*(-s)*anchor);
    float unfurl=reveal*(1.f-.984f*gather)*(1-.40f*grip*flare);
    // Once a twist has let go, the two overlapping film edges separate.
    // Bunching in the actual pinch remains even when one side is fully loose.
    float split=ss(.56f,1.f,op)*ss(8.71f,12.78f,d)*(1-.98f*gather)
              *(1-.64f*crush)*(1-.66f*sat(tick))*ss(.53f,.19f,p.unveil);
    float stretch=(clamp.x*s-18.f);
    // The film stays pinned in the thumb/index nip as its shoulders and tails move.
    V centre=V(x,0,0)+V(s*stretch,clamp.y,clamp.z)*anchor;
    float swept=(.52f+.48f*loose);
    centre+=V(-s*crush*1.6f, (right?-.6f:.42f)+.29f*clamp.y+crush*(right?2.9f:-2.5f),
              (right?-.45f:.76f)+.30f*clamp.z)*flare*swept;
    centre+=V(1.82f*s,.4f*s,1.82f)*flare*(1-.43f*crush)*(1-.73f*unfurl);
    centre+=V(-s*3.6f,-11.7f,5.45f)*tick*ss(18,27,d);
    centre+=V(0,-(right?.55f:5.8f)*anchor-1.85f,-1.65f-2.65f*anchor)*unfurl;
    // The base is a cylinder stretched gently round a rounded lozenge.
    float skirt=powf(sat(d/8.6f),3.15f);
    float ry=7.37f-1.38f*skirt,rz=6.48f-1.13f*skirt;
    float throatY=1.46f+4.85f*loose,throatZ=1.27f+4.21f*loose;
    ry=mix(ry,throatY,waist);rz=mix(rz,throatZ,waist);
    float fy=1.78f+relaxed*(2.42f+1.36f*op),fz=3.78f+relaxed*(1.07f+.86f*op);
    ry=mix(ry,fy,wing);rz=mix(rz,fz,wing);
    // At full flare the film doubles back on itself into a flattened fan.
    // The small axis runs along the pressure of opposed pads. The big axis
    // keeps the developed length close to the original width of the sheet.
    float pleating=ss(18,26.8f,d);
    ry=mix(ry,1.94f+1.04f*op+1.39f*(1-grip)+.78f*tick,pleating);
    rz=mix(rz,10.57f+.63f*op+.51f*tick,pleating);
    ry*=1-(.38f*crush)*fan;rz*=1-(.31f*crush)*fan;
    ry=mix(ry,6.45f+.63f*sin(x*.35f),unfurl);
    rz=mix(rz,6.84f-.68f*cos(x*.28f),unfurl);
    // A partial turn at the neck, followed by the fluted twist on each side.
    float k=(v-.5f)*2*pi*1.072f;
    float curl=(right?1.0f:-.94f)*(1-.84f*loose);
    float wind=curl*(2.56f*ss(7.3f,15.7f,d)+1.29f*ss(12.f,24.f,d));
    float base=.795f+wind+.24f*sinf(.34f*x)+.21f*turn*neck;
    float torque=mix(p.twistL,p.twistR,ss(-11.f,11.f,x));
    base+=.46f*torque*ss(13.7f,5.9f,d);
    base+=split*(-.23f+.31f*s+.29f*turn);
    float theta=mix(base,-.5f*pi+.085f*sin(.27f*x),unfurl);
    float arc=1-.935f*powf(unfurl,1.38f);
    float aperture=arc-.214f*split*(1-.34f*fan);
    float pinchAngle=(.72165f+turn)*anchor+(.36f-.21f*turn+.14f*side-.56f*tick)*flare;
    pinchAngle*=1-unfurl;
    float ripple=sin(k*4.12f+2.13f*side+.148f*x);
    float thread=sin(k*2.45f+.15f*x-1.6f*side);
    float flutes=(k*(8.8f+.16f*side)+.28f*x+.54f*ripple+1.29f*thread+.73f*turn*neck)/(2*pi);
    float pleat=.76f*zig(flutes)+.28f*zig(flutes*1.91f+.11f*ripple)+.21f*thread;
    float w1=crushed(x*.327f+v*3.5f+turn*neck*.24f,v*11.25f+.119f*x+.22f*ripple);
    float w2=crushed(x*.71f+v*1.92f,v*17.06f-.246f*x+.4f*crush*neck);
    float w3=crushed(x*.143f+v*1.2f,v*5.2f+.044f*x);
    float fold=(.27f+1.17f*waist-1.11f*wing+1.53f*fan)*(1-.46f*unfurl);
    float radial=(pleat*.51f*fold+(.58f+.19f*neck+.32f*crush)*w1+.188f*w2+.58f*w3);
    // Long, narrowing darts where the two ends pulled the film over the shoulders.
    float ridge=sin(3.84f*k+.145f*x+.65f*sin(x*.24f)+.26f*ripple);
    float dart=crest((ridge-.18f)*5.73f)-.72f*crest((ridge+.065f)*5.9f);
    radial+=dart*(.16f+.39f*ss(3.f,10.f,d))*(1-.73f*wing);
    radial*=1-.67f*gather;
    radial*=1-.57f*knot*(1-loose);
    float a=k*aperture+.026f*thread+.038f*w1+.013f*w2;
    float yy=cosf(a),zz=(1+.095f*split)*sinf(a)/arc;
    float ct=cosf(theta),st=sinf(theta);
    V section(0,(ry+radial*.84f)*(yy*ct-zz*st),(rz+radial)*(yy*st+zz*ct));
    section=section.rotx(pinchAngle);
    // Unlocking creases crackle and the imperceptible saw-cut on the two ends
    // leaves a copper-green hairline as it catches the stage lamps.
    section.x=(1-.79f*gather)*(.145f*w1+.088f*w2+.22f*w3+waist*(.18f*pleat+.11f*thread));
    section.x+=s*flare*(.74f*ripple+.54f*thread+.35f*w3+.24f*zig(v*36));
    section.x+=unfurl*(.41f*thread+.79f*w3+.5f*pleat);
    section.z+=unfurl*(.87f*pleat+1.61f*w1+.54f*w2+1.59f*w3);
    float seam=split*ss(.63f,.994f,fabsf(2*v-1));
    section+=V(-s*(.81f+.71f*thread),v<.5f?-1.22f:1.41f,
               1.61f+1.03f*pleat+.37f*crush)*seam*(1-.46f*flare);
    V pos=centre+section;
    if(fabsf(pos.x)<9.3f&&p.unveil<.78f){
        // A unilateral contact. Film may lift from the moulded sweet, never go through it.
        V j=pos.rotx(-p.roll);
        float rr=powf(fabsf(j.x/9.24f),2.66f)+powf(fabsf(j.y/6.78f),2.66f)+powf(fabsf(j.z/5.77f),2.66f);
        if(rr<1.f)pos*=mix(powf(max(1e-3f,rr),-1/2.66f),1.f,ss(.61f,.78f,p.unveil));
    }
    float ao=1-.41f*knot*(1-loose)-.10f*neck-.14f*gather;
    float tint=sat(.48f+.24f*w1+.32f*w3+.17f*pleat+.07f*thread);
    V col=mix(hex(0x00613c),hex(0x07bf71),tint);
    return Vertex(pos,col,.88f+.13f*w1-.042f*pleat,ao);
}
inline void paper(World&w,const Pose&p){
    auto&m=w.grid(216,144,FOIL,[&](float u,float v){return form(p,u,v);},true);
    uvmap(m,p.unveil);
}
inline void draw(World&w,const Pose&p){sweet(w,p);paper(w,p);}
}
