#ifndef ERI_ASTAR_H
#define ERI_ASTAR_H

#include "Vector2i.h"
#include <vector>


class AStarCell
{
public:
	int value;
	float g;
	float f;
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

public:
	AStar(Vector2i gridSize);

	void SetStart(int x, int y);
	void SetGoal(int x, int y);
	void AddViableMove(int dirX, int dirY, int cost);

	Vector2i GetGridSize();
	int GetGridWidth();
	int GetGridHeight();
	AStarCell& GetCellAt(int x, int y);
	AStarCell& GetCellAt(Vector2i pos);
	bool LoadGridFromFile(std::string filename);

	std::vector<Vector2i> CalculatePath();
};


#endif // ERI_ASTAR_H