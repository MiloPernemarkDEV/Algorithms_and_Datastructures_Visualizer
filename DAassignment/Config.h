#pragma once
#include <raylib.h>

struct Config
{
	Config();

	const int width;
	const int height;
	int targetFps;
	Color backgroundColor;
	const char* title;
};

