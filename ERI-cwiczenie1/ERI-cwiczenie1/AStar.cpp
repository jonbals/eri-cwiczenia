#include "AStar.h"
#include <iostream>
#include <fstream>

// AStarCell

AStarCell::AStarCell(int value)
	: value(value), g(0), f(-1)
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
}

void AStar::SetGoal(int x, int y)
{
	goal.x = x;
	goal.y = y;
}

Vector2i AStar::GetGridSize()
{
	return gridSize;
}

int AStar::GetGridWidth()
{
	return gridSize.x;
}

int AStar::GetGridHeight()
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
			file >> GetCellAt(x, y).value;
		}
	}
	file.close();
	return true;
}

void AStar::AddViableMove(int dirX, int dirY, int cost)
{
	viableMoves.emplace_back(Vector2i(dirX, dirY), cost);
}

std::vector<Vector2i> AStar::CalculatePath()
{
	std::vector<Vector2i> path;
	std::vector<Vector2i> closedList;
	std::vector<Vector2i> openList;
	Vector2i currentPos = start;
	while (currentPos != goal)
	{
		closedList.emplace_back(currentPos);
		const AStarCell& currentCell = GetCellAt(currentPos);

		for (const AStarMove& move : viableMoves)
		{
			Vector2i checkPos = currentPos + move.direction;

			// checking if the move is out of bounds
			if (checkPos.x < 0 || checkPos.x >= gridSize.x || checkPos.y < 0 || checkPos.y >= gridSize.y) continue;

			// checking if the move position is already in closedList
			if (std::find(closedList.begin(), closedList.end(), checkPos) != closedList.end()) continue;

			AStarCell& cell = GetCellAt(checkPos);

			// checking for collision
			if (cell.value == 5) continue;

			float g = currentCell.g + move.cost;
			float h = (checkPos - goal).GetLength();
			float f = g + h;

			if (f < cell.f || cell.f < 0)
			{
				cell.f = f;
				cell.g = g;
				cell.parentPos = currentPos;

				bool inOpenList = std::find(openList.begin(), openList.end(), checkPos) != openList.end();
				if (!inOpenList)
				{
					openList.emplace_back(checkPos);
				}
			}
		}

		if (openList.empty())
		{
			std::cout << "AStar: Couldn't reach goal\n";
			return path;
		}

		size_t lowestCostIndex = 0;
		for (size_t i = 1; i < openList.size(); i++)
		{
			if (GetCellAt(openList[i]).f <= GetCellAt(openList[lowestCostIndex]).f)
			{
				lowestCostIndex = i;
			}
		}
		currentPos = openList[lowestCostIndex];
		openList.erase(openList.begin() + lowestCostIndex);
	}

	std::cout << "AStar: Reached goal!\n";

	path.emplace_back(currentPos);
	while (currentPos != start)
	{
		currentPos = GetCellAt(currentPos).parentPos;
		path.emplace_back(currentPos);
	}

	std::reverse(path.begin(), path.end());

	return path;
}
