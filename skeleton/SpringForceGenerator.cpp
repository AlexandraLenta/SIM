#include "SpringForceGenerator.h"

SpringForceGenerator::SpringForceGenerator(double k, double restL, Particle* first, Particle* second, float dampRatio)
	: ForceGenerator(), _k(k), _restingLength(restL), _firstParticle(first), _secondParticle(second), _dampingRatio(dampRatio) {}

void SpringForceGenerator::applyForceToParticle(Particle* p, double t) {
	if (!_firstParticle->alive || !_secondParticle->alive) return;

	Vector3D relativePos = _secondParticle->position.p - _firstParticle->position.p;

	const float length = relativePos.magnitude();

	Vector3D force;

	const float deltaX = length - _restingLength;

	float bc1 = 2 * sqrt(_firstParticle->simulatedMass * _k);
	float bc2 = 2 * sqrt(_secondParticle->simulatedMass * _k);

	float b1 = bc1 * _dampingRatio;
	float b2 = bc2 * _dampingRatio;

	force = relativePos.normalized() * deltaX * _k;

	_firstParticle->applyForce(force - b1 * _firstParticle->velocity);
	_secondParticle->applyForce(Vector3D{-force.x(), -force.y(), -force.z()} - b2 * _secondParticle->velocity);

}

void SpringForceGenerator::applyForce(std::vector<Particle*> p, double t) {
	if (_isActive) {
		applyForceToParticle(nullptr, t);
	}
}

void SpringForceGenerator::setK(double k) {
	_k = k;
}

double SpringForceGenerator::getK() {
	return _k;
}

AnchoredSpringForceGenerator::AnchoredSpringForceGenerator(double k, double restL, const Vector3D& anchorPos, Particle* first, float dampRatio) : SpringForceGenerator(k, restL, first, nullptr, dampRatio) {
	_secondParticle = new Particle();
	_secondParticle->position = physx::PxTransform(anchorPos);
	_secondParticle->velocity = { 0, 0, 0 };
}

AnchoredSpringForceGenerator::~AnchoredSpringForceGenerator() {
	delete _secondParticle;
	_secondParticle = nullptr;
}
void AnchoredSpringForceGenerator::applyForceToParticle(Particle* p, double t) {
	if (!_firstParticle->alive || !_secondParticle->alive) return;

	Vector3D relativePos = _secondParticle->position.p - _firstParticle->position.p;

	const float length = relativePos.magnitude();

	Vector3D force;

	const float deltaX = length - _restingLength;

	float bc = 2 * sqrt(_firstParticle->simulatedMass * _k);

	float b = bc * _dampingRatio;

	force = relativePos.normalized() * deltaX * _k;

	_firstParticle->applyForce(force - b * _firstParticle->velocity);
}

ElasticForceGenerator::ElasticForceGenerator(double k, double restL, Particle* first, Particle* second, float dampRatio) : SpringForceGenerator(k, restL, first, second, dampRatio) {}

void ElasticForceGenerator::applyForceToParticle(Particle* p, double t) {
	if (!_firstParticle->alive || !_secondParticle->alive) return;

	Vector3D relativePos = _secondParticle->position.p - _firstParticle->position.p;

	const float length = relativePos.magnitude();
	
	// loose elastic
	if (length <= _restingLength) {
		return;
	}

	Vector3D force;

	const float deltaX = length - _restingLength;

	force = relativePos.normalized() * deltaX * _k;

	float bc1 = 2 * sqrt(_firstParticle->simulatedMass * _k);
	float bc2 = 2 * sqrt(_secondParticle->simulatedMass * _k);

	float b1 = bc1 * _dampingRatio;
	float b2 = bc2 * _dampingRatio;

	_firstParticle->applyForce(force - b1 * _firstParticle->velocity);
	_secondParticle->applyForce(Vector3D{ -force.x(), -force.y(), -force.z() } - b2 * _secondParticle->velocity);
}