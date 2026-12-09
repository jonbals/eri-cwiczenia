#include "Vector2.h"

#include <sstream>

Vector2::Vector2()
{
}

Vector2::Vector2(float x, float y)
	: x(x), y(y)
{
}

std::string Vector2::ToString() const
{
	std::ostringstream ss;
	ss << "(" << x << ", " << y << ")";
	return ss.str();
}

float Vector2::GetLength() const
{
	return sqrtf(x * x + y * y);
}

Vector2 Vector2::operator+(const Vector2& other)
{
	return Vector2(x + other.x, y + other.y);
}

Vector2 Vector2::operator-(const Vector2& other)
{
	return Vector2(x - other.x, y - other.y);
}

Vector2 Vector2::operator*(const Vector2& other)
{
	return Vector2(x * other.x, y * other.y);
}

Vector2 Vector2::operator/(const Vector2& other)
{
	return Vector2(x / other.x, y / other.y);
}

bool Vector2::operator==(const Vector2& other)
{
	return x == other.x && y == other.y;
}

bool Vector2::operator!=(const Vector2& other)
{
	return x != other.x || y != other.y;
}
