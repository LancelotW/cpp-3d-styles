#pragma once
// Drawn cap by cap for the two lines on a puffy packet. The bowls, feet and
// crossbars bend with the baseline. Units are 160 to the cap height.
namespace foil::press {
struct Outline {
    CGMutablePathRef path=CGPathCreateMutable();
    float at=0,ox=0,oy=0,kx=1,ky=1,arch=0;
    Outline()=default;
    Outline(const Outline&)=delete;
    ~Outline(){CGPathRelease(path);}
    float X(float a)const{return ox+(at+a)*kx;}
    float Y(float a,float b)const{return oy+ky*b+arch*sq((X(a)-600.f)/500.f);}
    Outline& M(float x,float y){CGPathMoveToPoint(path,nullptr,X(x),Y(x,y));return *this;}
    Outline& L(float x,float y){CGPathAddLineToPoint(path,nullptr,X(x),Y(x,y));return *this;}
    Outline& C(float a,float b,float c,float d,float e,float f){
        CGPathAddCurveToPoint(path,nullptr,X(a),Y(a,b),X(c),Y(c,d),X(e),Y(e,f));return *this;}
    Outline& Q(float a,float b,float c,float d){
        CGPathAddQuadCurveToPoint(path,nullptr,X(a),Y(a,b),X(c),Y(c,d));return *this;}
    Outline& Z(){CGPathCloseSubpath(path);return *this;}
    void cap(char letter){
        switch(letter){
        case 'P':
            M(0,160).L(0,148).C(11,147,15,144,15,133).L(15,27).C(15,15,10,14,0,13)
            .L(0,0).L(57,0).C(92,0,106,16,106,46).C(106,80,90,98,57,98).L(50,98)
            .L(50,132).C(50,145,55,147,70,148).L(70,160).Q(36,157,0,160).Z();
            M(50,16).L(50,83).L(55,83).C(67,83,70,70,70,47).C(70,25,66,16,55,16).Z();
            break;
        case 'O':
            M(56,-3).C(16,-3,1,32,1,80).C(1,129,17,163,56,163).C(95,163,111,129,111,80)
            .C(111,32,96,-3,56,-3).Z();
            M(56,13).C(69,13,72,32,72,80).C(72,128,69,147,56,147).C(43,147,40,127,40,80)
            .C(40,32,43,13,56,13).Z();
            break;
        case 'T':
            M(1,0).Q(55,3,109,0).L(112,55).L(99,55).C(93,26,86,17,73,17).L(73,131)
            .C(73,143,77,147,88,148).L(88,160).Q(56,157,22,160).L(22,148).C(32,147,37,143,37,131)
            .L(37,17).C(24,17,17,26,11,55).L(-2,55).Z();
            break;
        case 'A':
            M(-3,160).L(-3,148).C(6,147,10,141,13,129).L(44,2).Q(57,4,72,-2).L(105,133)
            .C(108,143,112,147,120,148).L(120,160).Q(89,158,55,160).L(55,148)
            .C(67,147,70,142,68,132).L(64,115).L(34,115).L(31,131).C(29,142,32,147,45,148)
            .L(45,160).Q(21,158,-3,160).Z();
            M(37.5f,99).L(60.8f,99).L(49.5f,43).Z();
            break;
        case 'C':
            M(96,-2).L(99,58).L(86,58).C(79,30,72,14,60,14).C(45,14,40,36,40,80)
            .C(40,125,47,143,65,143).C(77,143,88,132,93,108).L(107,112)
            .C(101,143,85,163,57,163).C(19,163,1,132,1,81).C(1,30,18,-3,55,-3)
            .C(75,-3,76,5,83,5).Q(87,5,89,-2).Z();
            break;
        case 'R':
            M(0,160).L(0,148).C(11,147,15,144,15,133).L(15,27).C(15,15,10,14,0,13)
            .L(0,0).L(57,0).C(91,0,106,16,106,43).C(106,65,97,77,80,83)
            .C(96,86,100,96,102,116).L(105,135).C(106,144,111,148,119,146).L(119,158)
            .C(110,162,103,163,96,163).C(77,163,70,155,69,133).L(67,112)
            .C(66,98,63,92,53,92).L(50,92).L(50,133).C(50,145,54,147,64,148).L(64,160)
            .Q(33,157,0,160).Z();
            M(50,16).L(50,77).L(55,77).C(67,77,70,66,70,46).C(70,25,66,16,55,16).Z();
            break;
        case 'I':
            M(0,0).Q(33,3,69,0).L(69,13).C(57,14,52,17,52,28).L(52,132)
            .C(52,143,57,147,69,148).L(69,160).Q(33,157,0,160).L(0,148)
            .C(12,147,17,143,17,132).L(17,28).C(17,17,12,14,0,13).Z();
            break;
        case 'S':
            M(94,-2).L(97,49).L(84,49).C(76,25,66,14,52,14).C(42,14,35,21,35,32)
            .C(35,43,42,50,63,61).C(92,75,104,89,104,113).C(104,143,84,163,54,163)
            .C(34,163,27,155,19,155).Q(14,155,12,162).L(4,162).L(1,106).L(15,106)
            .C(23,131,36,146,54,146).C(66,146,72,138,72,127).C(72,115,62,107,42,97)
            .C(14,83,4,68,4,45).C(4,15,23,-3,51,-3).C(68,-3,74,5,80,5).Q(85,5,86,-2).Z();
            break;
        }
    }
    void word(bool upper){
        const char*text=upper?"POTATO":"CRISPS";
        const float up[]={0,114,233,334,444,563};
        const float lo[]={0,116,245,324,437,554};
        at=0;ox=upper?92:82;oy=upper?451:763;
        kx=(1200-2*ox)/(upper?674:658);ky=upper?1.48f:1.60f;arch=upper?53.f:20.f;
        for(int j=0;j<6;j++){at=upper?up[j]:lo[j];cap(text[j]);}
    }
};
}
