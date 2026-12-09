#include "Button.h"

#include <iostream>

Button::Button(Rectangle rect, const char* text)
	: rect(rect), text(text)
{
}

void Button::Draw()
{
	Color bgColor = RAYWHITE;
	if (isPressed) bgColor = GRAY;
	else if (isHovered) bgColor = LIGHTGRAY;

	DrawRectangleRec(rect, bgColor);
	DrawRectangleLinesEx(rect, 2.0f, DARKGRAY);

	int fontSize = 20;
	int textWidth = MeasureText(text, fontSize);
	int textX = static_cast<int>(rect.x + (rect.width - textWidth) / 2.0f);
	int textY = static_cast<int>(rect.y + (rect.height - fontSize) / 2.0f);

	DrawText(text, textX, textY, fontSize, BLACK);
}

bool Button::IsPressed()
{
	Vector2 mousePos = GetMousePosition();
	isHovered = CheckCollisionPointRec(mousePos, rect);
	isPressed = isHovered && IsMouseButtonDown(MOUSE_BUTTON_LEFT);

	if (cooldownTimer > 0.0f) cooldownTimer -= GetFrameTime();

	if (isPressed)
	{
		if (allowHolding)
		{
			holdTime += GetFrameTime();

			if (cooldownTimer <= 0.0f)
			{
				cooldownTimer = std::fmaxf(cooldown - (holdTime * 0.05), 0.01f);
				return true;
			}
			return false;
		}
		else if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
		{
			return true;
		}
	}
	return false;
}