#pragma once
#include "audio.hpp"

// Equalise the bandwidth of different contact filters for a unit white driver.
// The thin upper strand can then be moved in pitch without changing its weight.
namespace contact {
inline double colour(Band &b,double x){return b(x)*std::sqrt(3./b.a);}
inline double bell(double x,double centre,double width){return std::exp(-sq((x-centre)/width));}
inline double press(double t,double width){
    return t<=0||t>=width?0.:dt*(1.-wave(t/width+.25))/width;
}

// A damped displacement mode which can be struck again while it is ringing.
// This matters when the block first touches one cleat and then the other.
struct Ring {
    double c,s,x=0,y=0,g;
    Ring(double frequency,double decay,double weight):g(weight){
        double r=std::exp(-dt/decay);
        c=r*std::cos(tau*frequency*dt);s=r*std::sin(tau*frequency*dt);
    }
    double operator()(double force){
        x+=g*force;
        double q=x;x=c*x-s*y;y=s*q+c*y;return y;
    }
};
}

// Each breaking fibre starts a short bending oscillation. Many small local
// fractures can drive the same two broad modes of the larger sheet.
struct FibreGrains {
    struct Fibre {double x=0,y=0,c=0,s=0;};
    std::array<Fibre,24> parts{};
    int index=0;
    void fire(Random &r,double strength,double scale=1.){
        auto &g=parts[index];index=(index+1)%int(parts.size());
        double pitch=scale*(650.+6550.*sq(r.unit()));
        double loss=std::exp(-dt/(r.between(.0012,.0052)/(1.+pitch*.00019)));
        g.c=loss*std::cos(tau*pitch*dt);g.s=loss*std::sin(tau*pitch*dt);
        g.x=strength*r.between(.24,1.)*(r.unit()<.5?1.:-1.);g.y=0;
    }
    double tick(){
        double v=0.;
        for(auto &g:parts){
            double q=g.x;g.x=q*g.c-g.y*g.s;g.y=q*g.s+g.y*g.c;v+=g.y;
        }
        return v;
    }
};

// Pressure at the edge of two inked surfaces. The first patches come loose
// together, then a handful of larger sticky bridges let go separately.
struct Adhesion {
    Mix &m;
    void draw(Random r,double at,double len,double strength,double pan,bool sheet){
        using namespace contact;
        FibreGrains grain;
        Band pull(sheet?475.:365.,1.2),paper(1170.,1.1),rim(2810.,1.35);
        Low shade(sheet?4500.:3450.),drift(19.);
        double force=0;
        const double decay=std::exp(-dt/.0023);
        double pullAt=r.between(.17,.39),snag=r.between(.56,.76),release=r.between(.81,.9);
        double density=sheet?128.:r.between(163.,259.);
        m.source(at,len,pan,(sheet?.018:.015)*strength,Bus::Studio,.14,[&](double t){
            const double u=t/len;
            double pressure=.19+.86*bell(u,pullAt,.19)+.49*bell(u,snag,.16)+.85*bell(u,release,.031);
            force*=decay;
            if(r.unit()<dt*pressure*density){
                double a=r.between(.32,.91);
                grain.fire(r,a,.42+.39*u);force+=a;
            }
            double n=r.noise(),p=clamp(.85+drift(r.noise())*9.,.35,1.3);
            double rasp=(.23*colour(pull,n)+.10*colour(paper,n)+.041*colour(rim,n));
            double x=grain.tick();
            return shade(.64*x+rasp*(.19+.85*force))*p*window(t,len,.018,.109*len);
        });
    }
};
