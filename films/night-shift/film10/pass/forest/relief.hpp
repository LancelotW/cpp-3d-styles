#pragma once
namespace forest {
// A cold break in the storm above three forested ridgelines. Horizontal
// layers have finite distance, so even a moving telephoto gets parallax.
inline float crest(float x,float z,int i){
    const int k=3147+i*67;
    float body=fb(3.8f*x,3.8f*z,k)-.5f;
    float rough=fb(31*x,31*z,73+i)-.5f;
    return .081f+.047f*i+.21f*body+.035f*rough+
           .0048f*(n2(x*401,z*401,k)-.5f)+.0018f*(n2(x*1773,z*1773,k+9)-.5f);
}
// The mountain profile is a function of longitude. Tabulating only the
// heightfield leaves all atmosphere and every camera's parallax ray-traced.
inline float skyline(float longitude,int level){
    constexpr int n=65536;
    struct Ridges{
        std::array<float,n*3> height;
        Ridges(){
            for(int j=0;j<n;j++){
                float angle=(j*(TAU/n))-PI,x=sinf(angle),z=cosf(angle);
                for(int i=0;i<3;i++)height[j*3+i]=crest(x,z,i);
            }
        }
    };
    static const Ridges ridges;
    float u=(longitude+PI)*(n/TAU);
    int a=int(u),b=a+1;
    return mix(ridges.height[(a&(n-1))*3+level],ridges.height[(b&(n-1))*3+level],u-a);
}
inline float waterway(float z){return 670.f+338.f*sinf(.00231f*z+.4f)+127.f*sinf(.0047f*z-.8f);}
inline float ward(float x,float z){
    float land=n2(.00204f*x,.00215f*z,338)*.56f+n2(.00094f*x,.00097f*z,118)*.44f;
    float approach=haze((x-waterway(z))*.0019f);
    return smooth(.31f,.68f,land+.12f*approach);
}
inline V sky(const Scene&s,V ray){
    V eye=s.cam.p;
    float inv=1.f/sqrtf(std::max(.0001f,ray.x*ray.x+ray.z*ray.z));
    float x=ray.x*inv,z=ray.z*inv,b=ray.y*inv;
    // The steel-span master looks straight onto the inhabited basin.
    // Where the ground is opaque, skip the clouds and ridges behind it.
    if(b<-.04f&&basin::elevated(s)){
        float reach=(eye.y-basin::level)/-b;
        float a=basin::siteX(eye.x+x*reach),d=basin::siteZ(eye.z+z*reach);
        if(basin::district(a,d)>.999999f)return basin::floorColor(a,d,V());
    }
    float roll=n2(x*4.27f+b*.56f,z*5.35f+b*8.66f,319);
    float vapour=fb(x*3.6f+z*3.2f+b*3.77f+roll*.45f+.00093f*s.time,z*2.48f-x*5.39f+b*11.78f+roll*.5f,469);
    float thin=n2(x*18.3f+b*6.4f+vapour*.47f,z*18.47f+b*43.32f+roll*.352f,992);
    float glow=smooth(-.23f,.79f,x*.6f-z*.76f);
    float cascade=.6f*vapour+.22f*roll+.18f*thin;
    float moon=smooth(.30f,.85f,cascade+.22f*glow)*haze((b-.12f)*3.5f);
    V c=mix(V(.0053f,.0126f,.0225f),V(.039f,.088f,.129f),moon)*(.77f+.52f*cascade);
    c+=V(.024f,.035f,.042f)*pulse((b-.14f)*9.f)*(.22f+.78f*roll);
    // Two distinct wind fields tear holes in the higher cloud deck. The
    // silver backlight shows through moving rags of mist over each ridge.
    float loose=fb(11.4f*x-5.7f*z+vapour*1.5f+s.time*.00131f,
                   10.7f*z+6.4f*x+b*38.2f+roll*1.67f,2113);
    float ripple=n2(74.11f*x-31.f*z+loose*1.47f,b*241.f+z*58.14f+loose*1.35f,1241);
    float stratus=.56f*loose+.24f*vapour+.2f*ripple;
    c*=.75f+.49f*stratus;
    c+=V(.021f,.033f,.043f)*(smooth(.61f,.842f,stratus)*moon);
    c*=1-.189f*smooth(.45f,.23f,.63f*loose+.37f*ripple);
    if(b>.345f)return c;
    float fog=.32f+.68f*smooth(.15f,.79f,.64f*vapour+.36f*thin);
    for(int i=b>-.15f?2:-1;i>=0;i--){
        float distance=i==2?9850.f:i==1?5420.f:3350.f;
        V dir=V(x,0,z)*distance+eye;
        float ilen=1.f/sqrtf(dir.x*dir.x+dir.z*dir.z);
        float ax=dir.x*ilen,az=dir.z*ilen;
        float longitude=atan2f(ax,az);
        float h=skyline(longitude,i)-(b*distance+eye.y)*ilen;
        if(h>-.0061f&&h<.0071f){
            // Individual foreground leaders against the distant light.
            float n=longitude*(683.1f+271.f*i);
            int id=int(floorf(n));
            float crown=1.f-fabsf(fract(n)-.5f)*2.f;
            h+=.0028f*(.071f+.929f*hash(id,i,72))*crown;
        }
        if(h<0)continue;
        float shelf=n2(ax*29.f-az*4.7f+b*7.13f,az*33.78f+ax*4.6f+b*11.4f,i*173+19);
        float needle=n2(ax*798+b*101,az*798+b*361,i*17+32);
        float mist=smooth(.013f,.163f,h)*(.24f+.44f*fog);
        V limestone=mix(V(.0027f,.0065f,.0108f),V(.011f,.030f,.047f),.45f*i);
        float ravine=fb(ax*12.7f+az*9.6f+h*2.81f,az*18.79f-ax*17.4f-b*8.39f,815+i);
        float fall=smooth(.24f,.82f,.39f*shelf+.61f*ravine);
        V lit=limestone*(.55f+.28f*shelf+.19f*needle+.21f*mist+.44f*fall);
        float height=.069f+i*.053f+.014f*(roll-.47f);
        float drift=fb(ax*15.61f-az*7.21f+s.time*.00073f+h*.913f,
                      az*15.81f+ax*8.32f+b*67.42f+loose*1.27f,779+i);
        float rag=smooth(.42f,.805f,.61f*drift+.32f*loose+.07f*ripple);
        float lowCloud=pulse((b-height)*26.4f)*rag;
        lit+=V(.0094f,.0184f,.0243f)*lowCloud*(.69f+.21f*i);
        float air=.118f*i+mist*.26f+fog*.072f;
        c=mix(lit,mix(c,V(.026f,.051f,.073f),.42f),air);
    }
    if(b>-.093f&&b<.204f){
        float townHalo=0;
        auto hamlet=[&](V p,float w,float h){
            V d=norm(p-eye);
            float angle=sq((d.x-ray.x)*w)+sq((d.z-ray.z)*w)+sq((d.y-ray.y)*h);
            return 1.f/sq(1.f+angle);
        };
        if(x<-.41f){
            townHalo+=hamlet(V(-1531,158,-1046),9.4f,37.f);
            townHalo+=hamlet(V(-1477,128,-596),8.78f,34.f);
        }
        if(z<-.61f){
            townHalo+=hamlet(V(712,118,-1781),14.f,42.f);
            townHalo+=hamlet(V(114,117,-1898),13.f,33.f);
        }
        c+=V(.0109f,.0053f,.0014f)*(townHalo*(.51f+.81f*stratus));
    }
    if(b<.078f){
        // Valley floor under the pass. A wet river interrupts both the
        // street grid and the reflections of low cloud over each ward.
        float d=std::min(5100.f,(eye.y+206.f)/std::max(.011f,-b));
        float X=eye.x+x*d,Z=eye.z+z*d;
        float wardLight=ward(X,Z);
        float e=n2(X*.013f,Z*.012f,781);
        float g=n2(X*.071f,Z*.071f,935);
        float fogbase=haze((b+.042f)*9.2f)*smooth(.078f,.022f,b);
        float depth=smooth(.049f,-.15f,b);
        V floor=V(.0016f,.0041f,.0075f)*(.62f+.6f*e+.32f*g);
        floor+=V(.008f,.0074f,.0043f)*(wardLight*wardLight*(.21f+.7f*e+.34f*g));
        float margin=fabsf(X-waterway(Z));
        float river=smooth(76,49,margin);
        floor=mix(floor,V(.007f,.019f,.028f)*(.57f+.8f*g),river*.54f);
        c=mix(c,floor,depth);
        c+=V(.0083f,.0107f,.012f)*(fogbase*(.18f+.59f*fog)*(.3f+.77f*wardLight));
        c+=V(.012f,.0056f,.002f)*(fogbase*pulse((b+.052f)*18.f)*wardLight*wardLight);
        if(basin::elevated(s)){
            float reach=(eye.y-basin::level)/std::max(.011f,-b);
            c=basin::floorColor(basin::siteX(eye.x+x*reach),basin::siteZ(eye.z+z*reach),c);
        }
    }
    return c;
}
// Used as the broad, rough component of metal reflections. The sharp car,
// streetlight and road images are handled in the renderer.
inline V reflection(float station,float x,float height,V ray){
    float dx=std::max(.042f,fabsf(ray.x));
    float wall=(4.48f-(ray.x>=0?x:-x))/dx;
    float y=height+wall*ray.y;
    float u=station+ray.z*wall;
    float canopy=n2(u*.071f,y*.046f,882);
    float slit=n2(u*.372f,y*.117f,661);
    float open=smooth(.25f,.91f,canopy*.58f+slit*.21f+
            .41f*ray.y+(ray.x>.14f?.18f:0));
    V c=mix(V(.0031f,.0079f,.0097f),V(.040f,.093f,.152f),open);
    float rail=smooth(.41f,.51f,y)*smooth(.84f,.74f,y);
    c=mix(c,V(.054f,.092f,.127f)*(.49f+.52f*slit),rail*.86f);
    return c;
}
struct Town {
    struct Point {V p,t;float size;};
    struct Home {uint32_t point;V along;};
    std::vector<Point> lights;
    std::vector<Home> homes;
    // A handful of the pinpricks on the high roads resolve into a real
    // house under a long lens. A lit room, other dim bays, an awning,
    // dark gables and the weight of the terrace below occupy separate depths.
    void face(Scene&s,const Home&home)const{
        const Point&lamp=lights[home.point];
        V p=lamp.p;
        if(!s.visible(p,14.f))return;
        V axis=norm(V(home.along.x,0,home.along.z));
        V front=cross(axis,UP);
        if(dot(front,p)>0)front=-front;
        V view=norm(s.cam.p-p);
        float facing=dot(view,front);
        if(facing<.35f)return;
        Random q(hash32(home.point*0x97f11b7u));
        V bed=sky(s,-view),lampTint=lamp.t/std::max(.01f,std::max({lamp.t.x,lamp.t.y,lamp.t.z}));
        float width=q(4.07f,7.46f),depth=q(5.38f,10.91f);
        bool upstairs=q()<.47f;
        float h=upstairs?q(5.24f,6.42f):q(3.21f,4.06f);
        float litFloor=upstairs&&q()<.59f?1:0;
        V F=p-front*1.31f+axis*(width*.29f)-UP*(1.51f+2.73f*litFloor);
        V R=axis*width,E=F+UP*h,B=front*depth;
        V moon=V(.0027f,.0056f,.0091f)*q(.56f,1.16f);
        V shadow=bed*q(.864f,.983f)+moon*.061f;
        V wall=shadow+lampTint*q(.00036f,.0028f);
        V roof=bed*.881f+moon*q(.29f,.96f);
        V lip=E+front*.73f;
        V peak=E-B*.43f+UP*q(1.37f,2.91f);
        V span=R+axis*.73f;
        s.quad(F-R,F+R,E+R,E-R,basin::lit(wall));
        s.quad(lip-span,lip+span,peak+span,peak-span,basin::lit(roof));
        s.quad(lip-span,lip+span,lip+span-UP*.38f,lip-span-UP*.38f,basin::lit(shadow*.86f));
        int side=dot(view,axis)>0?1:-1;
        V A=F+R*side,T=E+R*side;
        s.quad(A,A-B,T-B,T,basin::lit(shadow));
        s.tri(T,T-B,peak+R*side,basin::lit(wall*.85f));
        float shelf=q(1.1f,2.4f);
        V found=F+front*shelf,D=UP*q(.91f,2.6f);
        s.quad(F-span,F+span,found+span,found-span,basin::lit(wall*.93f));
        s.quad(found-span,found+span,found+span-D,found-span-D,basin::lit(mix(shadow,bed,.57f)));
        for(int floor=0;floor<(upstairs?2:1);floor++)for(int bay=0;bay<3;bay++){
            if(q()<.54f&&bay!=0)continue;
            V at=F+front*.089f+R*((bay-1)*.535f)+UP*(1.54f+2.71f*floor);
            V panel=axis*q(.61f,1.06f),v=UP*q(.43f,.69f);
            V glass=shadow*.83f;
            if((floor==litFloor&&bay==0)||q()<.36f)glass+=lampTint*q(.014f,.11f);
            s.quad(at-panel-v,at+panel-v,at+panel+v,at-panel+v,basin::lit(glass));
        }
        if(q()<.33f){
            int edge=q()<.5f?-1:1;
            V foot=F+axis*(edge*(width+q(.97f,5.2f)))-UP*q(.31f,2.4f);
            V tip=foot+UP*q(5.1f,12.9f)+axis*q(-.71f,.41f);
            V spread=axis*q(1.4f,3.82f);
            s.sprig(foot-spread,foot+spread,tip+spread,tip-spread,basin::lit(bed*q(.77f,.96f)),2+q.index(3));
        }
        if(q()<.42f){
            V pool=p+front*.93f;
            s.glow(pool,lampTint*q(.0037f,.012f),q(6.9f,13.8f));
        }
    }

