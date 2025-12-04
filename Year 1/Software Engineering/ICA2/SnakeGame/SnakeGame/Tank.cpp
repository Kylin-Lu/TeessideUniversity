#include <vector>
#include <string>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <SFML/Graphics.hpp>

#include "Framework.h"
#include "Tank.h"
#include "Food.h"

// Using 2D vector to repersent map of tank
// 'W' is water
// 'A' is air
// 'S' is snake
// 'F' is food


// Initialization of tank
Tank::Tank(void) {
	for (int i = 0; i < numbCellY; i++)
		tank2D[i] = temp;
}

// Check wether the cell is something else than water
bool Tank::CheckCollision(int x, int y) {
	if (x >= numbCellX || x < 0 || y >= numbCellY || y < leakLevel) {
		return true;
	}
	else if (tank2D[y][x] == 'S') {
		return true;
	}
	else {
		return false;
	}
}

// Check is the cell water
bool Tank::CheckWater(int x, int y) {
	if (tank2D[y][x] == 'W') {
		return true;
	}
	else {
		return false;
	}
}

// Check is the cell air
bool Tank::CheckAir(int x, int y) {
	if (tank2D[y][x] == 'A') {
		return true;
	}
	else {
		return false;
	}
}

// Check is the cell food
bool Tank::CheckFood(int x, int y) {
	if (tank2D[y][x] == 'F') {
		return true;
	}
	else {
		return false;
	}
}

char Tank::CheckCell(int x, int y) {
	return tank2D[y][x];
}

// Random generate food at water
void Tank::GenerateFood(void) {
	if (numbFood < 5) {
		std::srand(time(0));

		if (((rand() % 10) < 2) || numbFood == 0) {
			int x = rand() % numbCellX;
			int y = rand() % numbCellY;

			while (!(CheckWater(x, y))) {
				x = rand() % numbCellX;
				y = rand() % numbCellY;
			}

			tank2D[y][x] = 'F';
			numbFood++;

			// Random choice food type
			int r = rand() % 10;

			if (r < 1) {
				foodPool.push_back(Food(EFoodType::eShrimp, x, y, 3));
			}
			else if (r < 5) {
				foodPool.push_back(Food(EFoodType::eApple, x, y, 2));
			}
			else {
				foodPool.push_back(Food(EFoodType::eCherry, x, y, 1));
			}
		}
	}
}

// Generate Snake Body at position in tank
void Tank::GenerateSnakeBody(int x, int y) {
	tank2D[y][x] = 'F';
	foodPool.push_back(Food(EFoodType::eSnakebody, x, y, 1));
}

// Eat food 
int Tank::EatFood(int x, int y) {
	int score = 0;

	for (int i = 0; i < foodPool.size(); i++) {
		if (foodPool[i].GetPosition() == sf::Vector2f(x, y)) {
			score = foodPool[i].GetScore();

			if (foodPool[i].GetFoodType() != EFoodType::eSnakebody) {
				numbFood--;
			}

			tank2D[y][x] = 'W';
			foodPool.erase(foodPool.begin() + i);
			break;
		}
	}

	return score;
}

// Water leaking
void Tank::LeakWater(void) {
	for (int i = 0; i < numbCellX; i++) {
		tank2D[leakLevel][i] = 'A';
	}

	leakLevel++;
}

// Change the value of cell
void Tank::ChangeCell(int x, int y, char cell) {
	if (x < 0 || x >= 30) {
		std::cerr << "ERROR : index x out of range" << std::endl;
	}
	else if (y < 0 || y >= 30) {
		std::cerr << "ERROR : index x out of range" << std::endl;
	}
	else {
		tank2D[y][x] = cell;
	}
}

// Drawing water and food
sf::RectangleShape water(sf::Vector2f(900.f, 900.f));
void Tank::Draw(void) {
	water.setScale(sf::Vector2f(900.f, (900 - 30 * leakLevel)));
	water.setFillColor(sf::Color(0, 0, 255, 255));
	water.setPosition(sf::Vector2f(0.f, (30 * leakLevel)));

	DrawShape(water);

	for (Food food : foodPool) {
		food.Draw();
	}
}