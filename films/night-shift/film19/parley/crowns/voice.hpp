#pragma once
// Pivot kept behind the cheek. A real mouth opens against the moving jaw.
// The same hinge sets the lower lip, jaw silhouette, light, stubble and the
// point from which the loose water is allowed to fall.
struct Voice{
    bool red;
    double x,y,opening,joy,edge,round,force,breath,angle;
    P pivot={1.184,1.206};
    P corner,top,lip,tooth,scoop,front,low,crease,curveA,curveB,lowA,lowB;
    Voice(bool r,const Look& l):red(r),x(r?9.86:10.04),y(3.959),opening(l.open),joy(l.smile),
       edge(l.bite),round(l.purse),force(l.call),breath(l.cheer),
       angle(.279*opening-.012*joy-.013*edge){
        double full=opening,stiff=force+.41*edge;
        double stretch=.21*edge+.71*force+.93*joy+.19*breath;
        corner={6.748-.932*stretch+.69*round-.131*full,4.067-1.363*joy+.053*l.staff+.229*full+.31*round+.147*edge-.228*force};
        lip={x-.124+.233*round-.105*stretch,y-.146*joy-.207*force-.036*full+.106*round};
        top={x-.109-.14*stretch+.281*round,3.159-.124*joy-.136*stiff+.096*round};
        front=jaw(lip)+P{.021+.074*round+.047*joy-.036*full,.113*full+.077*stiff};
        // When closed the two inner contours share exactly one line.
        front=mix(front,lip,1.-step(.001,.071,full));
        low=jaw({x-1.031+.266*round,4.944-.128*joy-.049*edge+.087*round});
        crease=jaw({x-.811+.164*round,5.321-.083*joy});
        curveA=mix(corner,lip,.367)+P{-.086*joy,.324*joy-.02*edge-.284*full+.039*round};
        curveB=mix(corner,lip,.761)+P{.096,.147+.153*joy-.046*edge-.383*full};
        lowA=curveA+P{-.407*full,1.13*full};
        lowB=curveB+P{-.737*full,2.77*full};
        P edge=front-lip;
        tooth=lip+edge*.264+P{-.419*full,-.006};
        scoop=front-edge*.379+P{-.167*full,.043};
    }
    P jaw(P q)const{
        double a=angle;
        return pivot+spin(q-pivot,a)+P{.299*opening+.197*round+.113*edge+.03*joy,.312*opening+.032*edge};
    }
    P chin()const{
        if(red)return jaw({7.763,8.982});
        return quad(jaw({8.103,8.996}),jaw({5.184,11.776}),{.003,7.657},.40);
    }
    P upper(double u)const{return bez(corner,curveA,curveB,lip,u);}
    P lower(double u)const{return bez(corner,lowA,lowB,front,u);}
    P between(double arg,double v)const{return mix(upper(arg),lower(arg),v);}
    void openingLine(Stroke& path)const{
        path.B(tooth,scoop,front,8);
    }
    void silhouette(Stroke& path)const{
        path.Q({9.143+.172*round,2.313},top)
            .Q({x+.468+.376*round-.146*edge,3.679-.159*force-.168*joy+.092*round},lip);
        openingLine(path);
        path.B(front+P{.519,.237},jaw({x-.032+.219*round,4.783-.162*joy}),low)
            .Q(jaw({x-.866+.156*round,5.088-.09*joy}),crease);
        if(red){
           path.Q(jaw({x-1.092,5.718}),jaw({x-.58,6.312}))
               .B(jaw({x+.03,6.987}),jaw({9.14,8.864}),jaw({7.763,8.982}))
               .B(jaw({4.304,8.931}),{.746,5.994},{-.124,5.107}).Q({-1.24,4.172},{-2.264,1.923});
        }else{
           path.Q(jaw({x-.987,5.536}),jaw({x-.443,6.005}))
               .B(jaw({x+.674,7.201}),jaw({9.181,8.59}),jaw({8.103,8.996}))
               .Q(jaw({5.184,11.776}),{.003,7.657}).Q({-3.372,5.348},{-4.322,1.873});
        }
    }
};
