#ifndef ERI_BUTTON_H
#define ERI_BUTTON_H

#include "raylib.h"

enum ButtonState
{
	BUTTON_NORMAL,
	BUTTON_HOVERED,
	BUTTON_PRESSED,
};

class Button
{
public:
	Rectangle rect;
	bool allowHolding = false;
	int state = BUTTON_NORMAL;
	const char* text;
private:
	float cooldownTimer = 0.0f;
	float cooldown = 0.1f;
	float holdTime = 0.0f;
	bool isHovered = false;
	bool isPressed = false;

public:
	Button(Rectangle rect, const char* text);
	
	void Draw();
	bool IsPressed();
};

#endif // ERI_BUTTON_H