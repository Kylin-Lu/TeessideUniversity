// Class Circle
#include <iostream>
#include <random>
#include "Framework.h"
#include "Circle.h"
#include "main.h"

// Constructor
Circle::Circle() {
	x = rand() % (gScreenWidth - rMax);
	y = rand() % (gScreenHeight - rMax);
	radius = rand() % rMax;
	movX = rand() % movXMax;
	movY = rand() % movYMax;
	R = rand() % 255;
	G = rand() % 255;
	B = rand() % 255;
	A = rand() % 255;
	std::cout << "Circle created ." << std::endl;
};

// Destructor
Circle::~Circle() {
	std::cout << "Circle destroyed ." << std::endl;
}

void Circle::Draw() {
	ChangeColour(R, G, B, A);
	DrawCircle(x, y, radius);
}

void Circle::Update() {
	// Randomly change color
	if (rand() % 20 == 0) {
		setColour();
		ChangeColour(R, G, B, A);
	}

	// Movement
	x += movX;
	y += movY;

	// Collison with wall
	if (x >= (gScreenWidth - radius * 2) || x <= 0) {
		movX *= -1;
	}
	else if (y >= (gScreenHeight - radius * 2) || y <= 0) {
		movY *= -1;
	}
}

void Circle::Teleport() {
	int mouseX, mouseY;
	GetMousePosition(mouseX, mouseY);

	x = mouseX - radius - movX;
	y = mouseY - radius - movY;
}

void Circle::MoveTo() {
	int mouseX, mouseY;
	GetMousePosition(mouseX, mouseY);

	int dx = mouseX - x - radius;
	int dy = mouseY - y - radius;
	movX = dx / 4;
	movY = dy / 4;
}