#pragma once
// A little plano-convex lens made of boiled barley sugar. The brass mould has
// left the front and back dished and a short rounded wall between the faces.
// Work in the frame of the sweet, recovered from a transported axis and normal.
struct Mould {
    V X,Y,Z,y,z;
    Mould(const Fragment&f){
        X=f.warp.unit();
        Y=f.n.cross(X).unit(); Z=X.cross(Y);
        y=f.col.cross(V(1,0,0)).unit(); z=V(1,0,0).cross(y);
    }
    V local(V a)const{return V(a.dot(X),0,0)+y*a.dot(Y)+z*a.dot(Z);}
    V world(V b)const{return X*b.x+Y*b.dot(y)+Z*b.dot(z);}
};
// Trace a ray to the far wall of a rounded oval. Its equation mixes quadratic
// and quartic terms. Factoring out the known entrance point leaves a cubic.
inline float crossing(V& q,V d,V& n){
    V q2=q*q,dd=d*d;
    float b=1.44f*q.dot(d)+1.12f*(q2*q).dot(d);
    float a=.72f*d.dot(d)+1.68f*q2.dot(dd);
    float c=1.12f*(q*d).dot(dd),e=.28f*dd.dot(dd);
    float t=0.5f*(.12f+19.5f),start=.12f,end=19.5f;
    for(int j=0;j<11;j++){
        if(((e*t+c)*t+a)*t+b>0)end=t;else start=t;
        t=.5f*(start+end);
    }
    q+=d*t;n=(q*(V(.72f)+q*q*.56f)*V(1.f/9,1.f/6.5f,1.f/5.5f)).unit();
    return t;
}
inline V through(const Mould&basis,V position,V n,V eye,V L,float&caustic,V&focus){
    constexpr float eta=1.483f;
    V inv(1.f/9,1.f/6.5f,1.f/5.5f),q=position*inv;
    float a=.72f*q.dot(q),b=.28f*(q*q).dot(q*q);
    q*=sqrtf(2.f/(a+sqrtf(a*a+4*b)+1e-12f));
    float din=sat(n.dot(eye));
    V inward=(n*(din/eta-sqrtf(1-(1-din*din)/(eta*eta)))-eye/eta);
    V D=basis.local(inward),N1;
    float t=crossing(q,D*inv,N1);
    focus=position+D*(t*.42f);
    float along=sat(D.dot(N1)),trans=1-eta*eta*(1-along*along);
    float fr=ss(.025f,-.065f,trans)+.17f*ss(.15f,.0f,trans);
    V out=D*eta+N1*(sqrtf(max(0.f,trans))-eta*along);
    V wall=basis.world(out).unit();
    float lit=sat(-L.dot(wall)),glove=ss(.093f,.63f,-wall.dot(eye));
    float penumbra=ss(.04f,.42f,q.y-.63f*q.x-.04f);
    float haze=fb(focus.y*.54f+focus.z*.51f,focus.x*.35f+focus.y*.12f);
    V shade=mix(V(.37f,.078f,.016f),V(1.41f,1.12f,.61f),glove);
    shade*=.77f+.27f*lit+.18f*penumbra+.16f*haze;
    V absorb(expf(-.024f*t),expf(-.107f*t),expf(-.487f*t));
    V back=shade*absorb;
    // Total internal reflection forms a dark meniscus bounded by bright streaks.
    V bounced=D-N1*(2*along),N2;
    if(fr>.001f){
        V Q=q;
        float t2=crossing(Q,bounced*inv,N2);
        V second=basis.world(bounced);
        float hot=powf(sat(second.dot(L)),13.f);
        float radiant=ss(-.31f,.53f,second.y+.24f*second.x);
        V third=V(.54f,.12f,.004f)*(.35f+.65f*radiant)+V(1.25f,.63f,.092f)*hot;
        third+=V(.31f,.097f,.007f)*gauss((t+t2-14.5f)*.73f);
        back=mix(back,third,sat(fr));
    }
    caustic=gauss(trans*9.7f)*.71f+.65f*gauss((trans-.32f)*12.f)*ss(.1f,.74f,-n.dot(L));
    return back;
}
inline V glass(const Fragment&f,V n,V eye,V L,House env,float key,float fill,float ao){
    float ne=sat(n.dot(eye)),nl=n.dot(L),ff=pow5(1-ne);
    V q=f.rest,focus;
    float angle=atan2f(q.y*1.32f,q.x),fold=.011f*sinf(9.1f*angle+.72f)+.012f*sinf(2.11f*q.z+4*angle);
    float d=ne+fold,caustic=0;
    float accent=ss(.42f,-.38f,nl);
    V volume=through(Mould(f),q,n,eye,L,caustic,focus);
    float hot=gauss((d-.565f)*5.74f)*accent,edge=gauss((d-.104f)*25.f);
    V body=volume*.91f+V(.122f,.023f,.0009f)+V(.97f,.65f,.088f)*(hot+.57f*edge+.93f*caustic);
    // Refraction displaces the entrained bubbles against what is seen through them.
    for(int i=0;i<2;i++){
        float u=focus.x*(.77f+i*1.45f)+.123f*focus.z+3.513f*i;
        float v=focus.y*(.87f+i*1.65f)-.215f*focus.z-.155f*i;
        int ix=floorf(u),iy=floorf(v);
        float seed=grainHash(ix,iy+1);
        if(seed>.63f){
            float xx=frac(u)-.23f-.54f*grainHash(ix+47,iy-1);
            float yy=frac(v)-.23f-.54f*grainHash(ix+51,iy-6);
            float size=.034f+.088f*sq((seed-.63f)/.37f);
            float rad=len(xx+.2f*yy,yy*1.23f)/size;
            float glint=ss(1.23f,.74f,rad);
            body*=1-.37f*glint;
            body+=V(1.05f,.76f,.32f)*(glint*ss(-.013f,.035f,xx+yy)+.26f*gauss((rad-.8f)*4.7f));
        }
    }
    float transmitted=.39f+.41f*key+.22f*fill;
    V sheen=env.light*(.38f+.43f*ff)+V(1,.85f,.59f)*(.063f*env.silk+.35f*ff);
    float high=powf(sat(n.dot((eye+L).unit())),139.f);
    return body*(transmitted*sqrtf(ao))+sheen*(.09f+.91f*ao)+V(1.13f,.994f,.8f)*(1.41f*high*key);
}
