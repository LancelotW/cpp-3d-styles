#pragma once
namespace forest {
struct Panel {
    Scene& s;
    V o,r,u,n;
    V p(float x,float y,float z=0)const{return o+r*x+u*y+n*z;}
    void quad(float x0,float x1,float y0,float y1,float z,Mat m){
        s.quad(p(x0,y0,z),p(x1,y0,z),p(x1,y1,z),p(x0,y1,z),m);
    }
    void stripe(float x0,float y0,float x1,float y1,float z,float half,Mat m){
        V a=p(x0,y0,z),b=p(x1,y1,z),side=norm(cross(n,b-a))*half;
        s.quad(a-side,a+side,b+side,b-side,m);
    }
    void chevron(float shift,float z,float h,int dir,Mat m){
        V a=p(shift+dir*(-.105f),h,z),b=p(shift+dir*.041f,h,z);
        V c=p(shift+dir*.219f,0,z),d=p(shift+dir*.073f,0,z);
        V e=p(shift+dir*(-.105f),-h,z),f=p(shift+dir*.041f,-h,z);
        s.quad(a,b,c,d,m);s.quad(d,c,f,e,m);
    }
    void roundel(){
        const Mat white=marker(rgb(0xebece1)),red=marker(rgb(0xe62922)),blue=marker(rgb(0x173373),false);
        const Mat rim=painted(rgb(0x626960),STEEL);
        disc(s,p(0,0,-.018f),r*.349f,u*.349f,rim,32);
        disc(s,o,r*.348f,u*.348f,white,32);
        ring(s,p(0,0,.001f),r*.335f,u*.335f,.797f,red,32);
        stripe(-.084f,-.156f,-.084f,.166f,.003f,.0206f,blue);
        stripe(-.203f,-.038f,-.1f,.164f,.003f,.02f,blue);
        stripe(-.216f,-.04f,-.032f,-.04f,.003f,.019f,blue);
        V c=p(.105f,0,.003f);
        ring(s,c,r*.094f,u*.167f,.65f,blue,24);
        // Back of a stamped sign, both cruciform clamps and fasteners.
        for(float dy:{-.144f,.144f}){
            s.box(p(0,dy,-.03f),r*.263f,u*.014f,n*.012f,rim);
            for(float dx:{-.196f,.196f})disc(s,p(dx,dy,.004f),r*.007f,u*.007f,rim,6);
        }
    }
    void hazard(int dir){
        const Mat yellow=marker(rgb(0xffbb1c)),dark=marker(rgb(0x151c1a),false);
        const Mat rim=painted(rgb(0x8b9086),STEEL);
        auto plate=[&](float radius,float z,Mat m){
            s.quad(p(-radius,0,z),p(0,radius,z),p(radius,0,z),p(0,-radius,z),m);
        };
        plate(.559f,-.012f,rim);plate(.555f,0,yellow);plate(.533f,.002f,dark);plate(.5f,.004f,yellow);
        stripe(-.103f*dir,-.26f,-.103f*dir,.03f,.006f,.043f,dark);
        V arc=p(.027f*dir,.03f,.006f);
        for(int i=0;i<10;i++){
            float a=(PI*.5f)*i/10.f,b=(PI*.5f)*(i+1)/10.f;
            V m=u*sinf(a)-r*(dir*cosf(a)),q=u*sinf(b)-r*(dir*cosf(b));
            s.quad(arc+m*.087f,arc+m*.173f,arc+q*.173f,arc+q*.087f,dark);
        }
        stripe(.026f*dir,.16f,.131f*dir,.16f,.006f,.043f,dark);
        s.tri(p(.119f*dir,.057f,.006f),p(.267f*dir,.16f,.006f),p(.119f*dir,.263f,.006f),dark);
        for(float dy:{-.138f,.138f})s.box(p(0,dy,-.024f),r*.277f,u*.017f,n*.016f,rim);
    }
    void arrow(int dir){
        const Mat white=marker(rgb(0xf3eece)),red=marker(rgb(0xf03613)*1.18f),rim=painted(rgb(0x73796f),STEEL);
        s.box(p(0,0,-.013f),r*.431f,u*.298f,n*.012f,rim);
        quad(-.423f,.423f,-.29f,.29f,0,white);
        chevron(-.21f,.0028f,.248f,dir,red);chevron(.156f,.0028f,.248f,dir,red);
        for(float dy:{-.167f,.167f})s.box(p(0,dy,-.039f),r*.366f,u*.017f,n*.012f,rim);
        for(int j:{-1,1})for(int k:{-1,1})disc(s,p(.39f*j,.248f*k,.003f),r*.008f,u*.008f,rim,6);
    }
    void convex(){
        Mat orange=painted(rgb(0xd75618),ENAMEL,.28f,.16f,.56f);
        Mat dark=painted(rgb(0x282e30),FERRO,.39f,.24f,.24f);
        Mat glass=Mat(V(.22f,.28f,.286f),.105f,.87f,.37f,V(),K_CHROME);
        s.line(p(0,0,-.217f),p(0,0,-.04f),.036f,dark,7);
        disc(s,p(0,0,-.046f),r*.437f,u*.437f,orange,32);
        ring(s,o,r*.44f,u*.44f,.89f,orange,32);
        ring(s,p(0,0,.002f),r*.403f,u*.403f,.959f,dark,32);
        for(int j=0;j<32;j++){
            float a=TAU*j/32,b=TAU*(j+1)/32;
            V A=r*cosf(a)+u*sinf(a),B=r*cosf(b)+u*sinf(b);
            s.quad(o+A*.44f,o+B*.44f,o+B*.44f-n*.049f,o+A*.44f-n*.049f,orange);
            if(sinf(a)>-.15f){
                V aa=o+A*.439f,bb=o+B*.439f;
                s.quad(aa,bb,bb+n*(.155f*sinf(b)+.03f),aa+n*(.155f*sinf(a)+.03f),orange);
            }
            for(int i=0;i<5;i++){
                float r1=(i/5.f),r2=((i+1)/5.f);
                auto pos=[&](V a,float d){return o+a*(.393f*d)+n*(.065f*(1-d*d)+.003f);};
                auto nor=[&](V a,float d){return norm(n+a*(.315f*d));};
                s.quad(pos(A,r1),pos(A,r2),pos(B,r2),pos(B,r1),
                    nor(A,r1),nor(A,r2),nor(B,r2),nor(B,r1),glass);
            }
        }
        s.box(p(0,-.562f,-.08f),r*.159f,u*.067f,n*.013f,orange);
        quad(-.132f,.132f,-.612f,-.51f,-.065f,marker(rgb(0xdad9cb)));
    }
};
inline void notice(Scene&s,float sta,int side,int type,int direction=1){
    Road q=road(sta);
    V f=norm(q.f-UP*q.f.y),r=q.r;
    float yaw=type==0?.635f:type==3?.76f:.22f;
    V n=norm(-f*cosf(yaw)-r*(sinf(yaw)*side)),R=cross(n,UP);
    float h=type==0?1.336f:type==1?2.034f:type==2?2.055f:2.42f;
    V root=q.point(side*(type==0?4.939f:5.038f),-.026f);
    V p=root+UP*h;
    if(!s.visible(p,2.f))return;
    const Mat steel=painted(rgb(0x939b94),POLE,.45f,.44f,.41f);
    const Mat orange=painted(rgb(0xe37327),POLE,.36f,.13f,.49f);
    s.line(root,p+UP*.162f,type==3?.059f:.039f,type==3?orange:steel,7);
    s.box(root+UP*.136f,q.r*.115f,UP*.16f,q.f*.115f,mineral(rgb(0x777973),CURB));
    if(type==3){
        for(int i=0;i<5;i++){
            V p=root+UP*(.39f+.088f*i);
            s.line(p,p+UP*.042f,.061f,painted(rgb(0xe5dfd3),ENAMEL),8);
        }
    }
    Panel a{s,p+n*(type==3?.218f:.092f),R,UP,n};
    if(type==0)a.arrow(direction);
    else if(type==1)a.roundel();
    else if(type==2)a.hazard(direction);
    else a.convex();
}
inline void signs(Scene&s,float station){
    // Direct the approaching car through the longer blind bends.
    for(float pos:{-1597.f,-1147.f,-749.f,-367.f,-112.f}){
        if(fabsf(station-pos)<293)notice(s,pos,-1,1);
    }
    for(float pos:{-1579.f,-1461.f,-1199.f,-879.f,-732.f,-373.f}){
        if(fabsf(station-pos)<284)notice(s,pos,-1,2,(pos==-1461||pos==-732||pos==-1199)?1:-1);
    }
    for(float pos:{-1533.f,-1520.f,-1507.f,-1494.f,-1481.f,-1351.f,-1336.f,-1321.f,-1306.f,
                   -313.f,-292.f,-271.f,-250.f,-229.f,-208.f,-187.f}){
        if(fabsf(station-pos)<293)notice(s,pos,1,0,-1);
    }
    for(float pos:{-1423.f,-1410.f,-1397.f,-1384.f,-1371.f,-701.f,-688.f,-675.f,-662.f,-649.f,-636.f,-623.f,-610.f}){
        if(fabsf(station-pos)<289)notice(s,pos,-1,0,1);
    }
    for(float pos:{-1559.f,-921.f,-708.f,-310.f,38.f}){
        if(fabsf(station-pos)<177)notice(s,pos,pos==-708.f?-1:1,3);
    }
}
} // namespace forest
