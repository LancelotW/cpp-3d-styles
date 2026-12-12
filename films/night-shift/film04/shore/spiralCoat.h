#pragma once
#include "spiralBody.h"
namespace shellwork {
inline float mineral(float x,float y,int k){
    // Two dissimilar scales, both fixed relative to a shell's growth coordinates.
    return .694f*noise(x,y,k)+.306f*noise(1.934f*x+1.44f*y,1.934f*y-1.44f*x,k+7);
}
inline void relief(Texel& x,float a,float b){
    // Isotropic mineral pitting plus the much finer lamellae left by the moving lip.
    V p=un(cross(V(.42f,.79f,.47f),x.n)),q=cross(x.n,p);
    x.n=un(x.n+p*a+q*b);
}
inline V lustre(float x){
    // Three close spectral bands of light reflected by aragonite plates.
    return V(.52f+.48f*cosf(x),.54f+.46f*cosf(x*1.107f+2.17f),.59f+.41f*cosf(x*1.286f+4.02f));
}
inline void nacre(Texel&x,int id,float q,float v,float aa){
    float t=max(0.f,q-.094f),edge=ss(-.03f,.074f,q);
    float si=sinf(v),co=cosf(v);
    float flood=fb(v*1.9f+t*2.46f,t*5.8f,51+id);
    float bloom=mineral(v*6.7f,t*14.3f,291+id);
    float layer=sinf(61*t+6*si+5.1f*flood+1.5f*bloom);
    float graze=sat(abs(dot(x.n,x.view)));
    float lobes=.64f+.36f*sinf(27*t+flood*4.31f+si*6.2f);
    float grain=noise(v*118.f,t*219.f,392+id)-.5f;
    float old=ss(.65f,.97f,bloom+.27f*grain+.08f*cosf(v*19));
    float outer=id==5?1.f:id==1?.73f:.47f;
    float colour=7.04f*graze+2.26f*flood+1.73f*si+1.26f*cosf(v*2-t*6.3f)+.67f*bloom+.092f*layer;
    V flash=lustre(3.64f+colour*1.67f);
    V alabaster=mix(rgb(255,222,172),rgb(240,219,214),flood);
    V lining=id==5?rgb(246,157,95):id==1?rgb(221,148,103):id==2?rgb(158,94,108):
             id==3?rgb(176,134,96):rgb(191,117,86);
    float skin=ss(.0f,.67f,t);
    V tone=mix(alabaster,lining,sat(skin*.84f+.12f*bloom));
    // Pink and green interference collects on the polished lip. The throat itself is dark.
    float opal=outer*(.13f+.39f*lobes+.14f*(1-graze))*ss(.72f,.025f,t);
    tone=mix(tone,tone*V(.74f,.86f,.91f)+flash*.33f,opal);
    tone=mix(tone,rgb(112,58,32),old*.28f*ss(.22f,.03f,t));
    float nearLip=ss(.042f,.096f,q)*ss(.203f,.058f,t);
    tone=mix(tone,rgb(248,192,121),.32f*nearLip*(.55f+.45f*cosf(v*7.f)));
    float glaze=ss(.36f,.055f,t)*ss(.031f,.081f,q);
    float enamel=.5f+.5f*cosf((id==4?19.f:17.f)*v+.58f*si+.33f*co-2.37f*t);
    float scratch=ss(.937f,.998f,.50f+.50f*sinf(212*t+7.71f*si+4.34f*bloom+2.88f*flood));
    scratch*=ss(.37f,.72f,bloom+.15f*grain)*ss(.023f,.003f,aa);
    float grit=ss(.734f,.94f,.42f*bloom+.43f*flood+.21f*grain+.14f*enamel);
    tone*=1+glaze*(.127f*(enamel-.48f)-.31f*grit+.046f*scratch);
    float deep=expf(-t*(3.00f+.58f*co+.25f*si));
    float occ=.01f+.99f*deep;
    x.c=tone*((1+.035f*layer+.09f*(bloom-.5f)+.055f*grain-.13f*old)*occ);
    float sheen=.071f*opal*(.38f+.61f*lobes)*(.66f+.34f*edge);
    x.m.e+=(flash*V(.89f,1.02f,1.09f)+V(.32f,.21f,.15f))*sheen*deep;
    x.m.e+=V(.058f,.038f,.024f)*(.73f+.27f*bloom)*ss(.62f,.00f,t);
    x.m.e+=V(.044f,.034f,.023f)*ss(.14f,.028f,abs(q-.074f));
    x.m.e+=glaze*(.017f*scratch+.006f*enamel)*(flash+.4f)*outer;
    x.m.rough=.198f+.048f*bloom+.27f*ss(.20f,1.38f,t)+.078f*old;
    x.m.wet=mix(.34f,x.m.wet,.69f)*ss(.92f,.11f,t);
    if(t>1.03f)x.m.k=MATTE;
    relief(x,.012f*layer+.038f*grain,.016f*(bloom-.5f)+.016f*(flood-.5f));
}
inline float band(float v,float p,float wide,float aa){
    return ss(wide+aa,wide-aa,abs(v-p));
}
inline float ridge(float phase,float width){
    return ss(width,0.f,abs(fr(phase+.5f)-.5f));
}
inline V pomatia(float t,float v,float grain,float drift,float aa){
    // A single heavy cinnamon belt and two hair-fine echoes on either side.
    float y=v+.034f*sinf(2.13f*t+.86f*v)+.036f*(drift-.5f)+.004f*grain;
    float stain=mineral(t*4.8f,v*2.1f,423);
    float d=.028f*(stain-.5f)+.008f*sinf(t*16.f);
    float width=.146f+.031f*cosf(2.65f*t)+d;
    float main=band(y,.176f,width,.014f+aa);
    float smaller=band(y,-.615f,.064f+.025f*stain,.015f+aa);
    float stripe=band(y,.874f,.047f+d,.011f+aa);
    float stripe2=band(y,-1.103f,.024f+.013f*stain,.011f+aa);
    float thin=max(band(y,.176f-width-.046f,.008f,.008f+aa),band(y,.176f+width+.038f,.01f,.011f+aa));
    float thinB=max(band(y,.781f,.009f,.009f+aa),band(y,-.740f,.014f,.009f+aa));
    float pigment=sat(max({main,smaller*.96f,stripe*.78f,stripe2*.64f,thin*.58f,thinB*.45f}));
    V ivory=mix(rgb(245,206,151),rgb(255,247,227),sat(.31f+.84f*drift+.12f*stain));
    V burn=mix(rgb(102,36,14),rgb(197,83,27),sat(.23f+.66f*stain+.22f*(drift-.5f)+.14f*grain));
    float pale=ss(.74f,.97f,stain+.15f*drift+.13f*grain);
    float fringe=band(y,.176f,width+.078f,.041f+aa);
    ivory=mix(ivory,rgb(239,168,83),.31f*fringe);
    V c=mix(ivory,burn,pigment*(1-.65f*pale));
    return c;
}
inline V tessellata(float t,float v,float x,float y,float drift,float grain,float aa){
    // The mantle deposits amber, sepia and cream in successive growth increments.
    // The mottled black tracks are broken along their length by staggered golden ocelli.
    float k=fb(2.58f*x,4.28f*y,5231);
    float wav=.018f*sinf(x*16.8f-.4f*y)+.017f*sinf(21.6f*x-1.72f*y)+.005f*grain;
    wav+=.022f*sinf(2.83f*x+1.67f*y)+.045f*(drift-.5f);
    float py=(y+.052f*(k-.5f)+wav)*1.197f+.408f;
    int j=int(floorf(py));
    float z=fr(py)-.5f;
    float px=x*(4.18f+.36f*h(j,16))+.43f*sinf(j*7.1f)+.26f*sinf(y*4.65f)+.134f*(drift-.5f)+.088f*(k-.5f);
    int i=int(floorf(px));
    float r1=h(i,j,138),r2=h(i,j,714),r3=h(i,j,383);
    float u=fr(px)-.503f+.155f*(r1-.5f);
    float h1=.284f+.072f*sinf(6.01f*x+1.41f*y)+.101f*(k-.5f)+.044f*cosf(27.5f*x+.62f*y);
    float rag=.023f*sinf(9.7f*x+1.18f*y)+.053f*(noise(x*27.f,y*14.f,61)-.5f);
    float out=abs(z+rag);
    float ink=ss(h1+.029f+aa,h1-.020f-aa,out);
    float fill=ss(h1+.10f+aa,h1+.033f-aa,out);
    float grain2=mineral(x*23.3f,y*9.31f,709);
    float pool=.20f+.47f*k+.55f*grain2+.12f*grain;
    V honey=mix(rgb(150,55,9),rgb(255,179,51),sat(pool));
    V milk=mix(rgb(253,198,86),rgb(255,243,186),sat(.37f+drift*.57f+.18f*grain));
    V field=mix(honey,milk,ss(.334f,.465f,out+.05f*(drift-.5f))*.86f);
    field=mix(field,rgb(111,45,13),fill*.46f);
    V black=mix(rgb(12,7,11),rgb(75,29,14),sat(.59f*grain2+.21f*k+.11f*grain));
    field=mix(field,black,ink);
    float dz=z+.164f*(r2-.5f)+.025f*(grain2-.5f);
    float a=(u+.134f*dz)/(.222f+.128f*r2);
    float b=dz/(.114f+.064f*r3);
    float dist=sqrtf(sq(a*(1+.198f*b))+sq(b))+.235f*(grain2-.5f)+.068f*grain;
    float fleck=ss(1.03f+2*aa,.84f-2*aa,dist)*ss(.018f,.176f,r1);
    float rim=ss(1.22f+aa,1.02f-aa,dist);
    field=mix(field,rgb(106,51,15),rim*.67f);
    field=mix(field,mix(honey,milk,.21f+.64f*r1+.10f*grain),fleck);
    // A second row of tiny enamel spots and golden dashes either side of the dark track.
    float s=z>.0f?1.f:-1.f;
    float off=abs(z)-(.204f+.015f*(drift-.5f));
    float bits=abs(fr(px*2.63f+.34f*s+.12f*j)-.5f);
    float dash=ss(1.11f+aa,.56f-aa,sq(bits/.186f)+sq(off/.024f));
    field=mix(field,milk,dash*(.48f+.45f*r3)*ink);
    float gliss=ridge((y+.019f*sinf(x*4.4f))*6.19f+.071f*k,.057f+aa);
    field=mix(field,honey,gliss*.17f*(.42f+.58f*drift));
    // Very fine branching orange flammules seep into the pale intervals.
    float stem=abs(fr(px*1.674f+.241f*grain2+.13f*k+.19f*y)-.5f);
    float blaze=ss(.021f+.43f*max(0.f,h1+.13f-out),.00f,stem)*fill;
    field=mix(field,rgb(161,74,17),blaze*(1-ink)*(.19f+.56f*r2));
    return field;
}
inline V littoral(int id,float a,float b,float old,float grains,float aa){
    float clay=mineral(2.217f*a,2.844f*b,41+id);
    float lean=fb(a*6.73f,b*5.56f,176+id);
    float ribs=.5f+.5f*cosf(a*forms[id].ribs+.46f*sinf(2*a+id)+.79f*sinf(b));
    float wash=mineral(7.71f*a+2.01f*b,4.873f*b,99);
    float rough=mineral(32.7f*a,24.31f*b,451);
    V colour;
    if(id==2){
        // Powder lavender in the worn flutes, aubergine in the old siphon.
        float bloom=ss(.20f,.78f,.46f*clay+.32f*lean+.25f*ribs+.069f*grains);
        colour=mix(rgb(73,43,49),rgb(188,164,177),bloom);
        float streak=ss(.52f,.89f,.39f*ribs+.42f*old+.26f*wash+.19f*rough);
        colour=mix(colour,rgb(238,213,179),streak*.8f);
        float thread=ridge(1.32f*b+.14f*lean+.23f,.108f+.042f*clay);
        colour=mix(colour,rgb(96,47,34),thread*(.37f+.48f*wash));
    }else if(id==3){
        // Green-grey, compact and wave-polished, with worn cream arrows.
        float mark=.58f*lean+.49f*clay+.064f*grains-.04f;
        colour=mix(rgb(32,36,33),rgb(146,140,110),ss(.19f,.79f,mark));
        float zig=a*2.17f+.53f*abs(fr(b*1.6f+.17f*lean)-.5f)+.23f*lean;
        float dash=ridge(zig,.19f+.18f*wash)*ss(.27f,.65f,.46f*rough+.54f*old+.23f*clay);
        colour=mix(colour,rgb(221,196,147),dash*.81f);
        colour=mix(colour,rgb(90,48,26),ridge(1.19f*b+.073f*lean+.18f,.112f)*.58f);
    }else{
        // The large resident has abraded the old orange periostracum down to chalk.
        float map=.27f*clay+.25f*lean+.17f*ribs+.35f*wash+.09f*grains;
        colour=mix(rgb(54,35,29),rgb(178,118,71),ss(.212f,.77f,map));
        float chalk=ss(.47f,.73f,.31f*old+.37f*clay+.14f*rough+.29f*ribs+.06f*grains);
        colour=mix(colour,rgb(220,200,178),chalk*.94f);
        float brine=ss(.26f,.69f,lean+.08f*grains)*ridge(b*1.61f+.092f*old,.176f);
        colour=mix(colour,rgb(73,47,30),brine*.74f);
    }
    return colour*(.85f+.17f*ribs+.13f*(rough-.4f));
}
inline void paintShell(Texel&x){
    int id=x.m.seed;
    float t=x.u,v=x.v>PI?x.v-TAU:x.v;
    float aa=x.pixel/(max(.01f,x.m.b)*.30f)*expf(forms[id].decay*max(t,0.f));
    if(t<-.001f){nacre(x,id,-t,v,aa);return;}
    float si=sinf(v),co=cosf(v);
    float plume=fb(t*2.81f,v*2.46f,777+id);
    float pebble=mineral(t*15.35f,v*8.92f,810+id);
    float dust=noise(t*116.f,v*95.f,386+id)-.5f;
    float grains=(noise(t*333.f,v*202.f,865+id)-.5f)*ss(.023f,.003f,aa);
    float time=t+.071f*si-.048f*si*si+.025f*sinf(2.6f*t+.8f*v)+.011f*(plume-.5f);
    float y=v+.033f*sinf(t*2.3f+id+.3f*v)+.025f*(plume-.5f)+.006f*(pebble-.5f);
    float opacity=ss(.025f,.002f,aa);
    float comb=time*49.13f+1.14f*plume+.91f*pebble+.079f*dust;
    float growth=ridge(comb,.103f+.112f*pebble)*opacity*(.15f+.87f*pebble);
    float blade=ridge(time*12.77f+.21f*plume+.17f*pebble,.097f)*ss(.083f,.012f,aa)*(.36f+.67f*plume);
    float lines=cosf(145.7f*y+.61f*si+1.63f*plume+1.57f*pebble)*ss(.031f,.005f,aa)*(.33f+.58f*plume);
    V c;
    if(id==1)c=pomatia(time,y,dust,plume,aa);
    else if(id==5)c=tessellata(t,v,time,y,plume,dust,min(.055f,aa));
    else c=littoral(id,time,y,pebble,dust,aa);
    float ageScale=id==5?.309f:id==1?.516f:1.f;
    float calc=mineral(6.47f*t+3.51f*y,6.56f*y,747+id);
    float moss=ss(.606f,.774f,.32f*plume+.42f*pebble+.249f*calc+.105f*dust+.119f*grains+.158f*ss(4.f,13.f,t));
    float scrape=ss(.592f,.776f,calc*.42f+pebble*.31f+plume*.23f+.25f*grains+.119f*dust+.06f*blade);
    float pores=ss(.77f,.98f,noise(t*81.f,v*66.f,671+id)+.124f*dust+.16f*grains);
    float trail=ss(.002f,.0f,abs(fr(time*1.898f-.007f*v+.138f*(plume-.5f)+.715f)-.5f));
    float etch=.202f*growth+.104f*blade+.42f*trail;
    float reflect=ss(.442f,.79f,plume+.18f*pebble);
    float outerFade=ss(.007f+.006f*pebble,.084f+.047f*calc,t);
    float erosion=ageScale*(.67f*scrape+.54f*moss);
    c=mix(c,rgb(238,213,178),sat(erosion));
    c=mix(c,rgb(63,75,38),moss*ageScale*.76f);
    c*=1-(.55f*pores+.14f*growth+.12f*blade)*ageScale;
    c*=1+.123f*(pebble-.5f)+.117f*(plume-.5f)+.039f*lines+.088f*grains+.064f*dust-.28f*etch;
    V glaze=mix(rgb(255,231,188),rgb(239,179,117),.41f*plume);
    float scuff=ss(.51f,.81f,.53f*calc+.44f*pebble+.27f*grains+.23f*dust);
    glaze=mix(glaze,rgb(131,81,50),scuff*ageScale*.72f);
    c=mix(glaze,c,outerFade);
    // A growth scar at the old mantle edge, polished through to iridescent shell.
    float seam=ridge((time-.016f)*3.712f,.016f)*ss(.25f,.84f,calc)*ageScale;
    c=mix(c,rgb(240,218,185),seam*.59f);
    float saline=ss(.655f,.889f,.54f*calc+.43f*pebble+.12f*grains+.117f*dust);
    c=mix(c,rgb(244,227,189),saline*.23f*ageScale);
    x.c=c;
    x.m.rough=clip((id==5?.232f:id==1?.29f:.391f)+.12f*(pebble-.35f)+.081f*ageScale+.152f*moss+.045f*pores,.19f,.69f);
    float z=.54f+.63f*ageScale;
    relief(x,z*(.023f*lines+.059f*grains+.084f*(growth-.07f)+.071f*pores+.035f*dust),
             z*(.048f*dust+.061f*(blade-.09f)+.023f*lines+.068f*seam));
    float edge=1-sat(abs(dot(x.n,x.view)));
    if(id==1&&x.s>71.6f&&t>4.34f&&t<4.68f&&v<1.0f&&v>-.03f){
        float slip=.181f*ss(71.88f,72.81f,x.s)+.273f*ss(73.37f,74.06f,x.s)+.215f*ss(74.29f,74.71f,x.s);
        float depth=.841f-v;
        float track=4.493f+.068f*depth+.007f*sinf(11.3f*depth);
        float wet=ss(.037f,.008f,abs(t-track))*ss(-.03f,.032f,depth)*ss(slip+.041f,slip-.026f,depth);
        float contact=ss(.089f,.038f,sqrtf(sq(t-track)+sq(.56f*(slip-depth))));
        x.c*=1-.068f*wet-.18f*contact;
        x.m.rough*=1-.27f*wet;
        x.m.wet=mix(x.m.wet,1.f,wet);
    }
    if(id==5||id==1){
        float tint=(id==5?.021f:.014f)*reflect*(.26f+edge*edge);
        x.m.e+=lustre(15*edge+plume*3.61f+1.04f*si)*tint;
    }
}
}
