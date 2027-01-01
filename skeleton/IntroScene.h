#pragma once
#include "Scene.h"
#include <vector>

class Image;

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

private:
    static constexpr double SECONDS_PER_IMAGE = 5.0;

    static std::string NEXT_SCENE; // circular for now


    size_t _currentImg = 0;
    std::vector<Image> _images;

    double _timer = 0.0;

    // checks if there is another image, switches to it if yes, changes scene if not
    void next();

    // changes the scene to the next scene
    void finish();
};