    static V lampTint(float k){
        if(k<.31f)return {1,.382f,.094f};
        if(k<.64f)return {1,.613f,.264f};
        if(k<.76f)return {1,.827f,.601f};
        if(k<.85f)return {.39f,.81f,.926f};
        if(k<.95f)return {.73f,.96f,.77f};
        return {1.f,.113f,.027f};
    }
    static float ground(float x,float z){
        return -215.f+26*n2(.0021f*x,.0021f*z,839)+17*n2(.008f*x,.008f*z,325)+
            42*smooth(475,1740,fabsf(x-waterway(z)))*n2(.0016f*x,.0016f*z,558);
    }
    void hamlet(V org,V axis,float length,int count,int seed,float relief){
        Random q(seed);
        V forward=norm(axis),normal=norm(cross(forward,UP));
        for(int j=0;j<count;j++){
            float t=(j+q(.12f,.84f))/count;
            float u=length*(t-.5f);
            V lane=org+forward*u+normal*(11.f*sinf(u*.0351f)+9.f*cosf(u*.049f));
            lane+=UP*(relief*(.66f*sinf(.026f*u+seed)+.39f*sinf(.067f*u+1.28f)));
            bool isolated=q()<.21f;
            if(!isolated){
                V roadlight=lampTint(q(.021f,.61f))*q(1.68f,6.3f);
                lights.push_back({lane+UP*3.6f,roadlight,q(.21f,.44f)});
            }
            if(q()<.35f)continue;
            int dwellingCount=1+q.index(3);
            for(int j=0;j<dwellingCount;j++){
                float d=q(-32,32);
                V p=lane+normal*d+forward*q(-9.5f,9.5f)+UP*(q(-5.2f,4.2f)+.46f*d);
                V c=lampTint(q());float level=q(1.13f,6.12f);
                homes.push_back({uint32_t(lights.size()),forward});
                lights.push_back({p,c*level,q(.17f,.52f)});
                if(q()<.28f)lights.push_back({p+forward*q(3.4f,6.7f),c*(level*q(.21f,.81f)),q(.19f,.46f)});
                if(q()<.026f)lights.push_back({p+UP*5.21f,V(.34f,.72f,.99f)*q(7.4f,16.f),q(.58f,1.1f)});
            }
        }
    }
    Town(){
        lights.reserve(55000);
        // Distant tea-farming settlements on the opposing foothill, seen
        // intermittently between the trunks at either end of the pass.
        hamlet(V(-1531,176,-1046),V(.072f,.051f,1),267,27,17,13.f);
        hamlet(V(-1491,123,-776),V(.23f,-.09f,1),209,16,36,9.f);
        hamlet(V(-1476,105,-503),V(.18f,-.076f,1),166,14,79,11.f);
        hamlet(V(-1526,119,-1393),V(-.29f,.11f,1),152,12,91,8.f);
        hamlet(V(-1443,149,-984),V(.09f,.055f,1),321,23,119,14.f);
        hamlet(V(737,133,-1762),V(1,.31f,.22f),161,12,389,8.1f);
        hamlet(V(621,87,-1810),V(1,.21f,.31f),162,11,417,12.8f);
        hamlet(V(156,114,-1890),V(1,-.21f,.12f),142,9,91,9.4f);
        hamlet(V(59,148,-1903),V(1,-.135f,.09f),105,7,522,8.f);
        // Villages occupy separate plots. Each small group is laid out on
        // the same lot lines, with rows of apartments along the main river.
        Random r(44817);
        for(int j=-64;j<=56;j++)for(int i=-63;i<=63;i++){
            float x=i*68.f+53*sinf(j*.281f)+r(-6,6);
            float z=j*68.f+31*sinf(i*.218f)+r(-5,5);
            float density=ward(x,z);
            if(r()>.05f+.59f*density*density||fabsf(x-waterway(z))<71)continue;
            float y=ground(x,z);
            float a=n2(x*.0024f,z*.0024f,561)*1.2f-.73f;
            V across=radial(a),along=radial(a+PI*.5f);
            int count=1+r.index(4)+int(density*2.1f);
            for(int b=0;b<count;b++){
                V org=V(x,y,z)+across*r(-27,27)+along*r(-29,29)+UP*r(2,11);
                V tint=lampTint(r());
                int rooms=r()<.77f?1:r.index(4)+2;
                int nf=r()<.058f?2+r.index(5):1;
                float power=r(1.7f,8.4f)*r(.6f,1.28f);
                for(int floor=0;floor<nf;floor++)for(int k=0;k<rooms;k++){
                    if((floor||k)&&r()<.32f)continue;
                    V pos=org+UP*(floor*3.14f)+across*(4.11f*k);
                    lights.push_back({pos,tint*(power*r(.43f,1.17f)),r(.32f,.78f)});
                }
                if(r()<.045f)lights.push_back({org+along*11.f, lampTint(r())*r(8,31),r(.59f,1.03f)});
            }
        }
        // Two riverbank roads, long switchbacks and the cross-valley links.
        for(int i=0;i<18;i++){
            float o=r(-3300,3150),space=r(19.f,35.f);
            float base=r(.25f,1.3f);
            V tint=lampTint(r(.0f,.65f));
            for(int k=-182;k<=182;k++){
                float t=k*space;
                float x=0,z=0;
                if(i<2){z=t;x=waterway(z)+(i?123.f:-88.f)+11.f*sinf(z*.013f);}
                else if(i<8){x=o+239.f*sinf(.00172f*t+i*1.3f)+73.f*cosf(.0065f*t);z=t;}
                else{x=t;z=o+176.f*sinf(.00195f*t+i*3.7f)+51.f*sin(.0064f*t);}
                if(r()<(i<2?.086f:.21f))continue;
                float y=ground(x,z)+6.5f;
                lights.push_back({{x,y,z},tint*(base*r(5.f,15.f)),r(.5f,.86f)});
                if(r()<.088f)lights.push_back({V(x+3,y-5,z+5),V(1,.044f,.008f)*r(4,14),.47f});
            }
        }
        // Settlements clinging to the far, higher foothill. The little road
        // leading to a hamlet and the houses on it share elevation changes.
        for(int j=0;j<129;j++){
            float a=r(-PI,PI),ax=sinf(a),az=-cosf(a);
            float distance=r(1590.f,2980.f);
            float slope=crest(ax,az,0)-r(.018f,.119f);
            float y=distance*std::max(-.069f,slope);
            V center=V(ax*distance,y,az*distance);
            float width=r(66,306);
            V axis=V(-az,r(-.19f,.19f),ax);
            float wave=r(3,19),phase=r(0,TAU);
            int count=9+r.index(48);
            for(int k=0;k<count;k++){
                float t=r(-.5f,.5f)*width;
                V pos=center+axis*t+UP*(sinf(t*.019f+phase)*wave+r(-12,16))+V(ax,0,az)*r(-41,41);
                if(pos.y>distance*(crest(pos.x/distance,pos.z/distance,0)-.005f))continue;
                V tint=lampTint(r());
                float power=r(3,12);
                homes.push_back({uint32_t(lights.size()),axis});
                lights.push_back({pos,tint*power,r(.42f,.81f)});
                if(r()<.35f)lights.push_back({pos+axis*r(4,10),tint*r(3,9),.58f});
            }
        }
    }
};
inline void town(Scene&s){
    static const Town map;
    const int last=s.object;s.object=4;
    float x=.509f*s.w/s.cam.focal,y=.509f*s.h/s.cam.focal;
    // Preserve an identical set of lit rooms as the lens moves. Very wide
    // close-ups need only a subset of the lowest, distant valley streets.
    bool cropped=s.shot=="inches"||s.shot=="visitor"||s.shot=="slit"||s.shot=="jump";
    uint32_t index=0;
    for(const auto&q:map.lights){
        ++index;
        V p=s.cam.local(q.p);
        if(p.z<84.f||fabsf(p.x)>p.z*x+3||fabsf(p.y)>p.z*y+3)continue;
        if(cropped&&q.p.y< -94.f&&rnd(index+166)>.548f)continue;
        if(basin::elevated(s)&&basin::district(q.p.x,q.p.z)>.34f)continue;
        float dist=std::max(700.f,len(p));
        float a=smooth(5410,2500,dist);
        float factor=(.66f+.34f*a);
        s.glow(q.p,q.t*factor,q.size);
    }
    if(!basin::elevated(s))for(const auto&house:map.homes)map.face(s,house);
    s.object=last;
}
} // namespace forest
