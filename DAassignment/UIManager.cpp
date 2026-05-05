#define RAYGUI_IMPLEMENTATION
#include <raygui.h>

#include "UIManager.h"

UIManager::UIManager(SceneManager& sceneManager)
	: sceneManager(&sceneManager), editMode(true)
{
}

void UIManager::drawSceneSelection()
{
    GuiPanel({ 10, 10, 130, 205 }, "Scenes");
    
    if (GuiLabelButton({ 18, 38, 114, 24 }, "Bubble")) {
        sceneManager->changeScene(sceneIds.bubbleSortID);
    }

    if (GuiLabelButton({ 18, 67, 114, 24 }, "Heap")) {
        sceneManager->changeScene(sceneIds.heapSortID);  
    }

    if (GuiLabelButton({ 18, 96, 114, 24 }, "Insert")) {
        sceneManager->changeScene(sceneIds.insertionSortID);
    }

    if (GuiLabelButton({ 18, 125, 114, 24 }, "Maze")) {
        sceneManager->changeScene(sceneIds.mazeSceneID);
    }

    if (GuiLabelButton({ 18, 154, 114, 24 }, "Main Menu")) {
        sceneManager->changeScene(sceneIds.menuSceneID);
    }
    
}

void UIManager::update(float dT)
{
    drawSceneSelection();
}

void UIManager::drawStartButton(std::function<void()> startFunction)
{
    if (GuiLabelButton({ 0, 0, 0, 0 }, "START")) {
        startFunction();
    }
}