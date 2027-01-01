#include "IntroScene.h"
#include <iostream>
#include "Render/Image.h"
#include "SceneManager.h"

void IntroScene::init() {
    _currentImg = 0;
    _timer = 0.0;
    for (const char* path : INTRO_IMAGE_FILES) {
        _images.push_back(loadOrGetImage(path));
    }
}

void IntroScene::cleanup() {
    _images.clear();
}

void IntroScene::update(double dt) {
    _timer += dt;

    if (_timer >= SECONDS_PER_IMAGE) {
        next();
    }
}

void IntroScene::next() {
    _timer = 0;
    if (_currentImg + 1 < _images.size()) {
        _currentImg++;
    }
    else {
        finish();
    }
}

void IntroScene::finish() {
    SceneManager::instance().changeScene(NEXT_SCENE);
}

void IntroScene::keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {
    // space
    if (key == ' ') {
        next();
    }
    // enter key
    else if (key == 13) {
        finish();
    }
}

void IntroScene::renderUI()
{
    if (_currentImg < _images.size()) {
        _images[_currentImg].drawFit();
    }
}

void IntroScene::mouseClick(int x, int y) {
    next();
}

void IntroScene::mouseMove(int x, int y) {
}

std::string IntroScene::NEXT_SCENE = "MainMenu";