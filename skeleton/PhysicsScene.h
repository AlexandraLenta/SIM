#pragma once
#include <utility>
#include "Scene.h"
#include "GameContext.h"
#include "callbacks.hpp"

class PhysicsScene :
    public Scene
{
public:

    explicit PhysicsScene(std::string name) : Scene(std::move(name)) {}
    virtual ~PhysicsScene() = default;

    void init() override;

    void cleanup() override;

    void update(double dt) override;

    void keyPress(unsigned char key, const physx::PxTransform& cameraTransform) override;

protected:
    virtual void onEnter() = 0;
    virtual void onUpdate(double dt) = 0;
    virtual void onExit() = 0;
    physx::PxScene* _scene = nullptr;
    ContactReportCallback m_contacts;
};