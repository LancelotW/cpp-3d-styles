#pragma once
#include "ringlets.hpp"
#include "bristle.hpp"
namespace oils {
struct Sitter {
    Panel image,sleeve,posy,undercurls,visage,topcurls,drop;
    Expression previous;
    void seated(CGContextRef cg){
        Box bounds{-41,-34,1222,1470};
        if(!CGRectIntersectsRect(CGContextGetClipBoundingBox(cg),bounds)){image.clear();return;}
        if(!image.image){
#ifdef OIL_STUDY
            Board surface(bounds,1.18);
#else
            Board surface(bounds,2.32);
#endif
            Pen p(surface.cg,bounds);
            velvetGround(p);chair(p);skirt(p);chairArm(p);
            corpus(p);neckline(p);upperSleeve(p);
            surface.scumble(.829,1.16,3);
            image.adopt(surface);
        }
        image.draw(cg);
    }
    void resting(CGContextRef cg,double t){
        Box bounds{52,501,453,311};
        if(!CGRectIntersectsRect(CGContextGetClipBoundingBox(cg),bounds)){posy.clear();return;}
        if(!posy.image){
            Board panel(bounds,2.98);Pen p(panel.cg,bounds);lap(p);
            panel.scumble(.591,1.03,3);posy.adopt(panel);
        }
        // The posy lifts just as the first drops reach the child.
        double flinch=step(89.37,89.74,t)*step(91.95,91.19,t)
                     +.54*pulse(t,89.766,.118)-.21*pulse(t,90.03,.15)
                     +.91*pulse(t,91.36,.142)-.29*pulse(t,91.62,.17);
        CGContextSaveGState(cg);CGContextTranslateCTM(cg,161.,666.);
        CGContextRotateCTM(cg,-.044*flinch);
        CGContextTranslateCTM(cg,-161.,-666.);posy.draw(cg);CGContextRestoreGState(cg);
    }
    template<class Draw>
    static void portraitLayer(Panel& panel,Box area,Draw draw) {
        panel.clear();
        Board surface(area,2.87);
        Pen p(surface.cg,area);
        p.move({391,301});p.turn(.177);p.scale(1.02,1.03);
        draw(p);
        surface.scumble(.48,1.,3);
        panel.adopt(surface);
    }
    void look(CGContextRef cg,double t){
        Box bounds{144.,80.,465.,459.};
        if(!CGRectIntersectsRect(CGContextGetClipBoundingBox(cg),bounds)){
            undercurls.clear();visage.clear();topcurls.clear();drop.clear();return;
        }
        // The sitter only enters the widening frame at 90.88. She
        // glances down, shuts her eyes against the tail of the shower,
        // then catches her dog's eye as he holds out his present.
        Expression e;
        double spray=step(91.215,91.351,t)*step(91.78,91.43,t);
        double duck=step(91.214,91.41,t)*step(91.923,91.466,t);
        double rise=step(91.516,91.935,t)*step(92.48,91.951,t);
        e.watch=step(9.64,10.12,t)*step(14.84,14.29,t)
             +(.53*step(90.93,91.217,t)+.46*step(91.646,91.971,t))*step(95.86,95.02,t);
        e.blink=pulse(t,9.87,.09)+pulse(t,95.34,.116)+spray;
        e.smile=step(91.69,92.537,t)*step(95.86,95.18,t);
        e.pearl=.139*duck-.188*rise+.065*pulse(t,92.33,.166);
        if(e.blink<.003)e.blink=0;
        if(std::abs(e.pearl)<.002)e.pearl=0;
        // Quiet hair can be kept on either side of the changing face.
        // Only the skin and the small pearl are relaid during the blink.
        if(!undercurls.image)portraitLayer(undercurls,bounds,hairUnder);
        if(!topcurls.image)portraitLayer(topcurls,bounds,hairLights);
        if(!visage.image||e.watch!=previous.watch||e.blink!=previous.blink||e.smile!=previous.smile)
            portraitLayer(visage,{261.,154.,255.,277.},[&](const Pen& p){face(p,e);});
        if(!drop.image||e.pearl!=previous.pearl)
            portraitLayer(drop,{268.,302.,71.,80.},[&](const Pen& p){earDrop(p,e.pearl);});
        previous=e;
        CGContextSaveGState(cg);
        CGContextTranslateCTM(cg,378.-6.48*duck,408.+5.4*duck-1.7*rise);
        CGContextRotateCTM(cg,.038*e.watch-.095*duck+.026*rise);
        CGContextTranslateCTM(cg,-378,-408);
        undercurls.draw(cg);visage.draw(cg);topcurls.draw(cg);drop.draw(cg);
        CGContextRestoreGState(cg);
    }
    void lace(CGContextRef cg){
        Box bounds{441.,548.,396.,375.};
        if(!CGRectIntersectsRect(CGContextGetClipBoundingBox(cg),bounds)){sleeve.clear();return;}
        if(!sleeve.image){
            Board surface(bounds,3.37);Pen p(surface.cg,bounds);wristlace(p);
            surface.scumble(.441,.9,3);sleeve.adopt(surface);
        }
        sleeve.draw(cg);
    }
};
} // namespace oils
