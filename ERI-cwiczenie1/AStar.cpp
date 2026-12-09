#include "AStar.h"
#include <iostream>
#include <fstream>

// AStarCell

AStarCell::AStarCell(int value)
	: value(value)
{
}

// AStarMove

AStarMove::AStarMove(Vector2i direction, float cost)
	: direction(direction), cost(cost)
{
}


// AStar

AStar::AStar(Vector2i gridSize)
	: gridSize(gridSize), start(0, 0), goal(0, 0)
{
	int cellCount = gridSize.x * gridSize.y;
	cells.reserve(cellCount);
	for (int i = 0; i < cellCount; i++)
	{
		cells.emplace_back(0);
	}
	viableMoves.clear();
}


void AStar::SetStart(int x, int y)
{
	start.x = x;
	start.y = y;
	GetCellAt(start).value = CELL_START;
}

void AStar::SetGoal(int x, int y)
{
	goal.x = x;
	goal.y = y;
	GetCellAt(goal).value = CELL_GOAL;
}

Vector2i AStar::GetGridSize() const
{
	return gridSize;
}

int AStar::GetGridColumns() const
{
	return gridSize.x;
}

int AStar::GetGridRows() const
{
	return gridSize.y;
}

AStarCell& AStar::GetCellAt(int x, int y)
{
	return cells[x + gridSize.x * (gridSize.y - y - 1)];
}

AStarCell& AStar::GetCellAt(Vector2i pos)
{
	return GetCellAt(pos.x, pos.y);
}

void AStar::ResetGrid()
{
	for (AStarCell& cell : cells)
	{
		cell.value = CELL_EMPTY;
		cell.g = 0.0f;
		cell.f = -1.0f;
	}
	openList.clear();
	currentPos = start;
	finished = false;
	path.clear();
}

bool AStar::LoadGridFromFile(std::string filename)
{
	std::ifstream file(filename.c_str());
	if (!file.is_open())
	{
		std::cout << "AStarGrid: Failed to open file \"" << filename << "\"\n";
		return false;
	}
	for (int y = gridSize.y - 1; y >= 0; y--)
	{
		for (int x = 0; x < gridSize.x; x++)
		{
			int val;
			file >> val;
			GetCellAt(x, y).value = val;
		}
	}
	file.close();
	return true;
}

void AStar::AddViableMove(int dirX, int dirY, int cost)
{
	viableMoves.emplace_back(Vector2i(dirX, dirY), cost);
}

bool AStar::IsFinished() const
{
	return finished;
}

bool AStar::CalculatePathStep()
{
	if (finished) return true;

	AStarCell& currentCell = GetCellAt(currentPos);

	for (const AStarMove& move : viableMoves)
	{
		Vector2i movePos = currentPos + move.direction;

		// checking if the move is out of bounds
		if (movePos.x < 0 || movePos.x >= gridSize.x || movePos.y < 0 || movePos.y >= gridSize.y) continue;

		AStarCell& moveCell = GetCellAt(movePos);
		if (moveCell.value == CELL_CLOSED_SET) continue;
		if (moveCell.value == CELL_WALL) continue;

		float g = currentCell.g + move.cost;
		float h = (movePos - goal).GetLength();
		float f = g + h;

		if (f < moveCell.f || moveCell.f < 0)
		{
			moveCell.f = f;
			moveCell.g = g;
			moveCell.parentPos = currentPos;
		}

		bool inOpenList = std::find(openList.begin(), openList.end(), movePos) != openList.end();
		if (!inOpenList)
		{
			openList.emplace_back(movePos);
			GetCellAt(movePos).value = CELL_OPEN_SET;
		}
	}

	if (openList.empty())
	{
		std::cout << "AStar: Can't reach goal\n";
		return false;
	}

	size_t lowestCostIndex = 0;
	for (size_t i = 1; i < openList.size(); i++)
	{
		if (GetCellAt(openList[i]).f <= GetCellAt(openList[lowestCostIndex]).f)
		{
			lowestCostIndex = i;
		}
	}

	currentCell.value = CELL_CLOSED_SET;
	currentPos = openList[lowestCostIndex];
	GetCellAt(currentPos).value = CELL_CURRENT;
	openList.erase(openList.begin() + lowestCostIndex);

	if (currentPos == goal) finishPath();

	return true;
}

std::vector<Vector2i> AStar::CalculatePath()
{
	while (!finished)
	{
		bool stepSuccess = CalculatePathStep();
		if (!stepSuccess) return path;
	}
	return path;
}

void AStar::finishPath()
{
	std::cout << "AStar: Reached goal!\n";
	while (true)
	{
		path.emplace_back(currentPos);
		GetCellAt(currentPos).value = CELL_PATH;
		if (currentPos == start) break;
		currentPos = GetCellAt(currentPos).parentPos;
	}
	std::reverse(path.begin(), path.end());
	finished = true;
}
