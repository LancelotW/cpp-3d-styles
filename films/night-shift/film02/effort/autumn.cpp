#include "autumn.h"
#include "autumn_cast.h"
#include "autumn_park.h"
#include "autumn_gale.h"
#include "autumn_riders.h"
#include "sycamore.h"

V autumnVisitor(float t){return october::visitor(t);}
V autumnPassenger(float t){return october::passenger(t);}

void autumn(Scene &s,float t){
    october::park(s,t);
    october::gale(s,t);
    october::hitchhikers::shed(s,t);
    october::actors(s,t);
    october::lastLeaf(s,t);
}
