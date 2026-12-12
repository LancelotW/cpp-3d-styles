#pragma once
#include "march.h"

namespace staff {
namespace tribuna {
// Seat-by-seat casting. Pairs and family groups give the opening whistle
// something to interrupt. The lady with the paper sunshade and the little
// boy with the melting ice are immediately in front of their neighbours.
enum Relation { GENT, LADY, GRANDAD, AUNT, GIRL, BOY, YOUTH, DEB };
enum Fabric { SUIT, BAND, LINEN_OPEN, POLO, SHIFT, SUNDRESS, COAT, KNIT, RESORT, DUNGAREES };
enum Hairdo { WAVE, BOB, COILS, KNOT, PIXIE, BARE, SCARF, FLOPPY, BOATER, VISOR, PANAMA, KERCHIEF, CLOCHE, CAP };
enum Business { CHAT_L, CHAT_R, EAGER, PRIM, BRIM, FAN, CONE, BROWNIE, OPERA, PROGRAM, JUICE, SHADE, BAG, CROSS, LISTEN };
enum Dye { MILK, INK, CARMINE, CHAMOIS, EMERALD, SEA, CORN, APRICOT, CHOCOLATE, MINT, SKY, ORANGE, OCHRE, INDIGO, ROSE, CEDAR };
constexpr M samples[]={
    {240,231,198,LINEN},{33,53,71,WOOL},{189,54,43,LINEN},{207,168,105,LINEN},
    {29,107,91,WOOL},{36,130,143,LINEN},{238,183,51,LINEN},{244,160,106,LINEN},
    {82,51,37,WOOL},{128,190,165,LINEN},{131,176,191,LINEN},{210,89,37,LINEN},
    {174,113,49,WOOL},{52,78,115,WOOL},{205,109,101,LINEN},{139,66,40,WOOL}
};
struct Ticket {
    Relation age;Fabric cut;Hairdo hair;Business action;
    Dye coat,bottom,accent;int tint;
    int glasses=0; // 1 wire, 2 tortoiseshell, 3 dark cat's-eye
};
constexpr Ticket stalls[]={
    // First row, closest to the laps of water.
    {GRANDAD,BAND,CAP,EAGER,MILK,INK,INDIGO,0,1},
    {LADY,SHIFT,SCARF,BROWNIE,SEA,SEA,CARMINE,7},
    {GIRL,DUNGAREES,COILS,CHAT_R,CORN,CARMINE,MILK,1},
    {AUNT,SUNDRESS,FLOPPY,FAN,CARMINE,CARMINE,MILK,2,3},
    {YOUTH,POLO,WAVE,LISTEN,MINT,CHAMOIS,MILK,3},
    {GENT,LINEN_OPEN,PANAMA,PROGRAM,MILK,INDIGO,CORN,6,2},
    {LADY,SUNDRESS,KNOT,CROSS,CORN,CORN,INK,1,3},
    {BOY,BAND,VISOR,CONE,MILK,INDIGO,CARMINE,8},
    {GRANDAD,SUIT,BARE,OPERA,CHAMOIS,CHAMOIS,SEA,0},
    {DEB,KNIT,KERCHIEF,BAG,INK,MILK,CARMINE,4},
    {BOY,DUNGAREES,WAVE,CHAT_R,SKY,SEA,MILK,5},
    {AUNT,COAT,CLOCHE,CHAT_L,ROSE,INK,MILK,7,1},
    {YOUTH,LINEN_OPEN,WAVE,SHADE,MILK,EMERALD,CARMINE,10},
    // The second row. Two neighbours share an afternoon programme.
    {DEB,SUNDRESS,PIXIE,BRIM,MINT,MINT,INK,3,3},
    {GENT,SUIT,BOATER,CHAT_R,INK,MILK,APRICOT,6},
    {LADY,SUNDRESS,BOB,CHAT_L,APRICOT,APRICOT,EMERALD,1},
    {AUNT,SHIFT,COILS,PROGRAM,INDIGO,INDIGO,MILK,10,1},
    {GIRL,SHIFT,KERCHIEF,CHAT_L,MILK,SEA,CORN,6},
    {GRANDAD,LINEN_OPEN,PANAMA,PRIM,SKY,CHOCOLATE,INDIGO,3,2},
    {LADY,COAT,SCARF,BAG,MILK,CARMINE,SEA,11,3},
    {GENT,POLO,WAVE,EAGER,CARMINE,MILK,INK,9},
    {YOUTH,BAND,CAP,JUICE,MILK,INK,INDIGO,5},
    {DEB,SHIFT,FLOPPY,BRIM,SEA,SEA,CORN,1},
    {GENT,SUIT,BARE,CHAT_R,CHOCOLATE,CHOCOLATE,APRICOT,8,1},
    {LADY,SUNDRESS,KNOT,CHAT_L,CORN,OCHRE,MILK,6},
    // Another family behind the bandmaster, two children behind a lady in a red cloche.
    {GENT,LINEN_OPEN,WAVE,BROWNIE,APRICOT,CHAMOIS,INK,9},
    {LADY,COAT,CLOCHE,BAG,SEA,INK,MILK,7,2},
    {YOUTH,RESORT,WAVE,CHAT_R,CARMINE,CHAMOIS,MILK,5},
    {DEB,SUNDRESS,BOB,JUICE,MILK,MILK,CARMINE,11,3},
    {AUNT,SHIFT,FLOPPY,FAN,EMERALD,EMERALD,CORN,3},
    {GIRL,BAND,COILS,CHAT_R,APRICOT,INK,MILK,4},
    {BOY,POLO,CAP,CHAT_L,INK,CHAMOIS,CARMINE,7},
    {GRANDAD,SUIT,PANAMA,EAGER,MILK,MILK,CEDAR,2,2},
    {GENT,RESORT,WAVE,CROSS,SEA,INK,CHAMOIS,5},
    {LADY,SUNDRESS,PIXIE,PROGRAM,CARMINE,CARMINE,SKY,6},
    {GRANDAD,KNIT,BARE,OPERA,OCHRE,CHOCOLATE,INK,8},
    {LADY,COAT,CLOCHE,PRIM,MINT,INDIGO,MILK,4,3},
    {DEB,BAND,KNOT,SHADE,INK,MILK,MILK,11},
    // Upper promenade.
    {GRANDAD,POLO,BOATER,SHADE,CORN,EMERALD,INK,5},
    {AUNT,SUNDRESS,SCARF,PRIM,INDIGO,INDIGO,CARMINE,3,2},
    {GIRL,SHIFT,BOB,CONE,CARMINE,CARMINE,CORN,6},
    {GENT,SUIT,PANAMA,EAGER,CHAMOIS,CHOCOLATE,INDIGO,0},
    {YOUTH,RESORT,COILS,BROWNIE,SEA,MILK,CORN,4},
    {DEB,KNIT,FLOPPY,FAN,ROSE,MILK,CARMINE,8,3},
    {LADY,SHIFT,BOB,CHAT_R,MINT,MINT,INK,1},
    {GENT,LINEN_OPEN,BARE,CHAT_L,MILK,INK,ORANGE,10,1},
    {AUNT,COAT,KERCHIEF,PRIM,APRICOT,CARMINE,CHAMOIS,6},
    {GENT,BAND,CAP,LISTEN,MILK,INDIGO,CARMINE,8},
    {YOUTH,LINEN_OPEN,WAVE,EAGER,SKY,CHOCOLATE,MILK,9,2},
    {DEB,SUNDRESS,FLOPPY,BRIM,CARMINE,INK,CORN,7,3}
};
static_assert(sizeof(stalls)/sizeof(*stalls)==50);
inline int count(int row){return row%2?12:13;}
inline int number(int row,int seat){return row/2*25+(row%2?13:0)+seat;}
inline V reserved(int row,int seat){
    return {((seat-(count(row)-1)*.5f)*.557f),.16f+.30f*row,11.50f+.81f*row+.146f};
}
inline bool invitation(const Cue& c,V p,V size){
    V q=p-c.eye;
    auto border=[&](V plane){
        return dot(plane,q)+abs(plane.x)*size.x+abs(plane.y)*size.y+abs(plane.z)*size.z>=-.001f;
    };
    V w=c.forward*(.5f*c.w/max(c.focal,1.f)),h=c.forward*(.5f*c.h/max(c.focal,1.f));
    return border(w+c.right)&&border(w-c.right)&&border(h+c.up)&&border(h-c.up);
}
struct Spectator {
    const Cue& c;
    int row,seat,id;Ticket who;
    V point;
    Carve k;
    bool lady,child,aged,dress;
    float g,w,phase,yaw,bend,headYaw,headLift,look,habit,focus,frolic;
    Frame hips,jacket;
    Head h;
    M coat,cloth,trim,skin,hair;

