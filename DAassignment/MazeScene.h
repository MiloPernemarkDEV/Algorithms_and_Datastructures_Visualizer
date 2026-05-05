#pragma once
#include "Scene.h"
#include <vector>
#include <deque>

enum class PathAlgorithm {
	BFS,
	DFS
};

class MazeScene : public Scene
{
public:
	MazeScene();
	void update(float dT) override;
	void shuffle() override;
	void start() override;
	void reset() override;
	void stop() override;
	void setActive(bool flag) override;
private:
	struct Node {
		int x;
		int y;
	};

	static constexpr int gridSize = 25;
	void generateMaze();
	void drawMaze() const;
	void initializeSearch();
	void stepSearch();
	void reconstructPath(const std::vector<std::vector<Node>>& parent);
	bool inBounds(int x, int y) const;
	bool hasAnyPath() const;
	void moveMouse(float dT);
	void drawUi();

	std::vector<std::vector<int>> maze;
	std::vector<std::vector<bool>> visited;
	std::vector<std::vector<Node>> parent;
	std::deque<Node> frontier;
	std::vector<Node> finalPath;
	Node startNode;
	Node endNode;
	bool isActive;
	bool running;
	bool pathFound;
	PathAlgorithm selectedAlgorithm;
	float mouseProgress;
};
