#pragma once
#include <raylib.h>
#include "Config.h"
class rWindow
{
public:
	rWindow(Config& config);
	bool init();
private:
	Config* config;
};

