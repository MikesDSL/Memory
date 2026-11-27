#include "Memory.h"
#include "raylib.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>

void Memory::Main()
{


	Start();
	InitWindow(widthHeight, widthHeight, "Memory");
	SetTargetFPS(60);
	icons = LoadTexture("IconAtlas.png");
	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground({25,16,28,255});
		Update();
		EndDrawing();
	}

	CloseWindow();
}

void Memory::Start() 
{ 
	compareMode = false;
	tile1 = nullptr;
	tile2 = nullptr;
	buttons.clear();
	tiles.clear();

	int x = GAP;
	int y = GAP;

	int widthForTiles = (widthHeight * RESIZE_FACTOR) - (gridSize+1) * GAP;
	int size = widthForTiles / gridSize;


	vector<int> numbers;
	for (int i = 1; i <= gridSize * gridSize / 2; i++)
	{
		numbers.push_back(i);
		numbers.push_back(i);
	}


	for (int c = 0; c < gridSize; c++)
	{
		for (int r = 0; r < gridSize; r++)
		{
			int randIndex = rand() % numbers.size();
			int n = numbers[randIndex];
			
			MemoryTile tile = MemoryTile(x, y, size, n, icons);
			tiles.push_back(tile);
			numbers.erase(numbers.begin() + randIndex);

			x += GAP + size;
		}
		y += GAP + size;
		x = GAP;
	}

	float buttonWidth = ((widthHeight / 2) * RESIZE_FACTOR) - GAP;

	buttons.push_back(Button(x, y + GAP/2, buttonWidth, buttonWidth/3, "Size: " + to_string(gridSize)));
	buttons.push_back(Button(x + buttonWidth, y + GAP / 2, buttonWidth, buttonWidth / 3, showIcons ? "ICONS: ON" : "ICONS: OFF"));
	buttons.push_back(Button(buttonWidth*2 + GAP * 2, 5, buttonWidth/3, widthHeight - GAP * 2, "+"));
}

void Memory::Update() 
{
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
	{
		if (CheckCollisionPointRec(GetMousePosition(), buttons[0].rect))
		{
			if (gridSize < 6)
				gridSize += 2;
			else if (gridSize == 6)
				gridSize = 2;
			Start();
		}
		if (CheckCollisionPointRec(GetMousePosition(), buttons[1].rect))
		{
			showIcons = !showIcons;
			buttons[1].text = showIcons ? "ICONS: ON" : "ICONS: OFF";
			
		}
		if (CheckCollisionPointRec(GetMousePosition(), buttons[2].rect))
		{
			Start();
		}

		if (!compareMode)
		{
			for (int i = 0; i < tiles.size(); i++)
				if (CheckCollisionPointRec(GetMousePosition(), tiles[i].rect))
				{
					if (tiles[i].status != Hidden) break;

					tiles[i].status = Flipped;

					if (tile1 == nullptr)
						tile1 = &tiles[i];
					else
					{
						tile2 = &tiles[i];
						compareMode = true;
						timeOfSecondClick = GetTime();
					}
					break;
				}
		}
	}
		if (compareMode)
		{
			if (GetTime() > timeOfSecondClick + WAIT_TIME)
			{
				if (tile1->number == tile2->number)
					tile1->status = tile2->status = Matched;
				else
					tile1->status = tile2->status = Hidden;

				tile1 = tile2 = nullptr;
				compareMode = false;
			}
		}

	for (Button button : buttons)
		button.Draw();

	for (MemoryTile tile : tiles)
		tile.Draw(showIcons);
}