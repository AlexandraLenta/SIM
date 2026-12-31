#pragma once
#include "Scene.h"

class IntroScene : public Scene
{
public:
    explicit IntroScene(std::string name) : Scene(std::move(name)) {}
    virtual ~IntroScene() = default;

    void init() override;

    void cleanup() override;

    void update(double dt) override;

    void keyPress(unsigned char key, const physx::PxTransform& cameraTransform) override;

    void renderUI() override;
    void mouseClick(int x, int y) override;
    void mouseMove(int x, int y) override;
};