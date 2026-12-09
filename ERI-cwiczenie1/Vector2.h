#ifndef ERI_VECTOR2_H
#define ERI_VECTOR2_H

#include <string>

class Vector2
{
public:
	float x = 0.0f;
	float y = 0.0f;

public:
	Vector2();
	Vector2(float x, float y);

	std::string ToString() const;
	float GetLength() const;

	Vector2 operator+(const Vector2& other);
	Vector2 operator-(const Vector2& other);
	Vector2 operator*(const Vector2& other);
	Vector2 operator/(const Vector2& other);
	bool operator==(const Vector2& other);
	bool operator!=(const Vector2& other);
};

#endif // ERI_VECTOR2_H