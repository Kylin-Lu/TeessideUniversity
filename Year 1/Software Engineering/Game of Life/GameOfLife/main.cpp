/*
	GPF Week 6 - Maze Start Code
*/

#include <iostream>
#include <vector>
#include <time.h>
#include <stdio.h>

#include "Framework.h"
#include "CultureDish.h"
using namespace std;

// Screen dimensions
int gScreenWidth{ 800 };
int gScreenHeight{ 800 };

// Delay to slow things down
int gTimeDelayMS{ 200 };

int main()
{
	CultureDish dish;
	dish.Start();
	bool paused = false;

	while (UpdateFramework())
	{
		// When left button clicked change the cell state
		if (IsButtonPressed(EButton::eLeft)) {
			int mouseX, mouseY;
			GetMousePosition(mouseX, mouseY);

			// Check if the mouse is in the window
			if ((mouseX >= 0) && (mouseY >= 0) && (mouseX <= gScreenWidth) && (mouseY <= gScreenHeight)) {
				dish.ChangeCellState((mouseY / 20), (mouseX / 20 - 1));
			}
		}

		// When key P pressed stop update dish
		if (GetLastKeyPressed() == EKeyPressed::ePause) {
			paused = !paused;
		}

		// Update is not paused , else only show the dish
		if (!paused) {
			dish.UpdateDish();
		}
		else {
			dish.ShowDish();
		}
	}
	return 0;
}
