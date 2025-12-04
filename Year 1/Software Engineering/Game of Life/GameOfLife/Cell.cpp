#include "Cell.h"
#include "Framework.h"
#include <iostream>

// Constructor
Cell::Cell() {
	state = 'd';
	x = 0;
	y = 0;
}

// Destructor
Cell::~Cell() {

}

char Cell::CheckState(void) {
	return state;
}

void Cell::SetState(char newState) {
	state = newState;
}

void Cell::LocateCell(int CellX, int CellY) {
	x = 20 * CellX;
	y = 20 * CellY;
}

// Set the colour of the cell
void Cell::SetColour(void) {
	switch (state) {
	case 'd': // Black for dead
		R = 0;
		G = 0;
		B = 0;
		A = 255;
		break;
	case 'l': // White for live
		R = 255;
		G = 255;
		B = 255;
		A = 255;
		break;
	}
}

void Cell::DrawCell(int CellX, int CellY) {
	LocateCell(CellX, CellY);
	SetColour();
	DrawRectangle(x, y, 20, 20);
	ChangeColour(R, G, B, A);
}