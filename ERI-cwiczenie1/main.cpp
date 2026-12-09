#include <iostream>
#include <fstream>

#include "raylib.h"

#include "Vector2i.h"
#include "AStar.h"
#include "Button.h"


Color GetCellColor(int value)
{
	switch (value)
	{
		case CELL_EMPTY: return RAYWHITE;
		case CELL_WALL: return DARKGRAY;
		case CELL_OPEN_SET: return { 144, 238, 144, 255 };
		case CELL_CLOSED_SET: return { 173, 216, 230, 255 };
		case CELL_START: return BLUE;
		case CELL_GOAL: return RED;
		case CELL_PATH: return GOLD;
		case CELL_CURRENT: return ORANGE;
		default: return LIGHTGRAY; // fallback
	}
}

void RenderGrid(AStar& astar, int gridWidth, int gridHeight)
{
	const int rows = astar.GetGridRows();
	const int cols = astar.GetGridColumns();
	const int cellWidth = gridWidth / cols;
	const int cellHeight = gridHeight / rows;
	const int fontSize = std::max(10, cellHeight / 4);

	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < cols; c++)
		{
			const AStarCell& cell = astar.GetCellAt(c, r);
			int x = c * cellWidth;
			int y = gridHeight - ((r + 1) * cellHeight);

			Color bgColor = GetCellColor(cell.value);
			DrawRectangle(x, y, cellWidth, cellHeight, bgColor); // draw cell
			DrawRectangleLines(x, y, cellWidth, cellHeight, GRAY); // draw cell border

			// draw f value
			if (cell.value != CELL_WALL && cell.f >= 0.0f)
			{
				const char* fText = TextFormat("%.1f", cell.f);
				int textWidth = MeasureText(fText, fontSize);

				int textX = x + (cellWidth - textWidth) / 2;
				int textY = y + (cellHeight - fontSize) / 2;

				Color textColor = (cell.value == CELL_START || cell.value == CELL_GOAL) ? WHITE : BLACK;
				DrawText(fText, textX, textY, fontSize, textColor);
			}
		}
	}
}


void ReloadGrid(AStar& astar)
{
	astar.ResetGrid();
	astar.LoadGridFromFile(PROJECT_ROOT_DIR "/grid.txt");
	astar.SetStart(0, 0);
	astar.SetGoal(19, 19);
}

int main()
{
	const int gridWidth = 800;
	const int gridHeight = 800;
	const int toolbarHeight = 60;

	const int windowWidth = gridWidth;
	const int windowHeight = gridHeight + toolbarHeight;

	InitWindow(windowWidth, windowHeight, "A* Pathfinding Visualizer");
	SetTargetFPS(60);

	Vector2i gridSize(20, 20);
	AStar astar(gridSize);
	ReloadGrid(astar);
	astar.AddViableMove(0, 1, 1);
	astar.AddViableMove(0, -1, 1);
	astar.AddViableMove(-1, 0, 1);
	astar.AddViableMove(1, 0, 1);

	// button layout across the bottom toolbar
	const float padding = 15.0f;
	const float buttonWidth = (windowWidth - padding * 4.0f) / 3.0f;
	const float buttonHeight = 36.0f;
	const float buttonY = gridHeight + (toolbarHeight - buttonHeight) / 2.0f;

	Rectangle baseBtnRect = {0, buttonY, buttonWidth, buttonHeight};

	Button reloadBtn(baseBtnRect, "Reload Grid");
	reloadBtn.rect.x = padding;

	Button stepBtn(baseBtnRect, "A* Step");
	stepBtn.rect.x = padding * 2.0f + buttonWidth;
	stepBtn.allowHolding = true;

	Button runBtn(baseBtnRect, "A* Run");
	runBtn.rect.x = padding * 3.0f + buttonWidth * 2.0f;

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground({ 30, 30, 30, 255 });

		if (reloadBtn.IsPressed()) ReloadGrid(astar);
		if (stepBtn.IsPressed()) astar.CalculatePathStep();
		if (runBtn.IsPressed()) astar.CalculatePath();

		RenderGrid(astar, gridWidth, gridHeight);
		reloadBtn.Draw();
		stepBtn.Draw();
		runBtn.Draw();

		EndDrawing();
	}

	CloseWindow();
	return 0;
}
