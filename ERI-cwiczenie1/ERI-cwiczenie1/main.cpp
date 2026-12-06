#include <iostream>
#include "Vector2.h"

int main()
{
	Vector2 a(1, 4);
	Vector2 b(3, 5);

	Vector2 c = a + b;

	std::cout << "x: " << c.x << ", y: " << c.y << std::endl;
	return 0;
}