    explicit Spectator(const Cue& cue,int row,int seat,Carve lod):c(cue),row(row),seat(seat),
        id(number(row,seat)),who(stalls[id]),point(reserved(row,seat)),k(lod),
        hips(),jacket(),h{lod,Frame(),complexion(who.tint),{}}{
        auto age=who.age;
        lady=age==LADY||age==AUNT||age==GIRL||age==DEB;
        child=age==GIRL||age==BOY;aged=age==GRANDAD||age==AUNT;
        dress=who.cut==SHIFT||who.cut==SUNDRESS||who.cut==COAT||(lady&&who.cut==KNIT);
        phase=speck(id,70)*tau;
        g=(child?.645f:lady?.905f:.971f)+speck(id,9)*(child?.114f:.107f);
        w=(child?.641f:lady?.784f:.914f)+speck(id,75)*(child?.08f:.135f)+(aged?.068f:0);
        skin=h.p.base;
        coat=samples[who.coat];cloth=samples[who.bottom];trim=samples[who.accent];
        constexpr M shades[]={{45,32,26,HAIR},{86,49,30,HAIR},{149,74,33,HAIR},
                    {206,152,70,HAIR},{92,62,46,HAIR},{65,47,41,HAIR},{44,29,23,HAIR}};
        hair=aged?M(175,156,129,HAIR)*(1-.31f*speck(id,17)):shades[(id*5+3)%7];
        if(who.tint==4||who.tint==9)hair=M(47,33,27,HAIR);
        h.p.hair=hair;
        h.p.scale=(child?.719f:lady?.835f:.876f)+speck(id,312)*.076f;
        h.p.breadth=(lady?.97f:1.f)+.108f*(speck(id,9)-.5f);
        h.p.length=child?.872f:lerp(.904f,1.029f,speck(id,43));
        h.p.jaw=child?.922f:lady?.854f+.065f*speck(id,89):.95f+.14f*speck(id,82);
        h.p.youth=child?1.f:age==DEB?.51f:age==YOUTH?.38f:lady?.27f:.0f;
        h.p.age=aged?.93f:child?.14f:.40f+.31f*speck(id,61);
        h.p.hook=child?.399f:lady?.593f+speck(id,64)*.28f:.72f+speck(id,12)*.41f;
        h.p.cheeks=child?1.32f:aged?.885f:1.01f;
        act();
    }
    V body(float x,float y,float z)const{return jacket(x*w,y*g,z*g);}
    V lap(float x,float y,float z)const{return hips(x*w,y*g,z*g);}
    void act(){
        float t=c.pose,eyes=c.t;
        auto job=who.action;
        // A small delay across and up the rows. The entire bank of heads
        // catches the sound within ten frames, with the front corner first.
        float delay=.053f+.025f*row+.016f*(3.36f-point.x)+.143f*speck(id,54);
        float heads=sstep(5.27f+delay,5.64f+delay,t);
        float listen=sstep(5.20f+delay,5.38f+delay,eyes);
        float dive1=span(5.18f,5.30f,10.50f,12.33f,t);
        float dive2=span(16.69f+delay,17.43f+delay,20.93f,21.84f,t);
        float last=span(29.f,34.f,52.96f,55.81f,t);
        float splash=span(9.87f+delay,10.19f+delay,10.52f,10.92f,t)
                     +span(20.18f+delay,20.41f+delay,20.83f,21.22f,t);
        float supervisor=span(60.27f+delay,60.66f+delay,63.62f,65.03f+delay,t);
        float watching=span(63.66f+delay,64.52f+delay,72.46f,73.25f,t);
        float catchup=span(58.7f+.34f*row,59.73f+.32f*row,60.39f,61.07f,t);
        float interest=(id%7==3?.25f:id%5==2?.58f:1.f);
        look=sat(heads*dive1+dive2+last);
        focus=sat(interest*(supervisor+watching+catchup));
        float f=dive2>.5f?sstep(18.625f,20.25f,t-delay*.43f):sstep(8.50f,10.f,t-delay*.43f);
        f*=1-last;
        V target=V(-9.2f+2.43f*f,10.96f-10.67f*f,0);
        if(t>51.f&&t<55.f)target=V(-15.45f,10.4f-(t-51)*.69f,0);
        auto sight=[&](V a){
            V v=a-(point+Y*(.45f+.71f*g));
            return V(atan2f(v.x,-v.z)/deg,atan2f(v.y,sqrtf(v.x*v.x+v.z*v.z))/deg,0);
        };
        V diving=sight(target);
        V walk=sight(route(t-.12f*delay)+Y*1.56f);
        V guard=sight({3.85f,1.83f,9.18f});
        V other=mix(walk,guard,supervisor);
        float chat=(job==CHAT_L?-1.f:job==CHAT_R?1.f:0.f);
        float nod=sinf(t*2.9f+phase)*.83f;
        float casual=chat!=0?chat*(56.f+3.1f*nod):-15.f+speck(id,180)*21.f+2.5f*nod;
        float idleAngle=chat!=0?(child?14.f:-5.2f):job==PROGRAM?-22.f:job==CONE?-9.f:1.2f+3.f*nod;
        headYaw=lerp(lerp(casual,diving.x*.941f,look),other.x*.872f,focus);
        headLift=lerp(lerp(idleAngle,diving.y*.947f,look),other.y*.82f,focus);
        float settle=span(5.51f+delay,5.66f+delay,5.69f+delay,5.89f+delay,t);
        headLift+=.69f*nod+1.1f*splash+settle*(1.41f+speck(id,36)*1.99f);
        headYaw-=settle*(.96f+speck(id,29)*1.64f);
        headYaw=sat(headYaw,-76,76);
        float tilt=lerp(-7.f,6.f,speck(id,82))*(1-.46f*look)+.46f*nod;
        yaw=lerp(-7.4f+12.03f*speck(id,48)+chat*14,diving.x*.39f,look);
        yaw=lerp(yaw,other.x*.30f,focus);
        float eager=job==EAGER?1:job==SHADE?.67f:job==PROGRAM?.64f:.20f;
        float reset=span(5.23f+delay,5.60f+delay,8.6f,9.57f,t);
        bend=-3.2f-10.3f*eager+reset*6.1f+look*1.33f-3.4f*splash-.47f*nod;
        float lean=chat*5.7f*(1-sat(look+focus))+3.5f*sinf(phase);
        hips=Frame(point+Y*(.443f+.073f*g)+X*((speck(id,5)-.5f)*.023f),-2.f+14.f*(speck(id,12)-.5f));
        jacket=Frame(hips.p,yaw,bend,lean);
        float baseH=aged?.603f:child?.625f:.652f;
        V pivot=body(.001f,baseH-.071f,.033f);
        Frame q(pivot,headYaw,headLift,tilt);
        h.q=q.at(q(0,.072f*g,.018f*g));
        float blink=lerp(child?.052f:.143f,1.f,bell(part(.295f*eyes+phase/tau),.431f,.0184f));
        float flick=(listen-heads)*dive1;
        h.e={sat(-.1f-.68f*flick+.14f*chat+focus*.08f,-.94f,.94f),
             sat(.27f*look+.68f*flick-.41f*(job==PROGRAM)*(1-look),-1,1),blink,
             .09f+.31f*flick+.15f*focus,.053f,0,.02f,child?.56f:.19f+.21f*chat};
        // Fans stop half folded at the first whistle. Other jobs have
        // their own intervals; a row is never driven by one loop.
        frolic=(.5f+.5f*sinf(t*(5.76f+.43f*speck(id,8))+phase))*(1-.91f*look-.52f*focus);
        habit=1.f;
        if(job==SHADE||job==BRIM)habit=sat(look+.87f*focus,.09f,1.f);
        if(job==OPERA||job==BROWNIE){
            float reach=5.37f+delay+.113f*speck(id,83);
            float lift=sstep(reach,reach+.43f+.063f*speck(id,31),t);
            habit=sat(look*lift+.66f*focus-.16f*splash);
        }
        if(job==JUICE||job==CONE)habit=span(3.32f+phase*.141f,3.82f+phase*.141f,4.63f+phase*.09f,5.16f+phase*.046f,t)
                                    +span(62.91f+phase*.135f,63.54f+phase*.135f,64.70f+phase*.047f,65.15f+.12f*phase,t);
    }
    bool close()const{return c.shot==stage::LIDO&&c.t>=5.f;}
    V clothPoint(float a,float y,float margin=0)const;
    void faceAndHair()const;
    void dressTop()const;
    void legs()const;
    V knee(float side)const;
    void hands(int side,V point,V orient)const;
    void business()const;
    void show()const{legs();dressTop();faceAndHair();business();}
};
} // namespace tribuna
} // namespace staff
