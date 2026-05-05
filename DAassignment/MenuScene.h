#pragma once
#include "Scene.h"
#include "Config.h"
#include <functional>

class MenuScene : public Scene
{
public:
	MenuScene() = default;
	MenuScene(Config& get_config);
	void update(float dT) override;
	void start() override;
	void stop() override;
	void shuffle() override;
	void reset() override;
	void setActive(bool flag) override;
	void setSceneChangeHandler(std::function<void(int)> handler);
private:
	Config* config;
	bool isActive;
	std::function<void(int)> onChangeScene;
};

