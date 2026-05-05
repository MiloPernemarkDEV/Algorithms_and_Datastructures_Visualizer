#include "Application.h"

Application::Application()
	: editor(sceneManager), window(config), uiManager(sceneManager)
{
}

bool Application::init()
{
	window.init();
	sceneManager.init();

	return true;
}

void Application::run()
{
	while (!WindowShouldClose()) {
		const float deltaTime = GetFrameTime();
		BeginDrawing();
		ClearBackground(BLACK);
		

		sceneManager.update(deltaTime);
		uiManager.update(deltaTime);

		EndDrawing();
	}
}

void Application::end()
{
	CloseWindow();
}


