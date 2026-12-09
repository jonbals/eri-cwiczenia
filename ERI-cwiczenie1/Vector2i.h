#ifndef ERI_VECTOR2I_H
#define ERI_VECTOR2I_H

#include <string>

class Vector2i
{
public:
	int x = 0;
	int y = 0;

public:
	Vector2i();
	Vector2i(int x, int y);

	std::string ToString() const;
	float GetLength() const;

	Vector2i operator+(const Vector2i& other);
	Vector2i operator-(const Vector2i& other);
	Vector2i operator*(const Vector2i& other);
	Vector2i operator/(const Vector2i& other);
	bool operator==(const Vector2i& other);
	bool operator!=(const Vector2i& other);
};

#endif // ERI_VECTOR2_H