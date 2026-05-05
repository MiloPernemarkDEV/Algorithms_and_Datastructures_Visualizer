#include "BarArray.h"
#include <algorithm>
#include <numeric>
#include <random>

BarArray::BarArray()
	: minValue(5), maxValue(100)
{
}

void BarArray::initialize(int count, int minValueIn, int maxValueIn)
{
	minValue = minValueIn;
	maxValue = maxValueIn;
	values.resize(count);
	states.assign(count, BarState::Default);
	std::iota(values.begin(), values.end(), minValue);
	shuffle();
}

void BarArray::shuffle()
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::shuffle(values.begin(), values.end(), gen);
	resetStates();
}

void BarArray::resetStates()
{
	std::fill(states.begin(), states.end(), BarState::Default);
}

void BarArray::draw()
{
	if (values.empty()) {
		return;
	}

	const int originX = 20;
	const int originY = 620;
	const int drawWidth = 1240;
	const int maxHeight = 470;

	const float barWidth = static_cast<float>(drawWidth) / static_cast<float>(values.size());
	const float valueRange = static_cast<float>(std::max(1, maxValue - minValue));

	for (int i = 0; i < static_cast<int>(values.size()); ++i) {
		const float normalized = static_cast<float>(values[i] - minValue) / valueRange;
		const float height = 10.0F + normalized * static_cast<float>(maxHeight);
		const Rectangle barRect{
			originX + i * barWidth,
			originY - height,
			std::max(1.0F, barWidth - 1.0F),
			height
		};
		DrawRectangleRec(barRect, getColorForState(states[i]));
	}
}

void BarArray::markSorted()
{
	std::fill(states.begin(), states.end(), BarState::Sorted);
}

Color BarArray::getColorForState(BarState state) const
{
	switch (state) {
	case BarState::Comparing:
		return ORANGE;
	case BarState::Swapping:
		return RED;
	case BarState::Sorted:
		return GREEN;
	case BarState::Default:
	default:
		return SKYBLUE;
	}
}
