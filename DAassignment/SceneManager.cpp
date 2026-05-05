#include "SceneManager.h"

SceneManager::SceneManager()
{
	menu = std::make_shared<MenuScene>();
	bubbleSort = std::make_shared<BubbleSort>();
	heapSort = std::make_shared<HeapSort>();
	insertionSort = std::make_shared<InsertionSort>();
	mazeScene = std::make_shared<MazeScene>();
	menu->setSceneChangeHandler([this](int sceneID) { changeScene(sceneID); });

	scenes.try_emplace(sceneIds.menuSceneID, menu);
	scenes.try_emplace(sceneIds.bubbleSortID, bubbleSort);
	scenes.try_emplace(sceneIds.heapSortID, heapSort);
	scenes.try_emplace(sceneIds.insertionSortID, insertionSort);
	scenes.try_emplace(sceneIds.mazeSceneID, mazeScene);

	currentScene = sceneIds.menuSceneID;
}

void SceneManager::update(float dT)
{
	
	const auto& current = scenes.find(currentScene);
	if (current != scenes.end()) {
		current->second->setActive(true);
		current->second->update(dT);
	}
	checkInput();
}

void SceneManager::changeScene(int sceneID)
{
	const auto& current = scenes.find(currentScene);
	if (current != scenes.end()) {
		current->second->setActive(false);
	}

	const auto& next = scenes.find(sceneID);
	if (next != scenes.end()) {
		next->second->setActive(true);
		currentScene = sceneID;
	}
}

void SceneManager::init()
{
}

void SceneManager::checkInput()
{
	if (IsKeyPressed(KEY_TWO)) {
		changeScene(sceneIds.bubbleSortID);
	}

	if (IsKeyPressed(KEY_ONE)) {
		changeScene(sceneIds.menuSceneID);
	}

	if (IsKeyPressed(KEY_THREE)) {
		changeScene(sceneIds.heapSortID);
	}

	if (IsKeyPressed(KEY_FOUR)) {
		changeScene(sceneIds.insertionSortID);
	}

	if (IsKeyPressed(KEY_FIVE)) {
		changeScene(sceneIds.mazeSceneID);
	}
}




