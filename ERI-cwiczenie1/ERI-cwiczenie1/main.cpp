#include <iostream>
#include <fstream>
#include "Vector2i.h"
#include "AStar.h"

int main()
{
	Vector2i gridSize(20, 20);
	AStar astar(gridSize);
	astar.LoadGridFromFile("grid.txt");
	astar.SetStart(0, 0);
	astar.SetGoal(19, 19);
	astar.AddViableMove(0, -1, 1);
	astar.AddViableMove(0, 1, 1);
	astar.AddViableMove(-1, 0, 1);
	astar.AddViableMove(1, 0, 1);

	std::vector<Vector2i> path = astar.CalculatePath();

	for (int y = gridSize.y - 1; y >= 0; y--)
	{
		for (int x = 0; x < gridSize.x; x++)
		{
			std::cout << astar.GetCellAt(x, y).value << " ";
		}
		std::cout << "\n";
	}

	for (const Vector2i& pos : path)
	{
		std::cout << pos.ToString() << ", cell value: " << astar.GetCellAt(pos).value << "\n";
	}

	return 0;
}
