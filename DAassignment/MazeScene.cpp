#include "MazeScene.h"
#include <raylib.h>
#include <raygui.h>
#include <queue>
#include <random>
#include <algorithm>

MazeScene::MazeScene()
	: startNode{ 0, 0 }, endNode{ gridSize - 1, gridSize - 1 }, isActive(false), running(false),
	pathFound(false), selectedAlgorithm(PathAlgorithm::BFS), mouseProgress(0.0F)
{
	generateMaze();
}

void MazeScene::update(float dT)
{
	if (!isActive) {
		return;
	}

	if (IsKeyPressed(KEY_B)) {
		selectedAlgorithm = PathAlgorithm::BFS;
		reset();
	}
	if (IsKeyPressed(KEY_D)) {
		selectedAlgorithm = PathAlgorithm::DFS;
		reset();
	}
	if (IsKeyPressed(KEY_S)) {
		start();
	}
	if (IsKeyPressed(KEY_R)) {
		reset();
	}
	if (IsKeyPressed(KEY_H)) {
		shuffle();
	}
	if (IsKeyPressed(KEY_P)) {
		stop();
	}

	if (running) {
		for (int step = 0; step < 8 && running; ++step) {
			stepSearch();
		}
	}

	moveMouse(dT);
	drawMaze();
	drawUi();
}

void MazeScene::shuffle()
{
	generateMaze();
}

void MazeScene::start()
{
	if (running) {
		return;
	}
	initializeSearch();
	running = true;
}

void MazeScene::reset()
{
	visited.assign(gridSize, std::vector<bool>(gridSize, false));
	finalPath.clear();
	frontier.clear();
	parent.assign(gridSize, std::vector<Node>(gridSize, { -1, -1 }));
	pathFound = false;
	mouseProgress = 0.0F;
	running = false;
}

void MazeScene::stop()
{
	running = false;
}

void MazeScene::setActive(bool flag)
{
	isActive = flag;
}

void MazeScene::generateMaze()
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<float> dist(0.0F, 1.0F);

	do {
		maze.assign(gridSize, std::vector<int>(gridSize, 0));
		visited.assign(gridSize, std::vector<bool>(gridSize, false));
		parent.assign(gridSize, std::vector<Node>(gridSize, { -1, -1 }));
		frontier.clear();
		finalPath.clear();
		pathFound = false;
		mouseProgress = 0.0F;

		for (int y = 0; y < gridSize; ++y) {
			for (int x = 0; x < gridSize; ++x) {
				if ((x == startNode.x && y == startNode.y) || (x == endNode.x && y == endNode.y)) {
					continue;
				}
				maze[y][x] = (dist(gen) < 0.28F) ? 1 : 0;
			}
		}

		for (int i = 0; i < gridSize; ++i) {
			maze[i][i] = 0;
		}
	} while (!hasAnyPath());
}

void MazeScene::drawMaze() const
{
	const int cellSize = 20;
	const int offsetX = 170;
	const int offsetY = 110;

	for (int y = 0; y < gridSize; ++y) {
		for (int x = 0; x < gridSize; ++x) {
			Color color = (maze[y][x] == 1) ? DARKGRAY : BLACK;

			if (visited[y][x]) {
				color = Color{ 58, 90, 140, 255 };
			}

			if (std::find_if(finalPath.begin(), finalPath.end(), [x, y](const Node& n) {
				return n.x == x && n.y == y;
				}) != finalPath.end()) {
				color = GOLD;
			}

			if (x == startNode.x && y == startNode.y) {
				color = GREEN;
			}
			if (x == endNode.x && y == endNode.y) {
				color = RED;
			}

			DrawRectangle(offsetX + x * cellSize, offsetY + y * cellSize, cellSize - 1, cellSize - 1, color);
		}
	}
}

void MazeScene::initializeSearch()
{
	visited.assign(gridSize, std::vector<bool>(gridSize, false));
	parent.assign(gridSize, std::vector<Node>(gridSize, { -1, -1 }));
	frontier.clear();
	finalPath.clear();
	pathFound = false;
	mouseProgress = 0.0F;

	frontier.push_back(startNode);
	visited[startNode.y][startNode.x] = true;
}

