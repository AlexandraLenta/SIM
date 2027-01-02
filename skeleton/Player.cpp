#include "Player.h"
#include "GameContext.h"
#include "Input.h"

Player::Player(physx::PxScene* scene, physx::PxVec3 pos, Controls keys, Vector4 color, float speed)
    : _keys(keys), _speed(speed) {

    // rigidbody
    _rigidBody = ctx().physics->createRigidDynamic(physx::PxTransform(pos));
    
    // shape for body
    physx::PxShape* shape = CreateShape(physx::PxSphereGeometry(1.f), ctx().material);
    
    // attach to rigid body
    _rigidBody->attachShape(*shape);
    
    physx::PxRigidBodyExt::updateMassAndInertia(*_rigidBody, 1.f);
    
    // only move in x and y
    _rigidBody->setRigidDynamicLockFlags(physx::PxRigidDynamicLockFlag::eLOCK_LINEAR_Z | physx::PxRigidDynamicLockFlag::eLOCK_ANGULAR_X | physx::PxRigidDynamicLockFlag::eLOCK_ANGULAR_Y | physx::PxRigidDynamicLockFlag::eLOCK_ANGULAR_Z);
    
    // no gravity
    _rigidBody->setActorFlag(physx::PxActorFlag::eDISABLE_GRAVITY, true);

    // add to scene
    scene->addActor(*_rigidBody);

    _shape = new RenderItem(shape, _rigidBody, color);
    
    shape->release();
}

Player::~Player() 
{ 
    _rigidBody->release(); _shape->release();
}

void Player::update() {
    const bool* k = keyStates();

    physx::PxVec3 dir(float(k[_keys.right]) - float(k[_keys.left]), float(k[_keys.up]) - float(k[_keys.down]), 0.f);

    // if its moving, normalize dir
    const bool moving = dir.magnitudeSquared() > 0.f;
    
    if (moving) 
        dir.normalize();

    // zero if nothing pressed
    const physx::PxVec3 target = dir * _speed;

    // if player is not pressing keys, slow down by 4%, else speed up by 15%
    const float blend = moving ? 0.15f : 0.04f;

    physx::PxVec3 v = _rigidBody->getLinearVelocity();


    v += (target - v) * blend;

    _rigidBody->setLinearVelocity(v);
}