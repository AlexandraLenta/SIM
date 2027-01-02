#pragma once
#include "RenderUtils.hpp"

struct Controls { int up, down, left, right; };

class Player
{
public:
	Player(physx::PxScene* scene, physx::PxVec3 pos, Controls keys, Vector4 color, float speed = 10.f);
	~Player();

	void update();

private:
	Controls _keys;
	physx::PxRigidDynamic* _rigidBody = nullptr;
	RenderItem* _shape = nullptr;

	float _speed;
};

