#pragma once
// A timber fishing village running along the break in the shore shelf. Cabins face the lanes.
float quayLine(float z){
    return -368.f-79.f*(noise(z*.0027f,3,261)-.44f)-36.f*(fb(z*.00571f,8,452)-.5f);
}
float laneX(float z,int j){
    return quayLine(z)-j*(42.f+11.f*noise(z*.00163f,j*.01f,67))+10.f*(noise(z*.012f,2*j,61)-.5f);
}
float terraceAt(float x,float z){
    float d=coastEdge(z)-x;
    float ground=waterY+1.4f+9.7f*ss(-2.97f,18.f,d)+d*.103f;
    if(d<0)return max(-28.f,waterY+1.4f+d*.568f);
    float land=(fb(x*.0041f,z*.00562f,384)-.461f);
    float toe=(fb(x*.027f,z*.017f,634)-.5f);
    return ground+ss(6.f,120.f,d)*(land*49.f+toe*3.84f)+ss(0,11.f,d)*1.1f;
}
struct HarbourWorks{
    Stage&g;bool lit;
    M planks=M(rgb(77,64,54)),tar=M(rgb(38,43,47)),pale=M(rgb(161,171,169)),chill=M(rgb(106,117,121));
    void schooner(V base,float yaw,float S,int seed){
        Axis axis(base,yaw);Unit u{g,axis};RNG r(seed);
        V paint=r.test(.37f)?rgb(79,116,122):r.test(.56f)?rgb(167,60,43):rgb(181,156,97);
        M paintm(paint);
        auto p=[&](float d,float j,int k){
            float t=j/9.f;
            float x=1.59f*d*(.831f+.272f*sinf(t*3.73f)-.806f*ss(.682f,1,t));
            float y=k==0?-.127f:1.1f+.477f*ss(.53f,1,t);
            return V(x*(k?1:.79f),y,t*10.04f-5.12f)*S;
        };
        for(int i=0;i<9;i++){
            for(float d:{-1,1}){
                V a=p(d,i,0),b=p(d,i+1,0),c=p(d,i+1,1),d1=p(d,i,1);
                u.quad(a,b,c,d1,paintm);u.line(c,d1,.153f,pale);
            }
            u.quad(p(1,i,1),p(1,i+1,1),p(-1,i+1,1),p(-1,i,1),tar);
        }
        u.box(V(0,1.836f,.813f)*S,V(2.51f,1.7f,3.31f)*S,pale);
        u.box(V(0,2.332f,.813f)*S,V(2.56f,.463f,3.36f)*S,tar);
        u.box(V(0,2.763f,.81f)*S,V(2.89f,.211f,3.73f)*S,chill);
        u.line(V(0,1.1f,-2.14f)*S,V(0,6.59f,-2.13f)*S,.097f,tar);
        u.line(V(0,5.93f,-2.14f)*S,V(0,1.63f,4.85f)*S,.033f,tar);
        u.line(V(0,5.29f,-2.14f)*S,V(0,1.62f,-4.91f)*S,.038f,chill);
        if(lit&&r.test(.689f))u.dotlight(V(0,6.644f,-2.14f)*S,V(1,.594f,.311f)*11,.117f,1.1f);
    }
    void pier(float z,int i){
        RNG r(97394+i);
        float length=r(38,81);
        float x=coastEdge(z)-17.f;
        float y=waterY+r(3.4f,4.7f),width=r(3.31f,5.79f);
        g.box({x+length*.5f,y,z},{length,.63f,width},planks);
        float sid=(r()>.5f?1:-1);
        if(r.test(.74f))g.box({x+length-3,y,z+sid*6.4f},{6.f,.643f,16.7f},planks);
        for(float s:{-1,1})for(float k=1;k<length;k+=r(4.22f,7.19f)){
            V p={x+k,y+.417f,z+s*(.5f*width-.19f)};
            g.cyl(p-Y*6.14f,p,.21f,tar,6);
            if(s>0)g.wire(p-Y*2.1f,p-Z*(s*width)+Y*.174f,.218f,tar);
            if(r.test(.36f))g.box(p+Y*.421f,V(.813f,1.03f,.794f),planks);
        }
        for(int i=0;i<3;i++)if(r.test(.626f)){
            float l=18.f+i*(length-24.f)/3;
            schooner({x+l,waterY,z-sid*(width*.5f+r(2.08f,3.61f))},PI*.5f+r(-.126f,.126f),r(.74f,1.19f),r.word());
        }
        V p(x+length-1.23f,y,z-.41f*width);
        g.cyl(p,p+Y*4.732f,.097f,tar,6);
        g.wire(p+Y*4.632f,p+Y*4.9f+X*.836f,.064f,tar);
        if(lit)g.spot(p+Y*4.832f+X*.861f,V(1,.49f,.163f)*19,.196f,.53f);
    }
    void boulder(V p,V s,int seed){
        RNG r(seed);
        V q[7],up[7];
        float a=r(),h=r(.23f,.6f);
        for(int j=0;j<7;j++){
            float t=a+j*TAU/7;
            q[j]=p+V(s.x*cosf(t),-s.y*.2f,s.z*sinf(t))*r(.813f,1.17f);
            up[j]=p+(q[j]-p)*h+Y*s.y*r(.69f,1.17f);
        }
        M basalt(rgb(47,51,58));
        for(int j=0;j<7;j++){
            int k=(j+1)%7;
            g.quad(q[j],q[k],up[k],up[j],basalt);
            g.tri(up[j],up[k],p+Y*s.y*1.107f,(p.y>waterY+1||s.y>2.58f)?chill:basalt);
        }
    }
    void coast(){
        auto point=[](float z,float d){float x=coastEdge(z)-d;return V(x,terraceAt(x,z),z);};
        for(int j=0;j<835;j++){
            float z=-3600.f+j*5.78f;
            if(!g.visible({-595,31,z},462))continue;
            auto d=[](int i){return i<12?-19.f+3.43f*i:22.16f+(i-12)*8.37f;};
            V p=point(z,d(0)),s=point(z+5.78f,d(0));
            for(int i=0;i<107;i++){
                V q=point(z,d(i+1)),r=point(z+5.78f,d(i+1));
                g.quadUV(p,q,r,s,M(rgb(58,67,74),CLIFF,71),d(i),z,d(i+1)-d(i),5.78f);
                p=q;s=r;
            }
            RNG r(45293+j);
            float x=coastEdge(z),rough=.29f+noise(z*.0127f,3.54f,88)*1.41f;
            for(int k=0;k<3;k++){
                float q=r(-5.751f,10.f)*rough;
                float b=r(.98f,3.841f)*rough;
                V p=point(z+r(-2.87f,2.87f),q);
                p.y=max(waterY-.33f,p.y-.841f);
                boulder(p,{b*r(.693f,1.67f),b*r(.64f,1.31f),b*.81f},r.word());
            }
            if(r.test(.13f))boulder({x+r(11,69),waterY-.41f,z},{r(1.34f,5.82f),r(.7f,3.1f),r(1.56f,6.37f)},r.word());
            if(j%17==3&&r.test(.69f))pier(z,j);
            if(j%11==7&&r.test(.43f))schooner({x+r(41,136),waterY,z},r(.118f,2.67f),r(.82f,1.81f),r.word());
        }
    }
    static V lanePt(int lane,float z,float dx,float height=.264f){
        float x=laneX(z,lane)+dx;
        return {x,terraceAt(x,z)+height,z};
    }
    void street(){
        for(int j=0;j<6;j++){
            V last;bool have=false;
            for(int k=0;k<812;k++){
                float z=-3410.f+k*5.57f;
                V p=lanePt(j,z,0);
                if(!g.visible(p,61.f)||p.x>coastEdge(z)-11.f||(j>0&&noise(z*.00162f,j*1.41f,519)<.236f+.056f*j)){have=false;continue;}
                V a=lanePt(j,z,-3.38f),b=lanePt(j,z,3.38f),c=lanePt(j,z+5.57f,3.38f),d=lanePt(j,z+5.57f,-3.38f);
                M stone(rgb(53,59,68));
                g.quad(a,b,c,d,stone);g.wire(a+Y*.026f,d+Y*.026f,.362f,chill);
                g.wire(b+Y*.029f,c+Y*.029f,.491f,chill);
                if((k+j*3)%27==0&&j<5){
                    V last=p;
                    for(int r=1;r<=9;r++){
                        float t=r/9.f,x=mix(p.x,laneX(z+11.14f,j+1),t);
                        V q(x,terraceAt(x,z+11.14f*t)+.263f,z+11.14f*t);
                        g.quad(last-Z*2.23f,q-Z*2.23f,q+Z*2.23f,last+Z*2.23f,stone);last=q;
                    }
                }
                if(k%6==0){
                    V o=lanePt(j,z,3.726f,-.053f),t=o+Y*(6.77f+.41f*h(j,k));
                    g.wire(o,t,.158f,tar);g.wire(t-X*.72f,t+X*.72f,.13f,tar);
                    if(have){
                        g.cable(last,t,1.076f,.038f,tar,7);
                        g.cable(last+X*.62f,t+X*.62f,1.186f,.036f,tar,7);
                    }
                    have=true;last=t;
                    if(j==0||h(j,k,193)>.271f){
                        V lamp=t-X*1.52f-Y*.417f;
                        g.wire(t-Y*.906f,lamp,.068f,tar);
                        g.box(lamp,{.667f,.239f,.32f},chill);
                        if(lit){
                            g.spot(lamp-Y*.149f,V(1,.466f,.162f)*32,.201f,.43f);
                            for(int r=0;r<11;r++){
                                float a1=TAU*r/11.f,a2=TAU*(r+1)/11.f;
                                V q=lanePt(j,z,.71f,.376f);
                                g.tri(q,q+horizon(a1)*3.3f,q+horizon(a2)*3.3f,M(V(0),LIGHT,0,0,0,V(.165f,.074f,.022f)*.61f));
                            }
                        }
                    }
                }
            }
        }
    }
    void drive(V p,V q,float width,int seed){
        RNG r(seed);
        V v=un(q-p),edge=un(cross(Y,v))*width*.5f;
        g.quad(p-edge,p+edge,q+edge,q-edge,M(rgb(62,67,73)));
        if(r.test(.61f)){
            V s=p+edge*2.57f,a=q+edge*2.57f;
            for(int j=0;j<6;j++){
                V o=mix(s,a,j/5.f);g.wire(o-Y*.51f,o+Y*.96f,.122f,planks);
            }
            for(float h:{.39f,.856f})g.wire(s+Y*h,a+Y*h,.124f,planks);
        }
        if(r.test(.44f)){
            V c=mix(p,q,.44f)+Y*.532f;V z=un(cross(Y,v));
            g.block(c,z*1.81f,Y*1.04f,v*4.12f,M(rgb(76,68,57)));
            g.block(c+Y*.63f,z*1.63f,Y*.677f,v*2.57f,chill);
        }
    }
};
