#include "MenuScene.h"
#include "SceneIds.h"
#include <raygui.h>

MenuScene::MenuScene(Config& get_config)
	: isActive(false), config(&get_config)
{
}

void MenuScene::update(float dT)
{
	(void)dT;
	if (isActive) {
		SceneIds ids;
		DrawText("Main Menu", 520, 20, 40, RAYWHITE);
		DrawText("Sorting Visualizer + Maze Pathfinding", 330, 75, 30, SKYBLUE);
		DrawText("Select a scene", 540, 125, 24, LIGHTGRAY);

		GuiPanel({ 460, 160, 360, 260 }, "Scenes");

		if (GuiButton({ 500, 200, 280, 35 }, "Bubble Sort")) {
			if (onChangeScene) onChangeScene(ids.bubbleSortID);
		}
		if (GuiButton({ 500, 245, 280, 35 }, "Heap Sort")) {
			if (onChangeScene) onChangeScene(ids.heapSortID);
		}
		if (GuiButton({ 500, 290, 280, 35 }, "Insertion Sort")) {
			if (onChangeScene) onChangeScene(ids.insertionSortID);
		}
		if (GuiButton({ 500, 335, 280, 35 }, "Maze Pathfinding")) {
			if (onChangeScene) onChangeScene(ids.mazeSceneID);
		}
	}
}

void MenuScene::start()
{
	
}

void MenuScene::stop()
{

}

void MenuScene::shuffle()
{
}

void MenuScene::reset()
{
}

void MenuScene::setActive(bool flag)
{
	isActive = flag;
}

void MenuScene::setSceneChangeHandler(std::function<void(int)> handler)
{
	onChangeScene = handler;
}
