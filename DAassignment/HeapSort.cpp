#include "HeapSort.h"
#include <raylib.h>
#include <raygui.h>
#include <algorithm>

HeapSort::HeapSort()
	: frameIndex(0), running(false), sorted(false), isActive(false), comparisons(0), swaps(0)
{
	bars.initialize(100, 5, 104);
}

void HeapSort::update(float dT)
{
	(void)dT;
	if (!isActive) {
		return;
	}

	if (IsKeyPressed(KEY_S)) {
		start();
	}
	if (IsKeyPressed(KEY_P)) {
		stop();
	}
	if (IsKeyPressed(KEY_R)) {
		reset();
	}
	if (IsKeyPressed(KEY_H)) {
		shuffle();
	}

	if (running && !sorted) {
		stepAlgorithm();
	}

	bars.draw();
	drawControls();
}

void HeapSort::shuffle()
{
	bars.shuffle();
	frames.clear();
	frameIndex = 0;
	comparisons = 0;
	swaps = 0;
	sorted = false;
	running = false;
}

void HeapSort::start()
{
	if (sorted) {
		return;
	}

	if (frames.empty()) {
		buildSortSnapshots();
	}
	running = true;
}

void HeapSort::reset()
{
	shuffle();
}

void HeapSort::stop()
{
	running = false;
}

void HeapSort::setActive(bool flag)
{
	isActive = flag;
}

void HeapSort::stepAlgorithm()
{
	if (frameIndex >= static_cast<int>(frames.size())) {
		running = false;
		sorted = true;
		bars.markSorted();
		return;
	}

	bars.getValues() = frames[frameIndex];
	std::fill(bars.getStates().begin(), bars.getStates().end(), BarState::Default);
	++frameIndex;
}

void HeapSort::drawControls()
{
	DrawText("Sorting: Heap Sort", 170, 10, 28, RAYWHITE);

	if (GuiButton({ 170, 45, 90, 28 }, "Start")) {
		start();
	}
	if (GuiButton({ 270, 45, 90, 28 }, "Pause")) {
		stop();
	}
	if (GuiButton({ 370, 45, 90, 28 }, "Reset")) {
		reset();
	}
	if (GuiButton({ 470, 45, 90, 28 }, "Shuffle")) {
		shuffle();
	}

	DrawText(TextFormat("Comparisons: %d", comparisons), 900, 20, 22, YELLOW);
	DrawText(TextFormat("Swaps: %d", swaps), 900, 50, 22, YELLOW);

	if (sorted) {
		DrawText("Complete!", 1080, 20, 28, GREEN);
	}
}

void HeapSort::buildHeapSnapshot()
{
	frames.push_back(bars.getValues());
}

void HeapSort::buildSortSnapshots()
{
	frames.clear();
	frameIndex = 0;
	comparisons = 0;
	swaps = 0;
	sorted = false;

	auto arr = bars.getValues();
	const int n = static_cast<int>(arr.size());

	for (int i = n / 2 - 1; i >= 0; --i) {
		heapify(arr, n, i);
		frames.push_back(arr);
	}

	for (int i = n - 1; i > 0; --i) {
		std::swap(arr[0], arr[i]);
		++swaps;
		frames.push_back(arr);
		heapify(arr, i, 0);
		frames.push_back(arr);
	}
}

void HeapSort::heapify(std::vector<int>& arr, int n, int i)
{
	int largest = i;
	const int left = 2 * i + 1;
	const int right = 2 * i + 2;

	if (left < n) {
		++comparisons;
		if (arr[left] > arr[largest]) {
			largest = left;
		}
	}

	if (right < n) {
		++comparisons;
		if (arr[right] > arr[largest]) {
			largest = right;
		}
	}

	if (largest != i) {
		std::swap(arr[i], arr[largest]);
		++swaps;
		heapify(arr, n, largest);
	}
}
