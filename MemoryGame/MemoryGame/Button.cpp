#include "Button.h"

Button::Button(float x, float y, float width, float height, std::string text)
{
	rect = Rectangle{ x, y, width, height };
	this->text = text;
}

void Button::Draw()
{
	int txtHeight = 30;
	DrawRectangle(rect.x, rect.y, rect.width, rect.height, pressed ? Color{ 19,12,2,255 } : Color{ 19,12,2,255 });
	DrawRectangleLinesEx(rect, 2, { 80,52,91,255 });
	int txtWidth = MeasureText(text.c_str(), txtHeight);
	int txtX = rect.x + rect.width / 2 - (float)txtWidth / 2;
	int txtY = rect.y + rect.height / 2 - (float)txtHeight / 2;
	DrawText(text.c_str(), txtX, txtY, txtHeight, { 254,200,240,255 });
}