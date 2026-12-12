#pragma once
#include "carving.h"
namespace father {
// One towel, 144 by 74 cm. Fifteen woven stripes, the two outside ones
// coloured, and a pair of ivory insets inside each rolled short end.
// It has one set of material coordinates from the first shake to the mop.
struct BathSheet {
    const Frame& f;
    M ink,ground;
    static constexpr int nx=48,ny=22;
    std::array<V,(nx+1)*(ny+1)> slack;
    // Milo picks up the inner ivory bar. The remaining 33 mm turn back
    // over his thumb and make a double layer against his father's brow.
    static constexpr float pinchAt=1-.03275f/1.44f;
    V takeUp{},turnBack{};
    explicit BathSheet(const Frame& frame):f(frame){
        constexpr C dye[]={{201,71,56},{228,161,53},{33,86,148}};
        ink=M(dye[f.ceremony?f.h.child:2],WOOL);
        ground=M(255,243,213,WOOL);
        tension();
        if(f.ceremony&&f.h.take>0){
            takeUp=f.h.pinch-relaxed(pinchAt,0);
            V tip=f.h.pinch+V{.0074f,-.0027f,-.0261f};
            if(f.h.wet>.001f){
                V local=f.head.rel(tip);Wax wax{f};
                float skin=wax.local(local.x,local.y).z+.0007f;
                tip+=f.head.z*(clamp(skin-local.z,-.008f,.011f)*f.h.wet);
            }
            turnBack=tip-(relaxed(1,0)+takeUp);
        }
    }
    M swatch(float u)const{return int(min(.99999f,max(0.f,u))*15.f)&1?ground:ink;}
    V opening(float u,float v)const{
        float x=u*2-1,w=abs(x);
        int side=x>=0?1:-1;
        float s=side,loose=1-f.spread;
        float z=f.ceremony?(side>0?f.h.farWing:f.h.nearWing):0.f;
        float wrap=lerp(f.wrap,z,step(0,.27f,w));
        float corner=f.ceremony&&side>0?step(.68f,1,w)*step(.37f,0,v)*f.h.lift:0;
        V p=edgeOfTowel(f,side,w,v);
        float station=gripStation(f,side);
        float held=g(w,station,.126f)*g(v,0,.164f);
        V correction=f.hand(side).grip-edgeOfTowel(f,side,station);
        if(!f.ceremony&&side<0)correction*=1-f.carry;
        p+=correction*held;
        float free=1.f-held;
        float at=f.time;
        float ripple=f.ceremony?wave(-2.71f,-2.04f,-1.98f,-1.37f,f.h.u):.30f*g(at,44.54f,.48f);
        float drape=.729f*(1.f-.09f*wrap)-.026f*loose;
        float pleats=(.0114f+.0178f*loose)*(1-wrap);
        float phi=x*(30.2f+6.94f*loose)+1.274f*sinf(v*3.82f+1.13f*x)+.33f;
        float fold=pleats*(.71f*sinf(phi)+.31f*sinf(phi*1.87f+1.873f*v)+.13f*cosf(phi*3.62f+2.43f));
        float hang=sinf(4.23f*x+.21f+1.71f*v)+.49f*cosf(9.17f*x-.81f*v);
        float down=drape*v;
        down-=.025f*sq(v)*hang+.024f*loose*sq(v)*sinf(9.12f*x+.76f);
        down-=ripple*.039f*v*v*cosf(6.33f*x-13.f*(at-.073f*v));
        down+=.054f*step(.883f,1,w)*(1-v)*(1-wrap);
        down+=.0025f*(1-v)*free*cosf(44.1f*x+.39f);
        p.y-=down;
        V shift=f.coat.z*(fold*free+.035f*v*hang+.011f*f.puff*v)
                +f.coat.x*(.022f*v*sin(8.73f*x+1.62f*v)-.048f*v*v*x);
        shift+=f.coat.z*(ripple*.093f*sinf(v*pi)*cosf(4.27f*x-2.16f*v+.54f));
        shift+=f.coat.x*(loose*.029f*v*sinf(13.53f*x+1.38f*v+.78f));
        p+=shift*(1-wrap);
        if(f.ceremony){
            float angle=angleOfFold(f,side)*w;
            float ca=cosf(angle),sa=sinf(angle);
            float soft=step(.01f,.28f,v);
            float flutes=(.0066f+.0072f*v)*sinf(39.3f*x+.59f*sinf(3.22f*v)+.78f);
            flutes+=.0048f*cosf(62*x-1.92f*v);
            float relief=.009f*soft+.018f*v*v+flutes*free;
            relief+=.0059f*g(v,.041f,.027f)-.0028f*g(v,.069f,.019f);
            V out=V{s*sa,0,-ca};
            p+=out*(wrap*relief*(1-.62f*corner));
            p.z-=f.h.look*wrap*.053f*soft;
            p.y+=wrap*soft*(.012f*cosf(5*angle+.31f)+.021f*w-.019f*sa);
            p.x+=wrap*(.016f*sq(v)*sinf(x*3.87f+v*4.36f)+.0094f*soft*sinf(8*x+v*3.2f));
            p.y-=wrap*(.029f*soft*sa*sa+.019f*v*cosf(4.19f*angle+v*2.201f));
            if(f.h.lift>0&&side>0&&w>.5f){
                float load=step(.5f,.74f,w)*f.h.lift;
                float middle=step(f.h.shoulder.y-.029f,f.h.shoulder.y+.111f,p.y)
                          *step(f.h.pinch.y-.006f,f.h.pinch.y-.10f,p.y);
                float height=clamp((p.y-f.h.shoulder.y)/max(.003f,f.h.pinch.y-f.h.shoulder.y));
                float path=lerp(f.h.corner.z,f.h.pinch.z,height);
                // A diagonal fan folds in behind Milo’s approaching thumb.
                p.z-=middle*load*(.026f+.48f*max(0.f,p.z-path));
                p.x+=.022f*load*middle;
            }
            // Roll the lifted edge into the palm and over the top of
            // his brow. The visible fold crosses a few millimetres past
            // the fingertips and flattens in the instant of contact.
            if(corner>0){
                float roll=step(.92f,1.f,w)*step(.102f,.0f,v);
                p+=V{.009f,-.0017f,-.0154f}*(roll*corner);
                p+=V{-.009f,.0022f,-.013f}*(corner*sinf(min(1.f,v*13.72f)*pi));
                p.y+=corner*.011f*sinf((1-w)*pi*4.1f);
            }
        }
        return p;
    }
    V streaming(float u,float v)const{
        // He has caught both ends in his right hand. The bend of the
        // doubled towel trails the fist, the lower hem later still. At
        // the whistle the lower third overtakes him and hangs heavily.
        V pin=f.hand(1).grip;
        float x=2*u-1,w=abs(x),side=x<0?-1.f:1.f;
        float l=clamp((.887f-w)/.887f),end=step(.887f,1,w);
        float span=sqrtf(sq(l*.71f)+sq(v*.69f));
        float loose=1-expf(-6.f*span);
        float phase=f.pulse-4.9f*l-2.7f*v;
        float air=wave(57.31f,58.08f,60.34f,61.015f,f.t)+wave(63.364f,63.827f,77.36f,78.23f,f.t);
        float recoil=g(f.t,60.827f,.19f)-.34f*g(f.t,61.125f,.19f);
        float crimp=.023f*sinf(25.13f*v+1.07f*sinf(5.41f*l)+.56f)+.011f*cosf(41*v+2.55f*l);
        float thin=side*.016f*sinf(l*pi)+(.007f*x+.009f*sinf(15.21f*x+.31f*v))*loose;
        V rest=pin+V{.093f*v+.047f*l+crimp*loose+thin,
                     -.543f*l-.144f*v-.048f*end-.026f*sin(v*pi)*l,
                     -.243f*l+.194f*v+.018f*sinf(6.8f*x+v)*loose};
        rest.z+=.037f*loose*sinf(12.03f*v+3.84f*x+1.4f);
        rest.z+=recoil*(.39f*l+.127f*v);
        rest.y+=recoil*.096f*l;
        V stream=pin;
        V attachment=V{.333f,1.109f,.015f};
        stream+=V{(attachment.x-pin.x)*.87f,(attachment.y-pin.y)*.54f,(attachment.z-pin.z)*.31f}*
                (step(.0f,.82f,span)*air);
        stream.x+=loose*(.063f+.147f*v+crimp+.041f*sinf(phase+.27f)+thin);
        stream.y+=-.179f*l-.427f*v-.042f*end+loose*(.061f*sinf(phase+.68f)+.047f*cosf(6.34f*v+phase*.41f));
        stream.z+=-.567f*l-.299f*v+.035f*end+loose*.038f*sinf(phase+.51f*v);
        stream.z-=.017f*sin(32.47f*x-2*v)*loose;
        stream.x+=step(.273f,.137f,abs(stream.z))*.077f*loose;
        return mix(rest,stream,air);
    }
    V aroundSleeve(V p,float u,float v)const{
        // The trailing fold is on the outer side of the loaded arm.
        // Treat his suit as tapered capsules. Blend the tangency at
        // their rims so a crease slides over the elbow without popping.
        float dist=sq((abs(2*u-1)-.887f)*.72f)+sq(v*.74f);
        float loose=step(.0004f,.0105f,dist)*f.carry;
        if(loose<.0001f)return p;
        auto divert=[&](V a,V b,float ra,float rb){
            V d=b-a,w=p-a;
            float q=clamp((w.y*d.y+w.z*d.z)/(sq(d.y)+sq(d.z)+.00001f));
            V centre=a+d*q;
            float r=lerp(ra,rb,q);
            float sep=sq(p.y-centre.y)+sq(p.z-centre.z);
            if(sep>sq(r+.037f))return;
            float h=r*r-sep;
            float bump=sqrtf(.5f*(h+sqrtf(h*h+.0000013f)));
            float edge=step(sq(r+.037f),sq(r),sep);
            float diff=centre.x+bump-p.x;
            p.x+=.5f*(diff+sqrtf(diff*diff+.00009f))*loose*edge;
        };
        auto& a=f.hand(1);auto& leg=f.foot(1);
        if(p.y>a.wrist.y-.5f){
            divert(a.shoulder,a.elbow,.083f,.073f);
            divert(a.elbow,a.wrist,.075f,.059f);
        }
        if(p.y<leg.hip.y+.17f){
            divert(leg.hip,leg.knee,.116f,.084f);
            divert(leg.knee,leg.ankle,.084f,.069f);
        }
        return p;
    }
    V protect(V p,float u,float v)const{
        if(!f.ceremony)return f.carry>0?aroundSleeve(p,u,v):p;
        if(f.h.u<-1.91f)return p;
        auto& h=f.h;
        // The middle of the cloth is between them. It yields to his
        // chest before the ends close, and cannot travel through a cap.
        float w=abs(2*u-1),ahead=step(-1.89f,-1.43f,h.u);
        float q=step(h.shoulder.y-.044f,h.shoulder.y+.053f,p.y);
        float dx=abs(p.x-lerp(h.shoulder.x,h.capCentre.x,q));
        float rx=lerp(.154f,.117f,q);
        float z=lerp(h.shoulder.z-.100f,h.capCentre.z-h.capRadii.z-.025f,q);
        float clearance=z+.048f*sq(clamp(dx/rx));
        float soft=p.z-clearance;
        float cushion=.5f*(soft+sqrtf(soft*soft+.00014f));
        float limit=step(rx+.047f,rx*.56f,dx)*step(.42f,.19f,w);
        p.z-=cushion*ahead*limit;
        // Their forearms fold forward into the terry as the children
        // lean in. Give the wrists a pair of shallow pockets below
        // the shoulders and keep the rolled edge on the outside.
        float scale=h.height/1.29f;
        float down=(h.shoulder.y-p.y)/scale;
        float front=step(.331f,.208f,w)*step(.211f,.141f,dx/scale)
                   *step(h.shoulder.z+.009f,h.shoulder.z-.033f,p.z);
        float press=step(.094f,.213f,down)*step(.486f,.322f,down);
        if(front*press>0){
            float far=step(-.036f,.078f,p.x-h.shoulder.x);
            float lip=h.shoulder.z-(.205f+.026f*h.look+.023f*far)*scale;
            float excess=p.z-lip;
            float allowance=step(-1.64f,-.93f,h.u)*front*press;
            p.z-=.5f*(excess+sqrtf(excess*excess+.0001f))*allowance;
        }
        if(down>-.064f&&down<.268f&&dx>.033f){
            float side=p.x<h.shoulder.x?-1.f:1.f;
            float level=clamp(down/.217f);
            float centre=h.width*.5f-.041f*scale+(.018f+(side>0?.004f:0))*scale*level;
            float lean=(side<0?.026f:.001f)+.044f*g(h.u,-1.16f,.342f)-.033f*h.look;
            V offset(p.x-h.shoulder.x-side*centre,0,p.z-h.shoulder.z-lean*level);
            float radius=scale*(.0468f-.0072f*level);
            float above=max(0.f,-down),below=max(0.f,down-.217f);
            float distance=sqrtf(dot(offset,offset)+sq((above+below)*scale)+.000001f);
            if(distance<radius+.024f){
                float fold=step(-1.51f,-1.09f,h.u)*(1-(side<0?h.take:0));
                float length=radius-distance;
                float correction=.5f*(length+sqrtf(sq(length)+.000016f))*step(radius+.024f,radius,distance);
                p+=offset*(fold*correction/distance);
            }
        }
        if(down>.062f&&down<.381f&&p.x>h.shoulder.x){
            // The left elbow presses on the inside of the far fold. A
            // broad hollow below it continues up to the folded forearm.
            float side=(p.x-h.shoulder.x)/scale;
            float load=g(down,.214f,.089f)*step(.072f,.121f,side);
            load*=g((p.z-h.shoulder.z)/scale,-.003f,.055f)*step(-1.37f,-.91f,h.u);
            float excess=.5f*h.width+scale*(.022f-side);
            p.x+=.5f*(excess+sqrtf(excess*excess+.000086f))*load;
        }
        return p;
    }
    V raw(float u,float v)const{
        if(f.carry>.999f)return aroundSleeve(streaming(u,v),u,v);
        V p=opening(u,v);
        return protect(f.carry>.001f?mix(p,streaming(u,v),f.carry):p,u,v);
    }
    float freedom(float u,float v)const{
        if(v>.17f)return 1;
        float x=2*u-1,w=abs(x);
        float grip=gripStation(f,x>=0?1:-1);
        float h=1-g(w,grip,.069f)*g(v,0,.068f);
        if(x>0&&f.ceremony&&f.h.child==2)h*=1-g(w,1,.139f)*g(v,0,.097f)*f.h.take;
        return h;
    }
    // A coarse woven net regularises the hand animation. Resolve broad
    // stretching before local pull, pinning grips and the raised corner.
    // A clear rest pose at each exposure makes arbitrary seeks identical.
    void tension(){
        constexpr int row=nx+1;
        std::array<V,row*(ny+1)> guide,net;
        std::array<float,row*(ny+1)> weight;
        for(int y=0;y<=ny;y++)for(int x=0;x<=nx;x++){
            float u=x/float(nx),v=y/float(ny);int id=y*row+x;
            net[id]=guide[id]=raw(u,v);
            weight[id]=freedom(u,v);
        }
        auto pair=[&](int i,int j,float d,float press){
            V delta=net[j]-net[i];float size=dot(delta,delta);
            if(size<=d*d||size<.0000001f)return;
            float a=weight[i],b=weight[j];
            V fix=delta*((1-d/sqrtf(size))*press/(a+b+.001f));
            net[i]+=fix*a;net[j]-=fix*b;
        };
        constexpr float dx=1.44f/nx,dy=.74f/ny;
        for(int k=0;k<9;k++){
            int span=k<2?6:k<4?3:1;
            for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
                int x=k&1?nx-i:i,y=k&1?ny-j:j,n=y*row+x;
                if(x+span<=nx)pair(n,n+span,dx*span*1.044f,.81f);
                if(y+span<=ny)pair(n,n+span*row,dy*span*1.064f,.76f);
                if(span==1&&x<nx&&y<ny){
                    pair(n,n+1+row,sqrtf(dx*dx+dy*dy)*1.084f,.53f);
                    pair(n+1,n+row,sqrtf(dx*dx+dy*dy)*1.084f,.53f);
                }
            }
        }
        for(int i=0;i<int(slack.size());i++)slack[i]=net[i]-guide[i];
    }
    V relaxed(float u,float v)const{
        float a=clamp(u)*nx,b=clamp(v)*ny;
        int x=min(nx-1,int(a)),y=min(ny-1,int(b)),n=y*(nx+1)+x;
        V d=mix(mix(slack[n],slack[n+1],a-x),mix(slack[n+nx+1],slack[n+nx+2],a-x),b-y);
        return protect(raw(u,v)+d*freedom(u,v),u,v);
    }
    V P(float u,float v)const{
        V p=relaxed(u,v);
        if(f.ceremony&&f.h.child<2&&u<.246f){
            // Ease the second leaf over the rolled end of the first.
            // The little hollow running down from the knuckles opens
            // under its own weight. Keep both held selvedges pinned.
            float pressure=step(.804f,.986f,f.h.nearWing)*step(.246f,.181f,u);
            float fall=step(.084f,.53f,v);
            float shape=f.h.child==0?
                (.0081f+.0087f*fall)*g(u,.145f,.066f)+.00591f*g(u,.069f,.047f):
                .00445f*fall*g(u,.168f,.063f);
            p.z+=pressure*shape*freedom(u,v);
        }
        if(f.ceremony&&f.h.take>.001f&&v>.039f){
            // The wool has to give behind the arm as he reaches up from
            // inside the wrap. His elbow lets that pocket fall again
            // before the thumb arrives at his father's cheek.
            auto& h=f.h;V d=p-h.shoulder;
            float load=step(.047f,.937f,h.take)*step(.45f,.089f,h.lift);
            load*=step(.034f,-.101f,d.x)*step(-.284f,-.160f,d.x)*step(-.043f,.032f,d.z);
            load*=step(.039f,.142f,v)*step(-.422f,-.249f,d.y);
            float excess=.063f+.126f*step(-.012f,-.187f,d.y)-d.z;
            p.z+=.5f*(excess+sqrtf(excess*excess+.000091f))*load;
            p.x-=.016f*load;
        }
        if(f.ceremony&&f.h.take>0&&u>.904f&&v<.14f){
            float own=f.h.take*step(.904f,pinchAt,u)*step(.14f,0,v);
            float over=clamp((u-pinchAt)/(1-pinchAt));
            p+=(takeUp+turnBack*over+V{-.0019f,.0036f,-.0018f}*sinf(over*pi))*own;
        }
        if(f.ceremony&&f.h.lift>0&&u>.62f&&v<.45f){
            auto& h=f.h;
            V d=p-h.capCentre;
            float s=sinf(h.headPitch),c=cosf(h.headPitch);
            float r2=sq(d.x/h.capRadii.x)+sq((c*d.y+s*d.z)/h.capRadii.y)+sq((s*d.y-c*d.z)/h.capRadii.z);
            if(r2<1.22f){
                float r=sqrtf(max(.0001f,r2)),gap=1.032f-r;
                p+=d*(.5f*(gap+sqrtf(gap*gap+.000253f))*step(1.10f,1.04f,r)/r);
            }
        }
        return p;
    }
};
inline void Maker::towel()const{
    BathSheet fabric(f);
    auto P=[&](float u,float v){return fabric.P(u,v);};
    int baseline=15*(lod==3?9:lod==2?6:lod==1?4:3);
    int nv=res(46,9);
    std::vector<float> stations;stations.reserve(baseline+15);
    for(int i=0;i<=baseline;i++)stations.push_back(float(i)/baseline);
    if(lod){
        for(float d:{.0195f,.0245f,.03275f,.03525f}){
            stations.push_back(d/1.44f);stations.push_back(1-d/1.44f);
        }
        std::sort(stations.begin(),stations.end());
    }
    int nu=int(stations.size())-1;
    surface(nu,nv,[&](float u,float v){return P(stations[int(u*nu+.5f)],v);},
      [&](float u,float v,int i,int j){
        float station=.5f*(stations[i]+stations[i+1]),edge=min(station,1-station)*1.44f;
        M dye=fabric.swatch(station);
        if((edge>=.0195f&&edge<=.0245f)||(edge>=.03275f&&edge<=.03525f))dye=fabric.ground;
        float nap=.974f+.041f*noise(i,j,1962)+.015f*noise(j,2,71);
        return dye*nap;
    },.149f);
    // Rolled selvedges on all four sides. The two ivory bars and three
    // woven ribs are the same ones visible on the rolls in the hamper.
    for(int end:{0,1}){
        auto shortEdge=[&](float u,float v){return P(end?1-u:u,v);};
        auto rim=[&](float a,float b){return shortEdge(a/1.44f,b);};
        V prev=shortEdge(0,0);
        for(int j=1;j<=nv;j++){
            V p=shortEdge(0,float(j)/nv);
            if(lod>=2)rod(prev,p,.00224f,fabric.ink*.93f,5,false);
            else line(prev,p,.00234f,fabric.ink);
            prev=p;
        }
        if(lod){
            for(int i=0;i<3;i++){
                seam([&](float v){return rim(.0052f+.0034f*i,v);},49,.00086f,fabric.ink*(i==1?.81f:1.10f));
            }
        }
        prev=P(0,end);
        for(int j=1;j<=nu;j++){
            V next=P(stations[j],end);
            M dye=fabric.swatch((stations[j]+stations[j-1])*.5f);
            if(lod>=2)rod(prev,next,end?.0021f:.00267f,dye,5,false);
            else line(prev,next,.00252f,dye);
            prev=next;
        }
    }
    if(lod>=2){
        // Faint loops near the fold and a short fringe along each edge.
        // The seed lives in material coordinates, so none of it boils.
        Random rnd(407);
        for(int i=0;i<trim(472);i++){
            float u=rnd(.001f,.999f),v=(i%2?0:1);
            float h=rnd(.0008f,.0033f);
            V a=P(u,v),n=unit(P(u,v)-P(u,v? .992f:.008f));
            V q=P(min(.9999f,u+.0012f),v);
            V r=mix(a,q,.52f)+n*h;
            M m=fabric.swatch(u)*rnd(.89f,1.09f);
            line(a,r,.00053f,m);line(r,q,.00045f,m);
        }
        for(int i=0;i<trim(471);i++){
            float u=rnd(.0008f,.9989f),v=rnd(.001f,.995f);
            if(i%3==0)v*=.094f;
            V p=P(u,v),a=P(u+.001f,v)-p,b=P(u,v+.002f)-p;
            V n=unit(cross(a,b));
            if(dot(n,f.space.rel(cameraPosition())-p)<0)n=-n;
            V tip=p+n*rnd(.0006f,.0027f)+b*.33f;
            M dye=fabric.swatch(u)*rnd(.94f,1.10f);
            line(p,tip,.00044f,dye);line(tip,p+a*.64f,.00038f,dye);
        }
    }
}
} // namespace father
