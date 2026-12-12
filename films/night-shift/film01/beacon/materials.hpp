#pragma once
#include "core.hpp"
#include "fixture.hpp"
namespace Housing {
using S=Surface;
inline V overcast(V r,float rough=0.f){
 // A broken ceiling reflected around the field. The closest dark forms are
 // headland and hangar, with a cold slit of cloud exposed beyond them.
 float u=r.x*.87f+r.z*.63f,v=r.z-.34f*r.x;
 float crest=noise(u*7.55f+1.f,v*14.8f);
 float splinter=noise(u*34.73f,r.z*44.71f);
 float ridge=.111f+.112f*crest+.027f*splinter+.074f*r.z+.037f*noise(r.x*1.418f,r.z*1.614f);
 float h=r.y-ridge;
 float open=ss(-.005f-.156f*rough,.006f+.26f*rough,h);
 float stratum=noise(u*5.1f+1.1f,r.y*14.f+v);
 float cirrus=noise(u*20.28f,r.y*65.1f+3.81f);
 float slit=hill((r.y-.187f-.076f*r.x-.051f*stratum-.011f*cirrus)/(.049f+.083f*rough));
 float arc=ss(.92f,-.61f,r.x+.35f*r.z);
 float edge=ss(-.67f,.51f,r.x-.46f*r.z);
 float breakInCloud=ss(-.16f,.47f,.43f*stratum-.29f*crest+.27f*cirrus+.61f*arc);
 float reflection=ss(.78f,.04f,r.y);
 V cloud=mix(rgb(26,41,67),rgb(74,91,117),reflection)*(.81f+.23f*stratum+.16f*cirrus);
 cloud+=rgb(133,165,194)*(slit*(.27f+.87f*breakInCloud)*(1.f-.59f*rough));
 float light=hill((r.y-.43f+r.x*.121f+.048f*stratum)/(.102f+.14f*rough))
               *ss(.21f,.889f,dot(r,V{.623f,.394f,-.67f}));
 cloud+=rgb(131,151,181)*(light*(.93f-.57f*rough));
 float glint=hill((r.y-.395f-.081f*r.x-.017f*cirrus)/(.018f+.07f*rough))
             *ss(.34f,.92f,dot(r,V{-.848f,.25f,.46f}));
 cloud+=rgb(185,208,228)*(glint*(.64f+.28f*stratum));
 V land=mix(rgb(6,10,15),rgb(24,36,53),(.46f+.31f*crest+.165f*splinter+.08f*edge));
 float snow=ss(-.001f,-.19f,r.y-.032f*crest);
 land=mix(land,rgb(34,48,62)*(.7f+.31f*stratum+.13f*cirrus),snow);
 float tarmac=ss(.16f,.77f,r.x)*ss(.11f,-.22f,r.y);
 land*=1.f-.68f*tarmac;
 return mix(land,cloud,open);
}
// A narrow hole in the cloud deck, visible by reflection on the wet
// optics and machined faces. A second, broader patch is the snow bank.
inline V iceBreak(V r,float blur=0.f){
 float gap=noise(3.86f*r.z-2.47f,8.12f*r.x);
 float sky=ss(.26f,.83f,-r.x+.41f*r.z);
 float upper=hill((r.y-.347f-.209f*r.z+.074f*gap)/(.076f+.12f*blur))*sky;
 float narrow=spot((r.y-.194f-.112f*r.z+.023f*gap)/(.017f+.09f*blur))
            *ss(-.36f,.21f,-r.x-.73f*r.z)*ss(-.74f,.1f,-r.x+.24f*r.z);
 float ice=hill((r.y+.249f-.181f*r.x+.071f*gap)/(.059f+.11f*blur))
          *ss(.31f,.94f,r.x+.61f*r.z);
 float high=spot((r.y-.754f+.041f*gap-.084f*r.z)/(.034f+.15f*blur))
          *ss(-.49f,.42f,-r.z-r.x);
 return (rgb(161,194,218)*(upper+high*.6f)+rgb(235,265,286)*narrow
     +rgb(87,113,137)*ice)*(.82f+.29f*gap)*(1.f-.79f*blur);
}
inline V metal(V p,V n,V d,Surface kind,float wear,float aperture){
 if(kind==S::ice){
  float g=noise(p.x*1.03f+p.z*.62f,p.y*1.064f-.818f*p.z);
  float salt=noise(p.x*.45f+p.y*.4f,p.z*.53f);
  float face=ss(-.81f,.92f,dot(n,V{-.601f,.65f,-.464f})+.53f*g+.24f*salt);
  float sparkle=sq4(ss(.44f,.94f,.58f*g+.49f*salt+.21f*wear));
  V ice=mix(rgb(19,26,37),rgb(57,70,88),face);
  return ice*(.81f+.21f*g+.28f*wear+.11f*salt)+rgb(95,116,137)*sparkle;
 }
 if(kind==S::droplet){
  V to=reflect(d,n);
  float spec=.091f+.64f*sq4(1.f-sat(-dot(d,n)));
  V inside=mix(rgb(7,11,17),rgb(42,38,26),ss(.42f,-.67f,n.y)*ss(237,243,p.y));
  return mix(inside,overcast(to,.02f)+iceBreak(to,.02f),spec)+rgb(42,56,69)*sq4(ss(-.21f,.84f,n.y));
 }
 bool paint=kind==S::paint||kind==S::casting||kind==S::edge;
 bool iron=kind==S::steel||kind==S::stain;
 bool gasket=kind==S::rubber;
 bool wire=kind==S::wire;
 float r=radial(p),y=p.y;
 float u=atan2f(p.x,-p.z)*77.5f;
 float a=fractal(u*.042f+.061f*r,y*.064f-r*.0351f,3);
 float b=noise(.239f*u+.274f*r,.311f*y-r*.052f);
 float grain=noise(.92f*u+.621f*r,1.067f*y+r*.707f);
 float detail=noise(u*2.06f+r*1.392f,y*1.51f+r*1.197f)*ss(1.73f,.22f,aperture);
 float patina=noise(.154f*u+.076f*r,y*.0191f+r*.078f);
 float score=noise(.12f*u+.149f*r,1.86f*y+r*.82f);
 float runoff=ss(.24f,.72f,patina+.48f*a+.19f*grain+.31f*b);
 float dirt=ss(-.21f,.7f,.51f*patina+.39f*a+.35f*grain+.13f*detail+.26f*b+.17f*score);
 float damage=.38f*a+.47f*b+.38f*grain+.23f*detail+.18f*score;
 float chipped=ss(.62f,.84f,damage+wear*.55f+.09f*runoff);
 float rust=ss(.17f,.66f,patina*.34f+.47f*b+.45f*a+.37f*grain+.19f*score);
 float scratch=ss(.53f,.87f,score+.31f*b+.21f*detail)*ss(.03f,.54f,.54f*wear+.3f*damage-.59f*patina);
 float grime=.74f*dirt+.26f*runoff;
 V col;
 if(paint){
  V primer=mix(rgb(20,22,26),rgb(35,24,16),rust);
  V enamel=mix(rgb(64,49,20),rgb(75,62,31),ss(-.7f,.69f,a*.8f+.46f*patina));
  if(kind==S::casting)enamel*=.81f;
  if(y<159)enamel=mix(enamel,rgb(44,45,41),.44f*ss(160,73,y));
  col=mix(enamel,primer,sat(chipped+.36f*scratch));
 }else if(iron)col=mix(rgb(28,34,39),rgb(36,24,17),rust*.83f);
 else if(gasket)col=rgb(8,10,14);
 else if(wire)col=mix(rgb(37,42,45),rgb(27,26,24),dirt);
 else col=mix(rgb(39,47,53),rgb(22,25,25),.75f*dirt);
 float surfaceRough=(paint?.088f:iron?.148f:.074f)*(wire?.45f:1.f);
 float dimple=surfaceRough*(.76f*grain+.52f*b+.33f*detail+.33f*score+.71f*chipped);
 V facet=unit(n+V{dimple,.071f*grain-.045f*score+.017f*detail,dimple*.63f});
 V refl=reflect(d,facet);
 float face=sat(dot(n,-d));
 float side=ss(-.51f,.85f,dot(facet,unit({.86f,.68f,-.19f})));
 float cap=ss(-.64f,.86f,facet.y-.24f*facet.z);
 float occlusion=.15f+.85f*ss(-.58f,.26f,n.y+.13f);
 if(y<236.f){
  float shade=ss(239,190,y)*ss(115,64,r);
  float skirt=hill((y-232)/22.f)*ss(119,47,r);
  occlusion*=1.f-.53f*skirt-.23f*shade;
 }
 if(y>261&&y<279.f&&r<95)occlusion*=.73f+.25f*ss(261,276,y);
 // The casting is dim on the underside. The top edge and the steel pick
 // up much colder light from the sky than the oxide beneath the enamel.
 float sky=.14f+.49f*side+.29f*cap+.15f*ss(.2f,.72f,facet.y);
 col*=sky*occlusion*(.91f+.13f*a+.138f*grain+.11f*b+.09f*detail-.49f*grime);
 float rough=(paint?.47f:iron?.33f:wire?.082f:.21f)+.17f*dirt;
 float f0=gasket?.007f:wire?.37f:iron?.15f:paint?.031f:.21f;
 f0+=.18f*scratch+.17f*wear*(paint?.41f:1.f)+.086f*chipped;
 float f=f0+(.84f-f0)*sq4(1.f-face);
 float drops=ss(.59f,.84f,.53f*grain+.27f*b+.51f*detail+.17f*score+.27f*n.y);
 V env=overcast(refl,rough)+iceBreak(refl,rough)*.71f;
 col+=env*(f*(1.f-.64f*dirt)*(.49f+.51f*occlusion)*(.94f+.31f*grain+.16f*detail));
 col+=rgb(99,127,149)*(drops*occlusion*(.33f+.58f*side)*(.29f+.58f*cap));
 float shed=ss(-.01f,.76f,-.76f*facet.x+.65f*facet.y-.23f*facet.z);
 col+=rgb(66,86,106)*(occlusion*sq(shed)*(.077f+.38f*wear+.21f*scratch)*(.64f+.26f*b+.17f*grain));
 float scoreline=ss(.27f,.01f,abs(y-255.89f-.94f*noise(.061f*u,26.41f)-.24f*grain));
 col+=rgb(64,71,76)*(scoreline*ss(99.f,115.f,r)*ss(-.14f,.83f,b+.48f*a+.14f*grain));
 float salt=ss(.58f,.86f,.42f*grain+.194f*detail+.41f*b+.31f*score+.23f*patina+.29f*n.y);
 col=mix(col,rgb(50,61,72)*(.71f+.43f*cap),salt*.66f);
 col*=.34f+.66f*ss(79,183,y);
 return col;
}
}
