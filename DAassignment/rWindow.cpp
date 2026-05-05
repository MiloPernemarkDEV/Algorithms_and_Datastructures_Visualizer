#include "rWindow.h"
#include <iostream>

rWindow::rWindow(Config& config)
	: config(&config)
{
}

bool rWindow::init()
{
	InitWindow(config->width, config->height, config->title); 
	if (!IsWindowReady()) {
		std::cerr << "Window not ready!" << std::endl;
		return false;
	}
	SetTargetFPS(config->targetFps);
	return true;
}