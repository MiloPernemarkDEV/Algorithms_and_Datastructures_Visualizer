#include "InsertionSort.h"
#include <raylib.h>
#include <raygui.h>
#include <algorithm>

InsertionSort::InsertionSort()
	: i(1), j(0), key(0), keyLoaded(false), running(false), sorted(false), isActive(false), comparisons(0), swaps(0)
{
	bars.initialize(100, 5, 104);
}

void InsertionSort::update(float dT)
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

void InsertionSort::shuffle()
{
	bars.shuffle();
	i = 1;
	j = 0;
	key = 0;
	keyLoaded = false;
	comparisons = 0;
	swaps = 0;
	sorted = false;
	running = false;
}

void InsertionSort::start()
{
	if (!sorted) {
		running = true;
	}
}

void InsertionSort::reset()
{
	shuffle();
}

void InsertionSort::stop()
{
	running = false;
}

void InsertionSort::setActive(bool flag)
{
	isActive = flag;
}

void InsertionSort::stepAlgorithm()
{
	auto& values = bars.getValues();
	auto& states = bars.getStates();
	std::fill(states.begin(), states.end(), BarState::Default);

	const int n = static_cast<int>(values.size());
	if (i >= n) {
		sorted = true;
		running = false;
		bars.markSorted();
		return;
	}

	if (!keyLoaded) {
		key = values[i];
		j = i - 1;
		keyLoaded = true;
	}

	if (j >= 0) {
		++comparisons;
		states[j] = BarState::Comparing;
		states[j + 1] = BarState::Comparing;
		if (values[j] > key) {
			values[j + 1] = values[j];
			states[j] = BarState::Swapping;
			states[j + 1] = BarState::Swapping;
			++swaps;
			--j;
			return;
		}
	}

	values[j + 1] = key;
	++i;
	keyLoaded = false;
}

void InsertionSort::drawControls()
{
	DrawText("Sorting: Insertion Sort", 170, 10, 28, RAYWHITE);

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
	DrawText(TextFormat("Swaps/Shifts: %d", swaps), 900, 50, 22, YELLOW);

	if (sorted) {
		DrawText("Complete!", 1080, 20, 28, GREEN);
	}
}
