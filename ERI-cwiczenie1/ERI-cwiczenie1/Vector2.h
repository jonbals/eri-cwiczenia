#ifndef ERI_VECTOR2_H
#define ERI_VECTOR2_H

class Vector2
{
public:
	float x;
	float y;

public:
	Vector2(float x, float y);

	Vector2 operator+(const Vector2& other);
	Vector2 operator-(const Vector2& other);
	Vector2 operator*(const Vector2& other);
	Vector2 operator/(const Vector2& other);
};

#endif // ERI_VECTOR2_H