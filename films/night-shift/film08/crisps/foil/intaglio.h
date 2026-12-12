#pragma once
// The crown is chased in two tones of gilt over claret. A little eight-petalled
// mark reappears from the confection. At the foot, the copperplate illustration
// gives the crisps irregular, almost translucent edges and engraved folds.
inline void Plate::crown(){
    for(float side:{-1.f,1.f}){
        save();shift(600,387);scale(side,1);
        Outline wing;
        wing.M(78,-6).C(139,23,184,5,225,-2).C(281,-12,304,8,341,26)
            .C(327,3,329,-8,350,-27).C(318,-20,273,-55,210,-43)
            .C(155,-33,140,-21,100,-49).Z();
        seal(wing,claret,depth,13);path(wing,gold,5.8f);
        Outline l;l.M(110,-33).C(149,-5,204,-45,249,-36).C(280,-33,312,-16,331,-19);
        path(l,pale,2.9f);Outline j;j.M(90,-16).C(147,15,195,-6,233,-12).Q(285,-18,325,9);
        path(j,brass,3.5f);
        Outline stem;stem.M(137,33).C(221,4,272,16,332,49).C(396,84,442,37,421,-4);
        path(stem,depth,9);path(stem,gold,4.2f);
        Outline filament;filament.M(142,24).C(220,14,234,65,293,58).C(324,54,306,19,289,40)
            .M(328,49).C(381,69,379,27,364,27).C(352,26,351,40,361,40);
        path(filament,gold,4.f);
        for(int a=0;a<9;a++){
            float t=a/8.f;
            float x=150+137*t,y=21+9*sinf(4.2f*t);oval(x,y,2.42f,2.42f,pale);
        }
        Outline sprig;sprig.M(127,-38).C(175,-74,243,-67,304,-46);path(sprig,gold,4.4f);
        for(int j=0;j<5;j++){
            float t=j/4.f;
            leaf(138+134*t,-45-15*sinf(t*2.7f),12+5*(1-t),33+9*t,.39f+t*.63f,gold,caramel);
            leaf(151+137*t,-46-14*sinf(t*2.7f),10.6f,30.f,1.65f+t*.31f,brass,pale);
        }
        scroll(304,-40,.59f,1.024f,1,pale);
        star(387,4,18,gold,4,.28f);star(181,-97,7.8f,pale,4,.29f);
        pop();
    }
    save();shift(600,388);
    Outline cap;
    cap.M(-93,-8).C(-131,-49,-142,-99,-106,-111).C(-65,-122,-45,-118,-28,-130)
        .C(-18,-138,18,-138,28,-130).C(45,-118,65,-122,106,-111)
        .C(142,-99,131,-49,93,-8).Q(0,-29,-93,-8).Z();
    seal(cap,claret,depth,15);path(cap,gold,6.6f);path(cap,pale,2.6f);
    for(float side:{-1.f,1.f}){
        save();scale(side,1);
        Outline hoop;hoop.M(10,-127).C(32,-122,58,-74,49,-37).L(68,-36)
            .C(83,-92,53,-125,10,-130).Z();
        seal(hoop,gold,caramel,3);Outline cut;cut.M(23,-126).Q(70,-98,55,-45);path(cut,pale,3.5f);
        Outline point;point.M(0,-12).L(0,-47).C(36,-20,49,-42,58,-77)
            .C(61,-38,92,-31,115,-81).L(124,-80).L(98,-10).Z();
        seal(point,gold,caramel,3);path(point,pale,1.6f);
        for(int j=0;j<8;j++){
            float a=j/7.f;
            float x=25.f+a*36.f+14.f*sinf(a*pi),y=-125+73.f*a;
            oval(x,y,3.3f,3.3f,ivory);
        }
        oval(59,-78,9,9,oxide);oval(59,-78,7,7,pale);oval(57,-80,3,3,ivory);
        oval(117,-84,9,9,brass);oval(117,-84,6.1f,6.1f,pale);
        diamond(76,-27,9,13,oxide);diamond(76,-27,6.1f,9.4f,claret);
        pop();
    }
    Outline staff;staff.M(-11,-36).L(-6,-127).L(6,-127).L(11,-36).Z();seal(staff,gold,caramel,2.6f);
    for(int j=0;j<7;j++)oval(0,-122+11*j,3.65f,3.65f,ivory);
    oval(0,-135,16,16,brass);oval(0,-135,11,11,gold);
    star(0,-154,20,pale,8,.39f);oval(0,-154,4,4,claret);
    Outline base;base.M(-101,-16).Q(0,-36,101,-16).L(91,10).Q(0,-6,-91,10).Z();
    seal(base,brass,depth,9);path(base,pale,4.8f);
    for(int i=-5;i<=5;i++){
        float x=i*16.5f,y=-13+8*sq(i*.2f);
        if(i%2){oval(x,y,4.3f,4.3f,ivory);}
        else{diamond(x,y,6,8.2f,oxide);diamond(x,y,4.4f,6.4f,enamel);}
    }
    star(0,-48,36,depth,8,.44f);star(0,-48,33,pale,8,.49f);
    star(0,-48,23,brass,8,.58f);oval(0,-48,12,12,oxide);oval(-2,-51,6,5,claret);oval(-5,-53,2.4f,2.4f,ivory);
    pop();
    // Two tipped-in corner fronds, clear of the seal.
    for(float side:{-1.f,1.f}){
        save();shift(600,176);scale(side,1);
        Outline b;b.M(324,15).C(481,18,515,44,543,177)
            .C(507,120,503,99,459,80).C(417,61,408,23,324,15).Z();
        path(b,bottle);path(b,gold,2.2f,.8f);
        scroll(373,24,1.19f,2.09f,-1,gold);
        scroll(521,110,.77f,-.24f,1,brass);
        leaf(460,48,25,71,1.42f,gold,enamel);leaf(504,82,15,42,.14f,brass,enamel);
        star(557,22,13,pale,4,.33f);star(299,24,8,gold,4,.31f);
        pop();
    }
}
inline void Plate::potatoes(){
    for(float side:{-1.f,1.f}){
        save();shift(600,1420);scale(side,1);
        // Rococo half scroll under the printed pile.
        Outline tail;tail.M(86,-35).C(206,38,319,9,419,-51).C(451,-71,464,-83,494,-86)
            .Q(460,-51,474,-23).C(408,-33,373,20,286,34)
            .C(210,47,188,95,119,63).Q(86,48,86,-35).Z();
        seal(tail,claret,depth,11);path(tail,gold,5);
        Outline bright;bright.M(128,-8).C(302,72,398,-55,468,-67);path(bright,brass,4.f);
        Outline dark;dark.M(139,53).C(193,74,220,36,283,23).C(362,7,400,-36,456,-36);path(dark,pale,2.7f);
        Outline stem;stem.M(275,4).C(349,-41,314,-114,392,-145).C(478,-178,499,-225,476,-281);
        path(stem,depth,8.8f);path(stem,gold,4.8f);
        for(int j=0;j<6;j++){
            float t=j/5.f;
            float x=340+121*t+25*sinf(t*pi),y=-90-126*t;
            leaf(x,y,16.f,46.f+14*t,-.21f-.27f*t,gold,caramel);
            leaf(x,y-6,14.7f,39+13*t,1.26f+.62f*t,brass,gold);
        }
        scroll(357,-47,1.18f,.79f,1,gold);scroll(361,-55,.82f,.44f,1,pale);
        scroll(383,32,.94f,1.66f,1,gold);
        scroll(260,65,1.37f,1.88f,1,pale);
        star(513,-142,19,gold,4,.27f);star(520,-183,9,ivory,4,.21f);

        pop();
    }
    oval(603,1372,300,79,depth,0,.66f);
    auto crisp=[&](float X,float Y,float rx,float ry,float rot,int seed,bool flute){
        save();shift(X,Y);spin(rot);scale(rx/170.f,ry/100.f);
        Rng gen(692u+seed*89);
        float wave=seed*.671f;
        auto rim=[&](float t){
            float r=1+.065f*sinf(t*3.f+wave)+.047f*cosf(4*t-.73f*wave)+.029f*sinf(t*7.2f+wave)+.013f*cosf(t*13.f-2.f*wave);
            float x=165.f*r*cosf(t);
            float y=99*r*sinf(t)-.00093f*x*x+6.f*sinf(3*t+wave);
            return V(x,y);
        };
        Outline edge;for(int j=0;j<172;j++){V e=rim(float(j)/172*2*pi);if(!j)edge.M(e.x,e.y);else edge.L(e.x,e.y);}edge.Z();
        save();shift(3,9);seal(edge,oxide,depth,15);pop();
        save();shift(1,6);seal(edge,caramel,caramel,9.4f);pop();
        seal(edge,0xf3b64e,0xffe5a0,7.f);
        save();trim(edge);
        for(int j=0;j<23;j++){
            float t=float(j)/22;
            oval(-18-17*t,-13+12*t,189-106*t,109-81*t,0xffdb85,0,.078f);
        }
        for(int j=0;j<14;j++){
            save();shift(0,-3.1f*j);path(edge,0xb95519,1.65f,.58f-.032f*j);pop();
        }
        if(flute){
            for(int j=-10;j<=10;j++){
                float x=17*j;
                Outline a;a.M(x+19,-145).C(x+7,-48,x-19,28,x+6,120);
                path(a,0xcc6f20,7.4f,.57f);save();shift(4.8f,.7f);path(a,0xffefa1,3.6f,.88f);pop();
            }
        }else{
            for(int i=0;i<22;i++){
                float y=-106+i*8.6f;
                Outline a;a.M(-209,y).C(-85,y+68,18,y+48,169,y-14);
                path(a,brass,1.3f,.58f);
            }
        }
        for(int i=0;i<170;i++){
            float x=gen(-170,170),y=gen(-108,108),r=.7f+3.85f*sq(gen());
            oval(x,y,r,r*.53f,i%3?0xae5925:0xffffb2,0,.22f+.49f*gen());
            if(i%9==0)diamond(x-1.8f,y-1.25f,1.83f,2.31f,ivory);
        }
        save();shift(3,6);path(edge,0xffeca4,4.f,.97f);pop();
        pop();
        // Curl back a narrow, translucent tip of each slice.
        if(!flute){
            Outline bend;bend.M(-144,-72).C(-114,-52,-73,-41,-26,-45)
                .C(-85,-34,-111,-41,-148,-64).Z();path(bend,0xae5322,0,.70f);
            Outline highlight;highlight.M(-144,-72).C(-107,-51,-76,-42,-29,-47);path(highlight,0xffebaa,3.4f);
        }
        pop();
    };
    crisp(-2+600,1208,170,103,-.06f,1,true);
    crisp(425,1251,163,111,.52f,4,false);
    crisp(790,1258,163,113,-.65f,5,true);
    crisp(657,1356,185,110,-.22f,6,false);
    crisp(493,1371,142,82,.45f,10,true);
    for(float side:{-1.f,1.f}){
        save();shift(600,1511);scale(side,1);
        Outline stem;stem.M(36,0).C(84,29,118,41,202,7).C(298,-31,365,45,475,-12);
        path(stem,depth,7.f);path(stem,gold,4.2f);
        for(int j=0;j<7;j++){float x=75+j*22;oval(x,30+6*sin(j*.7f+1.9f),2.71f,2.71f,pale);}
        leaf(45,1,13,44,1.4f,pale,caramel);leaf(73,16,14,49,1.54f,gold,caramel);
        scroll(219,9,.78f,.82f,1,brass);scroll(218,11,.59f,.28f,1,pale);
        star(387,29,12,gold,4,.32f);
        pop();
    }
    star(600,1515,58,depth,8,.44f);star(600,1515,54,gold,8,.44f);
    star(600,1515,43,claret,8,.45f);star(600,1515,28,pale,8,.63f);
    oval(600,1515,14,14,bottle);oval(600,1515,7,7,gold);
}
