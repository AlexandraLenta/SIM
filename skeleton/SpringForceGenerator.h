#pragma once
#include "ForceGenerator.h"

// Force generator between two particles linked by a spring
class SpringForceGenerator :
    public ForceGenerator
{
public:
    SpringForceGenerator(double k, double restL, Particle* first, Particle* second, float dampRatio = 0.1f);

    void virtual applyForce(std::vector<Particle*> p, double t) override;
    void applyForceToParticle(Particle* p, double t) override;

    void setK(double k);
    double getK();

protected:
    double _k;
    double _restingLength;
    Particle* _firstParticle;
    Particle* _secondParticle;
    float _dampingRatio;
};

// Force generator for a particle anchored to a static object by a spring
class AnchoredSpringForceGenerator : 
    public SpringForceGenerator 
{
public:
    AnchoredSpringForceGenerator(double k, double restL, const Vector3D& anchorPos, Particle* first, float dampRatio = 0.1f);
    ~AnchoredSpringForceGenerator();

    void applyForceToParticle(Particle* p, double t) override;
};

// Force generator between two particles linked by a spring, with elastic behavior 
// (does not keep pulling when the length is lower than the resting length of the elastic)
class ElasticForceGenerator :
    public SpringForceGenerator {
public:
    ElasticForceGenerator(double k, double restL, Particle* first, Particle* second, float dampRatio = 0.1f);

    void applyForceToParticle(Particle* p, double t) override;
};