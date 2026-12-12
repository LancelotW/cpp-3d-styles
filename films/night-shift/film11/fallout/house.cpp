#include "chips.h"
#include "little.h"
#include "portico.h"
#include "libation.h"
#include "lucerna.h"
#include "atrium.h"
namespace pompeii {
void triclinium(const Pen&p,const Beat&a){
    houseWall(p,a);plasterAbove(p,a);slab(p,a);kylix(p,a);lucerna(p,a);plate(p,a);plaything::littleHorse(p,a);cornice::all(p,a);
}
}
