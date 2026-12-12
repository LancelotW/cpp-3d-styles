#pragma once
namespace baker::dough {
// Pressure at the insertion of a straight-edged, ridged die. Once it lifts,
// elastic rebound draws unevenly on the corners. Later the impressed crust
// buckles, opens between grains, and flakes away down to the porous crumb.
inline float press(V& p,float& loss,const Rise& life,const Mark&m,float lamp,float pebble,float broken) {
    float x=(p.x-m.p.x)*(.899f/life.sx),z=(p.z-m.p.z)*(.899f/(life.sx*m.down.z));
    if(fabsf(x)>3.512f||fabsf(z)>2.14f)return 0;
    float loosen=life.release,hot=life.heat,old=life.coal;
    float breast=smooth(-2.224f,-1.935f,x)*smooth(.099f,-.367f,x)*smooth(.243f,-.119f,z);
    float keystone=old*breast;
    float softness=.061f*loosen+.092f*hot+.119f*old-.103f*keystone;
    float folds=stain(x*2.34f,z*2.88f,3571);
    float stone=stain(x*8.8f+1.7f,z*9.11f,333);
    float curd=stain(x*22.26f,z*18.94f,103);
    // The top film is stretched by the lifting bronze before it releases.
    // The lettering moves with it, spot by spot, then relaxes outwards.
    float yeast=loosen*(1-old);
    float halo=yeast*(.46f-.16f*hot);
    float drag=.61f*lamp+.17f*pebble+.07f*stone+.022f*curd;
    float tilt=smooth(-2.3f,1.7f,x)*.48f+.31f*folds+.26f*stone;
    float stretch=stain(.67f*x+1.59f,.93f*z-.24f,87);
    float xx=x+softness*(.043f*folds+.081f*pebble+.025f*stone-.151f*z);
    float zz=z+softness*(.156f*lamp+.099f*folds+.029f*stone+.009f*curd+.077f*x);
    xx+=halo*(.047f*drag+.021f*folds+.009f*stone+.0035f*curd+.061f*sinf(x*1.59f+.77f*z));
    zz+=halo*(.026f*folds+.0079f*curd+.012f*stone+.059f*stretch+.047f*cosf(1.911f*x-.317f*z));
    float irregular=.011f*(stone+.422f*curd)+.037f*folds;
    float rect=cutout(xx,zz,2.65f,.9016f,.107f+.24f*softness)+irregular*softness*2;
    rect+=halo*(.042f*folds+.013f*stone+.004f*curd+.033f*tilt);
    if(rect>.777f&&old<.5f)return 0;
    // The broken upper left corner deliberately removes the initial C.
    float chip=0,spall=0;
    if(old>.01f&&x<-1.417f){
        float rough=.088f*folds+.051f*stone+.037f*curd;
        float bank=max(x+2.048f+.307f*sq(z+.341f),-x-2.952f+.123f*sq(z+.38f));
        float d=max(bank,fabsf(z+.428f)-.941f)+rough;
        chip=smooth(.089f,-.052f,d);
        spall=chip*(.133f+.079f*stone+.048f*curd+.115f*bell((x+2.32f)*4.7f)+.077f*folds);
        loss=max(loss,chip*old);
    }
    float inset=smooth(.112f+.076f*loosen+.391f*softness,.001f-.039f*loosen-.55f*softness,rect);
    float die=m.p.y+(p.z-m.p.z)*(m.down.y/m.down.z);
    float bankWidth=.375f+.053f*drag+.015f*tilt;
    inset=mix(inset,smooth(bankWidth,-.148f+.06f*tilt,rect),yeast*.957f);
    float floor=die+(hot*.043f+old*.073f)*(lamp+.274f*pebble+.493f*folds)*(1-.283f*keystone)+
             (.0031f*loosen+.006f*hot+.0114f*old)*(stone+.422f*curd)*(1-.381f*keystone);
    float roll=smooth(.737f,.067f,rect);
    // Pocks left by trapped bubbles and the irregular wet planes pressed flat
    // between the characters. No texture is switched on at the moment of lift.
    float well=stain(x*2.86f+drag*.28f,z*3.97f-.177f*pebble,477);
    float air=stain(x*10.8f+.29f*well,z*9.65f-.17f*folds,224);
    float bubble=smooth(.67f,1.03f,air+.31f*curd+.24f*well);
    float counter=halo*(.029f*folds+.054f*stretch+.025f*drag+.007f*stone+.0014f*curd+.010f*well-.013f*bubble);
    floor+=counter;
    float desired=floor+m.depth*(.94f-.183f*old)+.088f*lamp+.071f*pebble;
    desired+=halo*(counter*.44f+.0041f*curd+.009f*stone+.027f*well-.151f*smooth(.28f,.992f,-z));
    p.y=mix(p.y,desired,roll*(.836f-.414f*old));
    float cut=0;
    if(inset>.0001f){
        float wear=.121f*loosen+.264f*hot+.615f*old-.317f*keystone;
        float face=matrix().sample(xx,zz);
        float thin=wear*(.0073f*stone+.0061f*curd+.0059f*folds);
        thin+=halo*(.0048f*stone+.0034f*curd+.002f*well);
        float frame=moulding(xx,zz)+thin+wear*.0016f;
        float print=.102f*smooth(.019f+.0203f*wear,-.033f-.014f*wear,face+thin);
        float bevel=.064f*smooth(.018f+wear*.019f,-.027f-.013f*wear,frame);
        float lumpy=smooth(.17f,.72f,well+.27f*stone+.36f*folds+.24f*curd);
        float glaze=smooth(-.62f,.72f,.66f*stretch+.52f*stone+.257f*folds+.22f*curd+.19f*pebble);
        // Elastic recovery erases parts of the key line, pinches the serifs
        // and leaves short stretches where the stroke is barely held.
        float rolled=.093f*smooth(.047f,-.031f,face+thin+.005f*air+.002f*curd);
        print=mix(print,rolled*(.91f-.34f*glaze-.39f*lumpy+.112f*well),halo);
        bevel*=1-yeast*(.37f+.627f*smooth(-.18f,.54f,.14f+well+.47f*lamp+.63f*stretch));
        float stamp=max(print,bevel);
        float worn=clamp(.765f+.312f*folds+.218f*stone+.191f*curd);
        cut=stamp*(1-.081f*loosen-.127f*hot)*(1-.981f*chip)*
            (1-old*(.024f+(.821f-.414f*breast)*(1-worn)))*mix(1.f,.839f+.139f*folds+.101f*keystone,hot);
        // A pressed point follows the plane normal all the way to the die.
        // As the die clears, the material rebounds toward the vertical.
        float contact=inset*(1-.344f*chip);
        float fray=bell((face+thin-.044f)*18.6f);
        floor+=halo*.015f*fray*(.60f+.25f*stone+.38f*folds);
        p.y=mix(p.y,floor-cut*mix(m.down.z,1/m.down.z,loosen),contact);
        p.z+=cut*contact*m.down.y*(1-loosen);
    }
    // Dough displaced from below the stamp has nowhere to go but upwards.
    float raised=bell((rect-.139f-.183f*softness)/(.118f+.127f*softness));
    raised*=mix(smooth(0.f,.102f,rect),1.f,loosen);
    p.y+=raised*(.082f+.029f*lamp+.014f*stone-.023f*loosen-.017f*hot)*(1-.721f*old)*(1-chip);
    // The ragged roll outside the plate tears in short parallel strokes.
    float collar=bell((rect-.161f)/.263f)*halo;
    float pleat=stain(x*12.f+3.72f*rect,z*4.3f,592);
    p.y+=collar*(.016f*pleat+.004f*curd+.029f*well+.021f*stretch);
    p.y-=halo*bell((rect-.467f)/.124f)*(.023f-.019f*well-.0037f*curd);
    // Dry flour sticks to the crest. Beneath it the wet gluten folds back
    // on itself in short gathers where the broad face meets the shoulders.
    if(rect>.001f&&rect<.772f&&old<.5f){
        float foot=smooth(.001f,.138f,rect)*smooth(.772f,.464f,rect);
        float rag=.143f*folds-.051f*stone+.067f*well+.023f*curd;
        float furrow=rect-.264f-rag-.062f*sinf(2.11f*x+1.151f*z);
        float touch=smooth(.961f,.381f,fabsf(sinf(1.251f*x+.794f*z-.28f*lamp)));
        float pocket=bell((furrow+.031f)/(.054f+.022f*touch));
        float wrinkle=bell((furrow-.101f)/.094f);
        float roll=bell((rect-.298f)/.22f);
        float pad=.947f*bell((x+1.548f)/.62f)+.794f*bell((x-.416f)/.43f)+.41f*bell((x-1.76f)/.41f);
        float raised=pad*smooth(.821f,1.007f,z)*(.087f+.032f*stone+.046f*folds)*roll;
        p.y+=foot*(raised+(.229f+.771f*touch)*(.032f*wrinkle-.038f*pocket+.0061f*well))*(1-.64f*hot);
    }
    // Loss of the projecting upper arris exposes the first line in raking light.
    // A small part of that arris survives on the right of the second fracture.
    if(old>.01f&&z<-.481f){
        float wear=smooth(-.547f,-.856f,z)*smooth(-2.124f,-1.38f,z)*
                   smooth(3.383f,2.291f,fabsf(x))*(1-.242f*smooth(-.057f,2.118f,x));
        float low=die+.024f+.174f*max(0.f,-z-.85f)+.026f*folds+.017f*stone+.027f*lamp;
        p.y-=wear*max(0.f,p.y-low)*.977f;
    }
    // Surface furthest from the lifting edge follows the handle briefly.
    // A two-tenths-of-a-millimetre lateral catch is visible in the flour.
    if(loosen>0&&loosen<1){
        float pull=16*sq(loosen-loosen*loosen);
        float stick=bell((loosen-.325f-.067f*x+.191f*z)/.316f);
        float release=pull*roll*(.372f+.628f*stick);
        p.y+=release*(.095f+.019f*folds-.027f*lamp+.057f*raised);
        float gum=smooth(.33f,.74f,.53f*stone+.29f*lamp+.62f*well+.16f*curd);
        p.y+=release*gum*(.071f+.028f*folds)*smooth(-.22f,.84f,z);
        p.x+=release*(-.019f+.026f*z);
        p.z-=release*.018f*x;
    }
    p.y-=spall*old+broken*inset*old*(1-.414f*breast);
    return inset*(1-.901f*chip)+cut*9.61f;
}
Vertex Loaf::grain(float angle,float t)const{
    Profile o=section(t);
    float sn=sinf(angle),cs=cosf(angle),r=o.r;
    float unfolded=run(t,r),u=sn*unfolded,v=cs*unfolded;
    const float b=life.heat,c=life.coal;
    const bool hero=q.hero==1;
    float rim=smooth(.22f,4.67f,r),frill=smooth(8.17f,13.51f,t);
    float shoe=smooth(24.16f,21.48f,t),cap=smooth(16.f,11.69f,t);
    float face=smooth(.04f,1.63f,r);
    float offset=(q.hero-1)*.571f;
    float a=angle+offset;
    float seed=(q.hero-1)*20.741f;
    float x=u+seed,z=v-.719f*seed;
    float lamp=stain(.556f*x+.195f*z,.556f*z-.195f*x,598);
    float lump=stain(x*1.211f+.073f*lamp,z*1.18f-.079f*lamp,215);
    float pebble=stain(x*2.85f,z*2.85f,500);
    float crust=stain(x*5.99f,z*5.99f,33);
    float blow=.396f*pebble+.303f*lump+.19f*crust;
    float hub=bell(r/.721f);
    float waist=bell((t-15.96f)/1.97f);
    // Eight separate passes of the knife. Fraying and width change along
    // each one, and cuts do not all reach over the shoulder of the bread.
    constexpr float skew[8]={.096f,-.004f,-.083f,.048f,-.015f,.041f,-.061f,-.102f};
    constexpr float drift[8]={-.016f,.025f,-.026f,-.013f,.027f,.006f,-.038f,.014f};
    constexpr float strength[8]={.93f,.713f,.869f,1.f,.863f,.786f,1.058f,.927f};
    constexpr float end[8]={14.38f,12.18f,14.48f,13.06f,15.039f,14.138f,12.79f,15.171f};
    float uncoil=smooth(.026f,5.7f,r);
    auto border=[&](int n){
        int j=(n+16)&7;
        return (n+.5f)*(pi/4)+skew[j]*uncoil+drift[j]*(r-5.4f)*.235f;
    };
    int k=int(floorf(a*(4/pi)-.5f));
    if(a<border(k))--k;
    else if(a>=border(k+1))++k;
    float left=border(k),right=border(k+1),arc=clamp((a-left)/(right-left));
    float dome=4*arc*(1-arc);
    float lobe=dome*(1.41f-.41f*dome)*rim*cap;
    // Loosely divided by hand. Some sectors have rested longer than others.
    // The centre of each pocket swells independently of the burden at its rim.
    constexpr float fullness[8]={.741f,.227f,.999f,.573f,.196f,.611f,.382f,.863f};
    constexpr float driftWeight[8]={.47f,-.58f,.91f,-.42f,.07f,-.99f,-.47f,.88f};
    int petal=(k+17)&7;
    float lift=fullness[petal],stretch0=driftWeight[petal];
    float airy=smooth(.05f+.22f*lift,.68f+.19f*lift,life.bake);
    float pressure=(.193f*lamp+.077f*lump+.054f*pebble+.033f*crust)*face;
    struct Furrow{float line,split,deep,side,opening;};
    auto slice=[&](int j,float d){
        int i=(j+16)&7;
        float start=.149f+.164f*sinf(i*3.83f+1.296f)+.103f*lamp+.108f*lump;
        float rise=smooth(start,start+.385f,life.bake);
        float delta=r*d+pressure+(.101f*sinf(1.072f*r+4.26f*i)+.052f*cosf(r*.617f+2.073f*i))*rim;
        float span=(.126f+.021f*r+.046f*b+.177f*rise*smooth(1.52f,6.381f,r))*(.947f+.228f*lamp+.117f*lump);
        float tornSide=float(i==0||i==1||i==5||i==7?1:-1);
        float under=delta*tornSide;
        float burst=smooth(.044f,.76f,.36f+.54f*sinf(2.3f*i+1.36f*r)+.18f*lamp+.21f*lump+.07f*pebble);
        span*=1+.35f*rise*burst;
        float edge=fabsf(delta);
        float blade=bell(edge/max(.047f,span*.421f));
        float side=bell(edge/max(.091f,span*1.71f));
        float cut=smooth(.036f,1.749f,r)*smooth(end[i]+1.37f,end[i]-3.41f,t);
        float line=(.449f*blade+.551f*side)*cut;
        float hotLip=smooth(-.379f,.763f,delta+.328f*lamp);
        float bevel=bell((edge-1.39f*span)/max(.13f,.731f*span))*cut;
        // The fine split sometimes meanders out of the groove as steam escapes.
        float seam=bell((delta+.139f*blow+.083f*lump)/max(.026f,.031f+.089f*rise+.059f*blow))*cut;
        float flake=bell((edge-.639f*span)/(.108f+.069f*span))*cut*rise*
                    smooth(.079f,.588f,.409f*lamp+.79f*lump+.491f*pebble);
        float gash=under+(.37f+.132f*lamp)*span+.062f*blow;
        float pocket=bell(gash/(.134f+.177f*span))*cut*rise*burst;
        float ear=bell((gash+.65f*span)/(.161f+.184f*span))*cut*rise*burst;
        float opened=pocket*(.911f+.27f*lump)+.67f*flake+.31f*ear;
        float incision=line*(.329f+.553f*rise)*strength[i]+seam*(.094f+.137f*rise)
                       +.189f*pocket-.243f*ear
                      -bevel*(.031f+.051f*rise+.047f*hotLip)-.146f*flake*(.496f+hotLip);
        // Oven spring catches the free edge of a cut. One bank is carried
        // upwards, exposing a thin strip of aerated crumb that browns late.
        constexpr float torn[8]={.71f,.51f,1.0f,.37f,.71f,.94f,.53f,1.31f};
        float release=smooth(.21f+.049f*lamp,.79f+.098f*pebble,life.bake);
        float rawLift=smooth(1.15f,3.48f,r)*smooth(13.64f,10.53f,t);
        float jag=.158f*lump+.066f*pebble+.039f*crust+.077f*lamp;
        float wall=under+.637f*span+jag;
        float pulse=.721f+.207f*sinf(r*1.76f+2.11f*i)+.27f*pebble+.163f*crust;
        float tornBank=torn[i]*release*max(.12f,pulse)*rawLift*(1-.671f*c);
        float vein=bell(wall/max(.143f,.211f+.231f*span+.11f*lump));
        float fold=bell((wall+.897f*span)/max(.123f,.128f+.184f*span+.067f*lump));
        float rag=clamp(.479f+.373f*lump+.363f*pebble+.239f*crust);
        incision+=tornBank*((.182f+.131f*rag)*vein-(.118f+.226f*rag)*fold);
        opened+=tornBank*(1.161f*vein+.21f*fold);
        return Furrow{line,seam,incision*max(.379f,1+.458f*blow),line*strength[i],opened};
    };
    auto furrow=slice(arc<=.5f?k:k+1,arc<=.5f?a-left:a-right);
    if(arc>.363f&&arc<.637f&&r<4.13f){
        auto a1=arc<=.5f?furrow:slice(k,a-left),b1=arc>.5f?furrow:slice(k+1,a-right);
        float w=smooth(.363f,.637f,arc);
        furrow={mix(a1.line,b1.line,w),mix(a1.split,b1.split,w),
                mix(a1.deep,b1.deep,w),mix(a1.side,b1.side,w),mix(a1.opening,b1.opening,w)};
    }
    float line=furrow.line,seam=furrow.split;
    float mask=hero?smooth(3.861f,2.251f,fabsf(u))*smooth(2.032f,.701f,fabsf(v-7.351f)):0;

    float irregular=(.093f+.028f*b+.044f*c)*lamp+(.041f+.011f*b+.023f*c)*lump+
                    (.017f+.008f*b+.017f*c)*pebble+(.006f+.003f*b+.012f*c)*crust;
    float leak=smooth(.47f,.89f,crust+.41f*pebble+.351f*lump);
    float rind=(.76f+.24f*b)*irregular+leak*(.008f+.029f*b-.035f*c);
    float over=smooth(6.8f,12.43f,t)*smooth(24.87f,22.37f,t);
    float lower=smooth(14.11f,18.48f,t);
    float domeRise=(.103f+.224f*lift)+airy*(.084f+.373f*lift);
    float weight=lobe*bell((r-(5.71f+1.31f*stretch0))/3.28f);
    float bubbleFall=weight*(1-.893f*mask);
    float Y=o.h+(.048f+.068f*b)*lobe+bubbleFall*domeRise;
    Y+=(.085f*lamp+.118f*lump+.041f*pebble)*bubbleFall*(1-.7f*c);
    Y+=(.139f*sinf(2*a+1.33f)+.093f*cosf(3*a+.54f)+.059f*cosf(6*a-.61f))*rim*shoe;
    Y+=(.106f+.081f*b)*sinf(4.12f+1.97f*r+.71f*lamp)*hub;
    Y+=rind*(1-.643f*over)*shoe;
    Y-=furrow.deep*(1-.816f*frill)*(1-.364f*mask);
    Y+=(.136f*sinf(2*a-.413f)+.118f*sinf(5*a+1.13f)+.221f*lamp+.056f*pebble)*waist;
    float outline=(.21f*sinf(3*a+.31f)+.237f*cosf(2*a-1.22f)+.112f*cosf(5*a+1.3f)+.089f*sinf(7*a+.25f));
    float shoulder=bell((t-12.58f)/3.26f);
    float bulge=.028f*cosf(2.586f*t+1.336f*sinf(3*a))*rim*shoe+
          lobe*(.092f+.133f*stretch0)*shoulder;
    // The lip rolls down into the channel in a few places, opening and
    // closing this unbroken belt in silhouette as the peel turns underneath.
    Y+=shoulder*(.219f*cosf(4*a+.29f)+.168f*sinf(7*a+.94f)+.126f*lamp+.044f*pebble);
    Y-=shoulder*furrow.side*.173f;
    float squeezed=.56f+.31f*sinf(4*a+2.7f)+.27f*cosf(3*a-.44f)+.26f*sinf(9*a+.827f)+.147f*lamp;
    float belt=-.065f+.15f*sinf(3.0f*a+2.19f)+.094f*cosf(7*a+2.79f)+.047f*lump;
    float swell=.634f+.223f*cosf(2*a+.39f)+.112f*sinf(6*a-1.45f);
    belt+=.624f*squeezed-.234f+.063f*swell;
    float welt=bell((t-15.5f-.29f*lump)/4.57f)*rim*shoe;
    // A palm flattened a broad arc under the stamp, pushing dough back out
    // across the tie. Elsewhere the dough met the tie at an oblique angle.
    float hand=bell((cs-.951f)/.11f)*smooth(-.11f,.48f,sn+.286f);
    float pressed=hand*(.76f+.31f*sinf(a*7.02f+1.108f)+.221f*lamp);
    r+=.133f*welt*pressed*(1-.72f*c);
    r+=bell((t-17.08f)/1.328f)*(.147f*pressed+.106f*sinf(3*a+.917f))*(1-.57f*c);
    Y-=welt*(.19f*pressed+.28f*cosf(3*a+.971f)-.126f*sinf(5*a-.471f))*(1-.42f*c);
    r+=(1-.944f*mask)*((outline+.167f*lobe)*rim+bulge+rind*(over+.279f)*face*(.689f+.311f*smooth(8.639f,10.87f,t))+waist*belt);
    r-=furrow.side*frill*(.286f+.258f*b)*(1+.324f*lamp);
    r+=lower*rim*(.079f*cosf(5*a-1.129f)+.072f*sinf(2*a+.929f)-.127f*lamp)*shoe;
    // The crease of a fold trapped in the dough. It skewed one low edge.
    float peel=clamp(furrow.opening)*(1-.89f*mask);
    if(t>10.93f&&t<23.17f){
        float breadth=.723f+.248f*sinf(2*a+.941f)+.187f*cosf(5*a-2.33f);
        float curl=(.216f*sinf(3*a+.089f)-.163f*cosf(4*a+1.03f)+.097f*lump);
        float cord=bell((t-15.290f+curl*2.91f)/2.786f)*smooth(10.93f,11.901f,t);
        float heel=bell((t-19.927f+curl)/2.008f);
        float pleat=bell((t-18.39f+.72f*sinf(2*a)+.277f*lump)/.621f);
        float cleft=t-19.48f+.79f*sinf(3*a+.483f)+.452f*sinf(5*a-1.019f)+.338f*lump+.129f*pebble;
        float stretch=smooth(.016f,.736f,.619f*sinf(3*a+1.229f)+.229f*sinf(7*a-.243f)+.411f*lamp+.288f*lump);
        float splitAt=.192f+.167f*cosf(5*a)+.104f*lamp;
        float give=smooth(splitAt,splitAt+.26f,life.bake);
        float crack=bell(cleft/(.266f+.232f*give+.106f*pebble))*stretch;
        float lip=bell((cleft+.467f)/.441f)*stretch;
        peel=max(peel,crack*(.236f+.764f*give));
        float pressure=bell((t-16.61f+.461f*lamp+.83f*curl+.156f*pebble)/.91f);
        float white=clamp(smooth(.34f,.99f,squeezed+.152f*pebble)*.83f+.12f*stretch);
        peel=max(peel,pressure*white*give);
        r+=give*.149f*white*pressure;
        r-=.118f*bell((t-16.34f+.3f*lamp+.24f*pebble)/.647f)*(1.17f-squeezed);
        Y+=cord*curl*.697f + heel*(.067f*sinf(3*a-.14f)+.089f*lump);
        r+=cord*(.023f+.094f*lamp)-pleat*(.044f+.071f*lamp)*(.72f+.281f*cosf(a*4+.34f));
        r+=heel*(.017f+.077f*pebble+.091f*lump+.086f*sinf(4.f*a+.157f));
        r+=lip*.094f*give-.165f*peel*(.796f+.408f*breadth);
        Y+=give*(.107f*lip-.073f*crack)+.088f*cosf(3.02f*t+2.634f*lamp)*cord;
        // A blister tears through the belt on two of the portions. Under
        // its thin lip the crumb swells past a zigzagged line of crust.
        float gas=smooth(.236f,.75f,life.bake+.134f*lamp-.091f*lump)*(1-.543f*c);
        float crackStart=bell((sn+.596f+.043f*pebble)/.193f)*smooth(.186f,.69f,cs);
        float burst=bell((sn-.475f+.037f*lump)/.168f)*smooth(.231f,.72f,cs);
        float open=(crackStart+.724f*burst)*gas*(.878f+.243f*lump+.168f*pebble);
        float fissure=t-16.296f+.571f*sinf(8*a+.217f)+.48f*lump+.193f*pebble+.147f*crust;
        float hinge=bell((fissure+.863f)/.645f);
        float buckle=bell((fissure-.26f)/max(.268f,.921f+.201f*lamp+.179f*lump));
        float rag=stain(x*7.691f,z*6.788f,928);
        peel=max(peel,buckle*open*(1.27f+.453f*pebble+.27f*rag));
        Y+=open*(.173f*hinge-.171f*buckle+.057f*rag*buckle);
        r+=open*(.151f*hinge+.097f*buckle+.148f*rag*buckle);
    }
    // The dough sags onto the slab. The lower part sets on contact with
    // the oven floor, while the cap is still free to expand past the waist.
    if(t>8.61f){
        float toe=bell((t-23.18f)/1.744f)*smooth(26.17f,24.63f,t);
        float spring=1-smooth(.041f,.978f,b);
        float turn=smooth(8.61f,12.21f,t)*smooth(15.372f,13.217f,t);
        r+=toe*(.046f+.521f*spring);
        r+=spring*(-turn*(.176f+.05f*lamp)+.231f*waist+.067f*bell((t-20.378f)/2.4f));
        Y-=toe*(.039f+.153f*spring);
        Y-=spring*(.141f*turn+.093f*waist);
        // Before the crust sets, the damp wheel sags over part of the cord.
        // The shoulder bulges around it later, as escaping gas reopens the
        // fold. A broken low pleat and the thread mark survive the expansion.
        if(life.bake<.791f&&t>11.11f&&t<22.37f){
            float loose=1-smooth(.021f,.791f,life.bake);
            float cover=smooth(-.239f,.624f,.537f*cosf(3*a+.648f)+.351f*sinf(7*a+.526f)+.173f*lamp+.11f*lump);
            float band=smooth(11.11f,15.63f,t)*smooth(22.37f,17.89f,t);
            float fur=t-15.581f+.791f*sinf(3*a+.547f)+.472f*lamp+.278f*lump+.111f*pebble;
            float wetRadius=10.479f+outline+.108f*lamp+.072f*lump+.028f*pebble+.058f*cosf(5*a+.221f)
                        +.124f*bell((t-18.49f)/3.021f)+.093f*sinf(2.08f+.196f*t+6*a);
            r=mix(r,wetRadius,loose*band*(.489f+.486f*cover));
            r-=loose*band*(.117f-.093f*cover)*bell(fur/.493f);
            r+=loose*band*.078f*bell((fur-.836f)/.907f)*(.817f+.217f*pebble);
            Y+=loose*band*(.038f*lamp+.013f*pebble-.032f*bell(fur/.636f));
        }
    }
    // Small bubbles join along a crease as the film sets. The mesh carries
    // their large arcs. The shader supplies the steeper broken rims.
    if(t<23.54f&&hero&&b>.004f){
        auto cap=airPockets().fetch(u+seed,v-.719f*seed,1);
        float opening=smooth(.03f+.11f*lamp,.76f+.19f*lump,life.bake);
        float skin=opening*(1-.68f*c)*face*shoe*(1-.86f*mask);
        float gas=skin*(.86f+.49f*blow+.38f*peel)*cap.h;
        float beyond=smooth(8.93f,13.41f,t);
        Y+=gas*(1-.86f*beyond);
        r+=gas*beyond;
    }
    float underside=1.f-smooth(12.243f,14.325f,t)+smooth(17.776f,19.172f,t);
    float broken=0,loss=peel;
    if(hero&&t<23&&b>.001f){
        auto crack=lines().read(u,v);
        broken=crack.depth;
        float split=broken*(.134f*b+.866f*c);
        Y-=split*shoe*(1-.691f*over)*(.413f+.587f*underside);
        r-=split*over*shoe;
    }
    if(c>.5f&&t>8.33f&&t<21.88f){
        // Small facets broken from the outer edge where longer fractures reach
        // the fold. They leave all eight portions attached at their roots.
        auto notch=[&](float a,float b,float across,float along,float bias){
            float q=u-a,d=v-b;
            return sq((q+d*bias)/across)+sq((d-q*bias)/along);
        };
        float d=min(notch(-3.764f,11.063f,.339f,1.311f,.271f),notch(-3.382f,11.161f,.489f,.243f,-.513f));
        d=min(d,notch(2.259f,11.357f,.243f,.477f,.389f));
        d=min(d,notch(-10.351f,4.682f,.343f,.963f,.124f));
        d=min(d,notch(10.797f,2.774f,.681f,.477f,-.349f));
        d=min(d,notch(6.287f,13.789f,.607f,.374f,.274f));
        d=min(d,notch(-1.154f,15.407f,.394f,.267f,-.135f));
        d=min(d,notch(-7.913f,-7.724f,.373f,.771f,.624f));
        // Narrow splinters where the blackened outer layer detached from
        // the broken corner, and a short transverse nick through its toe.
        d=min(d,notch(-4.686f,10.964f,.216f,.756f,.291f));
        d=min(d,notch(-4.509f,10.831f,.481f,.191f,-.129f));
        d=min(d,notch(-8.821f,6.954f,.263f,.514f,-.359f));
        d=min(d,notch(7.912f,7.194f,.31f,.874f,-.543f));
        d=min(d,notch(8.243f,7.723f,.311f,.412f,.187f));
        float edge=smooth(1.621f,.191f,d+.674f*pebble+.413f*lump+.642f*crust);
        float chip=edge*max(.051f,.183f+.102f*pebble+.083f*crust-.051f*lump);
        r-=chip*(.561f+.671f*over);Y-=chip*(1.217f-.903f*over);
        loss=max(loss,edge);
    }
    // An off-centre dimple and a low compressed heel are still present in the find.
    V p={(sn*r+.189f*bell(o.r/3.8f)*cap)*life.sx,max(0.f,Y*life.sy),
         (cs*r-.214f*bell(o.r/3.52f)*cap)*life.sx};
    float imprint=0;
    if(t>4.49f&&t<10.5f&&cs>.481f&&hero)
        imprint=press(p,loss,life,m,lamp,pebble,broken);
    float trench=clamp(line+.271f*seam+.759f*hub);
    return {p,{},V(u,v,t),V(trench,imprint,loss)};
}
}
