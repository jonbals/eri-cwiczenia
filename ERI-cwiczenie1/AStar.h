#ifndef ERI_ASTAR_H
#define ERI_ASTAR_H

#include "Vector2i.h"
#include <vector>

enum AStarCellValue {
	CELL_EMPTY = 0,
	CELL_OPEN_SET = 1,
	CELL_CLOSED_SET = 2,
	CELL_START = 3,
	CELL_GOAL = 4,
	CELL_WALL = 5,
	CELL_PATH = 6,
	CELL_CURRENT = 7,
};

class AStarCell
{
public:
	int value = CELL_EMPTY;
	float g = 0.0f;
	float f = -1.0f;
	Vector2i parentPos;

public:
	AStarCell(int value);
};


class AStarMove
{
public:
	Vector2i direction;
	float cost;

public:
	AStarMove(Vector2i direction, float cost);
};


class AStar
{
private:
	Vector2i gridSize;
	std::vector<AStarCell> cells;
	Vector2i start;
	Vector2i goal;
	std::vector<AStarMove> viableMoves;
	std::vector<Vector2i> openList;
	std::vector<Vector2i> path;
	Vector2i currentPos;
	bool finished = false;

public:
	AStar(Vector2i gridSize);

	void SetStart(int x, int y);
	void SetGoal(int x, int y);
	void AddViableMove(int dirX, int dirY, int cost);

	Vector2i GetGridSize() const;
	int GetGridRows() const;
	int GetGridColumns() const;
	AStarCell& GetCellAt(int x, int y);
	AStarCell& GetCellAt(Vector2i pos);
	bool LoadGridFromFile(std::string filename);
	void ResetGrid();
	bool IsFinished() const;

	bool CalculatePathStep();
	std::vector<Vector2i> CalculatePath();

private:
	void finishPath();
};


#endif // ERI_ASTAR_H