void MazeScene::stepSearch()
{
	if (frontier.empty()) {
		running = false;
		return;
	}

	Node cur{};
	if (selectedAlgorithm == PathAlgorithm::BFS) {
		cur = frontier.front();
		frontier.pop_front();
	}
	else {
		cur = frontier.back();
		frontier.pop_back();
	}

	if (cur.x == endNode.x && cur.y == endNode.y) {
		pathFound = true;
		running = false;
		reconstructPath(parent);
		return;
	}

	const int dx[4] = { 1, -1, 0, 0 };
	const int dy[4] = { 0, 0, 1, -1 };

	for (int dir = 0; dir < 4; ++dir) {
		const int nx = cur.x + dx[dir];
		const int ny = cur.y + dy[dir];
		if (!inBounds(nx, ny) || visited[ny][nx] || maze[ny][nx] == 1) {
			continue;
		}
		visited[ny][nx] = true;
		parent[ny][nx] = cur;
		frontier.push_back({ nx, ny });
	}
}

void MazeScene::reconstructPath(const std::vector<std::vector<Node>>& parent)
{
	finalPath.clear();
	Node current = endNode;
	while (!(current.x == -1 && current.y == -1)) {
		finalPath.push_back(current);
		if (current.x == startNode.x && current.y == startNode.y) {
			break;
		}
		current = parent[current.y][current.x];
	}
	std::reverse(finalPath.begin(), finalPath.end());
}

bool MazeScene::inBounds(int x, int y) const
{
	return x >= 0 && y >= 0 && x < gridSize && y < gridSize;
}

bool MazeScene::hasAnyPath() const
{
	std::queue<Node> q;
	std::vector<std::vector<bool>> seen(gridSize, std::vector<bool>(gridSize, false));
	q.push(startNode);
	seen[startNode.y][startNode.x] = true;
	const int dx[4] = { 1, -1, 0, 0 };
	const int dy[4] = { 0, 0, 1, -1 };

	while (!q.empty()) {
		const Node cur = q.front();
		q.pop();
		if (cur.x == endNode.x && cur.y == endNode.y) {
			return true;
		}
		for (int dir = 0; dir < 4; ++dir) {
			const int nx = cur.x + dx[dir];
			const int ny = cur.y + dy[dir];
			if (!inBounds(nx, ny) || seen[ny][nx] || maze[ny][nx] == 1) {
				continue;
			}
			seen[ny][nx] = true;
			q.push({ nx, ny });
		}
	}
	return false;
}

void MazeScene::moveMouse(float dT)
{
	if (!pathFound || finalPath.empty()) {
		return;
	}
	mouseProgress += dT * 3.0F;
	const int idx = std::min(static_cast<int>(mouseProgress), static_cast<int>(finalPath.size()) - 1);
	const int cellSize = 20;
	const int offsetX = 170;
	const int offsetY = 110;
	const auto& node = finalPath[idx];
	const int x = offsetX + node.x * cellSize + cellSize / 2;
	const int y = offsetY + node.y * cellSize + cellSize / 2;
	DrawCircle(x, y, 6.0F, WHITE);
}

void MazeScene::drawUi()
{
	DrawText("Maze Pathfinding (25x25)", 170, 10, 28, RAYWHITE);

	if (GuiButton({ 170, 45, 70, 28 }, "BFS")) {
		selectedAlgorithm = PathAlgorithm::BFS;
		reset();
	}
	if (GuiButton({ 250, 45, 70, 28 }, "DFS")) {
		selectedAlgorithm = PathAlgorithm::DFS;
		reset();
	}
	if (GuiButton({ 330, 45, 90, 28 }, "Start")) {
		start();
	}
	if (GuiButton({ 430, 45, 90, 28 }, "Pause")) {
		stop();
	}
	if (GuiButton({ 530, 45, 90, 28 }, "Reset")) {
		reset();
	}
	if (GuiButton({ 630, 45, 100, 28 }, "New Maze")) {
		shuffle();
	}

	DrawText(TextFormat("Algorithm: %s", selectedAlgorithm == PathAlgorithm::BFS ? "BFS" : "DFS"), 860, 15, 22, YELLOW);
	DrawText(running ? "Searching..." : (pathFound ? "Path found" : "No path found"), 860, 45, 20, GREEN);
}
