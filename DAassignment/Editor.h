#pragma once
#include "SceneManager.h"
	
class Editor
{
public:
	Editor(SceneManager& sceneManager);
	void OnPressed();
private:
	SceneManager* sceneManager;

};

