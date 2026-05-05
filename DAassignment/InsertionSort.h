#pragma once
#include "Scene.h"
#include "BarArray.h"

class InsertionSort : public Scene
{
public:
	InsertionSort();
	void update(float dT) override;
	void shuffle() override;
	void start() override;
	void reset() override;
	void stop() override;
	void setActive(bool flag) override;
private:
	void stepAlgorithm();
	void drawControls();
	BarArray bars;
	int i;
	int j;
	int key;
	bool keyLoaded;
	bool running;
	bool sorted;
	bool isActive;
	int comparisons;
	int swaps;
};
