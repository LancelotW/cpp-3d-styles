#pragma once
#include "light.h"
#include "trades.h"
namespace avis {
struct Flight {
    int id;
    float start,size;
    V p,velocity,curve;
    bool sea;
    bool perched()const{return !sea&&id>=100;}
    V location(float s)const{
        float d=s-start;
        if(perched()){
            if(d<=0)return p;
            float v=d-.144f*(1-expf(-d/.144f));
            V q=p+V(velocity.x*v,velocity.y*d,velocity.z*v)+curve*(d*d);
            float launch=ss(0,.136f,d),phase=d*TAU*4.49f+float(id)*1.413f;
            q+=Y*((.241f+.041f*sinf(phase))*launch);
            q-=Y*((id>300?1.73f:3.291f)*ss(.53f,3.441f,d));
            return q+X*(.209f*launch*sinf(d*1.317f+id*1.467f));
        }
        V loc=p+velocity*d+curve*(d*d);
        if(!sea&&id>=31&&id<=36){
            const float rise[]={2.207f,.473f,.717f,.411f,.379f,.191f};
            loc.y+=rise[id-31]*ss(1.447f,3.876f,d);
            if(id==35)loc.y+=1.01f*ss(.282f,1.31f,d);
        }
        float a=id*1.467f;
        float period=(sea?3.31f:4.72f)*(.921f+.158f*h(id,192));
        loc.y+=.173f*sinf(d*1.81f+a)+.039f*sinf(d*TAU*period+a);
        loc+=X*(.237f*sinf(d*1.317f+a));
        return loc;
    }
    void pose(Stage&g,float s)const{
        V P=location(s);
        float d=s-start,phase=id*1.467f;
        float launch=perched()?ss(-.037f,.139f,d):1.f;
        V flight=un(location(s+.033f)-location(s-.033f));
        // The trailing bird pivots on the ridge as the eruption starts.
        // Others glance and settle at different times before they follow.
        float pivot=(id%6==3||id==333)?2.73f*ss(-.831f,-1.631f,d):0.f;
        float rest=.22f+.411f*sinf(.978f*s+id*2.371f)+pivot;
        float peck=(1-launch)*gaussian((d+1.57f+h(id,316)*1.183f)*7.24f);
        V face=un(V(-cosf(rest),.197f+.099f*sinf(s*3+id)-.361f*peck,sinf(rest)));
        V front=un(mix(face,flight,launch));
        float bank=(.177f*sinf(phase+2.76f*d)+.423f*gaussian((d-.59f)*2.17f))*launch;
        V side=un(cross(Y,front))*cosf(bank)+un(cross(front,cross(Y,front)))*sinf(bank);
        V up=un(cross(front,side));
        float frequency=(sea?3.31f:4.72f)*(.921f+.158f*h(id,192));
        float flap=d*TAU*frequency+phase;
        float at=d+(h(id,131)-.5f)*.819f;
        float glide=ss(1.31f,1.764f,at)*ss(3.14f,2.42f,at);
        float drive=mix(.37f,(.5f+.5f*cosf(flap+.63f))*(1-glide),launch);
        float lift=(1-glide)*sinf(flap);
        float inner=.19f+.848f*lift+.023f*sinf(flap*2.29f);
        float outer=.1f+(1-glide)*1.116f*sinf(flap-.86f);
        float fan=1.f-.277f*drive;
        float k=size;V white=rgb(245,238,221)*(.927f+.081f*h(id,4));
        V grey=rgb(155,156,151),brown=rgb(87,76,62);
        float marking=sea?.78f:id==32?.91f:id==35?.668f:.12f+.242f*h(id,63);
        V top=mix(white,grey,marking);
        V saddle=mix(top,rgb(89,97,111),marking*marking);
        M feather(mix(white,top,.387f),FEATHER,id),back(top,FEATHER,id);
        M cap(mix(white,saddle,.743f),FEATHER,id+217);
        M eye(rgb(38,30,23),FEATHER,id+193);
        V breast=P+front*.028f*k;
        g.oval(breast,side*(k*.052f),up*(k*.058f),front*(k*.123f),feather,10,6);
        float glance=(1-launch)*(.073f*sinf(g.s*3.119f+id*1.371f)+.137f*peck);
        V head=P+front*((.143f+.014f*peck)*k)+up*((.049f-.036f*peck)*k)+side*(glance*k*.256f);
        g.oval(P+up*.029f*k+front*.094f*k,side*.038f*k,front*.061f*k,up*.047f*k,cap,9,5);
        g.oval(head,side*k*.033f,up*k*.036f,front*k*.041f,cap,10,6);
        for(float sign:{-1.f,1.f}){
            V at=head+side*(.031f*k*sign)+front*.013f*k+up*.005f*k;
            g.oval(at,side*(.0047f*k),up*(.0061f*k),front*(.0057f*k),eye,6,4);
        }
        g.cyl(head+front*.029f*k,head+front*.088f*k-up*.008f*k,.012f*k,M(sea?rgb(207,147,49):brown,FEATHER,id),6,.002f*k);
        for(float sign:{-1.f,1.f}){
            V elbow=P+side*(sign*.12f*k*cosf(inner))+up*(.119f*k*sinf(inner))+front*(.061f*k);
            V wrist=elbow+side*(sign*.078f*k*cosf(inner))+up*(.077f*k*sinf(inner))-front*(.011f*k);
            V tip=wrist+side*(sign*.178f*k*cosf(outer)*fan)+up*(.174f*k*sinf(outer))-front*(.066f+.121f*drive)*k;
            if(launch<.999f){
                V fold=P+side*(sign*.049f*k)+up*.019f*k;
                elbow=mix(fold+front*.043f*k,elbow,launch);
                wrist=mix(fold-front*.033f*k-up*.009f*k,wrist,launch);
                tip=mix(fold-front*.161f*k-up*.004f*k,tip,launch);
                V leg=P+side*(sign*.021f*k)-front*(k*.024f)-up*(.031f*k);
                V toe=p+side*(sign*.028f*k)-Y*(.107f*k);
                toe=mix(toe,P-front*.072f*k-up*.059f*k,launch);
                g.cyl(leg,toe,.0064f*k,M(brown,FEATHER,id+4),5);
                g.wire(toe-front*.009f*k,toe+front*.038f*k,.008f*k,M(brown,FEATHER,id+4));
            }
            V back0=P-front*(.097f*k)+side*sign*.027f*k;
            V back1=elbow-front*k*.161f-up*.016f*k;
            V back2=wrist-front*k*.133f-up*.011f*k;
            V inside=P+front*.078f*k+side*sign*.024f*k;
            V arc=mix(inside,elbow,.487f)+up*k*.016f;
            V mid=mix(back0,back1,.463f)-front*k*.017f;
            g.quad(inside,arc,mid,back0,back);
            g.quad(arc,elbow,back1,mid,back);
            g.quad(elbow,wrist,back2,back1,back);
            // Overlapping secondary feathers and a pair of soft alar bars.
            for(int j=0;j<10;j++){
                float a=j/10.f,b=(j+1)/10.f;
                V u=mix(inside,wrist,a),v=mix(inside,wrist,b);
                V l0=mix(back0,back2,a),l1=mix(back0,back2,b);
                V featherAxis=up*(k*.0037f*sign);
                M shade(mix(top,saddle,.531f)*(.871f+.173f*h(j,id,49)),FEATHER,id+j);
                V P=mix(u,l0,.509f)+featherAxis,Q=mix(v,l1,.509f)+featherAxis;
                V R=l1-front*k*(.009f+.012f*(1-b*b));
                V S=l0-front*k*(.009f+.012f*(1-a*a));
                g.quad(P,Q,R,S,shade);
                if((j==6||j==8)&&marking>.5f)
                    g.quad(P+featherAxis,Q+featherAxis,R+featherAxis,S+featherAxis,M(saddle*.441f,FEATHER,id));
            }
            g.tri(wrist,tip,back2,back);
            V spread=tip-wrist+front*k*(.13f*drive);
            for(int i=0;i<8;i++){
                float a=(i+.044f)/8.f,b=(i+.997f)/8.f;
                float q=1-a;
                V root=mix(back2,wrist,b*.837f);
                V edge=back2+spread*(.274f+.62f*b)+front*(k*(.086f*b-.048f));
                edge-=up*k*(.015f+.016f*q);
                V high=mix(wrist,tip,b);
                V last=edge-(spread*.162f+front*k*.026f);
                V ink=mix(top,saddle,(.173f+.679f*b)*marking);
                g.quad(root,high,edge,last,M(sea&&i>4?grey*.59f:ink*(.831f+.127f*h(id,i)),FEATHER,id+i));
            }
        }
        float width=.043f+.031f*drive+.068f*abs(bank);
        for(int i=-4;i<=4;i++){
            float a=i/4.f;
            V base=P-front*k*.053f+side*a*k*.027f;
            V point=P-front*k*(.219f-.019f*a*a)+side*(a*k*width)+up*k*(.018f+.009f*(1-a*a));
            V edge=side*(k*width*.132f),u=point-edge,v=point+edge;
            g.quad(base-edge*.61f,base+edge*.61f,v,u,M(mix(white,saddle,.523f)*(.817f+.17f*h(id,i)),FEATHER,id));
        }
    }
    void exposure(Frame&frame,const Stage&g,const Weather&w)const{
        const auto& cam=g.cam;float s=g.s;
        V world=location(s),mid=cam.project(world);
        if(mid.z<.31f)return;
        int radius=std::min(301,4+int(.543f*size*cam.F/mid.z+.013f*len(velocity)*cam.F/mid.z));
        if(mid.x<-radius||mid.x>cam.w+radius||mid.y<-radius||mid.y>cam.h+radius)return;
        int x0=max(0,int(mid.x)-radius),x1=min(cam.w,int(mid.x)+radius+1);
        int y0=max(0,int(mid.y)-radius),y1=min(cam.h,int(mid.y)+radius+1);
        if(y0>=y1||x0>=x1)return;
        Camera patch=cam;patch.cx-=x0;patch.cy-=y0;patch.w=x1-x0;patch.h=y1-y0;
        int count=perched()&&s<start-.113f?1:radius>31?7:radius>11?5:3;
        int aa=radius>73?1:2;
        Pic sum(patch.w,patch.h);Mask cov(patch.w,patch.h);
        float weight=1.f/(count*aa*aa);
        for(int i=0;i<count;i++){
            float delta=((i+.5f)/count-.5f)*(g.shot==TERRACE?.00831f:.01273f);
            Stage bird(patch,s+delta,g.shot,g.t,240);pose(bird,s+delta);
            Raster pixels(patch.scaled(aa));pixels.draw(bird);
            for(int y=0;y<pixels.cam.h;y++)for(int x=0;x<pixels.cam.w;x++){
                RayHit hit=pixels.image(x,y);if(!hit.id)continue;
                int a=x/aa,b=y/aa;
                float z=1/hit.iz;
                if(z>frame.z(x0+a,y0+b))continue;
                auto&mesh=bird.faces[hit.id-1];
                V n=un(mesh.a.n*(1-(hit.u+hit.v)*z)+mesh.b.n*(hit.u*z)+mesh.c.n*(hit.v*z));
                if(dot(n,cam.f)>0)n=-n;
                float mu=dot(n,w.sun);
                float light=sat(mu)+sat(-mu)*.49f;
                V radiant=mesh.m.c*(w.ambient*(.687f+.43f*n.y)+w.direct*(.083f+.884f*light));
                sum(a,b)+=radiant*weight;cov(a,b)+=weight;
            }
        }
        for(int y=0;y<patch.h;y++)for(int x=0;x<patch.w;x++)if(cov(x,y)>.0006f){
            V&dst=frame.color(x+x0,y+y0);
            dst=dst*(1-sat(cov(x,y)))+sum(x,y);
            if(cov(x,y)>.463f)frame.z(x+x0,y+y0)=min(frame.z(x+x0,y+y0),mid.z);
        }
    }
};
inline vector<Flight> flightplan(const Stage&g){
    vector<Flight> result;
    if(g.shot==TERRACE){
        capua::Plane L(V(-22.78f,24.06f,49.62f),2.755f);
        for(int i=0;i<6;i++){
            float start=26.713f+i*.167f+.061f*h(89,i);
            float heading=3.07f+i*.416f+.663f*sinf(2.17f*i+.78f);
            V p=L.at(5.319f+.31f*(i%3),-.894f+.37f*h(i,312),3.863f+.39f*i);
            V d=L.d*(6.271f+.49f*i)-L.r*heading+Y*(-1.71f+.917f*h(i,611)+.364f*sinf(i*2.624f));
            Flight bird{31+i,start,.976f+.231f*h(i,25),p,d,-L.r*(.098f+.137f*h(i,575))+Y*.061f,false};
            if(g.s>start-.46f)result.push_back(bird);
        }
    }else if(g.shot==TREE){
        // The ridge positions are measured from the same roof meshes the
        // camera sees. The first pairs sit below the mountain until a rustle
        // spreads from the court across four more groups of houses.
        struct Ridge{V a,b;};
        constexpr Ridge near[]={
            {{6.01f,18.097f,42.56f},{8.65f,18.097f,42.44f}},
            {{.858f,20.451f,56.281f},{4.902f,20.451f,56.191f}}};
        for(int i=0;i<6;i++){
            RNG r(key(i,1038));
            float start=49.511f+.107f*(i%3)+r(.02f,.188f)+.19f*(i/3);
            auto ridge=near[i/3];
            float k=r(.951f,1.151f);
            V p=mix(ridge.a,ridge.b,(i%3+.411f+r(-.069f,.104f))/3.f)+Y*(.107f*k);
            V v=V(r(-3.87f,-2.514f),r(5.414f,7.971f),r(2.17f,4.881f));
            result.push_back({331+i,start,k,p,v,V(-.341f,-.401f,.134f),false});
        }
        constexpr Ridge rows[]={
            {{20.12f,22.925f,53.41f},{19.84f,22.925f,63.f}},
            {{31.7f,21.56f,77.18f},{32.40f,21.56f,65.62f}},
            {{11.612f,23.062f,86.29f},{20.42f,23.062f,86.57f}},
            {{25.85f,24.81f,99.4f},{35.02f,24.81f,99.38f}},
            {{48.70f,25.96f,73.16f},{57.33f,25.96f,73.18f}}};
        for(int i=0;i<28;i++){
            RNG r(key(i,147));
            float start=49.394f+r(.0f,.338f)+.083f*(i/6)+.071f*(i%6);
            auto ridge=rows[i/6];
            float k=r(.824f,1.22f);
            V p=mix(ridge.a,ridge.b,(i%6+.48f+r(-.209f,.207f))/(i<24?6.f:4.f))+Y*(.107f*k);
            V v=V(r(-9.996f,-6.08f),r(4.71f,8.63f),r(.096f,4.413f));
            // Splay the inside lines at the two crossings. This preserves
            // separation even between the frame times used by the shutter.
            switch(i){
                case 12:v+=V(0,.231f,-.223f);break;
                case 14:v+=V(-.179f,-.231f,-.223f);break;
                case 15:v+=V(.179f,.231f,0);break;
                case 16:v.y-=.231f;break;
                case 19:v+=V(-.358f,-.231f,.223f);break;
                case 21:v+=V(-.537f,-.924f,-.223f);break;
                case 22:v+=V(.179f,.462f,0);break;
            }
            result.push_back({133+i,start,k,p,v,V(-.37f,-.379f,.37f),false});
        }
    }else if(g.shot==COAST){
        for(int i=0;i<11;i++){
            RNG r(key(i,678));float s=7.62f+r(-1.56f,2.84f);
            V p=V(36.93f,17.38f,-2.64f)+V(r(-26.19f,32.68f),r(-4.31f,6.11f),r(-27.17f,26.6f));
            V v=V(r(-8.21f,-5.17f),r(-.79f,1.44f),r(-1.04f,1.88f));
            Flight bird{143+i,s,r(1.39f,1.83f),p,v,V(.043f,-.0321f,-.157f),true};
            result.push_back(bird);
        }
    }
    return result;
}
inline void air(Frame&f,const Stage&g,const Weather&w){
    for(const auto& bird:flightplan(g))bird.exposure(f,g,w);
}
}
