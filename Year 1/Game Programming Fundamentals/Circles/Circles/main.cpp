/*
    Start shape drawing file
*/

#include <iostream>
#include <random>
#include "Framework.h"
#include "Circle.h"
#include "main.h"

// Screen dimensions
int gScreenWidth{ 1600 };
int gScreenHeight{ 900 };

// Circle dimensions
int rMax{ 40 };
int movXMax{ 20 };
int movYMax{ 20 };

// Delay to slow things down
int gTimeDelayMS{10};

int main()
{
	std::vector<Circle> circleVector;

	std::cout << "Hello circles" << std::endl;

	circleVector.push_back(Circle());

	while(UpdateFramework())
	{
		// Teleport to mouse and
		if (IsButtonPressed(EButton::eLeft)) {
			for (Circle& c : circleVector) {
				c.Teleport();
			}
		}

		// Generate new circles
		else if (IsButtonPressed(EButton::eRight)) {
			circleVector.push_back(Circle());
		}

		// Move toward mouse
		else if (IsButtonPressed(EButton::eMiddle)) {
			for (Circle& c : circleVector) {
				c.MoveTo();
			}
		}

		// Reset movement of inactive circles
		if (IsButtonPressed(EButton::eMiddle) == false) {
			for (Circle& c : circleVector) {
				c.resetMov();
			}
		}

		// DRAW
		for (Circle& c : circleVector) {
			c.Update();
			c.Draw();
		}
	}

	std::cout << "Bye bye" << std::endl;

	return 0;
}