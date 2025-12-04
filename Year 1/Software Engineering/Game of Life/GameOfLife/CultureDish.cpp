#include "CultureDish.h"
#include "Cell.h"
#include "main.h"

Cell(*dish)[numbCellX] = new Cell[numbCellY][numbCellX];

CultureDish::CultureDish() {
	Cell(*dish)[numbCellX] = new Cell[numbCellY][numbCellX];
}

CultureDish::~CultureDish() {}

char CultureDish::CheckCell(int x, int y) {
	int livingNeighbor = 0;

	if (y != 0) { // Up
		if (x != 0) { // Left
			if (dish[y - 1][x - 1].CheckState() == 'l') {
				livingNeighbor++;
			}
		}

		if (dish[y - 1][x].CheckState() == 'l') {
			livingNeighbor++;
		}

		if (x != (numbCellX - 1)) { // Right
			if (dish[y - 1][x + 1].CheckState() == 'l') {
				livingNeighbor++;
			}
		}
	}

	if (x != 0) { // Left
		if (dish[y][x - 1].CheckState() == 'l') {
			livingNeighbor++;
		}
	}

	if (x != (numbCellX - 1)) { // Right
		if (dish[y][x + 1].CheckState() == 'l') {
			livingNeighbor++;
		}
	}

	if (y != (numbCellY - 1)) { // Down
		if (x != 0) { // Left
			if (dish[y + 1][x - 1].CheckState() == 'l') {
				livingNeighbor++;
			}
		}

		if (dish[y + 1][x].CheckState() == 'l') {
			livingNeighbor++;
		}

		if (x != (numbCellX - 1)) { // Right
			if (dish[y + 1][x + 1].CheckState() == 'l') {
				livingNeighbor++;
			}
		}
	}

	switch (livingNeighbor)
	{
	case 2: // When 2 neighbor alive return own state
		return dish[y][x].CheckState();
		break;
	case 3: // When 3 neighbor alive set to live
		return 'l';
		break;
	default: // Other situation are all dead
		return 'd';
		break;
	}
}

void CultureDish::SetCellLive(int x, int y)	{
	dish[y][x].SetState('l');
}

void CultureDish::ChangeCellState(int x, int y) {
	// Change cell state to the other
	switch (dish[y][x].CheckState()) {
	case 'l':
		dish[y][x].SetState('d');
		break;
	case 'd':
		dish[y][x].SetState('l');
		break;
	}
}

void CultureDish::UpdateDish(void) {
	// 2D pointer array to store new state
	char (*newState)[numbCellX] = new char[numbCellY][numbCellX];

	// Check cell state and store new state to array
	for (int i = 0; i < numbCellX; i++) {
		for (int j = 0; j < numbCellY; j++) {
			newState[j][i] = CheckCell(i, j);
		}
	}

	// Assign new state to cells and draw cells
	for (int i = 0; i < numbCellX; i++) {
		for (int j = 0; j < numbCellY; j++) {
			dish[j][i].SetState(newState[j][i]);
			dish[j][i].DrawCell(j, i);
		}
	}
}

void CultureDish::ShowDish(void) {
	for (int i = 0; i < numbCellX; i++) {
		for (int j = 0; j < numbCellY; j++) {
			dish[j][i].DrawCell(j, i);
		}
	}
}

void CultureDish::Start(void) {
	// Start the dish with Pulsar
	SetCellLive(4, 2);
	SetCellLive(5, 2);
	SetCellLive(6, 2);
	SetCellLive(10, 2);
	SetCellLive(11, 2);
	SetCellLive(12, 2);

	SetCellLive(4, 7);
	SetCellLive(5, 7);
	SetCellLive(6, 7);
	SetCellLive(10, 7);
	SetCellLive(11, 7);
	SetCellLive(12, 7);

	SetCellLive(4, 9);
	SetCellLive(5, 9);
	SetCellLive(6, 9);
	SetCellLive(10, 9);
	SetCellLive(11, 9);
	SetCellLive(12, 9);

	SetCellLive(4, 14);
	SetCellLive(5, 14);
	SetCellLive(6, 14);
	SetCellLive(10, 14);
	SetCellLive(11, 14);
	SetCellLive(12, 14);

	SetCellLive(2, 4);
	SetCellLive(2, 5);
	SetCellLive(2, 6);
	SetCellLive(2, 10);
	SetCellLive(2, 11);
	SetCellLive(2, 12);

	SetCellLive(7, 4);
	SetCellLive(7, 5);
	SetCellLive(7, 6);
	SetCellLive(7, 10);
	SetCellLive(7, 11);
	SetCellLive(7, 12);

	SetCellLive(9, 4);
	SetCellLive(9, 5);
	SetCellLive(9, 6);
	SetCellLive(9, 10);
	SetCellLive(9, 11);
	SetCellLive(9, 12);

	SetCellLive(14, 4);
	SetCellLive(14, 5);
	SetCellLive(14, 6);
	SetCellLive(14, 10);
	SetCellLive(14, 11);
	SetCellLive(14, 12);
}