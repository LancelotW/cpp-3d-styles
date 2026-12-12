// In addition to the dilute, ballistic flow through the court, a much
// denser basal flow overtops the edge of the table. The pressure impulse
// drives it in from the left. The ledge is a boundary flux, scaled by the
// fixed step, and the subsequent trajectory is the same gravity solve
// as all the accumulated material. The surface is free to split.
void crossCurrent(float sec){
    if(sec<.488f)return;
    auto pulse=[](float value,float rise,float peak,float stop,float end){
        return smooth(rise,peak,value)*smooth(end,stop,value);
    };
    auto admit=[&](int k,float height,float x,float z,float normal,float pale){
        if(height<.001f)return;
        float dh=height*(dt*normal/Bed::step);
        auto&c=bed.live[k];
        c.h+=dh;c.x+=dh*x;c.z+=dh*z;c.sand+=pale*dh;
        bed.impact[k]=std::min(1.f,bed.impact[k]+dh*.057f);
        received+=dh*Bed::step*Bed::step;
    };
    for(int z=3;z<Bed::D-1;z++){
        float w=Bed::point(1,z).z;
        float b=.318f*w-.217f*sinf(w*.54f);
        float side=smooth(-31.f,-12.f,w)*smooth(21.f,6.f,w);
        float age=sec-.092f-.0026f*w+.072f*sinf(b*.281f)+.028f*cosf(b*1.77f);
        float shoulder=pulse(age,.493f,.616f,.69f,.801f)*.89f;
        float surge=pulse(age,.672f,.804f,1.09f,1.361f)*4.81f;
        float bore=pulse(age,1.094f,1.196f,1.613f,2.142f)*6.71f;
        float roll=.781f+.157f*sinf(sec*18.37f+1.12f*b)+.223f*noise(b*.516f,sec*7.7f);
        float h=(shoulder+surge+bore)*(.13f+.87f*side)*roll;
        float speed=146.f+9.31f*sinf(b*.327f+sec*31.f);
        admit(2+z*Bed::W,h,speed,34.4f+16.21f*cosf(b*.761f-9.15f*age),speed,
            sat(.382f+.334f*sinf(sec*22.316f+1.37f*b)+.219f*noise(sec*17.3f,b*.67f)));
    }
    for(int i=2;i<Bed::W-2;i++){
        float x=Bed::point(i,2).x;
        float w=smooth(-42.f,-24.f,x)*smooth(19.4f,-5.f,x);
        float age=sec-.043f-.00113f*x-.049f*sinf(x*.36f)-.0132f*cosf(x*1.341f);
        float h=pulse(age,.823f,.957f,1.237f,1.396f)*1.867f+
                pulse(age,1.179f,1.382f,1.934f,2.461f)*6.88f;
        h*=.741f+.517f*noise(.141f*x,.512f*age+.375f*sinf(age*13.f));
        admit(i+2*Bed::W,w*h,54.6f,144.f,144.f,
            sat(.301f+.261f*cosf(sec*39.122f+.533f*x)+.33f*noise(sec*12.1f,x*.649f)));
    }
}
// Material actually leaving the open row becomes ballistic again. The
// underside falls away first. Some grains break loose from the upper lip.
void discharge(int n){
    for(int i=10;i<Bed::W-2;i++){
        int k=i+Bed::W*(Bed::D-2);
        auto&c=bed.live[k];
        if(c.h<.038f||c.z<.118f)continue;
        float vx=c.x/c.h,vz=c.z/c.h;
        float flow=c.z*dt*Bed::rate;
        Rand g{hash(n*323319u+i*91831u)};
        int count=std::min(20,int(.362f+g()+flow*6.13f));
        float y=bed.floor[k];
        float salt=bed.impact[k];
        for(int j=0;j<count;j++){
            auto seed=hash(g.a);
            float v=g(.071f,1.f),cap=smooth(.761f,1.f,v);
            V p=Bed::point(i,Bed::D-1)+V(g(-.254f,.248f),y+c.h*v,g(.028f,.286f));
            float r=g(.017f,.087f);
            float m=flow/(count+.001f);
            if(j%7==0)r*=1.614f;
            V vel{vx+g(-7.61f,8.71f),g(-8.413f,3.7f)+cap*(9.67f+salt*g(9.1f,28.16f)),vz+g(-6.2f,8.43f)};
            vel*=.47f+.53f*v;
            flying.push_back({p,vel,r,m,seed,0,DRAIN,0});
            launched++;
        }
    }
}
