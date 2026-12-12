#pragma once
// The view over the bakery compresses the opening of the summit and the
// spread at the head of the column. The bodies nearest the rock climb,
// turn out and return to the gullies. Higher ones are caught in the wind.
// Distances in the model are metres. The clock is dramatic film time.
inline float rise(float age){
    float x=max(0.f,age-4.25f);
    float jet=min(age,4.25f)+1.463f*(1.f-expf(-x/1.463f));
    return 1443.f+719.f*jet;
}
inline void upheaval(Bank& v,float s){
    // Separate trains in the turbulent transition from the high speed
    // jet to the slower, much wider buoyant column. Birth order is fixed
    // so pressure waves travel up the column even under a random seek.
    float first=ss(-.048f,.369f,s);
    for(int j=0;j<69;j++){
        float birth=.149f*j,age=s-birth;
        if(age<-.081f)break;
        age=max(0.f,age);
        RNG rnd(39198u+U(j)*17113u);
        float seed=rnd(-.28f,.31f);
        float turn=rnd(-.61f,.71f);
        float phi=j*2.39996f+turn;
        float angle=.686f*age+phi;
        float dir=cosf(angle),cross=sinf(angle);
        float choke=.5f+.5f*cosf(3.88f*birth-.243f);
        float pulse=.33f*choke+.096f*sinf(birth*1.83f);
        float vent=ss(.15f,3.95f,birth);
        float crown=ss(2.9f,5.81f,age);
        float y=rise(age)+48.f*dir+85.f*crown*seed;
        float x=980.f+age*(32.f+21.19f*age)+53.f*cosf(age*1.31f)+46.f*dir*age;
        float z=6540.f+47.f*age+14.f*age*cross+163.f*crown*seed;
        float turnup=ss(0.f,2.26f,age);
        float width=(126.f+104.f*vent+44.f*choke+89.f*age+17.861f*sq(min(age,3.8f)))
                   *(.89f+.13f*turnup+.241f*pulse+.14f*seed);
        float root=.9f+.43f*vent;
        V core(x,y,z);
        V size(width*.873f,width*(1.398f-.65f*crown),width*.838f);
        float amount=(j==0?first:ss(-.08f,.34f,age));
        amount*=ss(j%4==0?7.1f:5.98f,4.83f,age);
        if(amount<=.0001f)continue;
        v.ball(core,size,.172f+.16f*cosf(phi),.091f*cross,amount);
        // A coarser outside stream shears away from the core. In the
        // open sectors we see narrow reverse curls inside the dark tube.
        V out(cosf(phi+.24f*age),0,sinf(phi+.24f*age));
        V edge=core+out*(width*(.771f+.093f*dir+.163f*pulse));
        edge.y-=width*(.05f+.392f*cross);
        V r=size*V(.495f,.791f,.533f)*(.773f+.411f*choke);
        float roll=.813f*age+.527f*phi;
        knot(v,edge,r,8191+j,roll,.162f+out.x*.37f,.29f*out.z,4,amount*.928f);
        if(j%3!=1&&age<5.23f){
            V c=core-out*(.733f*width)+Y*(width*(.036f+.443f*dir));
            V u=r*V(.629f,.893f,.686f)*root;
            knot(v,c,u,3071+j,roll*.761f,-.39f*out.x,-.21f*out.z,4,amount*.779f*ss(5.22f,4.43f,age));
        }
    }
    // Fine oblique jets from the opening vent are outrun by the core.
    // Their rise and descent make a fractured, live base to the column.
    for(int i=0;i<17;i++){
        RNG g(149093u+U(i)*192391u);
        float angle=(i+g(-.27f,.35f))*TAU/17.f;
        float birth=g(.03f,1.65f);
        float u=s-birth;if(u<=0.f)continue;
        float a=ss(0.f,.741f,u);
        float wave=.729f+.262f*sin(u*g(1.48f,2.05f)+i);
        float speed=g(.89f,1.67f);
        float turn=angle+.074f*sinf(.98f*s+i);
        V dir(cosf(turn),0,sinf(turn));
        float top=(430.f+371.f*wave)*a*speed;
        float tilt=g(.19f,.593f);
        V c=V(980.f,1424.f+top*.44f,6550.f)+dir*(831.f*tilt*a*(.375f+.52f*wave));
        V r(108.f+109.f*wave,top*.552f,148.f+103.f*wave);
        v.ball(c,r,dir.x*tilt,dir.z*tilt,a*.882f);
        if(i%3!=0){
            V crown=c+Y*top*.407f+dir*(top*.49f*tilt);
            knot(v,crown,r*V(.719f,.449f,.695f),36037+i,u*.937f,.17f*dir.x,.21f*dir.z,4,.88f*a);
        }
    }
}
inline void slopesOfAsh(Bank& v,float s){
    // The ejected material that loses buoyancy spreads along the relief.
    // A few currents accelerate down the near face while others stall at
    // a spur. Finite knots, not a growing ring, travel over the summit.
    for(int i=0;i<28;i++){
        RNG g(94197u+U(i)*11177u);
        float start=g(.11f,3.49f);
        if(i%5==0)start*=.31f;
        float age=s-start;if(age<=0)continue;
        float a=(i+g(-.39f,.39f))*(TAU/28.f);
        float step=g(.87f,1.25f);
        float maximum=g(917.f,1987.f);
        if(i==16||i==25)maximum=2360.f;
        if(i%6==4)maximum*=.58f;
        float side=g(-.361f,.307f);
        float lane=g(.977f,1.62f);
        float rough=g(.791f,1.132f);
        float spread=ss(.14f,.91f,age);
        int count=7;
        for(int k=0;k<count;k++){
            float u=age-.723f*k;
            if(u<0.f)break;
            float run=1.f-expf(-.237f*u*step);
            float back=1.f-.077f*k;
            float d=maximum*run*back;
            float turn=a+side*run+.081f*cosf(1.63f*u+.095f*k);
            float p=sin(1.27f*u+.09f*k+i*1.89f),q=cosf(1.64f*u+.271f*i);
            float dx=cosf(turn),dz=sinf(turn);
            float x=987.f+dx*d+58.f*p,z=6550.f+dz*d+47.f*q;
            float rock=slopes().at(x,z);
            float r=rough*(164.f+88.f*run+35.f*p+15.f*k);
            float lift=.284f+.124f*q;
            V c(x,rock+lift*r,z),size(r*lane,r*(.641f-.046f*k+.185f*p),r*.888f);
            float w=ss(.02f,.848f,u)*spread*(.813f+.089f*p);
            if(k<2)knot(v,c,size,17729+i*37+k,.93f*u+i,.23f*dx,.07f*dz,5,w);
            else v.ball(c,size,.26f*dx,.14f*dz,w);
            if(k==0){
                V q=c-Y*.314f*r+V(dx,0,dz)*r*.811f;
                v.ball(q,size*V(.814f,.571f,.719f),.24f*dx,.35f*dz,w*.769f);
            }
        }
    }
}
inline void slipFaces(Bank& v,float s){
    // Branches of the settling apron, channelled by the near spurs. A
    // given parcel rises a little above ground, scours the crest and
    // forms a brief turbulent lip in the lee before the next overtakes it.
    constexpr float directions[]={-1.31f,-.976f,-.83f,-.55f,-.134f,.111f,.37f,.751f,.923f,1.278f};
    int id=0;
    for(float angle:directions){
        RNG r(513927u+U(++id)*374621u);
        float age=s-r(.492f,2.81f);
        if(age<=.01f)continue;
        float reach=r(1814.f,2797.f);
        float pivot=r(-.298f,.24f);
        float speed=r(.838f,1.29f);
        float width=r(108.f,246.f);
        float strength=r(.674f,.936f);
        for(int i=0;i<9;i++){
            float a=age-.587f*i;
            if(a<0.f)break;
            float x=1.f-expf(-max(.0f,a-.166f)*(.207f*speed));
            float alpha=angle+pivot*x+.037f*sinf(.91f*a+.671f*id);
            float travel=(reach*x+97.f)*(1.f-.052f*i);
            V p=V(980,0,6550)+V(sinf(alpha),0,-cosf(alpha))*travel;
            float phase=1.37f*a+.612f*id+.61f*i;
            float rad=width*(.91f+.22f*cosf(phase)+.29f*x);
            float h=rad*(.63f+.153f*sinf(phase));
            p.y=slopes().at(p.x,p.z)+h*(.41f+.25f*sinf(phase+.19f));
            float mass=ss(.0f,.84f,a)*strength*ss(1.f,.71f,x);
            V sz(rad*1.228f,h,rad*1.26f);
            if(i==0||i==3)knot(v,p,sz,61197+id*32+i,phase*.7f,.08f,.341f,4,mass);
            else v.ball(p,sz,-.079f,.361f,mass);
        }
    }
}
inline void umbrella(Bank& v,float s){
    // The leading mass reaches its maximum rise. Expansion at the level
    // of buoyant equilibrium is much faster in the prevailing wind. Each
    // limb opens in its own time and carries its own recirculating rim.
    for(int j=0;j<39;j++){
        RNG g(57783u+U(j)*221971u);
        bool inner=j>=24;
        float birth=inner?g(.18f,1.83f):g(.017f,1.16f);
        float age=s-birth;
        float power=ss(1.97f,3.47f,age);
        if(power<=0)continue;
        float expand=ss(2.86f,9.21f,age);
        float wind=ss(2.13f,8.85f,s);
        float rim=ss(4.21f,8.71f,age);
        float tilt=g(-.334f,.223f);
        float a=(j+g(-.36f,.19f))*TAU/24.f+tilt*expand;
        float dx=cosf(a),dz=sinf(a);
        float radial=inner?g(.25f,.672f):g(.764f,1.051f);
        float reach=(281.f+4591.f*expand)*radial;
        float bx=996.f+117.f*min(5.48f,s)+566.f*wind;
        float x=bx+dx*reach*(.894f+.157f*max(0.f,dx));
        float z=6530.f+dz*reach*.513f+179.f*wind+dx*reach*.037f;
        float phase=g(0,TAU);
        float roll=age*g(.649f,.937f)+phase;
        float overshoot=g(-446.f,449.f)-531.f*radial+.124f*(z-6630.f);
        float y=rise(age)+expand*overshoot;
        y+=132.f*sin(roll)*power+174.f*power-191.f*rim*dx;
        float width=(349.f+278.f*power+688.f*expand)*g(.784f,1.152f);
        V size(width*1.13f,width*(g(.716f,.967f)-.179f*radial),width*.681f);
        V core(x,y,z);
        knot(v,core,size,13193+j,.84f*roll,.241f*dx+tilt,.179f*dz,8,power);
        // Behind the rim, a broader and flatter feed keeps the high
        // canopy contiguous without filling all its undercut chambers.
        if(!inner){
            V parent=mix(V(bx,rise(age)+193.f,6610.f),core,.577f);
            v.ball(parent,size*V(1.43f,.752f,1.183f),.169f*dx,.181f*dz,power);
        }
        if(inner||rim<.001f)continue;
        // Separate falling folds on the underside with different ages
        // and thicknesses. Their tips shear into narrowing curtains.
        float droop=g(.482f,1.127f)+.149f*cosf(.788f*age+phase);
        V foot=core+V(size.x*.213f*dx,-size.y*droop,size.z*.119f*dz);
        V rimSize=size*V(.716f,.753f,.635f);
        knot(v,foot,rimSize,55999+j,-.59f*roll,-.613f*dx,-.34f*dz,6,.872f*rim);
        if(j%3!=0){
            for(int k=0;k<4;k++){
                float t=phase+.57f*k;
                float length=(343.f+611.f*rim)*(.39f+.66f*abs(cosf(t+.632f*age)));
                V extent(g(.142f,.35f)*width,length*.74f,width*g(.207f,.371f));
                V lift=foot+V(cosf(t)*width*.43f,-.53f*length+91.f*sinf(age),sinf(t)*width*.33f);
                v.ball(lift,extent,-.36f-.279f*dx,-.317f*dz,rim*g(.368f,.781f));
            }
        }
    }
    float riseTop=rise(s);
    for(int j=0;j<11;j++){
        RNG g(662837u+U(j)*5717u);
        float a=2.39996f*j;
        float u=ss(3.34f,7.23f,s-g(0.f,.86f));
        if(u<=.0002f)continue;
        float turn=.694f*s+j;
        V p(1380.f+686.f*u+cosf(a)*u*911.f,riseTop+(619.f+295.f*sinf(turn))*u,
              6490.f+sin(a)*819.f*u+173.f*u);
        V r(1226.f,1099.f,887.f);r*=.644f+.37f*u+.128f*cosf(1.313f*j+.913f);
        knot(v,p,r,89033+j,.584f*turn,.17f,.136f,7,.973f*u);
    }
}
inline void pine(Bank& v){
    float s=v.clock-.369f;
    if(s<-.048f)return;
    upheaval(v,s);
    slopesOfAsh(v,s);
    slipFaces(v,s);
    umbrella(v,s);
}
