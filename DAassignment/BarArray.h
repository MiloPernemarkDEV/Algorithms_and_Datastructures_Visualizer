#pragma once
#include <vector>
#include <raylib.h>

enum class BarState {
	Default,
	Comparing,
	Swapping,
	Sorted
};

class BarArray
{
public:
	BarArray();
	void initialize(int count, int minValue, int maxValue);
	void shuffle();
	void resetStates();
	void draw();
	void markSorted();
	void setState(BarState& state, int index) { states[index] = state; };
	void setValue(int value, int index) { values[index] = value; };
	
	int size() const { return static_cast<int>(values.size()); }
	std::vector<int>& getValues() { return values; };
	std::vector<BarState>& getStates () { return states; };
private:
	Color getColorForState(BarState state) const;
	int minValue;
	int maxValue;
	std::vector<int> values;
	std::vector<BarState> states;
};

