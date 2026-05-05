#pragma once
#include "Scene.h"
#include "BarArray.h"

class BubbleSort : public Scene
{
public:
	BubbleSort();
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
	int pass;
	int index;
	bool running;
	bool sorted;
	bool isActive;
	int comparisons;
	int swaps;
};

