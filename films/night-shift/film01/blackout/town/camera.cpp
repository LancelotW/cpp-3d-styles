#include "pad.h"
#include "finish.h"
namespace {
const V lightColour(1.f,.591f,.262f);
inline float ambient(const Surface&b,int x,int y,float z,V n,float F,float grain){
    int w=b.w,h=b.h;
    constexpr float dx[]={1.f,-.72f,.11f,.83f,-.92f,.41f,.08f,-.63f,.96f,-.53f};
    constexpr float dy[]={.045f,.64f,-.95f,.53f,-.26f,-.89f,.99f,-.75f,.33f,.80f};
    float R=min(125.f,.75f*F/z);
    float sign=grain>.5f?-1:1;
    float occ=0;
    for(int i=int(grain*2);i<10;i+=2){
        float r=(.022f+.014f*i*i)*R*(.71f+grain*.52f)+1.53f;
        int X=int(x+sign*(dx[i]*r)+.5f),Y=int(y+dy[i]*r+.5f);
        if((unsigned)X>=w||(unsigned)Y>=h)continue;
        float iz=b.inv[Y*w+X];
        if(iz<=0)continue;
        float dz=1/iz-z;
        float s=z/F;
        V v{(X-x)*s+(x-w*.5f)*dz/F,(y-Y)*s+(h*.5f-y)*dz/F,dz};
        float d=dot(v,v);
        float a=dot(n,v)/sqrtf(d+.00001f);
        occ+=sat(a-.075f)*sat(1-d*1.36f);
    }
    return max(.12f,1-.326f*occ);
}
inline float quart(float a){return sq(sq(a));}
inline float f8(float a){return sq(quart(a));}
inline V env(V p,V r){
    float up=ss(.037f,.219f,r.y+.112f*signedNoise(r.x*7.11f+p.z*.048f,r.z*8.141f));
    float border=gg((r.y-.182f)*7.81f)*ss(-.766f,.772f,r.x);
    V col=mix(V(.049,.068,.096),V(.216,.313,.444),up)+V(.531,.267,.113)*(border*up);
    return col*(.767f+.346f*noise(r.x*6.63f+r.z*2.36f+p.x*.23f,r.y*11.41f+p.y*.133f));
}
V peaks(V p,V n,V eye,float z,const M&m){
    float a=p.z+.411f*p.x;
    float basin=fb(.02147f*a,.0159f*p.y);
    float g=fb(a*.0481f+p.y*.007f+basin*.671f,p.y*.038f);
    float h=fb(a*.23f+p.y*.069f,p.y*.116f),q=noise(a*1.571f,p.y*1.27f);
    float shelf=n.y*.65f+(.21f*g+.331f*h+.12f*q)+ss(12,123,p.y)*.24f;
    float snow=ss(.691f,.992f,shelf+.437f*(basin-.5f));
    V rock=mix(V(.013,.018,.029),V(.06,.083,.116),.069f+.847f*g);
    float shadow=ss(-.66f,.381f,dot(n,V(.71f,.27f,-.663f))+.36f*(g-.5f));
    V snowcol=mix(V(.093,.136,.207),V(.246,.294,.351),shadow);
    V c=mix(rock,snowcol,snow)*(.621f+.49f*h+.22f*q);
    c+=V(.091,.043,.016)*(shadow*ss(42,179,p.y));
    float mist=(.22f+.27f*m.a+.211f*gg(p.y*.012f))*(.71f+.54f*g);
    float cloud=gg((p.y-39.f-21.f*basin)*.026f)*ss(.142f,.937f,basin+.143f*h);
    c=mix(c,V(.142,.183,.219),cloud*.371f);
    V air=V(.111,.154,.211)+V(.067,.036,.017)*ss(.114f,.017f,-eye.y);
    float cap=ss(47,172,p.y)*ss(-.17f,.81f,n.y);
    return mix(c,air,mist)*V(.052f,.096f,.147f)*(.653f+.52f*cap+.33f*g);
}
V ocean(V p,V eye,float z){
    float t=curT;
    float x=p.x*.54f+p.z*.842f,y=p.z*.54f-p.x*.842f;
    float r=noise(x*.063f,y*.037f);
    float crosswave=noise(x*.082f+t*.093f,y*.631f-t*.154f);
    float k=.399f*noise(x*.0391f+t*.014f,y*.1961f+t*.183f)+.213f*crosswave+.198f*noise(x*.241f+t*.083f,y*1.11f+t*.113f)+.19f*r;
    float lace=fb(.52f*x+.131f*t,1.413f*y+2.316f*k);
    float rise=ss(.213f,.89f,k*.531f+.349f*lace+.121f*r);
    float band=gg((eye.z-.514f)*4.719f);
    float sky=ss(.441f,.162f,eye.y+.073f*(k-.5f));
    V base=V(.018,.034,.06)+V(.033,.054,.083)*(rise*.662f+.17f*r);
    base+=V(.111,.093,.079)*((.22f+.78f*band)*rise*sky);
    base+=V(.063,.074,.083)*ss(.673f,.827f,.46f*k+.54f*lace+.072f*crosswave);
    // Ripples reflect the lasting apricot gap under the cloud.
    float sunset=.817f*gg((p.z+66.f+.219f*p.x)*.021f)+.241f*gg((p.z-34.f)*.022f);
    base+=V(.097,.041,.021)*(sunset*(.318f+.683f*rise)*ss(6,117,p.x-coast(p.z)));
    // The last streak of sky is still visible on moving water below town.
    base*=V(.142f,.226f,.329f);
    base+=V(.026f,.033f,.041f)*(rise*rise*sky);
    return base*(.581f+.419f*ss(8,83,p.x-coast(p.z)))*.813f;
}
float shadowAt(const World&w,int source,int owner,V p,V lamp){
    if(wide)return 1.f;
    float shade=1.f;
    for(int i=0;i<(int)w.cars.size();i++){
        if(i==source||i==owner)continue;
        auto&car=w.cars[i];
        V a=car.local(lamp),b=car.local(p),v=b-a;
        float t=sat(-(a.x*v.x+a.z*v.z)/(sq(v.x)+sq(v.z)+.0001f));
        V q=a+v*t;
        if(abs(q.x)>3.06f||abs(q.z)>3.96f)continue;
        float width=.067f+.211f*(1-t);
        float occ=0;
        for(float x:{-.79f,.79f}){
            if(abs(v.x)<.003f)continue;
            float k=sat((x-a.x)/v.x);q=a+v*k;
            float h=ss(.132f,.451f,q.y)*ss(2.1f,1.83f,q.y);
            float wheel=ss(.61f,.29f,abs(abs(q.z)-1.115f))*ss(.79f,.48f,q.y);
            occ=max(occ,ss(1.721f+width,1.729f-width,abs(q.z))*ss(.889f+width,.889f-width,abs(q.x))*max(h,wheel));
        }
        for(float z:{-1.68f,0.f,1.68f}) {
            if(abs(v.z)<.003f)continue;
            float k=sat((z-a.z)/v.z);q=a+v*k;
            float h=ss(.119f,.481f,q.y)*ss(2.11f,1.861f,q.y);
            occ=max(occ,ss(.887f+width,.823f-width,abs(q.x))*ss(1.806f+width,1.754f-width,abs(q.z))*h);
        }
        shade*=1-.966f*occ;
    }
    return shade;
}
V headlamps(const World&w,V p,V n,V eye,V al,float wet,int owner,float& ao){
    V c=0;
    for(int i:w.nearby(p.z)){
        if(i==owner)continue;
        const auto& car=w.cars[i];V q=car.local(p);
        if(abs(q.x)<2.057f&&abs(q.z)<3.f&&q.y<.56f){
            float tire=gg((abs(q.x)-.736f)*4.83f)*gg((abs(q.z)-1.115f)*2.833f);
            float base=1.f-sat(1.133f-.686f*quart(q.x)-.692f*quart(q.z*.552f));
            ao*=mix(.248f,1.f,base)*(1.f-.901f*tire);
        }
        if(car.power<=0||q.z<1.719f||q.z>35.f)continue;
        float z=q.z-1.718f, dx=abs(q.x)-.639f;
        float sx=.333f+.282f*z,sy=.139f+.103f*z;
        float dy=q.y-.878f-car.lift+(.103f+car.pitch)*q.z;
        float rad=sq(dx/sx)+sq(dy/sy);
        if(rad>24.f)continue;
        float pool=expf(-rad*.817f)+.127f*expf(-rad*.163f);
        float spill=car.power*pool*ss(34,18,z)/(1.f+.052f*z*z);
        V toLamp=car.lamp(q.x>0?1:-1)-p;
        V L=unit(toLamp);
        float spread=.047f+.951f*sat(dot(n,L));
        spill*=shadowAt(w,i,owner,p,p+toLamp);
        float shine=sq(f8(sat(dot(eye,n*(2.f*dot(n,L))-L))));
        c+=lightColour*(al*((wide?13.51f:owner>=0?1.69f:4.572f)*spread)+V(.008f+1.67f*wet*shine))*spill;
    }
    return c;
}
struct Material{
    V base;
    float spec=.03f,wet=0;
};
Material earth(V p,V&n,float z){
    float x=p.x-rzroad(p.z);
    float a=abs(x);
    float q=fb(p.x*.531f+11.81f,p.z*.571f+8.71f);
    float k=noise(p.x*3.131f,p.z*2.316f);
    float grain=ss(19,2,z)*(.631f*noise(38.1f*p.x,29.9f*p.z)+.369f*noise(95*p.x,91*p.z)-.5f);
    float mask=sat(.663f*q+.324f*k+.32f*grain);
    float shore=ss(6.8f,.46f,coast(p.z)-p.x);
    float pavement=ss(2.82f,3.59f,a+(.433f*k+.643f*q+.38f*grain-.723f));
    float lane=.136f*sinf(p.z*.217f)+.321f*sinf(.09f*p.z);
    float pair=min(abs(abs(x+.368f-lane)-.736f),abs(abs(x-1.363f+lane*.39f)-.717f));
    float tracks=gg(pair*4.59f);
    float slush=fb(p.x*5.4f,p.z*.514f)*.61f+.213f*k+.211f*mask+.202f*grain;
    float whiten=ss(.459f,.701f,slush-.291f*tracks+.094f*ss(1.892f,2.85f,a));
    V asphalt=mix(V(.044,.041,.039),V(.233,.237,.245),sat(mask-.11f));
    V dirt=mix(asphalt,V(.521,.534,.522),whiten*.89f);
    float snow=ss(.22f,.389f,mask+.196f*ss(5.134f,3.62f,a)+.051f*ss(.53f,.94f,n.y)-.259f*shore);
    float yard=1-ss(6,16,a);
    if(wide)snow=ss(.201f,.498f,mask+.124f*signedNoise(p.x*.1f,p.z*.074f)+.138f*yard-.321f*shore);
    else if(x>2.97f)snow*=1.f-gate(p.z)*.649f*yard;
    if(wide&&x<-3.7f){
        float trail=min(abs(x-backroad(p.z)),abs(x-highroad(p.z)));
        trail=min(trail,laneLink(x,p.z));
        float road=ss(1.87f,1.08f,trail+.331f*(k-.5f));
        snow*=1.f-road*(.473f+.26f*gg((trail-.726f)*3.5f));
    }
    float dark=0;
    if(!wide&&a>2.19f&&a<3.819f){
        float w=p.z*.714f+.641f,y=fract(w*2);
        float u=(a-2.816f-.103f*sin(p.z*1.24f)-.116f*(fract(w)>.5f?1:-1))/.069f;
        float v=(y-.5f)/.194f;
        dark=ss(1.31f,.62f,u*u+v*v)*(.46f+.52f*k);
    }
    V base=mix(dirt,mix(V(.124,.101,.076),V(.656,.737,.787),snow),pavement)*(.762f+.334f*q+.16f*k+.34f*grain);
    base*=1.f-.71f*dark;
    float wet=(1-pavement)*(.18f+.741f*ss(.71f,.39f,slush)+.216f*tracks);
    n=unit(n+V(.143f*(k-.5f)+.195f*grain,0,.237f*(mask-.5f)+.18f*grain));
    return {base*(wide?.791f:.919f),.029f+wet*(wide?.157f:.237f),wet};
}
V shade(World&w,V p,V n,V eye,float oc,float z,const M&m){
    if(m.k==CLIFF)return peaks(p,n,eye,z,m);
    if(m.k==OCEAN)return ocean(p,eye,z);
    V loc=m.car>=0?w.cars[m.car].local(p):p;
    float x=abs(n.x)>.677f?loc.z:loc.x,y=abs(n.y)>.672f?loc.z:loc.y;
    float u=.5f,k=.5f;
    if(m.k!=EARTH){u=noise(x*19.32f,y*17.07f);k=noise(x*79.78f,y*87.84f);}
    V al=m.c,add=0;
    float spec=.032f,wet=0,ao=oc;
    if(m.k==EARTH){
        auto q=earth(p,n,z);al=q.base;spec=q.spec;wet=q.wet;
        if(wide||abs(p.x)>4.f){
            float shadow=1;
            houses::platform(p.x,p.z,p.y,&shadow);
            ao*=shadow;
        }
    }else if(m.k==SNOW){
        al*=.812f+.302f*u+.131f*k;spec=.055f;
    }else if(m.k==COLDGLASS){
        if(m.a>0)return m.c*(.51f+.37f*noise(x*6.431f,y*1.07f)+.33f*u);
        al*=.371f+.652f*noise(x*5.46f,y*.379f);
        spec=.142f+.121f*ss(.189f,.79f,noise(3.42f*x+11,2.146f*y));
    }else if(m.k==ROOFING||m.k==CORRUGATED){
        float b=fb(p.x*.74f,p.z*.62f),r=noise(p.x*4.2f,p.z*6.17f);
        float melt=ss(.518f,.732f,b*.711f+.416f*r+.073f*k+.143f*(n.y-.681f)+.19f*(m.b-.48f));
        float rib=fract((abs(n.x)>.55f?p.z:p.x)/m.a);
        al=mix(al*(.671f+.371f*b+.141f*u+.219f*rib),V(.623,.683,.719),melt);
        spec=.041f+.074f*(1-melt);
    }else if(m.k==CLADDING||m.k==TIMBER||m.k==PEEL||m.k==BARK){
        float boards=max(.031f,m.a),t=fract(x/boards);
        float bark=noise(x*62.37f,y*2.11f),grain=fb(x*4.1f,y*1.08f),streak=noise(x*16.04f,y*.85f);
        float peel=ss(.709f,.89f,.421f*grain+.19f*bark+.274f*u+.212f*k);
        al=mix(al,V(.21,.158,.117),peel*.887f)*(.44f+.307f*bark+.43f*grain+.184f*streak+.101f*k);
        if(m.k==CLADDING)al*=.627f+.373f*ss(.02f,.14f,t);
        spec=.013f;
    }else if(m.k==STONE){
        float a=fb(x*2.17f,y*1.477f);
        al*=.514f+.71f*a+.364f*u+.156f*k;
        if(n.y>.41f)al=mix(al,V(.58,.662,.721),ss(1.01f,1.34f,.71f*n.y+.564f*a+.273f*u));
    }else if(m.k==LIGHT){
        float ripple=.553f+.447f*abs(cosf(x*278.f+1.423f*sinf(y*53.f)));
        float power=w.cars[m.car].power;
        if(power>.02f)return m.c*(ripple*(.937f+.237f*k));
        al*=.511f+.361f*ripple;spec=.41f*ripple;
    }else if(m.k==INDICATOR||m.k==BRAKE){
        add=m.c*(m.k==BRAKE?.411f:1.023f)*w.cars[m.car].power;
        spec=.192f;
    }else if(m.k==PANE||m.k==GLASS){
        spec=.233f+.101f*noise(x*2.08f,y*3.3f);
        al*=.436f;
    }else if(m.k==FLANK||m.k==ROOFSHELL||m.k==RIM||m.k==GALVANIZED||m.k==TIRE){
        bool tire=m.k==TIRE,matte=m.k==ROOFSHELL;
        float a=fb(x*5.39f+.37f,y*4.13f+.87f);
        float stream=noise(x*47.46f,y*4.113f);
        float salt=ss(.76f,1.021f,.54f*a+.37f*stream+.237f*u+.29f*k);
        float mud=ss(.347f,.711f,(1.036f-loc.y)+.431f*(a-.463f)+.26f*(k-.55f)+.231f*(u-.5f));
        float wear=ss(.684f,.881f,.31f*a+.217f*stream+.252f*u+.267f*k);
        if(tire){
            al=mix(al,V(.096,.086,.069),salt*.573f+wear*.54f);
            spec=.038f;
        }else{
            al*=.784f+.236f*a+.088f*stream+.082f*k;
            if(m.k!=GALVANIZED)al=mix(al,V(.184,.064,.018),wear*.92f);
            al=mix(al,V(.107,.079,.044),mud*(.69f+.277f*salt));
            al=mix(al,V(.489,.431,.344),salt*(.13f+.287f*mud));
            spec=m.k==GALVANIZED?.23f:matte?.062f:.11f;
            spec*=sat(1.131f-.525f*mud-.33f*salt);
        }
        n=unit(n+V((a-.5f)*.043f,(stream-.5f)*.018f,(u-.5f)*.019f));
    }else if(m.k==STEEL||m.k==METAL||m.k==REFLECTOR){
        spec=.311f;al*=.479f+.37f*u+.171f*k;
    }else if(m.k==FLESH||m.k==DRIVERCLOTH){
        al*=.347f+.227f*u;
        if(m.k==FLESH){
            float ignition=take==OUTAGE?ss(49,53,curT*24):1;
            add+=V(.103,.051,.018)*(.309f+.341f*ignition+.354f*w.cars[m.car].power)*(.49f+.51f*sat(.5f-.52f*n.y));
        }
        spec=.015f;
    }else{al*=.826f+.247f*u;spec=.011f;}
    float nv=sat(dot(n,eye));
    float key=sat(dot(n,V(.543,.562,-.62)));
    float fill=.399f+.56f*sat(.614f+.529f*n.y);
    V ambient=V(.099,.152,.237)*fill+V(.108,.089,.071)*key;
    if(m.car>=0){
        ambient+=V(.073,.058,.037)*ss(.353f,.92f,loc.y);
        ambient*=.41f+.592f*ss(.029f,.71f,loc.y);
        if(m.k==FLANK&&abs(loc.x)>.764f)ambient+=V(.054,.023,.005)*(.26f+.74f*ss(.61f,1.187f,loc.y));
    }
    if(m.k!=WIRE&&m.k!=BARK&&m.k!=CHASSIS)add+=headlamps(w,p,n,eye,al,wet,m.car,ao);
    V reflection=(spec<.041f&&nv>.31f)?V(.086,.119,.166):env(p,n*(nv*2.f)-eye);
    spec+=(1.f-spec)*(.104f+wet*.238f)*quart(1.f-nv);
    // The sky supplies a cool edge on the unlit houses. The passing car
    // beams, their shadows and the dim tachometer stay on their own circuit.
    V keyLight=wide?V(.143f,.196f,.268f):V(.107f,.151f,.203f);
    if(m.car>=0){
        bool lead=m.car==0;
        float rim=sq(1.f-nv);
        float gloss=ss(.222f,.853f,dot(n,V(-.39f,.68f,.532f)));
        keyLight=V(.211f,.273f,.379f)*(.714f+.741f*gloss+.334f*rim);
        float dash=take==OUTAGE?ss(49,55,curT*24):1.f;
        if(lead){
            keyLight+=V(.186f,.137f,.074f)*(.51f+.49f*ss(.431f,1.233f,loc.y));
            // A sliver of reflected dusk catches the curved front mudguard and
            // door rails. Old paint is visible even before the driver turns the key.
            float rail=ss(.278f,.887f,n.y)*ss(.71f,.977f,loc.y);
            if(m.k==FLANK||m.k==GALVANIZED)keyLight+=V(.164f,.159f,.122f)*rail;
            float along=ss(.6f,1.66f,loc.z);
            add+=V(.043f,.021f,.006f)*al*(along*w.cars[m.car].power);
            if(m.k==FLESH)add+=V(.096f,.039f,.006f)*(dash*ss(1.41f,1.58f,loc.y));
        }
    }else{
        float cap=ss(.49f,.927f,n.y);
        if(m.k==ROOFING||m.k==SNOW||m.k==CORRUGATED)keyLight*=.73f;
        keyLight*=.911f+.197f*cap;
    }
    V c=(al*ambient+reflection*spec)*ao*keyLight+add*(.108f+.892f*ao);
    float mist=wide?ss(74,580,z)*.163f:ss(7,121,z)*.436f;
    return mix(c,V(.013,.023,.041),mist);
}
V glasses(V c,const Vehicle&car,const M&m,V p,V n,V eye){
    V q=car.local(p);q.y-=car.lift-car.pitch*q.z+car.roll*q.x;
    bool wind=m.k==WINDSCREEN;
    float x=wind?q.x:q.z,y=q.y;
    float edge=min(y-1.301f,1.822f-y);
    if(wind)edge=min(edge,min(.754f-abs(x),abs(x)-.019f));
    else edge=min(edge,min(.396f-x,x+.547f));
    float l=fb(x*13.01f,y*18.4f),f=fb(x*68.19f,y*72.03f),u=noise(x*252.31f,y*231.06f);
    float rime=ss(.138f,.009f,edge+.237f*(l-.514f)+.102f*(f-.437f)+.042f*(u-.473f));
    float arc=hypotf(abs(x)-.619f,y-1.309f);
    float wipe=wind?ss(.019f,.112f,arc-.571f):.237f;
    float mist=sat(rime*.79f+.44f*wipe+.222f*l+.085f*f);
    if(wind){
        float radius=hypotf(abs(x)-.621f,y-1.322f);
        float theta=atan2f(y-1.322f,.621f-abs(x));
        float maxAngle=take==OUTAGE?ss(54.5f,69.2f,curT*24)*1.039f:1.039f;
        float blade=asinf(sat(.159f/max(.16f,radius)));
        float sweep=ss(.167f,.186f,radius)*ss(.504f,.489f,radius)*ss(blade-.035f,blade+.005f,theta)*ss(blade+maxAngle+.012f,blade+maxAngle-.019f,theta);
        float rub=noise(radius*527.f,theta*3.837f);
        mist=mix(mist,mist*.283f+.053f*rub,sweep);
        mist+=ss(.03f,.007f,abs(theta-blade-maxAngle))*.087f*ss(.54f,.472f,radius);
    }
    float nv=abs(dot(n,eye));V refl=env(p,n*(2*dot(n,eye))-eye);
    V r=V(.116,.183,.244)*(.24f+.29f*l+.464f*f+.171f*u);
    float sheen=.081f+.067f*quart(1.f-nv);
    V shades=V(.162f,.227f,.304f);
    V glass=mix(c*V(.596,.644,.713)+refl*sheen*shades,r*shades,mist*.811f);
    if(car.id==0&&wind){
        float electrical=take==OUTAGE?ss(49,55,curT*24):1.f;
        float dash=gg((abs(x)-.38f)*4.4f)*gg((y-1.36f)*14.21f);
        glass+=V(.048f,.017f,.003f)*(dash*electrical*(.33f+.68f*l));
    }
    return glass;
}
void lights(RGB&im,const World&w,const Lens&l,const Surface&buf,int factor){
    for(auto&car:w.cars){
        if(car.power<=.01f)continue;
        for(int side:{-1,1}){
            V o=car.lamp(side),v=l.proj(o);
            if(v.z<=0||v.x<-.08f*W||v.x>W*1.08f||v.y<0||v.y>=H)continue;
            float facing=dot(car.front,unit(l.p-o));
            if(facing<(wide?-.68f:-.14f))continue;
            float seen=0;
            for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++){
                int x=int(v.x*factor)+a,y=int(v.y*factor)+b;
                if((unsigned)x>=buf.w||(unsigned)y>=buf.h)continue;
                float inv=buf.inv[y*buf.w+x];
                if(inv*(v.z-(wide?1.94f:.184f))<1)seen+=1.f/9.f;
            }
            if(seen<.1f)continue;
            float power=car.power*seen*(wide?.68f+.34f*ss(-.36f,.63f,facing):.19f+.81f*ss(-.13f,.763f,facing));
            float radius=wide?max(.00101f*W,.211f*l.F/v.z):.092f*l.F/v.z;
            float reach=radius*(wide?8.9f:6.13f);
            for(int y=max(0,int(v.y-reach));y<min(H,int(v.y+reach)+1);y++)for(int x=max(0,int(v.x-reach));x<min(W,int(v.x+reach)+1);x++){
                float a=(x+.5f-v.x)/radius,b=(y+.5f-v.y)/radius,r2=a*a+b*b;
                float glow=expf(-r2*.067f)*.086f+expf(-r2*.379f)*.614f;
                float flare=gg(b*5.2f)*gg(a*.36f)*.273f;
                if(wide)glow+=expf(-r2*1.357f)*10.241f+expf(-r2*.101f)*.193f;
                // Let the faint tail die out before the bounds of the splat.
                float taper=ss(wide?78.8f:37.41f,wide?42.f:23.81f,r2);
                im[y*W+x]+=lightColour*((glow+flare)*power*taper);
            }
        }
    }
}
void exhaust(RGB&im,const World&w,const Lens&l,const Plane&depth){
    if(wide)return;
    float start=take==OUTAGE?50/24.f:-.67f;
    if(curT<start)return;
    for(auto&car:w.cars){
        float t=curT-start-(car.id==1?1.16f:car.id==2?2.42f:0.f);
        for(int i=0;i<19;i++){
            float age=(floorf(t*11.f)-i)/11.f;
            if(age<0)continue;
            float a=t-age;
            V p=vehicle(curT-a,car.id).world({-.603f,.333f,-1.831f});
            V q=p+V(-a*.461f,a*.433f+.069f*sinf(a*4.3f+age*11),-a*(1.58f-.366f*a));
            V v=l.proj(q);if(v.z<1.3f)continue;
            float r=(.143f+.475f*a)*l.F/v.z;
            for(int y=max(0,int(v.y-r*1.57f));y<min(H,int(v.y+r*1.57f)+1);y++)for(int x=max(0,int(v.x-r*1.98f));x<min(W,int(v.x+r*1.98f)+1);x++){
                int k=y*W+x;if(depth[k]<v.z-.331f)continue;
                float A=(x+.5f-v.x)/r,B=(y+.5f-v.y)/r;
                float n=noise(A*2.19f+age*4.13f,B*2.07f+a*.72f);
                float alpha=(.12f+.081f*n)*gg(A*.89f)*gg(B*1.41f)*ss(1.53f,.37f,a)*ss(.012f,.134f,a);
                im[k]=mix(im[k],V(.072,.103,.159),alpha);
            }
        }
    }
}
void outside(RGB&im,const Plane&depth,const RGB&motion){
    RGB temp=im;
    for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++){
        V v=motion[k];
        float mag=len(v);
        if(mag<.34f)continue;
        int steps=clamp(2+int(mag*.716f),3,11);
        V sum=0;float count=0;
        for(int j=0;j<steps;j++){
            float t=float(j)/(steps-1)-.5f;
            float a=x+v.x*t,b=y+v.y*t;
            int xx=clamp(int(a+.5f),0,W-1),yy=clamp(int(b+.5f),0,H-1);
            int h=yy*W+xx;
            if(depth[h]<depth[k]*.856f&&len(motion[h]-v)>1.61f)continue;
            sum+=bilerp(temp,W,H,a,b);count+=1;
        }
        if(count>0)im[k]=sum/count;
    }
}
#include "garage.inc"

}
void expose(World&w,const Lens&l,const Lens&next,Bytes&out){
    Lens hi=l;int factor=2;
    hi.w*=factor;hi.h*=factor;hi.F*=factor;hi.cx*=factor;hi.cy*=factor;
    Surface buf(hi.w,hi.h);buf.raster(w.set,hi);
    Surface wins(W,H);if(!wide)wins.raster(w.glass,l);
    RGB im(W*H),motion(W*H);Plane depth(W*H);
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){
        int k=y*W+x,b=y*factor*hi.w+x*factor;
        int ids[4]={buf.id[b],buf.id[b+1],buf.id[b+hi.w],buf.id[b+hi.w+1]};
        int offs[4]={0,1,hi.w,hi.w+1};
        int samples=ids[0]==ids[1]&&ids[0]==ids[2]&&ids[0]==ids[3]?1:4;
        if(samples>1&&ids[0]>=0&&ids[1]>=0&&ids[2]>=0&&ids[3]>=0){
            auto k0=w.set.ts[ids[0]].m.k;
            if((k0==EARTH||k0==OCEAN||k0==CLIFF)&&w.set.ts[ids[1]].m.k==k0&&w.set.ts[ids[2]].m.k==k0&&w.set.ts[ids[3]].m.k==k0)samples=1;
        }
        float grain=hsh(x,y,919),minz=10000;
        V total=0;int owner=-1;Kind nearest=FLAT;
        V centre=l.ray(x+.5f,y+.5f);
        for(int j=0;j<samples;j++){
            int id=ids[j];
            V ray=centre;if(samples>1)ray+=(l.r*float((j&1)*2-1)-l.u*float((j>>1)*2-1))*(.25f/l.F);
            if(id<0){total+=sky(unit(ray));continue;}
            auto&t=w.set.ts[id];
            float iz=samples>1?buf.inv[b+offs[j]]:.5f*(buf.inv[b]+buf.inv[b+hi.w+1]);
            float z=1.f/iz;
            V p=l.p+ray*z,eye=unit(-ray),n=normAt(t,p);
            if(dot(n,eye)<0)n=-n;
            if(z<minz){owner=t.m.car;minz=z;nearest=t.m.k;}
            float ao=.969f;
            if(z<48||wide&&z<323&&t.m.k!=OCEAN){
                V normal(dot(n,l.r),dot(n,l.u),dot(n,l.f));
                ao=ambient(buf,x*2+(j&1),y*2+(j>>1),z,normal,hi.F,grain);
            }
            total+=shade(w,p,n,eye,ao,z,t.m);
        }
        V c=total/float(samples);
        if(!wide&&wins.id[k]>=0&&wins.inv[k]*minz>1.001f){
            auto&t=w.glass.ts[wins.id[k]];
            minz=1.f/wins.inv[k];owner=t.m.car;
            c=glasses(c,w.cars[owner],t.m,l.p+centre*minz,t.np,unit(-centre));
        }
        depth[k]=minz;im[k]=c;
        V p=l.p+centre*minz;
        if(owner>=0){
            auto&a=w.cars[owner];auto&b=w.next[owner];
            V q=a.local(p);
            if(!wide&&(nearest==TIRE||nearest==RIM||nearest==GALVANIZED||nearest==METAL||nearest==CHASSIS)&&abs(q.z)<1.59f&&q.y<.779f){
                float side=q.x>0?1.f:-1.f,sign=q.z>0?1.f:-1.f;
                int wheel=(side>0)+(sign>0?2:0);
                V centre{side*.73f,.381f+a.tyre[wheel],sign*1.115f};
                V u=q-centre;
                if(abs(u.x)<.204f&&sq(u.y)+sq(u.z)<.389f*.389f){
                    V axis=rot(X,Y,sign>0?a.steer:0);
                    q=centre+rot(u,axis,b.spin-a.spin)+Y*(b.tyre[wheel]-a.tyre[wheel]);
                }
            }
            p=b.world(q);
        }
        V v=next.proj(p)-V(x+.5f,y+.5f,0);v.z=0;
        motion[k]=v*.398f;
    }
    exhaust(im,w,l,depth);lights(im,w,l,buf,factor);
    if(take!=OUTAGE||curT>3.91f)outside(im,depth,motion);
    if(take==OUTAGE)garage(im);
    Blur local(im,W,H,1,1),broad(im,W,H,3,3),far(im,W,H,4,4);
    for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++){
        float u=(x+.5f)/W-.5f,v=(y+.5f)/W-.25f;
        float vignette=1.f-(u*u+v*v)*.893f;
        V c=im[k];
        float focus=.113f;
        if(!wide)focus+=ss(10.81f,32.563f,depth[k])*(take==OUTAGE?.563f:.331f);
        c=mix(c,local.at(x,y),focus);
        c+=broad.at(x,y)*.069f+far.at(x,y)*.041f;
        c=curve(c*(vignette*.881f));
        out[3*k]=to8(c.x);out[3*k+1]=to8(c.y);out[3*k+2]=to8(c.z);
    }
}
