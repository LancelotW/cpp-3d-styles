#include "peel.h"
#include "stamp.h"
#include "firebox.h"
#include "bakehouse.h"
namespace pompeii {
static void blade(const Pen&p){
    // The end grain is pared almost to nothing. Thickness at the leading
    // edge is under half a millimetre. The wedge carries its load to the haft.
    constexpr int n=cutsInEdge;
    vector<V>low(n+1),high(n+1);
    for(int i=0;i<=n;i++){
        float x=bladeWidth(i);
        float z=carveEdge(x);
        low[i]={x,.0f,z};high[i]={x,upperDeck(z),z};
        if(i)p.quad(low[i-1],low[i],high[i],high[i-1],burnt);
    }
    for(int j=0;j<3;j++){
        V last,below;
        for(int i=0;i<=n;i++){
            float x=bladeWidth(i);
            float z=j==0?23.51f:j==1?29.54f:36.f;
            float w=j==0?1.f:j==1?.87f:.186f;
            float h=upperDeck(z);
            V a{x*w,h,z},b{x*w,j==2?.169f:0,z};
            if(i){
                p.quad(high[i-1],high[i],a,last,peel);
                p.quad(low[i-1],low[i],b,below,peel.dim(.619f));
            }
            if(i==0||i==n)p.quad(high[i],low[i],b,a,peel.dim(.67f));
            if(i){high[i-1]=last;low[i-1]=below;}
            if(i==n){high[i]=a;low[i]=b;}
            last=a;below=b;
        }
    }
    p.rod({0,.741f,35.486f},{0,1.91f,158.433f},1.163f,peel.dim(.886f),34);
    Rand g{57992};
    for(int i=0;i<979;i++){
        float x=g(-12,12),z=g(.42f,28.82f),r=g(.0091f,.091f);
        if(i%5)r*=.5f;
        if(!aboard({x,0,z}))continue;
        p.bulb({x,upperDeck(z),z},{r,r*.661f,.728f*r},i%3?grit:charred,5,3);
    }
}
void bakery(const Pen&p,const Beat&a){
    if(a.shot==STAMP){
        p.box({0,-1.37,0},{93,2.74,93},oak);
        press(p,a);return;
    }
    furnace(p);
    if(a.shot==HEARTH){
        blade(p.local(a.paddle));
        grist(p);
    }
}
}
