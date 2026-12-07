#include "Vector2.h"

#include <sstream>

Vector2::Vector2(float x, float y)
	: x(x), y(y)
{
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

std::string Vector2::ToString()
{
	std::ostringstream ss;
	ss << "(" << x << ", " << y << ")";
	return ss.str();
}