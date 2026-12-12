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
        if(a.take==ABORT){
            float drive=a.s;
            for(int d:{-1,1})for(int j=0;j<53;j++){
                float life=r(.512f,1.737f);
                float age=fr(.297f+j*.6742f+drive/life)*life;
                float birth=drive-age;
                float z=761+49.1f*(birth-2.32f);
                float t=age/life,k=r(.61f,1.66f);
                float x=d*(4.9f+r(0,7.6f)+age*r(3.6f,10.7f));
                float y=.16f+age*(1-t)*r(1.977f,7.941f);
                V p(x,y,z+age*8.7f);
                float phase=ss(.01f,.21f,t)*ss(1.02f,.33f,t);
                V color=mix(rgb(78,93,113),rgb(127,139,150),r());
                puff(p,(1.67f+t*6.93f)*k,(.21f+t*1.872f)*k,3.6f,color,phase*.123f*ss(3.07f,1.84f,birth),j+91,age*.62f);
            }
            // Blown grains cross the lens just before the operator looks up.
            for(int j=0;j<1280;j++){
                float born=r(.13f,2.94f),age=drive-born;
                float vel=r(2.1f,9.21f),life=r(.13f,.71f);
                V p={r(8.21f,15.9f)+age*vel,r(.05f,.85f)+age*(r(3.2f,8.73f)-age*8.1f),r(716,763)+r(2.83f,8.1f)*age};
                float b=r(.17f,.79f);
                if(age<0||age>life||p.y<0)continue;
                V q=cam.project(p);
                if(q.z<1)continue;
                float step=clip(cam.F/q.z*.009f,.34f,2.07f);
                int count=std::clamp(1+int(vel*.013f*cam.F/q.z),2,17);
                for(int i=0;i<count;i++){
                    int x=int(q.x+i*.691f*step),y=int(q.y-i*.251f*step);
                    if((unsigned)x>=out.w||(unsigned)y>=out.h)continue;
                    float s=ss(0,.14f,age/life)*ss(1,.73f,age/life)*sin((i+.5f)*PI/count);
                    out.color(x,y)+=V(.073f,.103f,.147f)*s*b*step;
                }
            }
        }
        if(a.take==LAND){
            float t=a.s-56/24.f;
            if(t<0)return;
            for(int d:{-1,1}){
                for(int j=0;j<45;j++){
                    float birth=r(.0f,1.04f),age=t-birth;
                    float life=r(.33f,1.47f),jump=r(.24f,.76f);
                    float speed=r(4.9f,26.f);
                    float z=84.16f+37.7f*birth-1.66f*birth*birth+speed*age;
                    V p={d*(1.854f+age*r(.43f,1.61f)),.091f+age*r(.63f,1.64f),z};
                    float shade=r(.47f,1.26f);
                    if(age<0||age>life)continue;
                    float power=ss(1,.36f,age/life)*ss(1.06f,.17f,birth);
                    puff(p,.41f+age*4.91f,.21f+age*1.74f,.69f+age*1.91f,rgb(161,173,186)*shade,power*.167f,j*59+d,age*.74f);
                }
                for(int j=0;j<14;j++){
                    float phase=fr(t*.942f+j*.7682f);
                    V p=a.ship.at({d*(1.87f+phase*.61f),.143f+.42f*phase,-.83f-phase*8.42f});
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
            V pale=mix(rgb(44,58,77),rgb(102,128,145),sat(z*.76f+.243f*t));
            out.color(x,y)=mix(out.color(x,y),pale,cover*(1-.26f*ss(.82f,.99f,a.t)));
            float transmit=1-sat(fog*.819f+extra*.211f);
            ship.color(x,y)*=transmit;ship.coverage(x,y)*=transmit;
        }
    }
};
