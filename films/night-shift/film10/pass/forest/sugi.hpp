#pragma once
namespace forest {
inline Mat cryptomeria(V base){return Mat(base,.43f,.033f,.21f,V(),K_FOLIAGE);}
inline void trunk(Scene&s,V a,V b,float r1,float r2,Mat bark,int sides){
    V u=norm(b-a);
    V x=norm(cross(u,V(.34f,0,.79f))),z=cross(x,u),prev=x;
    for(int j=1;j<=sides;j++){
        float ang=TAU*j/sides;
        V next=x*cosf(ang)+z*sinf(ang);
        s.quad(a+prev*r1,a+next*r1,b+next*r2,b+prev*r2,prev,next,next,prev,bark);
        prev=next;
    }
}
inline void cedar(Scene&s,V p,float height,float r,int seed,float pruned,bool simple=false){
    V eye=s.cam.p;
    if(!s.visible(p+UP*(height*.5f),height*.63f))return;
    float dist=dist2(p,eye);
    Random random(seed);
    float theta=random(0,TAU);
    V lean=radial(theta)*random(.029f,.082f)*height;
    float live=random(.18f,.49f)+pruned;
    live=std::clamp(live,.11f,.65f);
    float breadth=(.086f+random(.038f,.138f))*height;
    float c=random(.48f,1.13f);
    Mat bark=mineral(mix(rgb(0x4c382e),rgb(0x76503b),random())*c,BARK,.49f);
    Mat needle=cryptomeria(mix(rgb(0x24463a),rgb(0x545530),random())*c);
    float range=sqrtf(dist);
    bool nearby=!simple&&range<46.f;
    V pole=UP*height+lean;
    V crown=p+pole*live;
    if(s.visible(p+pole*(.32f),height*.39f)){
        V split=p+pole*.093f,middle=p+pole*.39f;
        int count=nearby?9:5;
        if(nearby){
            trunk(s,p,split,r*1.49f,r*.946f,bark,count);
            trunk(s,split,middle,r*.945f,r*.754f,bark,count);
        }else trunk(s,p,middle,r*1.11f,r*.75f,bark,count);
        if(dist<sq(117.f))trunk(s,middle,p+pole*.83f,r*.754f,r*.214f,bark,nearby?7:4);
    }
    float rot=random(0,PI);
    int mask=2+random.index(3);
    for(int j=0;j<2;j++){
        V side=radial(rot+j*PI*.5f)*breadth*(j?.91f:1.02f);
        V top=p+pole;
        V base=crown+UP*(j?.0f:.043f*height);
        if(s.visible((top+base)*.5f,(1-live)*height*.62f+breadth))
            s.sprig(base-side,base+side,top+side,top-side,needle,2+(mask+j)%3);
    }
    if(simple||range>89.f)return;
    // Sparse whorls below the canopy give every passing trunk a distinct
    // silhouette. Broken bare twigs are physically separate from wet fans.
    float phase=random(0,TAU);
    // Thin individual branches in stages as the car moves away. The
    // whorls that remain keep their seed, angle and needle pattern.
    int liveCount=int(14.5f*smooth(89.f,66.f,range)+23.f*smooth(66.f,31.f,range));
    for(int j=0;j<liveCount;j++){
        float h=random(std::max(.1f,live-.147f),.87f),ang=phase+2.399963f*j+random(-.42f,.42f);
        V start=p+pole*h,rad=radial(ang);
        float len=breadth*random(.62f,1.22f)*(1.35f-h*.75f);
        V end=start+rad*len+UP*((h*.46f+random(-.43f,.084f))*len);
        float tilt=random(-1.1f,1.1f);
        V spread=norm(cross(rad,UP)*cosf(tilt)+UP*sinf(tilt))*(.6f*len);
        int variant=random.index(2);
        if(!s.visible((start+end)*.5f,len*.93f))continue;
        if(range<32.f+21.f*hash(j,seed,37)&&j%2==0)s.line(start,mix(start,end,.62f),.013f+len*.008f,bark,4);
        if(len>.37f)s.sprig(start-spread,end-spread,end+spread,start+spread,needle,variant);
    }
    if(!nearby)return;
    int broken=int((14+23*hash(seed,1128,3))*smooth(46.f,25.f,range));
    for(int i=0;i<broken;i++){
        Random random(hash32(uint32_t(seed)*0xabd117u+i));
        float h=random(.054f,live);
        V start=p+pole*h,rad=radial(phase+i*2.399963f);
        float l=random(.13f,.91f);
        V end=start+rad*(r+l)+UP*(l*random(-.38f,.29f));
        if(!s.visible(start,l+r+.15f))continue;
        trunk(s,start,end,random(.022f,.064f),.011f,bark,4);
        if(i%3==0)s.line(mix(start,end,.77f),end+cross(rad,UP)*(.41f*l)+UP*.036f,.012f,bark,3);
    }
    if(dist<sq(25.f)){
        for(int i=0;i<6;i++){
            float a=TAU*i/6+theta;
            trunk(s,p+pole*.082f,p+radial(a)*r*2.43f-UP*.048f,r*.35f,r*.65f,bark,5);
        }
    }
}
inline void thicket(Scene&s,V p,float h,float b,int seed,int type,int count=2){
    if(!s.visible(p+UP*(h*.5f),std::max(h,b)*.98f))return;
    Random random(seed);
    bool grass=type>=7;
    V col=grass?mix(rgb(0x595936),rgb(0x798340),random()):mix(rgb(0x344931),rgb(0x455e36),random());
    col*=random(.45f,1.21f);
    float axis=random(0,TAU);
    V top=p+radial(axis)*(h*random(-.28f,.36f))+UP*h;
    for(int j=0;j<count;j++){
        V d=radial(axis+(j*PI)/count)*b*random(.83f,1.16f);
        s.sprig(p-d,p+d,top+d,top-d,cryptomeria(col),type);
    }
}
inline void shingle(Scene&s,V p,float r,int seed,bool deep=false){
    Random q(seed);
    if(!s.visible(p,r*2.f))return;
    V dx=radial(q(0,TAU)),dz=cross(dx,UP),prev=dx;
    Mat stone=mineral(mix(rgb(0x494840),rgb(0x786c57),q()),BASALT,.41f);
    float spread=q(.61f,1.25f),rise=q(.35f,.98f);
    int ct=deep?7:5;
    V top=p+UP*(r*rise);
    for(int i=1;i<=ct;i++){
        float t=TAU*i/ct;
        V a=dx*cosf(t)+dz*(sinf(t)*spread);
        if(i!=ct)a*=q(.78f,1.23f);
        V p0=p+prev*r,p1=p+a*r;
        V q0=mix(p0,top,.52f)+prev*(r*.17f),q1=mix(p1,top,.52f)+a*(r*.17f);
        s.quad(p0-UP*r*.44f,p1-UP*r*.44f,q1,q0,stone);
        s.tri(q0,q1,top,stone);
        prev=a;
    }
}
inline void stand(Scene&s,int sta,int side){
    int root=int(hash32(uint32_t(sta)*0x1c52ab21u+uint32_t(side)*0x729880a1u));
    Random q(root);
    RidgeForm a(sta,side);
    bool face=a.ridge>.4f;
    if(a.deck>.74f)return;
    bool limit=(side>0&&(closeBend(sta)>.081f||lastGlade(sta)>.01f||between(sta,-1198,-988)))||
               (side<0&&overtake(sta)>.036f);
    for(int j=0;j<5;j++){
        float d=j==0?q(7.09f,10.8f):j==1?q(10.5f,15.4f):j==2?q(15.2f,23.4f):j==3?q(23.f,34.f):q(35.1f,57.f);
        float chain=sta+q(.09f,2.93f);
        float height=q(14.7f,26.4f)*(j==0?.88f:1.f);
        float size=q(.116f,.283f),density=q(),light=q();
        RidgeForm b(chain,side);
        if(b.width(d)<d-.1f)continue;
        if(limit)continue;
        if(side<0&&lookout(chain,d)>.36f&&(j>0||density<.81f))continue;
        if(!face&&j==0&&density<.71f)continue;
        if(!face&&j>0&&density<.32f)continue;
        if(j==0&&light<.26f)continue;
        V p=b.ground(d,-.48f);
        if(dist2(p,s.cam.p)>sq(j==4?228.f:190.f))continue;
        if(!s.visible(p+UP*(height*.5f),height*.61f))continue;
        cedar(s,p,height,size,root+295*uint32_t(j),j<2?.065f:0,j>=3);
    }
    // Regrowth and grasses grow in separate pockets. Leave the concrete
    // waterway and the polished shoulder clear under each reflector.
    bool restricted=limit&&side<0;
    for(int j=0;j<6;j++){
        Random q(hash32(uint32_t(root)+j*0x71353657u));
        float d=q(6.44f,11.66f),chain=sta+q(.0f,2.97f);
        float h=q(.47f,2.07f)*(restricted?.31f:1);
        if(limit&&d>8)continue;
        if(side>0&&between(chain,-22.f,31.f))continue;
        RidgeForm b(chain,side);V p=b.ground(d,-.141f);
        if(dist2(s.cam.p,p)>sq(104.f))continue;
        thicket(s,p,h,h*q(.49f,.93f),root+8732+j,5+(j%2),j<2?3:2);
        if(j==2&&dist2(s.cam.p,p)<sq(51.f))shingle(s,p,h*.43f,root+352,true);
    }
    if(dist2(s.cam.p,a.at(5,0))>sq(81.f))return;
    for(int j=0;j<8;j++){
        Random q(hash32(uint32_t(root)+j*0x15276441u));
        float chain=sta+q(.02f,2.97f);
        RidgeForm b(chain,side);
        if(side<0&&fabsf(chain-7.12f)<.84f)continue;
        float d=q(4.832f,5.348f);
        float height=q(.118f,.68f);
        float scatter=n2(chain*.387f,float(side),2391);
        if(scatter<.31f&&j>2)continue;
        height*=.53f+scatter*.85f;
        V p=b.at(d,.044f);
        if(!s.visible(p,height*1.67f))continue;
        thicket(s,p,height,q(.151f,.373f),root+985+j,j%4?7:8,j%3?2:1);
        if(j<3&&dist2(s.cam.p,p)<sq(17.4f))shingle(s,p,q(.031f,.146f),root+1038+j);
        if(j==3&&b.wall>1.02f){
            V top=b.wallAt(b.wall+.036f,-.23f);
            thicket(s,top,q(.34f,.79f),q(.29f,.86f),root+225,5);
        }
    }
}
} // namespace forest
