#include "Vector2i.h"

#include <sstream>

Vector2i::Vector2i()
	: x(0), y(0)
{
}

Vector2i::Vector2i(int x, int y)
	: x(x), y(y)
{
}

float Vector2i::GetLength() const
{
	return sqrtf(x * x + y * y);
}

std::string Vector2i::ToString() const
{
	std::ostringstream ss;
	ss << "(" << x << ", " << y << ")";
	return ss.str();
}

Vector2i Vector2i::operator+(const Vector2i& other)
{
	return Vector2i(x + other.x, y + other.y);
}

Vector2i Vector2i::operator-(const Vector2i& other)
{
	return Vector2i(x - other.x, y - other.y);
}

Vector2i Vector2i::operator*(const Vector2i& other)
{
	return Vector2i(x * other.x, y * other.y);
}

Vector2i Vector2i::operator/(const Vector2i& other)
{
	return Vector2i(x / other.x, y / other.y);
}

bool Vector2i::operator==(const Vector2i& other)
{
	return x == other.x && y == other.y;
}

bool Vector2i::operator!=(const Vector2i& other)
{
	return x != other.x || y != other.y;
}