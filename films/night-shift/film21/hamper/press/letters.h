#pragma once
// Two hand-cut alphabets on the same frame. The B has unequal bowls, the
// joins in the N splay towards the baseline, and the crossbars ride high.
// The cuts in the feet are intentional, like a lettering brush being lifted.
namespace stella {
struct Cut{float advance;const char*s;};
Cut display(char c){
 switch(c){
  case 'B':return {116,
   "M3 1 L54 -1 C94 -3 108 13 108 38 C108 57 100 68 85 74 C105 79 114 94 114 115 "
   "C114 148 94 161 59 161 L2 160 Z M42 27 L42 63 L49 63 C65 63 69 55 69 44 C69 33 64 27 51 27Z "
   "M42 87 L42 133 L53 133 C67 133 73 124 73 110 C73 97 68 87 51 87Z"};
  case 'E':return {101,"M3 0 L99 0 96 31 41 31 41 62 86 61 85 91 42 91 42 129 101 128 96 160 2 160 Z"};
  case 'L':return {93,"M4 0 L45 -1 42 127 94 125 91 160 2 160Z"};
  case 'I':return {50,"M3 1 L46 -1 45 159 3 161Z"};
  case 'N':return {122,
    "M2 2 L42 -1 84 91 Q81 61 82 39 L82 1 118 -1 116 160 79 161 35 68 Q39 94 38 119 L38 159 3 161 Z"};
  case 'S':return {112,
    "M95 49 C87 38 75 28 60 28 C48 28 42 33 42 41 C42 49 48 55 69 65 "
    "C94 76 110 87 110 113 C110 145 89 163 54 163 C29 163 10 153 0 139 L16 109 "
    "C25 123 39 133 55 133 C65 133 71 127 71 119 C71 109 65 105 44 95 "
    "C18 84 4 71 4 48 C4 16 25 -3 59 -3 C82 -3 97 5 109 17Z"};
  case 'T':return {113,"M1 2 L114 -1 111 31 75 31 74 160 36 161 37 32 0 33Z"};
  case 'H':return {112,"M3 0 L41 -1 41 62 72 61 73 1 110 -1 109 160 71 161 72 92 40 93 40 159 3 161Z"};
  case 'F':return {98,"M3 1 L97 0 94 31 40 31 41 67 83 66 80 96 40 96 39 159 3 161Z"};
  case 'Y':return {116,"M0 1 L41 -1 60 62 80 1 118 0 77 97 76 159 36 161 37 97Z"};
  case 'G':return {119,
    "M113 49 L78 56 C77 38 71 26 59 26 C44 26 39 42 39 80 C39 120 45 134 60 134 "
    "Q71 134 77 129 L77 101 57 101 57 75 113 73 112 147 Q91 163 60 163 "
    "C21 163 1 135 1 82 C1 26 22 -3 60 -3 Q106 -3 113 49Z"};
  case ' ':return {45,nullptr};
  default:assert(false);return {};
 }
}
void Press::lineOfType(const char*name,Ink c,float x,float y,float width,float height,float spacing,float slant,float arch){
 float full=-spacing;
 for(const char*p=name;*p;p++)full+=display(*p).advance+spacing;
 float cursor=0;
 int count=0;
 for(const char*p=name;*p;p++,count++){
   Cut l=display(*p);
   float mid=(cursor+.5f*l.advance)/full-.5f;
   float q=mid*2,dx=(width-slant*height)/full;
   float y0=y+arch*sq(q)+(grainHash(count,3)-.5f)*1.9f;
   float bend=4*arch*q/width;
   if(l.s){
    save();shift(x+slant*height+cursor*dx,y0);
    CGContextConcatCTM(g,CGAffineTransformMake(dx,dx*bend,-slant*height/160,height/160,0,0));
    ink(c,l.s);restore();
   }
   cursor+=l.advance+spacing;
 }
}
void Press::layout(){
 box(linen,0,0,1500,1310);
 // A deep, warm stock with an unprinted rim.
 save();
 clip("M48 41 L1454 43 1453 685 C1278 736 1096 669 879 707 C634 747 382 686 47 721Z");
 coast();
 restore();
 // A second pull of ochre kicked a little to the right under the blue ink.
 lineOfType("BELLINIS",chrome,85,918,1350,235,10,.052f,12);
 lineOfType("BELLINIS",black,72,903,1350,235,10,.052f,12);
 lineOfType("THE FLYING",red,229,735,1036,137,14,.124f,-12);
 for(float side:{-1.f,1.f}){
    save();shift(750,0);scale(side,1);
    ink(red,"M530 767 L701 733 677 765 532 781 Z M529 788 L660 781 636 807 527 801 Z M525 810 L618 822 595 839 521 821Z");
    restore();
 }
 box(blue,62,1196,1372,3);
 type(black,"LIDO AURORA",75,1221,538,45,11.f);
 type(black,"AGOSTO 1962",884,1221,538,45,11.f);
 for(int j=0;j<3;j++){
  save();shift(674,1228+j*15);
  pen(sea,5.4f,"M0 0 Q13 -10 26 0 Q39 10 52 0 Q65 -10 78 0 Q91 10 104 0 Q117 -10 130 0 Q143 10 156 0");restore();
 }
}
}
