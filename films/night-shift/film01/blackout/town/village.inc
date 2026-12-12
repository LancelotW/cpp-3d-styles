// The high street. Lanes share the sinuous contours of the waterfront road.
// Warm windows are oil lights, deliberately rare during the power cut.
static void clothesline(Set&s,V p,V u,V d,Rnd&r){
    for(int i:{-1,1}){
        V q=p+u*(i*2.43f);q.y=ground(q.x,q.z);
        s.cyl(q-Y*.34f,q+Y*1.841f,.056f,weathered,5);
    }
    for(int j=0;j<2;j++){
        V a=p-u*2.45f+d*(j*.284f)+Y*1.715f,b=a+u*4.9f;
        s.cable(a,(a+b)*.5f-Y*.38f,b,.019f,wire,7,3);
        for(int i=0;i<4;i++){
            V q=a+u*r(.528f,4.451f)-Y*.137f;
            M cloth(renderColours[r.i(9)]*.573f,FABRIC);
            s.quad(q,q+u*.411f,q+u*.431f-Y*.66f+d*.34f,q-Y*.56f+d*.21f,cloth);
        }
    }
}
void annex(Set&s,V p,V u,V d,float w,float length,Rnd&r){
    p.y=ground(p.x,p.z);
    float h=r(1.932f,2.8f);
    M paint(renderColours[r.i(9)]*.783f,CLADDING,.172f,2);
    s.box(p+Y*(h*.5f-.319f),u*w,d*length,Y*(h+.691f),paint);
    s.box(p+Y*(h+.231f),u*(w+.473f),d*(length+.3f)+Y*.514f,Y*.24f,M(V(.076,.078,.081),ROOFING,.156f,.628f));
    V front=p+d*(length*.5f+.014f)+Y*1.016f;
    s.surf(front,u*(w*.383f),Y*.943f,ash);
    s.surf(front+d*.023f,u*.045f,Y*.927f,lead);
    for(int k:{-1,1}){
        V side=p+u*((w*.5f+.03f)*k)+Y*1.123f;
        s.surf(side,d*(length*.241f),Y*.393f,white);
        s.surf(side+u*(.012f*k),d*(length*.223f),Y*.331f,M(V(.071,.111,.13),COLDGLASS));
    }
}
void chapel(Set&s,float x,float z,float yaw){
    V p(x,ground(x,z),z),u=direction(yaw),d=cross(u,Y);
    House h(s,x,z,yaw,7.116f,15.68f,4.62f,4.16f,651,3,false);
    h.paint=M(V(.605,.592,.501),CLADDING,.144f,3);
    h.roof=M(V(.059,.067,.071),ROOFING,.131f,.635f);
    h.build();
    V a=p+d*7.406f;
    s.box(a+Y*4.541f,u*3.814f,d*3.689f,Y*10.641f,h.paint);
    for(int i=0;i<4;i++){
        V f=rot(d,Y,i*PI*.5f),g=cross(f,Y);
        V q=a+f*1.914f+Y*8.168f;
        s.surf(q,g*.937f,Y*1.014f,ash);
        for(int j=0;j<6;j++)s.box(q+f*.093f+Y*(-.874f+j*.318f),f*.147f,g*1.908f,Y*.15f,lead);
        s.tri(a+(f+g)*2.213f+Y*9.939f,a+(f-g)*2.213f+Y*9.939f,a+Y*17.312f,h.roof);
        for(int j=0;j<4;j++){
            V b=p+u*(i<2?3.594f:-3.594f)+d*(-5.68f+j*3.271f)+Y*2.488f;
            if(i%2)continue;
            s.surf(b,d*.71f,Y*1.419f,ash);
            s.surf(b+u*(i==0?.016f:-.016f),d*.574f,Y*1.28f,M(V(.047,.072,.081),COLDGLASS));
        }
    }
    s.box(a+Y*9.891f,u*4.418f,d*4.493f,Y*.283f,iron);
    s.line(a+Y*16.21f,a+Y*19.167f,.064f,iron);
    s.line(a+Y*18.449f-u*.576f,a+Y*18.449f+u*.576f,.056f,iron);
    for(int i=0;i<2;i++)for(int j=0;j<9;j++){
        V q=p+u*(i?5.44f:-5.43f)+d*(j*1.79f-7.4f);
        q.y=ground(q.x,q.z);
        s.box(q+Y*.337f,u*.54f,d*.211f,Y*.774f,lead);
    }
}
void breakwater(Set&s,float z){
    Rnd r(9899);
    float x=coast(z);
    V p(x-.228f,-2.038f,z);
    V q=p;
    for(int i=0;i<34;i++){
        V v=p+V(i*1.97f,0,i*.314f+max(0,i-21)*2.119f);
        if(i){
            V d=unit(v-q),u=cross(Y,d);
            s.box((v+q)*.5f-Y*.667f,v-q,u*3.161f,Y*1.963f,ash);
            s.box((v+q)*.5f+Y*.362f,v-q,u*2.992f,Y*.17f,M(V(.326,.381,.391),STONE));
            for(int j=0;j<6;j++){
                V a=mix(q,v,r())+u*(r(1.31f,2.74f)*(j%2?1.f:-1.f));
                s.ell(a-Y*r(.413f,1.211f),{r(.537f,1.106f),r(.719f,1.389f),r(.561f,1.26f)},M(V(.061,.067,.062),STONE),5);
            }
        }
        q=v;
    }
    for(int i=0;i<4;i++){
        V a=q+Y*(i*1.491f+.331f);
        s.cyl(a,a+Y*1.494f,1.112f-i*.139f,i%2?rust:white,9,.973f-i*.139f);
    }
    s.cyl(q+Y*6.26f,q+Y*6.398f,1.217f,tar,8);
    s.cyl(q+Y*6.37f,q+Y*7.592f,.591f,M(V(.103,.119,.109),COLDGLASS),8);
    s.cyl(q+Y*7.594f,q+Y*8.08f,.887f,rust,8,.109f);
    for(int j=0;j<5;j++){
        float u=j*10.337f;
        boat(s,p+V(13+u,-1.083f,9.037f+j*1.847f),1.768f+r(-.61f,.77f),r(6.439f,9.037f),431+j);
    }
}
void waterfront(Set&s){
    Rnd r(7316);
    // Mooring cleats, crane, net loft and a raised boardwalk along the quay.
    float z=-42.971f,x=coast(z)-1.681f;
    V wharf(x,-1.141f,z);
    V quay(x-5.34f,ground(x-5.34f,z)+.37f,z);
    s.beam(quay,wharf+X*2.511f+Y*.371f,5.07f,.42f,weathered,Y);
    for(int i=0;i<7;i++){
        V a=wharf+Z*(i*4.06f-12.09f)+X*12.351f;
        s.line(a-Y*2.27f,a+Y*.449f,.147f,lead,6);
    }
    s.box(wharf+X*6.09f,{13.4f,.556f,25.41f},ash);
    for(int i=0;i<13;i++){
        V a=wharf+X*12.433f+Z*(i*1.936f-11.501f);
        s.cyl(a-Y*3.141f,a+Y*.73f,.237f,ash,6);
        s.cyl(a+Y*.742f,a+Y*.803f,.251f,snowpack,6);
        if(i%2)s.hoop(a+X*.356f-Y*.23f,Z,Y,.377f,.099f,tar,9,4);
    }
    for(int j=0;j<9;j++){
        V q=wharf+X*r(3.37f,8.462f)+Z*r(-10.786f,10.325f);
        s.box(q+Y*.614f,{1.22f,1.319f,1.473f},j%2?rust:weathered);
        s.box(q+Y*1.299f,{1.268f,.102f,1.508f},snowpack);
    }
    V a=wharf+X*8.33f+Z*6.53f;
    s.cyl(a,a+Y*4.81f,.4f,iron,6,.322f);
    V b=a+Y*8.681f+X*6.981f;
    s.beam(a+Y*3.638f,b,.377f,.551f,rust);
    s.line(b,a+Y*6.016f-X*1.741f,.053f,iron);
    s.line(b,b-Y*5.691f,.027f,iron);
    s.box(a+Y*4.127f-X*.574f,{2.845f,1.587f,1.443f},rust);
    s.box(a+Y*4.282f-X*.574f,{2.897f,.682f,1.521f},ash);
    boat(s,wharf+V(16.435f,-1.98f,4.07f),.041f,14.11f,1039);
    boat(s,wharf+V(15.44f,-1.98f,-8.21f),-.053f,8.127f,2846);
    // A line of inshore net buoys, placed on a loose catenary.
    for(int i=0;i<24;i++){
        float f=i/23.f;
        V q=wharf+V(37.42f+12.17f*sinf(f*PI),-1.881f,-7.38f+68.5f*f);
        s.ell(q,{.337,.354,.337},i%4?white:rust,5);
    }
}
void upperTown(Set&s){
    Rnd r(92028);
    for(int row=0;row<5;row++)for(int i=0;i<36;i++){
        float z=-197.f+i*11.924f+row*1.634f+r(-1.294f,1.36f);
        float u=row==0?-13.421f:row==1?backroad(z)-8.333f:row==2?backroad(z)-18.62f:row==3?highroad(z)-9.117f:highroad(z)-22.3f;
        if(laneLink(u,z)<6.023f||r()<.144f||row==0&&i%2==0||row>2&&r()<.227f)continue;
        if(abs(z-49.8f)<14.41f&&row>=1&&row<=2)continue;
        float x=rzroad(z)+u+r(-.983f,.927f);
        float yaw=atanf(.5f*(rzroad(z+1.f)-rzroad(z-1.f)))+r(-.274f,.256f);
        if(row==1||row==3)yaw+=PI;
        V d=direction(yaw),e=cross(d,Y);
        float w=r(4.339f,7.231f),h=r(5.379f,8.721f);
        House house(s,x,z,yaw,w,h,r(2.592f,3.704f),r(1.796f,3.192f),1378+row*141+i,r.i(9),false);
        house.build();
        if(r()<.51f)annex(s,house.p-d*(w*.58f+1.338f)+e*r(-.91f,.868f),d,e,r(2.345f,3.244f),r(3.32f,4.42f),r);
        if(r()<.17f)clothesline(s,house.p+e*(h*.5f+2.141f),d,e,r);
        if(r()<.51f){
            V a=house.p+e*(h*.5f+1.78f)-d*(w*.54f);
            V b=a+d*(w*1.13f);
            a.y=ground(a.x,a.z);b.y=ground(b.x,b.z);
            s.beam(a+Y*.272f,b+Y*.272f,.438f,.611f,ash);
            s.beam(a+Y*.523f,b+Y*.523f,.093f,.649f,snowpack);
        }
    }
    float z=49.8f,x=rzroad(z)+backroad(z)-12.391f;
    chapel(s,x,z,.159f);
    breakwater(s,-93.726f);
    waterfront(s);
}
