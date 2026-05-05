#pragma once
#include "Scene.h"
#include "BarArray.h"
#include <vector>

class HeapSort : public Scene
{
public:
	HeapSort();
	void update(float dT) override;
	void shuffle() override;
	void start() override;
	void reset() override;
	void stop() override;
	void setActive(bool flag) override;
private:
	void stepAlgorithm();
	void drawControls();
	void buildHeapSnapshot();
	void buildSortSnapshots();
	void heapify(std::vector<int>& arr, int n, int i);
	BarArray bars;
	std::vector<std::vector<int>> frames;
	int frameIndex;
	bool running;
	bool sorted;
	bool isActive;
	int comparisons;
	int swaps;
};

