#include "town.h"
#include <signal.h>
namespace {
float lead(float t){return 1.163f*t+1.257f*t*t-.049f*t*t*t;}
V onPath(float t,int id){
    if(wide){
        float gap=12.071f*id+2.531f*sinf(13.f*id)+1.491f*cosf(id*5.11f);
        float z=88.8f+7.691f*t-gap;
        float line=rzroad(z)-.491f+.193f*sinf(z*.124f+id*.674f);
        if(id>16)line+=ss(-134,-156,z)*float((id%3)-1)*.993f;
        return {line,ground(line,z),z};
    }
    if(take==OUTAGE){
        float m=max(0.f,t-3.868f);
        return {-.143f-.114f*m*m,0,-.91f+.65f*m*m};
    }
    float z=lead(t),x=-.338f-.667f*ss(-.3f,1.7f,t)+.658f*ss(1.82f,4.11f,t)+.183f*sinf(t*1.216f);
    if(id==1){
        float k=ss(.583f,3.581f,t);
        x=6.623f-7.017f*k+.223f*ss(3.58,5.88,t);
        z=2.559f+1.083f*sq(max(0.f,t-1.09f))+.193f*sq(max(0.f,t-3.07f));
        if(t>3)z+=.592f*sq(t-3);
    }else if(id==2){
        float k=ss(2.522f,5.603f,t);
        x=6.63f-7.086f*k+.248f*ss(5.51f,6.7f,t);
        z=9.129f+1.367f*sq(max(0.f,t-3.107f))+.552f*sq(max(0.f,t-4.13f));
    }
    return {x,ground(x,z),z};
}
// Integrate each tyre path at six subframes per exposure. The engine, armature
// and vehicle can be evaluated at any frame without retaining simulation state.
float roadTravel(float t,int id){
    constexpr int hz=144,n=hz*7;
    static float track[3][n+1]={};static bool init=false;
    if(!init){
        for(int j=0;j<3;j++){
            V p=onPath(0,j);
            for(int k=1;k<=n;k++){
                V q=onPath(k/float(hz),j);track[j][k]=track[j][k-1]+len(p-q);p=q;
            }
        }
        init=true;
    }
    float f=clamp(t*hz,0.f,float(n)-.001f);int k=int(f);
    return mix(track[id][k],track[id][k+1],f-k);
}
}
Vehicle vehicle(float t,int id){
    Vehicle c;c.id=id;c.p=onPath(t,id);V a=onPath(t-.013f,id),b=onPath(t+.013f,id);
    c.velocity=len(b-a)/.026f;c.front=unit((b-a)*V(1,0,1));
    if(take==OUTAGE)c.front=direction(-.159f-.044f*ss(3.957,4.98,t));
    if(!wide&&take==FOLLOW&&id==0)c.front=direction(-.19f+.128f*ss(.0,.78,t)+.098f*ss(1.18,2.49,t)-.071f*ss(3.29,5,t));
    if(id&&!wide){
        float tm=id==1?.563f:2.542f;
        float ang=atan2f(c.front.x,c.front.z);
        c.front=direction(mix(-1.37f,ang,ss(tm+.01f,tm+.79f,t)));
    }
    c.up=Y;c.right=cross(Y,c.front);
    c.dir=atan2f(c.front.x,c.front.z);
    const V palette[]={V(.66,.36,.051),V(.282,.048,.019),V(.423,.506,.461),V(.054,.172,.163),V(.267,.281,.282),V(.412,.199,.058),V(.081,.23,.303),V(.21,.221,.149)};
    c.yellow=palette[id%8];
    if(wide){
        c.power=1.f;c.lod=3;c.spin=c.p.z/.381f;
        if(id==16||id==18)c.power=ss(id==16?.937f:2.367f,id==16?1.184f:2.59f,t);
        return c;
    }
    c.lod=id==0?0:1;
    float start=id==0?0:id==1?.592f:2.51f;
    if(take==OUTAGE){
        float f=t*24;
        c.power=ss(69.61f,71.21f,f)*(.949f+.051f*ss(71,75,f));
        if(f>=70)c.power=max(c.power,.657f);
        c.spin=(c.p.z+.91f)*1.01526f/.381f;c.steer=-.193f+.057f*ss(3.31f,4.98f,t);
    }else{
        c.power=id==0?1.f:ss(start-(id==2?.71f:.264f),start-(id==2?.593f:.147f),t);
        c.spin=((id?0.f:.848f)+roadTravel(t,id))/.381f;
        c.steer=id==0?-.133f+.19f*ss(0,.964,t)-.053f*ss(2.8,4.19,t):.42f*(1-ss(start+1.57f,start+2.91f,t));
    }
    float sum=0;
    for(int i=0;i<4;i++){
        V q=c.world({(i%2?1.f:-1.f)*.73f,0,(i>1?1.f:-1.f)*1.115f});
        c.tyre[i]=ground(q.x,q.z)-c.p.y;
        sum+=c.tyre[i];
    }
    c.lift=sum*.25f;
    c.pitch=.212f*(c.tyre[0]+c.tyre[1]-c.tyre[2]-c.tyre[3]);
    c.roll=.286f*(c.tyre[1]+c.tyre[3]-c.tyre[0]-c.tyre[2]);
    if(take==OUTAGE){
        float age=max(0.f,t-50/24.f);
        float shake=ss(49.5f,50.51f,t*24);
        c.lift+=shake*(.007f+.021f*expf(-5.1f*age))*sinf(53.12f*age);
        c.pitch+=shake*(.0037f+.012f*expf(-3.81f*age))*sinf(39.7f*age);
        c.roll+=shake*.007f*sinf(age*39.53f+.283f);
    }else{
        float speed=ss(.009f,3.123f,c.velocity);
        c.pitch+=speed*(-.017f*gg((t-start-.456f)*1.836f)+.0051f*sinf(9.26f*t+id)+.003f*cosf(16.23f*t));
        c.roll+=speed*(.0061f*cosf(4.12f*t+id)+.0036f*sinf(9.71f*t+3.12f)-.025f*c.steer);
        c.lift+=speed*(.0064f*sinf(9.27f*t)+.0073f*cosf(7.77f*t+id));
    }return c;
}
void populate(World&w){
    int count=wide?23:take==OUTAGE?1:3;
    Set local;local.ts.reserve(40000);
    for(int i=0;i<count;i++){
        Vehicle c=vehicle(curT,i),n=vehicle(curT+min(stepT,1.f/24.f),i);
        w.cars.push_back(c);w.next.push_back(n);
        for(int k=max(0,int(c.p.z)-12+270);k<=min(549,int(c.p.z)+39+270);k++)w.lanes[k].push_back(i);
        RoverPose o;o.id=i;o.lod=c.lod;o.yellow=c.yellow;o.power=c.power;o.rotation=c.spin;o.steer=c.steer;
        if(i>0)o.roof=i%3?c.yellow*.753f:V(.465,.434,.393);
        for(int j=0;j<4;j++)o.wheelLift[j]=c.tyre[j];
        o.lift=c.lift;o.roll=c.roll;o.pitch=c.pitch;
        if(take==OUTAGE)o.gesture=ss(.364f,1.776f,curT)-ss(2.18f,3.207f,curT);
        if(take==OUTAGE)o.wiper=ss(54.5f,69.2f,curT*24)*(1-ss(73.99f,89.03f,curT*24));
        local.ts.clear();rover(local,o);
        for(auto t:local.ts){
            t.p=c.world(t.p);t.q=c.world(t.q);t.r=c.world(t.r);
            t.np=c.dirW(t.np);t.nq=c.dirW(t.nq);t.nr=c.dirW(t.nr);
            t.m.car=i;
            if(t.m.k==WINDSCREEN||t.m.k==SIDEGLASS)w.glass.ts.push_back(t);
            else w.set.ts.push_back(t);
        }
    }
    architecture(w);landscape(w);
}
Lens camera(float t){
    V p,target;float F=.76f,roll=0;
    if(take==OUTAGE){
        float q=t/5.f;
        p={-4.533f+.527f*q,1.373f-.114f*q,3.849f+.157f*q};
        target={.218f+.19f*q,1.243f+.029f*q,-.363f+.138f*q};
        F=.846f+.024f*q;roll=-.008f+.0019f*sinf(1.16f*t);
    }else if(take==FOLLOW){
        Vehicle c=vehicle(t,0);
        float a=ss(-.47,3.28,t),b=ss(2.38,6.49,t);
        float x=-4.059f-.934f*a-.996f*b;
        float z=3.291f+2.033f*a+4.31f*b;
        p=c.p+V(x,.687f+.322f*a+.61f*b+.038f*sinf(7.972f*t)+.021f*sinf(13.73f*t),z);
        target=c.p+V(.36f+.279f*a,.948f+.173f*a+.24f*b+.027f*sinf(7.77f*t),-.084f-1.641f*a-1.817f*b);
        F=.643f+.094f*b;roll=-.0051f+.0037f*sinf(t*5.11f)+.0047f*cosf(2.8f*t);
    }else{
        float q=t/6.f;
        p={-154.64f+24.18f*q,134.784f-12.937f*q,90.791f+37.14f*q};
        target={-5.64f,4.09f,8.11f+37.1f*q};
        F=.709f+.017f*q;roll=-.004f+.003f*q;
    }
    V front=unit(target-p),r=unit(cross(front,Y)),up=unit(cross(r,front));
    return Lens(p,rot(r,front,roll),rot(up,front,roll),front,W,H,F*W);
}
int main(int argc,char**argv){
    if(argc!=7)return 1;
    if(!strcmp(argv[1],"outage"))take=OUTAGE;
    else if(!strcmp(argv[1],"follow"))take=FOLLOW;
    else if(!strcmp(argv[1],"stream"))take=STREAM;
    else return 2;
    wide=take==STREAM;
    W=atoi(argv[2]);H=atoi(argv[3]);totalFrames=atoi(argv[4]);int first=atoi(argv[5]),count=atoi(argv[6]);
    if(W<64||H<32||first<0||count<0||first+count>totalFrames)return 3;
    signal(SIGPIPE,SIG_DFL);Bytes dst(W*H*3);
    for(frameNo=first;frameNo<first+count;frameNo++){
        auto start=chrono::steady_clock::now();
        stepT=(take==OUTAGE?119.f:143.f)/(24.f*max(1,totalFrames-1));
        curT=stepT*frameNo;World w;w.set.t=curT;populate(w);
        Lens l=camera(curT),n=camera(curT+min(stepT,1.f/24.f));
        expose(w,l,n,dst);
        if(fwrite(dst.data(),1,dst.size(),stdout)!=dst.size())return 4;
        if(getenv("PROFILE"))fprintf(stderr,"%d %zu triangles %.3fs\n",frameNo,w.set.ts.size(),chrono::duration<double>(chrono::steady_clock::now()-start).count());
    }return ferror(stdout)!=0;
}
