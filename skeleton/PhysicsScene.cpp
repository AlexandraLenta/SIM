#include "PhysicsScene.h"

void PhysicsScene::init() {
    physx::PxSceneDesc desc(ctx().physics->getTolerancesScale());
    desc.gravity = physx::PxVec3(0.f, -9.8f, 0.f);
    desc.cpuDispatcher = ctx().dispatcher;
    desc.filterShader = contactReportFilterShader;
    desc.simulationEventCallback = &m_contacts;
    _scene = ctx().physics->createScene(desc);
    onEnter();
}

void PhysicsScene::update(double dt) {
    onUpdate(dt);   // fuerzas, spawn, remove, antes que simulate

    _scene->simulate(static_cast<physx::PxReal>(dt));
    _scene->fetchResults(true);
}
void PhysicsScene::cleanup() {
    onExit();
    _scene->release();
    _scene = nullptr;
}

void PhysicsScene::keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {

}