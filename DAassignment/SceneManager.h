#pragma once
#include "Scene.h"
#include "MenuScene.h"
#include "BubbleSort.h"	
#include "HeapSort.h"
#include "InsertionSort.h"
#include "MazeScene.h"
#include "SceneIds.h"
#include <unordered_map>
#include <memory>

class SceneManager
{
public:
	SceneManager();
	void update(float dT);
	void changeScene(int sceneID);
	void init();
	int getCurrentScene() const { return currentScene; };
private:
	void checkInput();
	std::unordered_map<int, std::shared_ptr<Scene>> scenes; 
	std::shared_ptr<MenuScene> menu;
	std::shared_ptr<BubbleSort> bubbleSort;
	std::shared_ptr<HeapSort> heapSort;
	std::shared_ptr<InsertionSort> insertionSort;
	std::shared_ptr<MazeScene> mazeScene;
	SceneIds sceneIds;
	int currentScene;
};

