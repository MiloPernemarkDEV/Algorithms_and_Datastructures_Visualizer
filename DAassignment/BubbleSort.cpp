#include "BubbleSort.h"
#include <raylib.h>
#include <raygui.h>
#include <algorithm>

BubbleSort::BubbleSort()
	: pass(0), index(0), running(false), sorted(false), isActive(false), comparisons(0), swaps(0)
{
	bars.initialize(100, 5, 104);
}

void BubbleSort::update(float dT)	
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

void BubbleSort::shuffle()
{
	bars.shuffle();
	pass = 0;
	index = 0;
	comparisons = 0;
	swaps = 0;
	sorted = false;
	running = false;
}

void BubbleSort::start()
{
	if (!sorted) {
		running = true;
	}
}

void BubbleSort::reset()
{
	shuffle();
}

void BubbleSort::stop()
{
	running = false;
}

void BubbleSort::setActive(bool flag)
{
	isActive = flag;
}

void BubbleSort::stepAlgorithm()
{
	auto& values = bars.getValues();
	auto& states = bars.getStates();
	std::fill(states.begin(), states.end(), BarState::Default);

	const int n = static_cast<int>(values.size());
	if (pass >= n - 1) {
		sorted = true;
		running = false;
		bars.markSorted();
		return;
	}

	const int limit = n - 1 - pass;
	if (index < limit) {
		states[index] = BarState::Comparing;
		states[index + 1] = BarState::Comparing;
		++comparisons;
		if (values[index] > values[index + 1]) {
			std::swap(values[index], values[index + 1]);
			states[index] = BarState::Swapping;
			states[index + 1] = BarState::Swapping;
			++swaps;
		}
		++index;
		return;
	}

	++pass;
	index = 0;
}

void BubbleSort::drawControls()
{
	DrawText("Sorting: Bubble Sort", 170, 10, 28, RAYWHITE);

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
