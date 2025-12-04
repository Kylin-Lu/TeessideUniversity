#pragma once
#include "Shape.h"
class Circle :
    public Shape
{
private:
    int radius;

public:
	Circle();
	~Circle();

	void Draw();
	void Update();
	void Teleport();
	void MoveTo();
};

