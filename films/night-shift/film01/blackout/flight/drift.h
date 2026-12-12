#pragma once
struct Haze{
    Frame&out;const Camera&cam;const Action&a;
    void puff(V p,float rx,float ry,float dz,V col,float strength,int seed,float drift){
        V q=cam.project(p);
        if(q.z<1.03f||strength<.0001f)return;
        float r=cam.F*rx/q.z,h=cam.F*ry/q.z;
        if(r<.39f||h<.39f)return;
        int x0=max(0,int(q.x-r)),x1=min(out.w-1,int(q.x+r)),y0=max(0,int(q.y-h)),y1=min(out.h-1,int(q.y+h));
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
            float u=(x+.5f-q.x)/r,v=(y+.5f-q.y)/h,b=1-u*u-v*v;
            if(b<=0)continue;
            float z=out.z(x,y);
            if(z>0&&z<q.z-dz)continue;
            float layer=(z<=0?1:ss(q.z-dz,q.z+.1f,z));
            float n=noise(3.78f*u+drift,3.63f*v,seed);
            float n2=noise(7.75f*u+drift*1.23f+1.3f*n,9.22f*v,seed+37);
            float amount=strength*sq(b)*(.17f+1.37f*n+.56f*n2)*layer;
            out.color(x,y)=mix(out.color(x,y),col,sat(amount));
        }
    }
    void snow(){
        RNG r(4717);
        if(a.take==LAND){
            float t=(a.frame-Rescue::mains)/24.f;
            if(t<0)return;
            for(int d:{-1,1}){
                for(int j=0;j<45;j++){
                    float birth=r(.0f,1.04f),age=t-birth;
                    float life=r(.33f,1.47f),jump=r(.24f,.76f);
                    float speed=r(4.9f,26.f);
                    float hit=Rescue::axle(0)+birth;
                    float z=Rescue::downstrip(hit)-.854f+speed*age;
                    V p={.3f*cosf(.81f*hit)+d*(1.796f+age*r(.43f,1.61f)),.051f+age*r(.63f,1.64f),z};
                    float shade=r(.47f,1.26f);
                    if(age<0||age>life)continue;
                    float power=ss(1,.36f,age/life)*ss(1.06f,.17f,birth);
                    puff(p,.41f+age*4.91f,.21f+age*1.74f,.69f+age*1.91f,rgb(161,173,186)*shade,power*.167f,j*59+d,age*.74f);
                }
                for(int j=0;j<14;j++){
                    float phase=fr(t*.942f+j*.7682f);
                    V p=a.ship.at(a.hub(d));
                    p+=V{d*phase*.61f,.0f,-phase*8.42f};
                    p.y=.072f+.42f*phase;
                    float alpha=ss(.0f,.18f,t)*ss(4.8f,1.84f,t)*ss(1,.1f,phase);
                    puff(p,.41f+phase*2.33f,.201f+phase*.515f,1,rgb(143,156,168),.172f*alpha,j*99+d,t*.59f);
                }
            }
        }
    }
    void ridgeCloud(Frame&ship){
        int w=cam.w,h=cam.h;
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V ray=cam.ray(x+.5f,y+.5f);
            V v=cam.p+ray*48;
            float u=(v.z+v.x*.49f)*.043f,r=v.y*.117f;
            float low=fb(u,r,17),high=fb(u*3.1f+low*1.81f,r*2.42f+low,31);
            float z=low*.71f+.29f*high;
            float s=x*1.f/w,t=y*1.f/h;
            float arrive=a.t-.645f+(s-.5f)*.096f+(t-.5f)*.107f+(z-.5f)*.258f;
            float fog=ss(-.158f,.068f,arrive)*ss(1.41f,.91f,a.t);
            float extra=ss(.01f,.082f,arrive);
            float band=ss(-.409f,.41f,t+(z-.5f)*.96f);
            float cover=fog*(.51f+.354f*band)+.11f*ss(.01f,.51f,a.t)*z;
            float rolls=fb(u*4.97f+z*2.6f,r*4.32f+low*1.72f,407);
            float crest=fb(u*8.61f+rolls*1.4f,r*11.1f+low*1.61f,873);
            float volume=sat((z-.4f)*.83f+(rolls-.37f)*.92f+(crest-.39f)*.397f+.39f*t+.063f);
            V pale=mix(rgb(10,18,30),rgb(40,59,73),volume);
            cover*=.696f+.291f*ss(.21f,.719f,rolls);
            out.color(x,y)=mix(out.color(x,y),pale,cover*(1-.26f*ss(.82f,.99f,a.t)));
            float transmit=1-sat(fog*.819f+extra*.211f);
            ship.color(x,y)*=transmit;ship.coverage(x,y)*=transmit;
        }
    }
};
