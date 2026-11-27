#include "MemoryTile.h"
#include "raylib.h"

MemoryTile::MemoryTile(float x, float y, float size, int num, Texture2D& icon)
{
	rect = Rectangle{ x, y, size, size };
	this->number = num;
	this->icon = &icon;
}

void MemoryTile::Draw(bool image)
{
	int txtHeight = 40;
	std::string txt = std::to_string(number);
	Color tileColor = { 153,61,140,255 };

	switch (status)
	{
	case Hidden:
		txt = "?";
		break;
	case Flipped:
		tileColor = { 239,88,184,255 };
		break;
	case Matched:
		tileColor = { 255,43,156,255 };
		break;
	}

	DrawRectangleRounded(rect, 0.25, 12, tileColor);

	if (image && txt != "?")
	{
		float iconSize = rect.height * 0.8;

		Rectangle source = Rectangle{ -266,0,266,266 };

		for (int i = 0; i < number; i++)
		{
			source.x += 266;
			if (source.x >= 780)
			{
				source.x = 0;
				source.y += 266;
			}
		}

		Rectangle destination = Rectangle{ rect.x + rect.width / 2,rect.y + rect.height / 2,iconSize,iconSize };

		DrawTexturePro(*icon, source, destination, Vector2{ destination.width/2, destination.height/2}, 0, WHITE);

		return;
	}
	int txtWidth = MeasureText(txt.c_str(), txtHeight);
	int txtX = rect.x + rect.width / 2 - (float)txtWidth / 2;
	int txtY = rect.y + rect.height / 2 - (float)txtHeight / 2;
	DrawText(txt.c_str(), txtX, txtY, txtHeight, { 254,200,240,255 });
}

MemoryTile::~MemoryTile()
{
	icon = nullptr;
}