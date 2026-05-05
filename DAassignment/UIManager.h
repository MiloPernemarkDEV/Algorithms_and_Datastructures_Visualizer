#pragma once
#include "SceneManager.h"
#include "SceneIds.h"
#include <functional>

class UIManager
{
public:
	UIManager(SceneManager& sceneManager);
	void drawSceneSelection();
	void update(float dT);
	void drawStartButton(std::function<void()> startFunction);
private:
	SceneManager* sceneManager;
	SceneIds sceneIds;
	bool editMode;
	char text[32] = "\0";
};

