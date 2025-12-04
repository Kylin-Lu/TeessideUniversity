#include "Cell.h"
#include "Framework.h"
#include "main.h"
#include <iostream>

// Constructor
Cell::Cell() {
	x = 0;
	y = 0;
}

// Destructor
Cell::~Cell() {

}

void Cell::locateCell(int CellX, int CellY) {
	x = CellWidth * CellX;
	y = CellHeight * CellY;
}

// Set the colour of the cell
void Cell::setColour(char CellType) {
	switch (CellType) {
	case 'W':
		R = 0;
		G = 0;
		B = 0;
		A = 255;
		break;
	case '.':
		R = 255;
		G = 255;
		B = 255;
		A = 255;
		break;
	case 'G':
		R = 255;
		G = 0;
		B = 0;
		A = 255;
		break;
	case 'P':
		R = 0;
		G = 0;
		B = 255;
		A = 255;
		break;
	}
}

void Cell::DrawCell(int CellX, int CellY, char CellType) {
	locateCell(CellX, CellY);
	setColour(CellType);
	DrawRectangle(x, y, CellWidth, CellHeight);
	ChangeColour(R, G, B, A);
}