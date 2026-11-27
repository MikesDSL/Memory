#pragma once
#include <raylib.h>
#include <string>

class Button
{
public:
	bool pressed = false;
	std::string text;
	
	Rectangle rect;

	Button(float x, float y, float width, float height, std::string text);

	void Draw();

};