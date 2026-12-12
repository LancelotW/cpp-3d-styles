#pragma once
namespace father {
// The right arm is already free during the first braking stroke. On
// the left the elbow waits for the boy to clear before opening out.
// Palms rotate against the current, with one knuckle lagging the other.
inline Gesture row(Frame&f,Arm&h,Gesture entry,int side){
    float q=f.t-milo::landfall,s=side;
    float time=q+s*wave(.091f,.61f,2.347f,2.891f,q)*.122f;
    float draw=wave(.143f,.78f,1.317f,1.73f,time),up=wave(1.06f,1.618f,1.821f,2.341f,time);
    float reach=step(.021f,.441f,q);
    float wide=follow(time,{{0,.058f},{.281f,.179f,.594f},{.724f,.407f},
           {.987f,.391f,-.292f},{1.312f,.134f,-.71f},{1.557f,.038f},
           {1.816f,.204f,1.013f},{2.109f,.437f},{2.427f,.337f,-.561f},
           {2.754f,.203f},{3.041f,.291f}});
    float high=follow(time,{{0,-.596f},{.31f,-.494f,.503f},{.647f,-.251f,.712f},
           {.893f,-.158f},{1.234f,-.283f},{1.456f,-.039f,1.483f},
           {1.768f,.291f},{2.078f,.053f,-1.472f},{2.441f,-.412f},
           {2.783f,-.248f},{3.113f,-.311f}});
    float ahead=follow(time,{{0,.029f},{.368f,.15f,.279f},{.793f,.194f},
           {1.204f,.362f},{1.329f,.344f},{1.701f,.456f},
           {2.091f,.291f,-.441f},{2.393f,.114f},{2.679f,.312f},{3.179f,.193f}});
    float inward=side<0?wave(.299f,.615f,1.648f,2.637f,q):0;
    wide-=inward*min(.227f,.51f*wide+.022f);
    high-=inward*(.103f*draw+.041f*up);
    ahead+=.029f*inward;
    // After the second pull, alternate short sculls to tread water.
    // The hands continue underneath his line of sight as he catches air.
    float phase=5.623f*(q-2.679f)+s*.887f+.371f*sinf(q*3.177f);
    float pair=step(2.351f,3.107f,q);
    float easy=step(3.511f,4.73f,q);
    float energy=1-.438f*easy;
    float front=cosf(phase-.279f),elbow=sinf(phase+.13f);
    float fill=wave(3.247f,3.722f,3.971f,4.368f,q);
    wide=lerp(wide,.224f+.118f*front*energy+.083f*fill-.034f*easy,pair);
    high=lerp(high,-.307f+.173f*elbow*energy+.036f*fill-.017f*easy,pair);
    ahead=lerp(ahead,.219f+.137f*energy*cosf(phase+.421f)+.017f*fill,pair);
    V intent{s*wide,high,ahead};
    float length=len(intent);
    // The final millimetres go more nearly straight without snapping
    // through the elbow joint. Drag takes the energy out of each reach.
    float more=length-.5821f;
    intent-=unit(intent)*(.5f*(more+sqrtf(more*more+.000526f)));
    // In recovery the point of the elbow sinks and the heel of the
    // hand goes ahead of it, reversing the two shapes of the pull.
    float rest=step(2.021f,2.402f,time),cradle=wave(.639f,1.199f,1.397f,1.704f,time);
    V pole=unit(V{s*(.861f-.129f*up+.149f*elbow*pair-.221f*rest),
                -.13f-.514f*up-.507f*rest-.307f*cradle-.27f*elbow*pair,
                -.61f+.071f*draw+.164f*rest+.113f*front*pair});
    V fore=unit(intent-solve({},intent,pole,.325f,.285f));
    V fingers=carried(V(0,0,1),-Y,fore);
    float tip=follow(time,{{0,3},{.545f,17},{.947f,21},{1.339f,-9},{1.63f,16.4f},
                        {1.877f,5.73f},{2.308f,-16.3f},{2.693f,7.21f},{2.98f,-6.f}});
    tip=lerp(tip,11.2f*sinf(phase-.62f)*energy,pair);
    V guide=unit(fore+fingers*tanf(tip*deg));
    float feather=follow(time,{{0,-8},{.493f,13.3f},{.863f,33.7f},{1.211f,4.3f},
         {1.531f,-21.3f},{1.97f,24.8f},{2.363f,51.3f},{2.892f,2.7f}});
    feather=lerp(feather,33.41f+27.8f*sinf(phase+.31f),pair);
    V inside=spin(carried(-X*s,-Y,guide),guide,feather*s);
    float scoop=.16f+.051f*draw+.041f*pair+.043f*sinf(phase+.13f);
    h.soft=lerp(h.soft,.37f+.241f*up+.16f*front,reach);
    h.spread=lerp(h.spread,.387f+.16f*draw-.144f*up+.27f*elbow*pair,reach);
    h.lag=lerp(h.lag,-.033f*tip+.27f*pair*front,reach);
    Gesture thrust{h.shoulder+f.coat.orient(intent),f.coat.orient(guide),f.coat.orient(inside),f.coat.orient(pole),scoop};
    return pass(entry,thrust,reach);
}
} // namespace father
