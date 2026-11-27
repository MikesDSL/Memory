#include <vector>
#include "raylib.h"
#include "MemoryTile.h"
#include "Button.h"

using namespace std;




class Memory
{
public:

#define GAP 6 
#define WAIT_TIME 0.5 
#define RESIZE_FACTOR 0.85

	vector<MemoryTile> tiles;
	vector<Button> buttons;

	int gridSize = 6;
	int widthHeight = 800;

	MemoryTile* tile1 = nullptr;
	MemoryTile* tile2 = nullptr;

	Texture2D icons;

	bool showIcons = true;

	bool compareMode = false;
	float timeOfSecondClick = -1.0f; // this is when the second click landed


	void Main(); // the Raylib stuff
	void Start(); // where starting stuff goes
	void Update(); // frame by frame calculation

};