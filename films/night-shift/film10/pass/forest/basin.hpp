#pragma once
// The view from the steel span opens over an inhabited valley. The river,
// streets, dykes and pools of light are geographical features in metres.
// Roofs, walls, bridges, windows, traffic and the climbing road are models.
namespace forest::basin {
// Valley parcels are surveyed at 1.86 metres to a unit. Buildings and
// individual lamps are dimensioned in world metres.
constexpr float scale=1.86f;
constexpr float level=121.f-327.f*scale;
inline V place(V coordinates){
    return V(196.f+(coordinates.x-196.f)*scale,coordinates.y,-742.f+(coordinates.z+742.f)*scale);
}
inline float siteX(float x){return 196.f+(x-196.f)/scale;}
inline float siteZ(float z){return -742.f+(z+742.f)/scale;}
inline V air(float x,float z){
    float wisps=fb(.0057f*x,.0117f*z,687), over=n2(x*.00381f,z*.0041f,705);
    float sheet=smooth(.37f,.86f,wisps*.62f+.38f*over);
    float mist=.18f+.41f*sheet+.24f*smooth(-1226.f,-2133.f,z);
    return V(.0075f,.0146f,.0236f)*mist;
}
inline float edge(float r,float a,float b,float k){return smooth(a-k,a,r)*smooth(b+k,b,r);}
inline float district(float x,float z){return edge(x,-1220,638,129)*edge(z,-2530,-998,145);}
inline float thalweg(float x){return -1631.f+.436f*x+112.f*sinf(.00623f*x+.61f)+32.f*sinf(.0125f*x-.56f);}
inline float bank(float x){return 26.f+8.f*sinf(x*.00831f)+5.6f*sinf(x*.0175f+1.5f);}
inline float highway(float x){return thalweg(x)+bank(x)+35.f+14.f*sinf(x*.0093f+.47f);}
inline float railLine(float x){return thalweg(x)-bank(x)-18.5f-8.f*sinf(x*.01141f);}
inline float gap(float x,float dist){return fabsf(x-dist*floorf(x/dist+.5f));}
inline float riverMist(float x,float z){return pulse((z-thalweg(x))/170.f);}
inline void blocks(float x,float z,float&u,float&v){
    z+=1670.f;
    u=x*.969147f+z*.246484f;
    v=z*.969147f-x*.246484f;
    u+=19.f*sinf(v*.009f-.43f);
    v+=15.f*sinf(u*.00983f+.7f);
}
inline V world(float u,float v,float h=0){
    v-=15.f*sinf(u*.00983f+.7f);
    u-=19.f*sinf(v*.009f-.43f);
    return V(u*.969147f-v*.246484f,level+h,v*.969147f+u*.246484f-1670.f);
}
inline float occupation(float x,float z){
    float density=.56f*n2(x*.0036f,z*.00372f,161)+.44f*n2(x*.00747f,z*.0076f,208);
    float near=riverMist(x,z);
    float countryside=.27f*smooth(-1132.f,-946.f,z)+.17f*smooth(-2011.f,-2401.f,z);
    return smooth(.337f,.773f,density+.143f*near-countryside);
}
inline bool elevated(const Scene&s){return s.cam.p.y>76.f&&s.cam.p.z<-606.f&&s.cam.f.y<-.12f;}
inline V floorColor(float x,float z,V ordinary){
    float strength=district(x,z);
    if(strength<.0001f)return ordinary;
    float u,v;blocks(x,z,u,v);
    float X=gap(u,85.f),Z=gap(v,74.f);
    float roads=std::min(X,Z);
    float river=thalweg(x);
    float t=z-river;
    float shore=fabsf(t)-bank(x);
    float main=fabsf(z-highway(x));
    float tracks=fabsf(z-railLine(x));
    float q=n2(x*.006f,z*.006f,407);
    float d=n2(x*.039f,z*.041f,771);
    float f=n2(x*.339f,z*.389f,37);
    float p=occupation(x,z);
    float light=n2(u*.037f,v*.062f,315);
    float patch=hash(int(floorf(u/85)),int(floorf(v/74)),771);
    V midnight=V(.0027f,.0068f,.0107f)*(.5f+.57f*q+.22f*light+.18f*f);
    V moss=V(.0021f,.0058f,.0064f)*(.48f+.84f*d+.3f*f);
    V plot=V(.0048f,.0082f,.0116f)*(.42f+.86f*patch+.38f*d);
    V c=mix(moss,plot,p);
    c=mix(c,midnight,.38f*smooth(.6f,.18f,q));
    float sheltered=.023f+.977f*p*p;
    float pavement=smooth(2.16f,.91f,roads)*sheltered;
    float roadway=smooth(4.13f,2.71f,main);
    V asphalt=V(.0081f,.0161f,.0241f)*(.37f+.62f*f+.21f*light);
    c=mix(c,asphalt,std::max(pavement,roadway));
    float falloff=haze((Z-1.89f)*.31f)*haze(gap(u+17.f,42.5f)*.117f);
    falloff+=.72f*haze((X-2.23f)*.34f)*haze(gap(v-17.f,37.f)*.119f);
    float tungsten=haze(main*.143f)*haze(gap(x,20.f)*.168f);
    float warm=falloff*sheltered*(.11f+.89f*light);
    c+=V(.021f,.0094f,.0027f)*warm;
    c+=V(.048f,.021f,.0039f)*tungsten*(.57f+.71f*f);
    c+=V(.012f,.008f,.004f)*p*p*light;
    c*=1-.53f*smooth(6.f,2.f,tracks);
    c+=V(.018f,.031f,.036f)*smooth(.91f,.21f,fabsf(tracks-1.47f))*(.37f+.54f*f);
    if(shore<12.f){
        float flow=n2(x*.149f,z*.82f,172);
        float curl=n2(x*.058f,z*.113f,816);
        float line=fabsf(t+5.f-12.f*sinf(.0181f*x+1.32f)+3.24f*(flow-.5f));
        V water=V(.0054f,.0182f,.0284f)*(.44f+.77f*curl+.33f*flow);
        water+=V(.005f,.014f,.019f)*pulse(line/21.f)*(.28f+1.42f*powf(flow,3));
        float edgeLight=gap(x+.45f*t-3.5f*flow,24.f);
        float glints=.68f*pulse(edgeLight*.36f)*pulse(shore*.044f)*(.28f+flow*flow*2.71f);
        water+=V(.055f,.021f,.007f)*glints;
        c=mix(c,water,smooth(1.31f,-.76f,shore+2.01f*(f-.5f)));
        float seam=smooth(1.7f,.28f,fabsf(shore-3.4f));
        c+=V(.0076f,.0137f,.0167f)*(seam*(.47f+.74f*d));
    }
    float veil=riverMist(x,z)*(.4f+.6f*q);
    c+=V(.0046f,.0068f,.008f)*(veil+.42f*p);
    float hill=smooth(.3f,.89f,n2(.0023f*x,.0023f*z,18));
    c*=1-.29f*hill;
    float forest=n2(.044f*x,.056f*z,95);
    float stand=smooth(.346f,.752f,.59f*q+.41f*forest)*smooth(.53f,.15f,p)*smooth(4.11f,24.7f,shore);
    float rough=n2(x*.495f,z*.29f,737);
    c=mix(c,V(.0015f,.0034f,.0043f)*(.34f+rough*.88f+.64f*forest),stand*.92f);
    // Spring paddies follow the terrace lines above the river. Some are
    // silver with rain, some are still dark furrows separated by earth dykes.
    float farmland=smooth(.42f,.071f,p)*smooth(12.f,49.f,shore)*smooth(.39f,.13f,hill);
    if(farmland>.002f){
        float a=u+6.3f*sinf(v*.031f),b=v+.94f*sinf(a*.078f);
        float wet=hash(int(floorf(a/28.333f)),int(floorf(b/37)),177);
        float bound=std::min(gap(a,28.333f),gap(b,37.f));
        float levee=smooth(.18f,1.39f,bound);
        float ripples=n2(.16f*x,z*1.11f,1347);
        V paddy=V(.0026f,.006f,.0083f)*(.54f+.7f*d);
        paddy+=V(.0032f,.0083f,.0137f)*sq(wet)*(.32f+.95f*ripples);
        paddy*=.49f+.51f*levee;
        c=mix(c,paddy,farmland*.82f);
    }
    float glint=sq(smooth(.61f,.9f,light*.48f+.52f*f));
    c+=V(.0035f,.006f,.0054f)*glint*(1-p);
    c+=air(x,z);
    return mix(ordinary,c,strength);
}
inline Mat lit(V c){return Mat(0,.9f,0,0,c);}
inline V tint(float t){
    if(t<.29f)return {1.f,.337f,.086f};
    if(t<.64f)return {1,.559f,.213f};
    if(t<.8f)return {1,.827f,.574f};
    if(t<.89f)return {.462f,.888f,.936f};
    if(t<.967f)return {.79f,.95f,.673f};
    return {1.f,.095f,.029f};
}
struct Ward {
    Scene& s;
    int n=0;
    void glow(V p,V c,float rad){
        if(!s.visible(p,2.4f)||n>=8150)return;
        s.glow(p,c,rad);n++;
        if(c.x>4.8f&&n<7900){
            s.glow(p,c*.0028f,rad*10.7f);n++;
        }
    }
    void orchard(V p,V right,V f,float h,float spread,V veil,int seed){
        Random q(seed);
        V moss=V(.0011f,.0038f,.0031f)*q(.26f,1.34f)+veil*.82f;
        V trunk=UP*h,drift=right*q(-1.27f,1.27f)+f*q(-.91f,.91f);
        int type=q()<.62f?5+q.index(2):2+q.index(3);
        if(type<5){trunk*=1.36f;spread*=.71f;}
        for(int k=0;k<2;k++){
            V horizontal=(k?right:f)*spread;
            V top=p+trunk+drift;
            s.sprig(p-horizontal,p+horizontal,top+horizontal,top-horizontal,lit(moss),type);
        }
    }
    void house(V base,float wide,float deep,float high,V x,V z,Random&q,float fill){
        V veil=air(siteX(base.x),siteZ(base.z));
        V sky=V(.0051f,.0109f,.0164f)*q(.45f,1.51f);
        V tintRoof=mix(V(.0037f,.0088f,.0132f),V(.012f,.0173f,.023f),q());
        if(q()<.09f)tintRoof=V(.013f,.0061f,.005f);
        float colour=q(.32f,1.18f),angle=q(.23f,.91f);
        V wallColor=V(.0026f,.0046f,.0064f)*colour+sky*.23f+veil;
        V reflected=V(.028f,.0125f,.0051f)*q(.01f,.64f)*q();
        V X=x*wide,Z=z*deep,U=UP*high;
        V eave=base+U;
        bool ridge=high<10.5f&&q()<.78f;
        float roofRise=ridge?q(1.13f,3.22f):0;
        V peak=eave+UP*roofRise;
        bool near=base.z>-2585.f;
        uint32_t seed=q.v;
        Random construction(hash32(seed+0x48d141u));
        bool hip=ridge&&construction()<.49f;
        float breadth=wide+.43f,top=hip?construction(.33f,.68f):1.f;
        V roofX=x*breadth,ridgeX=roofX*top,roofZ=z*(deep+.67f);
        if(near){
            // Damp footings and hedges break up the survey grid. Keep them
            // on the near side of the common valley plane, below the houses.
            V apron=base+UP*.044f+X*.054f-Z*.13f;
            V a=X*construction(1.11f,1.47f),b=Z*construction(1.2f,1.58f);
            V shadow=V(.0016f,.0033f,.0052f)*construction(.52f,1.29f)+veil*.87f;
            s.quad(apron-a-b,apron+a-b,apron+a+b,apron-a+b,lit(shadow));
            if(construction()<.66f){
                int sign=construction()<.5f?-1:1;
                V position=base+x*((wide+2.4f)*sign)+Z*construction(-1.15f,1.15f);
                float height=construction(3.73f,9.14f);
                orchard(position,x,z,height,construction(1.7f,4.32f),veil,seed+1102);
                if(construction()<.34f)orchard(position+z*4.12f,x,z,height*.79f,2.36f,veil,seed+5619);
            }
            if(construction()<.32f){
                V end=base+Z*1.57f+UP*.6f;
                V dark=V(.0019f,.0046f,.0041f)+veil*.88f;
                s.quad(end-X,end+X,end+X+UP*.87f,end-X+UP*.87f,lit(dark));
                end+=UP*.87f;
                s.quad(end-X,end+X,end+X+z*.75f,end-X+z*.75f,lit(dark+sky*.27f));
            }
        }
        for(int side:{-1,1}){
            V d=Z*side;
            V along=base+d;
            if(dot(s.cam.p-along,d)>0){
                s.quad(along-X,along+X,eave+d+X,eave+d-X,lit(wallColor+reflected));
                // Warm rooms separated by unlit bays and the shadow of the eaves.
                int floors=std::max(1,int((high+.71f)/3.f));
                int bays=std::clamp(int(wide*.52f),1,6);
                Random facade(hash32(seed+0x27107u*uint32_t(side)));
                for(int floor=0;floor<floors;floor++)for(int i=0;i<bays;i++){
                    float choice=facade();
                    if(choice>.129f+.153f*fill)continue;
                    float u=-.94f+1.88f*((i+.5f)/bays);
                    V at=along+X*u+UP*(1.66f+floor*3.f)+z*(.11f*side);
                    V room=tint(facade());
                    float power=facade(.008f,.24f)*facade(.52f,1.31f);
                    V w=x*facade(.43f,1.12f),h=UP*facade(.36f,.76f);
                    s.quad(at-w-h,at+w-h,at+w+h,at-w+h,lit(room*power+sky*.53f+veil));
                    if(facade()<.36f)glow(at+z*(.36f*side),room*facade(1.37f,6.46f),facade(.16f,.39f));
                }
                if(near){
                    V shade=wallColor*.76f+reflected*.44f;
                    V v=eave+d+z*(side*.093f);
                    s.quad(v-X,v+X,v+X-UP*.51f,v-X-UP*.51f,lit(shade));
                    if(high>8.7f){
                        for(int floor=1;floor<floors;floor++){
                            V at=along+UP*(floor*3.12f);
                            V into=z*(side*1.174f);
                            s.quad(at-X,at+X,at+X+into,at-X+into,lit(veil+sky*.93f+reflected*.62f));
                            s.quad(at-X+into,at+X+into,at+X+into+UP*.54f,at-X+into+UP*.54f,lit(shade));
                        }
                    }else if(facade()<.32f){
                        V center=along+X*facade(-.51f,.51f);
                        V into=z*(side*facade(1.76f,3.82f));
                        V awning=UP*facade(2.38f,3.22f);
                        V half=X*facade(.29f,.46f);
                        V front=center+into;
                        s.quad(front-half,front+half,front+half+awning,front-half+awning,lit(shade));
                        s.quad(front+half,center+half,center+half+awning,front+half+awning,lit(wallColor));
                        V top=center+awning+UP*.48f;
                        s.quad(front-half+awning,front+half+awning,top+half,top-half,lit(tintRoof+sky*.42f+veil));
                    }
                }
            }
            V A=base+X*side;
            if(dot(s.cam.p-A,X*side)>0){
                V cap=A+U;
                s.quad(A-Z,A+Z,cap+Z,cap-Z,lit(wallColor*.85f+reflected*.41f));
                if(ridge&&!hip)s.tri(cap-Z,cap+Z,peak+X*side,lit(wallColor+sky*.14f));
                Random flank(hash32(seed+uint32_t(side)*0x27324u));
                if(near&&flank()<.4f){
                    V light=tint(flank())*flank(.016f,.156f);
                    V at=A+UP*2.13f+x*(side*.086f)+Z*flank(-.6f,.6f);
                    V panel=z*flank(.7f,1.44f),up=UP*.62f;
                    s.quad(at-panel-up,at+panel-up,at+panel+up,at-panel+up,lit(light+wallColor));
                }
            }
            if(ridge){
                V slope=tintRoof*(side==1?angle*1.46f:.48f)+sky*.22f;
                V lip=eave+roofZ*side-UP*.063f;
                s.quad(lip-roofX,lip+roofX,peak+ridgeX,peak-ridgeX,lit(slope+veil));
                if(hip){
                    V corner=eave+roofX*side-UP*.063f;
                    s.tri(corner-roofZ,corner+roofZ,peak+ridgeX*side,lit(tintRoof*(side>0?.58f:1.19f)+veil));
                }
                if(near){
                    s.quad(lip-roofX,lip+roofX,lip+roofX-UP*.28f,lip-roofX-UP*.28f,lit(veil+sky*.27f));
                    V edge=peak+z*(.23f*side)-UP*.032f;
                    s.quad(peak-ridgeX+UP*.16f,peak+ridgeX+UP*.16f,edge+ridgeX,edge-ridgeX,lit(veil+sky*1.38f+tintRoof*.65f));
                }
            }
        }
        if(!ridge){
            s.quad(eave-X-Z,eave+X-Z,eave+X+Z,eave-X+Z,lit(tintRoof*.72f+sky*.39f+veil));
            if(high>11&&construction()<.58f){
                V v=eave-X*.43f+Z*.14f;
                s.box(v+UP*.78f,x*1.68f,UP*.78f,z*1.43f,lit(wallColor+sky*.48f));
                if(high>18)glow(v+UP*2.02f,V(1,.054f,.013f)*construction(1.f,4.f),.32f);
            }
        }
    }
    void buildings(){
        for(int j=-13;j<=10;j++)for(int i=-17;i<=10;i++){
            float u=i*85.f,v=j*74.f;
            V cell=world(u+42.5f,v+37.f);
            if(!s.visible(place(cell),120.f)||district(cell.x,cell.z)<.6f)continue;
            float fill=occupation(cell.x,cell.z);
            float empty=hash(i,j,793);
            if(empty>.283f+.94f*fill)continue;
            V X=norm(world(u+1,v)-world(u,v)),Z=cross(X,UP);
            bool inn=hash(i,j,11)<.14f;
            for(int row=0;row<(inn?4:6);row++)for(int col=0;col<(inn?5:8);col++){
                unsigned id=uint32_t(i)*0x37c4098fu+uint32_t(j)*0xba78101u+(row*11+col)*34723u;
                Random q(hash32(id));
                if(q()>.35f+.61f*fill)continue;
                float a=u+2.9f+(col+.5f)*(79.2f/(inn?5.f:8.f))+q(-1.03f,1.03f);
                float b=v+2.9f+(row+.5f)*(68.2f/(inn?4.f:6.f))+q(-1.18f,1.18f);
                V p=world(a,b);
                if(fabsf(p.z-thalweg(p.x))<bank(p.x)+9||fabsf(p.z-highway(p.x))<9.46f||fabsf(p.z-railLine(p.x))<8.81f)continue;
                p=place(p);
                if(!s.visible(p+UP*5,21.f))continue;
                float w=inn?q(6.68f,10.25f):q(3.68f,7.23f),d=inn?q(7.f,11.f):q(3.61f,7.62f);
                float h=inn?3.2f*(2+q.index(5)):q(3.6f,7.44f);
                float rot=q(-.18f,.18f);
                V dx=norm(X+Z*rot),dz=cross(dx,UP);
                house(p,w,d,h,dx,dz,q,fill);
                if(q()<.18f)glow(p+dx*(w+.45f)+dz*(d+.52f)+UP*3.32f,tint(q())*q(1.67f,8.4f),q(.21f,.48f));
            }
            for(int d=0;d<3;d++){
                Random q(hash32(uint32_t(i)*0x86a3c31u+uint32_t(j)*0x51e1761u+d));
                if(q()<.92f){
                    V p=world(u+11.f+d*28.4f,v+1.21f,6.f);
                    if(fabsf(p.z-thalweg(p.x))>bank(p.x)+5.f)glow(place(p),tint(q(.02f,.78f))*q(3.f,12.7f),q(.29f,.5f));
                }
                if(q()<.61f){
                    V p=world(u+1.33f,v+12.4f+d*24.3f,5.34f);
                    if(fabsf(p.z-thalweg(p.x))>bank(p.x)+5.f)glow(place(p),tint(q())*q(1.7f,8.4f),q(.19f,.39f));
                }
            }
        }
    }
    void arteries(){
        for(int i=-120;i<=60;i++){
            float x=i*13.25f;
            V p=place(V(x,level+7.4f,highway(x)+2.36f));
            if(!s.visible(p,52.f))continue;
            Random q(hash32(uint32_t(i)*9780211u));
            glow(p,V(1,.467f,.137f)*q(7.16f,14.f),q(.31f,.5f));
            if(q()<.58f)glow(place(V(x,level+5.8f,railLine(x))),V(.57f,.88f,.92f)*q(1.44f,6.4f),q(.21f,.38f));
            if(q()<.37f){
                float u=x+(s.time-8.f)*6.f+q(0,8.f);
                glow(place(V(u,level+.74f,highway(u)-1.11f)),V(1,.067f,.011f)*q(1.7f,5.8f),.21f);
            }
        }
        for(float x:{-938.f,-629.f,-316.f,-44.f,261.f,471.f}){
            V p=place(V(x,level+4.4f,thalweg(x)));
            if(!s.visible(p,96.f))continue;
            V f=norm(V(-.26f,0,1)),r=cross(UP,f);
            float width=(bank(x)+17.f)*scale;
            Mat side=lit(V(.0055f,.0082f,.01041f));
            s.box(p,r*3.42f,UP*.83f,f*width,side);
            s.quad(p-r*3.34f-f*width+UP*.86f,p+r*3.34f-f*width+UP*.86f,p+r*3.34f+f*width+UP*.86f,p-r*3.34f+f*width+UP*.86f,lit(V(.019f,.022f,.023f)));
            for(int j=-2;j<=2;j++){
                V c=p+f*(j*width*.44f);
                glow(c+r*3.1f+UP*4.46f,V(1,.595f,.186f)*8.6f,.35f);
                s.box(c-UP*2.9f,r*1.04f,UP*2.58f,f*.65f,side);
            }
        }
    }
};
inline void build(Scene&s){
    if(!elevated(s))return;
    int object=s.object;s.object=4;
    Ward town{s};town.buildings();town.arteries();
    s.object=object;
}
} // namespace forest::basin
