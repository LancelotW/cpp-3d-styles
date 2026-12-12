#pragma once
#include "hag-rig.h"
namespace animals::sleeve {
// A short position-based solve keeps the actual bodies in contact. Start
// from the authored centre lines on every frame, so an edit or a random
// seek does not depend on an integration history.
struct Pair {
    int i,j,k,l;
    float radius;
};
struct Shift {
    V d[nodes+1];
    float w[nodes+1]{};
};
inline vector<Pair> contacts(const vector<Eel>& cast){
    vector<Pair> out;out.reserve(4200);
    for(int i=0;i<int(cast.size());i++)for(int j=i;j<int(cast.size());j++){
        auto&a=cast[i];auto&b=cast[j];bool skip=false;
        for(int k=0;k<3;k++)if(a.high[k]<b.low[k]-.113f||b.high[k]<a.low[k]-.113f)skip=true;
        if(skip)continue;
        for(int k=0;k<=nodes;k++){
            V p=a.p[k];if(p.x>b.high.x+.113f||p.x<b.low.x-.113f||p.z>b.high.z+.113f||p.z<b.low.z-.113f)continue;
            for(int l=i==j?k+5:0;l<=nodes;l++){
                float r=(a.r[k]+b.r[l])*(i==j?.929f:.965f);
                if(len2(p-b.p[l])<sq(r+.061f))out.push_back({i,j,k,l,r});
            }
        }
    }
    return out;
}
inline void relax(const Basin&g,vector<Eel>&cast,int iterations=24){
    auto pairs=contacts(cast);
    vector<Shift> impulses(cast.size());
    int count=int(cast.size());
    for(int step=0;step<iterations;step++){
        float keep=iterations<24?0.f:ss(22.f,4.f,step);
        for(auto&imp:impulses)imp={};
        for(auto&e:pairs){
            V a=cast[e.i].p[e.k],b=cast[e.j].p[e.l],d=b-a;
            float l2=len2(d);
            if(l2>=sq(e.radius))continue;
            float l=sqrtf(l2),overlap=e.radius-l;
            // When two bodies meet at grade the later arrival takes the
            // higher path. Once in contact, pressure determines the side.
            if(e.i!=e.j){
                float agree=ss(.42f,.0f,abs(d.y)/e.radius);
                d.y+=.208f*e.radius*agree;
            }
            V normal=un(d);V push=normal*(overlap*.694f);
            impulses[e.i].d[e.k]=impulses[e.i].d[e.k]-push;
            impulses[e.i].w[e.k]+=1;
            impulses[e.j].d[e.l]+=push;
            impulses[e.j].w[e.l]+=1;
        }
        for(int i=0;i<count;i++){
            Eel&e=cast[i];auto&imp=impulses[i];
            V old[nodes+1];
            for(int j=0;j<=nodes;j++){
                V delta=imp.d[j]/sqrtf(max(1.f,imp.w[j]));
                float grip=(.009f+.023f*ss(9.f,.0f,j))*keep;
                old[j]=mix(e.p[j]+delta,e.rest[j],grip);
            }
            float dx=e.L/nodes;
            for(int j=0;j<=nodes;j++){
                V p=old[j];
                if(j>0&&j<nodes){
                    V bend=old[j-1]+old[j+1]-2.f*old[j];
                    V natural=e.rest[j-1]+e.rest[j+1]-2.f*e.rest[j];
                    float smooth=e.id==9?.128f:.286f;
                    p+=(bend-natural)*smooth;
                    float limit=ss(.482f,.993f,len(bend)/dx);
                    p+=bend*(limit*(e.id==9?.034f:.116f));
                }
                e.p[j]=p;
            }
            for(int it=0;it<2;it++){
                for(int which=0;which<2;which++){
                    for(int j=which;j<nodes;j+=2){
                        V d=e.p[j+1]-e.p[j];
                        V correction=d*((1.f-dx/sqrtf(max(1.e-12f,len2(d))))*.467f);
                        e.p[j]+=correction;e.p[j+1]=e.p[j+1]-correction;
                    }
                }
                for(int j=0;j<=nodes;j++)e.p[j]=g.clamp(e.p[j],e.r[j]*.961f);
            }
        }
    }
    for(auto&e:cast)e.bounds();
}
// Each route below is in metres across the cleft, height over silt, and
// distance out from the leading edge. There are two opposed streams and
// three foreground arrivals. Other animals keep working inside the gap.
inline vector<Eel> rawCast(float t){
    const Basin&g=basin();
    vector<Eel> cast;cast.reserve(20);
    auto role=[&](int i,float length,float girth,V color)->Eel&{
        cast.emplace_back(i,length,girth,t,color);return cast.back();
    };
    // Long, low, largely obscured. A ground for the occasional lifted head.
    grip(g,role(0,.436f,.0321f,rgb(76,52,61)),{-.129f,.099f,-.341f},-.673f,-.422f,1.37f,.092f);
    grip(g,role(1,.513f,.0319f,rgb(57,48,57)),{-.297f,.128f,-.305f},.521f,-.594f,.731f,.063f,1.153f);
    grip(g,role(2,.411f,.0359f,rgb(89,57,60)),{.099f,.037f,-.318f},.263f,-.122f,1.593f,.053f,.676f);
    grip(g,role(3,.347f,.0294f,rgb(128,94,83)),{.304f,.031f,-.044f},.511f,-.723f,1.032f,.043f,.412f);
    grip(g,role(4,.471f,.0331f,rgb(69,47,54)),{-.437f,.112f,-.217f},-.351f,.57f,1.271f,.098f,1.228f);
    grip(g,role(5,.531f,.0336f,rgb(109,78,82)),{-.532f,.087f,-.113f},.723f,-1.08f,1.309f,.076f,1.323f);
    grip(g,role(6,.482f,.0289f,rgb(63,52,60)),{.138f,.06f,-.19f},-.78f,-.092f,1.429f,.073f,.914f);
    grip(g,role(7,.459f,.0315f,rgb(101,71,64)),{-.215f,.129f,-.155f},-.737f,.56f,1.121f,.049f,.86f);
    grip(g,role(8,.517f,.0322f,rgb(84,59,65)),{-.042f,.126f,-.128f},.869f,-1.197f,1.226f,.043f,1.318f);
    purchase(g,role(9,.623f,.0275f,rgb(99,72,68)));
    static constexpr dark::Mark returner[]={
        {-3,{-.992f,.026f,.748f}},{-.4f,{-.589f,.058f,.437f}},{.42f,{-.413f,.079f,.406f}},
        {1.48f,{-.324f,.027f,.297f}},{2.28f,{-.296f,.049f,.198f}},{3.616f,{-.421f,.108f,.05f}},
        {4.702f,{-.302f,.125f,-.118f}},{5.413f,{-.241f,.076f,-.21f}},
        {6.86f,{-.394f,.054f,-.385f}},{8.65f,{-.519f,.054f,-.68f}}};
    swim(g,role(10,.515f,.0344f,rgb(108,73,76)),returner,.884f);
    static constexpr dark::Mark right[]={
        {-3.7f,{1.283f,.071f,.387f}},{-.44f,{.645f,.046f,.297f}},
        {.721f,{.476f,.094f,.262f}},{1.81f,{.328f,.046f,.176f}},
        {2.817f,{.304f,.048f,.007f}},{3.19f,{.268f,.047f,-.035f}},
        {4.69f,{.16f,.022f,-.206f}},{5.817f,{.086f,.027f,-.303f}},
        {7.343f,{-.137f,.035f,-.493f}},{9,{-.26f,.036f,-.659f}}};
    swim(g,role(11,.487f,.0348f,rgb(58,43,50)),right,1.191f);
    static constexpr dark::Mark under[]={
        {-4,{.269f,.029f,-.86f}},{-1.124f,{-.063f,.039f,-.323f}},
        {.23f,{-.279f,.126f,-.153f}},{1.387f,{-.155f,.133f,-.007f}},
        {2.497f,{-.043f,.096f,.086f}},{3.67f,{.129f,.117f,.154f}},
        {4.788f,{.245f,.10f,.239f}},{6.165f,{.385f,.036f,.219f}},
        {7.66f,{.556f,.025f,.373f}},{9.37f,{.911f,.07f,.378f}}};
    swim(g,role(12,.384f,.0293f,rgb(112,83,80)),under,.946f);
    // The first long arrival brushes the mud and banks up across the field.
    static constexpr dark::Mark scout[]={
        {-4.1f,{.124f,.034f,-.601f}},{-2.42f,{-.112f,.054f,-.411f}},
        {-1.27f,{-.156f,.112f,-.149f}},{-.65f,{-.101f,.097f,.042f}},
        {.192f,{-.175f,.066f,.197f}},{1.008f,{-.192f,.041f,.286f}},
        {1.861f,{-.093f,.099f,.295f}},{2.591f,{.059f,.119f,.301f}},
        {3.147f,{.118f,.072f,.343f}},{3.668f,{.167f,.012f,.385f}},
        {4.427f,{.269f,.044f,.368f}},{5.361f,{.411f,.106f,.276f}},
        {6.42f,{.422f,.033f,.131f}},{7.574f,{.343f,.021f,-.011f}},
        {8.455f,{.234f,.021f,-.113f}}};
    swim(g,role(13,.568f,.0311f,rgb(90,67,71)),scout,1.068f);
    static constexpr dark::Mark dash[]={
        {-3.5f,{-1.731f,.037f,.413f}},{-.756f,{-.977f,.074f,.492f}},
        {.173f,{-.749f,.058f,.55f}},{1.382f,{-.464f,.019f,.541f}},
        {2.496f,{-.098f,.037f,.521f}},{3.473f,{.162f,.063f,.496f}},
        {4.434f,{.437f,.035f,.459f}},{5.43f,{.612f,.037f,.283f}},
        {6.418f,{.727f,.049f,.226f}},{7.977f,{1.239f,.045f,.269f}}};
    swim(g,role(14,.392f,.0287f,rgb(74,52,58)),dash,1.415f);
    static constexpr dark::Mark sentinel[]={
        {-3.4f,{-.619f,.081f,-.636f}},{-.58f,{-.372f,.076f,-.307f}},
        {.774f,{-.223f,.073f,-.264f}},{2.107f,{-.038f,.082f,-.215f}},
        {2.873f,{.077f,.086f,-.117f}},{3.961f,{.091f,.108f,.015f}},
        {4.632f,{.017f,.149f,.133f}},{5.125f,{-.058f,.127f,.184f}},
        {5.792f,{-.101f,.061f,.259f}},{6.41f,{-.057f,.036f,.357f}},
        {6.876f,{.031f,.068f,.377f}},{7.384f,{.13f,.107f,.339f}},
        {8.011f,{.211f,.116f,.317f}},{8.781f,{.387f,.038f,.301f}}};
    swim(g,role(15,.601f,.0323f,rgb(88,59,66)),sentinel,1.064f);
    static constexpr dark::Mark retreat[]={
        {-4,{.819f,.027f,.63f}},{-.374f,{.427f,.04f,.49f}},{.508f,{.267f,.023f,.494f}},
        {1.185f,{.158f,.039f,.447f}},{1.892f,{.186f,.069f,.326f}},
        {2.51f,{.137f,.096f,.238f}},{3.402f,{.068f,.137f,.084f}},
        {4.617f,{-.071f,.099f,-.013f}},{6.35f,{-.164f,.129f,-.235f}},
        {8.37f,{-.341f,.08f,-.427f}}};
    swim(g,role(16,.426f,.0337f,rgb(89,68,74)),retreat,.861f);
    static constexpr dark::Mark high[]={
        {-4.67f,{-.854f,.054f,-.427f}},{.331f,{-.426f,.087f,-.143f}},
        {2.494f,{-.298f,.158f,-.012f}},{3.254f,{-.385f,.167f,.096f}},
        {4.213f,{-.467f,.123f,.193f}},{5.336f,{-.489f,.063f,.361f}},
        {6.957f,{-.758f,.032f,.549f}},{8.381f,{-.964f,.034f,.468f}}};
    swim(g,role(17,.451f,.0324f,rgb(104,67,69)),high,.98f);
    static constexpr dark::Mark late[]={
        {-4.72f,{.879f,.068f,.938f}},{.843f,{.772f,.012f,.552f}},
        {3.105f,{.741f,.043f,.267f}},{4.875f,{.569f,.052f,.134f}},
        {5.953f,{.417f,.037f,.079f}},{7.062f,{.267f,.071f,.136f}},
        {7.471f,{.229f,.104f,.229f}},{8.054f,{.121f,.126f,.233f}},
        {9.124f,{.038f,.106f,.11f}}};
    swim(g,role(18,.478f,.0314f,rgb(92,71,70)),late,1.241f);
    return cast;
}
struct Performances {
    // Only the contact correction travels between poses. Curvature, feeding
    // rhythms and timing are evaluated afresh at each 1/48 s. A lazy cache
    // gives identical results when seeking straight to any chosen frame.
    int step=-3;
    vector<Eel> previous,earlier;
    array<vector<Eel>,196> poses;
    void ensure(int frame){
        while(step<frame*2){
            ++step;
            vector<Eel> target=rawCast(step/48.f);
            if(!previous.empty())for(int i=0;i<int(target.size());i++){
                auto&a=target[i];auto&b=previous[i];
                for(int j=0;j<=nodes;j++){
                    V corr=b.p[j]-b.rest[j];
                    if(!earlier.empty()){
                        V old=earlier[i].p[j]-earlier[i].rest[j];
                        corr+=(corr-old)*.412f;
                    }
                    a.p[j]+=corr*.967f;
                }
                a.bounds();
            }
            relax(basin(),target);
            for(auto&a:target)for(int j=0;j<=nodes;j++){
                float clearance=a.p[j].y-a.r[j]-basin().bed(a.p[j]);
                float coat=ss(.0041f,-.0009f,clearance);
                float prior=previous.empty()?.265f*h(a.id,j,74):previous[a.id].silt[j];
                a.silt[j]=mix(prior*.9971f,1.f,.215f*coat);
            }
            if(step%2==0)poses[1+step/2]=target;
            earlier=std::move(previous);previous=std::move(target);
        }
    }
};
inline vector<Eel> school(float t){
    static Performances cache;
    int id=std::clamp(int(roundf(24.f*t)),0,191);
    cache.ensure(id+1);
    const auto&g=basin();
    auto cast=cache.poses[id+1];
    for(int i=0;i<int(cast.size());i++){
        auto&e=cast[i];const auto&before=cache.poses[id][i];const auto&after=cache.poses[id+2][i];
        for(int j=0;j<=nodes;j++){
            V a=before.p[j],b=after.p[j];
            V delta=(a+b)*.5f-e.p[j];
            e.p[j]+=delta*.37f;e.rest[j]=e.p[j];
            e.drift[j]=(g.world(b)-g.world(a))*12.f;
        }
        e.bounds();
    }
    relax(g,cast,9);
    return cast;
}
}
