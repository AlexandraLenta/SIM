#pragma once
#include "Scene.h"
#include <vector>
#include <queue>

class RenderItem;
class Button;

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

    void renderUI() override;
    void mouseClick(int x, int y) override;
    void mouseMove(int x, int y) override;

private:
    std::vector<RenderItem*> _items;
    std::deque<physx::PxTransform> _transforms;

    Button* _startButton;

    bool _hover = false;
};