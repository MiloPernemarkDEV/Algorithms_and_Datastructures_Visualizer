#pragma once
#include "SceneManager.h"
#include "rWindow.h"
#include "Editor.h"
#include "UIManager.h"
#include <raylib.h>
class Application
{
public:
	Application();
	bool init();
	void run();
	void end();
private:
	Config config;
	SceneManager sceneManager;
	Editor editor;
	rWindow window;
	UIManager uiManager;
};

