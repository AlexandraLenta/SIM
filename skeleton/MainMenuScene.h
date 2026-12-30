#pragma once
#include "Scene.h"
class MainMenuScene :
    public Scene
{
public:

    explicit MainMenuScene(std::string name) : Scene(std::move(name)) {}
    virtual ~MainMenuScene() = default;

    void init() override;

    void cleanup() override;

    void update(double dt) override;

    void keyPress(unsigned char key, const physx::PxTransform& cameraTransform) override;
};