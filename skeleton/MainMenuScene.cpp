#include "MainMenuScene.h"
#include "RenderUtils.hpp"
#include "Vector3D.h"
#include "Button.h"
#include "SceneManager.h"
#include <iostream>

void MainMenuScene::init() {

	_startButton = new Button(0.5, 0.5, 0.4, 0.2, "START GAME");
}

void MainMenuScene::cleanup() {

}

void MainMenuScene::update(double dt) {
}

void MainMenuScene::keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {

}

void MainMenuScene::renderUI()
{
	_startButton->draw(_hover); 
}

void MainMenuScene::mouseClick(int x, int y) {
    if (_startButton->contains(x, y)) 
		SceneManager::instance().changeScene("Intro");
}

void MainMenuScene::mouseMove(int x, int y) {
	_hover = _startButton->contains(x, y);      // detect hover
}