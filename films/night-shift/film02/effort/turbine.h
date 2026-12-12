// The scoured patch is permanent. A blade is driven only when a disc
// reaches it. Neighbouring leaves share a pressure front but retain
// individual launch, stall, side-slip, flutter and braking friction.
inline void jet(V& p,float& yaw,float& pitch,float& roll,float& curl,float t,int seed){
    if(p.y>.101f||p.z<1.064f||p.z>3.27f||std::abs(p.x)>.718f)return;
    Rng q(unsigned(seed)*7103u+5821u);
    float side=sign(p.x+.019f*q.pm());
    float distal=sat((2.972f-p.z)/1.209f);
    float damper=(1-ease(std::abs(p.x),.472f,.716f))*ease(p.z,1.055f,1.528f);
    float start=60.356f+distal*1.047f+q.f(.016f,.129f)+std::abs(p.x)*.142f;
    if(t<start)return;
    float flight=q.f(.432f,.893f)*(.826f+.174f*damper);
    float age=t-start;
    float x=sat(age/flight),a=tau*q.f(),phase=a+age*q.f(8.21f,15.8f);
    float height=q.f(.124f,.612f)*(.447f+.665f*damper);
    if(seed%10==2)height*=1.7f;
    float ballistic=4*x*(1-x),w=ballistic*damper;
    float width=(.693f-std::abs(p.x)+q.f(.062f,.814f))*damper;
    float reach=q.f(-.548f,.34f);
    float fan=x*(1.7f-.7f*x),landing=sat((age-flight)/.326f),skid=landing*(2-landing)*damper;
    float decay=4*landing*(1-landing)*damper;
    p.x+=side*(width*fan+.066f*std::sin(phase)*w+.11f*skid);
    p.z+=damper*reach*fan-.236f*w+.088f*w*std::cos(phase*.74f)-.086f*skid;
    p.y+=w*(height+.044f*std::sin(phase))+.041f*decay;
    float spin=q.f(1.18f,5.007f);
    yaw+=side*damper*(spin*fan+.212f*skid)+.357f*w*std::sin(phase);
    pitch+=w*(.458f+.773f*std::cos(phase))-.168f*decay;
    roll+=side*w*(.672f*std::sin(phase*.53f)+.181f)+tau*(seed%5==1?1.f:0.f)*ease(x,.08f,.946f);
    curl+=.187f*w*std::sin(phase+.517f);
}
