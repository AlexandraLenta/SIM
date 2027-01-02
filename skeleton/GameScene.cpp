#include "GameScene.h"

void GameScene::onEnter() {

    _p1 = std::make_unique<Player>(_scene, physx::PxVec3(-5, 2, 0),
                    Controls{ 'w', 's', 'a', 'd' },
                    Vector4(1, 0, 0, 1));

    _p2 = std::make_unique<Player>(_scene, physx::PxVec3(5, 2, 0),
                    Controls{ 256 + GLUT_KEY_UP, 256 + GLUT_KEY_DOWN,
                              256 + GLUT_KEY_LEFT, 256 + GLUT_KEY_RIGHT }, 
                    Vector4(0, 0, 1, 1));
}

void GameScene::onUpdate(double dt) {
    _p1->update();
    _p2->update();
}

void GameScene::onExit() {
    _p1.reset();
    _p2.reset();
}