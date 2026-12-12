#pragma once
namespace shellwork {
// The fringe consists of brittle polyolefin ligaments and fragments of wrack trapped
// in the screw starts. Their attachment and shape travel with the cap in every shot.
inline void sealDamage(Stage &g,const Mount&m,int level){
    if(level==0)return;
    RNG gen(4718);
    M broken(rgb(66,136,225),PLASTIC,71,.49f,.21f);
    M tornWhite(rgb(135,178,220),PLASTIC,72,.49f,.37f);
    for(int i=0;i<26;++i){
        float a=(i+.43f)*TAU/26+.027f*gen();
        if(a>1.31f&&a<1.56f)continue;
        V n(cosf(a),sinf(a),0),u(-sinf(a),cosf(a),0);
        float width=gen(.009f,.025f);
        V base=capPoint(a,{.466f,.072f,0});
        V p=base+u*gen(-.008f,.009f)-n*gen(.006f,.017f)+Z*gen(.015f,.045f);
        V d=u*width;
        g.quad(m.at(base-d),m.at(base+d),m.at(p+d*.52f),m.at(p-d*.86f),broken);
        g.tri(m.at(p+d*.52f),m.at(p-d*.86f),m.at(p-d*.38f+Z*.007f),tornWhite);
    }
    for(float side:{-1.f,1.f}){
        float a=side>0?1.349f:1.579f;
        V n(cosf(a),sinf(a),0),u(-sinf(a),cosf(a),0);
        for(int k=0;k<7;++k){
            CapPoint q={gen(.47f,.495f),gen(.005f,.052f),0};
            V left=capPoint(a,q,4);
            V tip=left+u*(side*gen(.009f,.035f))-n*gen(.001f,.012f)+Z*gen(-.005f,.014f);
            V edge=(Z*gen(.002f,.007f)+n*gen(.0008f,.003f));
            g.tri(m.at(left-edge),m.at(left+edge),m.at(tip),k%3?broken:tornWhite);
        }
    }
    if(level<2)return;
    // Deposits on the inside of the polypropylene ring, including iron oxide and algae.
    for(int k=0;k<19;++k){
        float a=.13f+TAU*k/19.f+gen(-.05f,.03f),spread=gen(.024f,.116f);
        float d0=gen(.082f,.154f),shade=gen();
        int count=gen.i(18)+7;
        for(int j=0;j<count;++j){
            float b=a+gen(-spread,spread),d=d0+gen(-.014f,.014f);
            V n(cosf(b),sinf(b),0);
            float r=gen(.0018f,.0078f);
            V root=capPoint(b,{.464f-r*.18f,d,0});
            fragment(g,m.at(root),-m.spin(n),m.d*r,gen(.78f,1.67f),gen,level,shade<.59f);
        }
    }
    for(int k=0;k<9;++k){
        float a=.24f+gen(-.083f,.068f)+TAU*k/9.f;
        float d0=gen(.082f,.195f);
        V n(cosf(a),sinf(a),0),u(-sinf(a),cosf(a),0);
        V origin=capPoint(a,{.466f,d0,0});
        float direction=k%2?1:-1,length=gen(.063f,.153f);
        V travel=u*(length*direction)-n*gen(.021f,.053f)+Z*gen(.033f,.099f);
        int fibres=gen.i(4)+2;
        for(int j=0;j<fibres;++j){
            V start=origin+u*gen(-.004f,.004f);
            V end=travel+u*gen(-.018f,.034f)+Z*gen(-.02f,.043f);
            float ph=gen(0,TAU);
            M alg(mix(rgb(86,50,18),rgb(106,119,68),gen()),WOOD,883,.56f,.64f);
            float radius=gen(.0008f,.0025f);
            V prev=start;
            for(int z=1;z<=8;++z){
                float s=z/8.f;
                V p=start+end*s+(-n*(.009f+.007f*sinf(ph+5.15f*s))+Z*(.016f*sinf(5.57f*s+ph)))*sinf(PI*s);
                if(level>2)g.cyl(m.at(prev),m.at(p),m.d*radius*(1-.66f*s),alg,5,-1,false);
                else g.wire(m.at(prev),m.at(p),m.d*radius*1.45f,alg);
                prev=p;
            }
        }
    }
    // Salt-caked resin along the outer edge, densest where the ring lay against the sand.
    for(int k=0;k<24;++k){
        float a=TAU*(k+.21f)/24,root=gen(.011f,.059f);
        if((a>1.26f&&a<1.61f)||(a>4.67f&&a<4.89f))continue;
        for(int j=0;j<8+gen.i(7);++j){
            float b=a+gen(-.036f,.035f);
            V n(cosf(b),sinf(b),0);
            float r=gen(.0013f,.0056f);
            V p=capPoint(b,{.498f,clip(root+gen(-.007f,.007f),.006f,.051f),0},4);
            fragment(g,m.at(p),m.spin(n),m.d*r,gen(.86f,1.52f),gen,level);
        }
    }
}
}
