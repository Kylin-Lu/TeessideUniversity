// Class Shape
#include <iostream>
#include <random>
#include "Framework.h"
#include "Shape.h"
#include "main.h"

// Constructor
Shape::Shape() {
	x = rand() % (gScreenWidth - rMax);
	y = rand() % (gScreenHeight - rMax);
	movX = rand() % movXMax;
	movY = rand() % movYMax;
	R = rand() % 255;
	G = rand() % 255;
	B = rand() % 255;
	A = rand() % 255;
	std::cout << "Shape created ." << std::endl;
};

// Destructor
Shape::~Shape() {
	std::cout << "Shape destroyed ." << std::endl;
}

// Reset movement for inactive shape
void Shape::resetMov(int movXMax, int movYMax) {
	int direction;

	if (movX == 0 && movY == 0) {
		movX = rand() % movXMax;
		movY = rand() % movYMax;

		// Random direction
		direction = rand() % 2;
		if (direction == 0) {
			movX *= -1;
		}

		direction = rand() % 2;
		if (direction == 0) {
			movY *= -1;
		}
	}
}

// Random colour
void Shape::setColour() {
	R = rand() % 255;
	G = rand() % 255;
	B = rand() % 255;
	A = rand() % 255;
}

// Getter of RGBA
unsigned char Shape::getRed() {
	return R;
}

unsigned char Shape::getGreen() {
	return G;
}

unsigned char Shape::getBlue() {
	return B;
}

unsigned char Shape::getAlpha() {
	return A;
}