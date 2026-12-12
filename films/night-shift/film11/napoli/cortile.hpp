#pragma once
namespace salone::museum {
// In the third room, beyond the great arch, the courtyard is glimpsed
// through four casements and the old high fanlight. Thin interior glazing
// bars sit proud of the lead and cast a second line into the reveal.
inline void thermal(Brush in,float radius,float spring,float low,float luminance,bool fan){
    Mat ivory=stone().dim(1.37f),iron=metal().dim(.38f),pewter=stone().dim(.957f);
    Mat light=window(luminance);light.tag=119;
    Mat band=brass().dim(.68f);
    auto b=in.at(0,spring,0);
    float width=radius*2,deep=low-spring;
    in.solid({0,.5f*(low+spring),0},{width,spring-low,48},light);
    for(int i=0;i<42;i++){
        float a=PI*i/42,beta=PI*(i+1)/42;
        V x={cosf(a),sinf(a),0},y={cosf(beta),sinf(beta),0};
        b.s.tri(b(x*radius-Z*23),b(y*radius-Z*23),b(0,0,-23),light);
    }
    arch(b.at(0,0,-133),radius*.935f,radius+98,232,ivory,46);
    arch(b.at(0,0,-91),radius*.894f,radius*.937f,117,iron,39);
    arch(b.at(0,0,-239),radius+61,radius+113,51,pewter,39);
    arch(b.at(0,0,-271),radius+84,radius+97,21,band,39);
    in.solid({0,low-60,-125},{width+357,165,314},pewter);
    in.solid({0,low+18,-187},{width+299,41,328},ivory);
    for(int j:{-1,1}){
        b.solid({(radius+28)*j,deep*.5f,-132},{151,-deep,245},ivory);
        b.solid({(radius-72)*j,deep*.5f,-89},{58,-deep,132},iron);
        b.solid({(radius+92)*j,deep*.5f,-247},{51,-deep,52},pewter);
        b.solid({(radius+90)*j,deep*.5f,-277},{17,-deep,17},band);
        b.solid({(radius+13)*j,-7,-163},{291,98,295},ivory);
        b.solid({(radius+21)*j,-97,-139},{234,61,243},pewter);
    }
    int count=fan?4:2;
    for(int j=-count+1;j<count;j++){
        float x=radius*j/count;
        b.solid({x,deep*.5f,-56},{j%2==0?57.f:21.f,-deep,57},iron);
        if(j%2==0)b.solid({x,deep*.5f,-88},{9,-deep,26},band);
    }
    for(int j=0;j<7;j++){
        float y=deep*j/7;
        b.solid({0,y,-57},{width-44,j==0?91.f:j%3==0?58.f:22.f,67},iron);
        if(!j)b.solid({0,y,-94},{width-34,34,27},pewter);
    }
    int spokes=fan?10:6;
    for(int j=1;j<spokes;j++){
        float a=PI*j/spokes;V v(cosf(a),sinf(a),0);
        b.line(v*radius*.18f-Z*61,v*(radius*.927f)-Z*61,j%2?15.21f:20.68f,iron,6);
    }
    for(float z:{.234f,.598f})arch(b.at(0,0,-77),radius*z-20,radius*z+15,34,iron,40);
    arch(b.at(0,0,-83),.001f,radius*.199f,34,pewter,21);
    for(int j=0;j<3;j++){
        float dx=(j-1)*.621f*radius;
        b.solid({dx,deep*.889f,-94},{.601f*radius,.22f*std::abs(deep),29},metal().dim(1.8f));
    }
}
inline void arcadeInterior(Brush w){
    w.solid({0,1830,14910},{8100,7900,310},lime());
    thermal(w.at(163,0,14653),1042,941,-653,1.14f,true);
    for(int side:{-1,1})thermal(w.at(2420*side,0,14630),576,1375,-697,.701f,false);
    // A low seat and the bronze stems of a barrier give the people
    // crossing the far room a common ground line.
    for(int s:{-1,1}){
        auto seat=w.at(s*2085,floorY,12120);
        seat.bevel({0,438,0},{1693,83,493},31,paint(0x544434,K_WOOD),2);
        for(int p:{-1,1}){
            seat.solid({640.f*p,207,0},{123,414,396},stone().dim(.795f));
            seat.solid({640.f*p,42,0},{177,84,449},flint().dim(1.44f));
        }
    }
}
inline void archivolt(Brush q,float R){
    Mat pale=stone().dim(1.17f),base=flint().dim(.756f),brassline=brass().dim(.66f);
    for(float depth:{-371,-398})arch(q.at(0,0,depth),R+154,R+164,21,brassline,63);
    for(int i=1;i<=27;i++){
        float a=PI*i/28;
        auto u=q.at((R+49)*cosf(a),(R+49)*sinf(a),-375).over(roll(a));
        u.bevel({0,0,0},{69,57,38},11,pale,2);
        u.ball({-3,0,-20},{22,18,9},base,8,4);
    }
    for(int side:{-1,1}){
        auto w=q.at(side*(R+153),0,-274);
        w.solid({0,0,-58},{528,78,266},pale);
        w.solid({0,-42,-73},{479,12,248},brassline);
        w.solid({0,-113,-50},{432,104,202},base);
        for(int c=-3;c<=3;c++){
            auto h=w.at(c*55,-91,-169);
            h.bevel({0,0,0},{34,75,86},6,pale,2);
        }
        w.solid({0,-161,-121},{429,25,171},stone());
    }
}
inline void floorwork(Brush w){
    // Basalt and pale travertine run lengthwise in the polished floor.
    Mat band=paint(0x504940,K_FLOOR,.375f),stone=paint(0xab9174,K_FLOOR,.44f);
    for(int side:{-1,1}){
        w.solid({static_cast<float>(side*1130),floorY-1.468f,5238},{76,3,20100},band);
        w.solid({static_cast<float>(side*1201),floorY-1.468f,5238},{26,3,20100},stone);
        w.solid({static_cast<float>(side*1231),floorY-1.468f,5238},{18,3,20100},band);
    }
}
}
