#include "raylib.h"
#include <string>

enum MemoryTileStatus {
	Hidden,
	Flipped,
	Matched
};

class MemoryTile
{
public:
	Rectangle rect;
	int number = 13;
	MemoryTileStatus status = Hidden; // default all are hidden
	Texture2D* icon;

	MemoryTile(float x, float y, float size, int num, Texture2D& icon);

	void Draw(bool image);

	~MemoryTile();
};