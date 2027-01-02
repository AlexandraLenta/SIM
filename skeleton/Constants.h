#pragma once
#include <vector>

static const int WINDOW_HEIGHT = 1080;
static const int WINDOW_WIDTH = 1920;

static const std::vector<const char*> INTRO_IMAGE_FILES = { "assets/intro1.png", "assets/intro2.png", "assets/intro3.png" };

static const std::string MAIN_MENU_SCENE = "MainMenu";
static const std::string INTRO_SCENE = "Intro";
static const std::string GAME_SCENE = "Game";

static constexpr double SECONDS_PER_IMAGE = 5.0;
