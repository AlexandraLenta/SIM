#pragma once
#include "PhysicsScene.h"
#include <memory>
#include "Player.h"

class GameScene :
    public PhysicsScene
{
public:

    explicit GameScene(std::string name) : PhysicsScene(std::move(name)) {}

    void init() override;

    void cleanup() override;

    void update(double dt) override;

    void keyPress(unsigned char key, const physx::PxTransform& cameraTransform) override;

protected:
    virtual void onEnter() override;
    virtual void onUpdate(double dt) override;
    virtual void onExit() override;

    std::unique_ptr<Player> _p1, _p2;
};

