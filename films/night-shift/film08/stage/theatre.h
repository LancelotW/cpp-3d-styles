#include "carving.h"
#include "desk.h"
#include "proscenium.h"
#include "audience.h"
#include "balcony.h"
void setBuild(){
   floorboards();
   if(cam.house)balconies();else{walls();organCase();}
   if(cam.wide)stalls();
   if(cam.wide){layer=LUSTRE;lustre({-4.364f,2.946f,-5.56f},.899f,11);layer=HALL;}
   platform();
}
