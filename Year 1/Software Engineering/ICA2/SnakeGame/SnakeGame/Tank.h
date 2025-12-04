#pragma once
#include "Food.h"
constexpr int numbCellX = 30;
constexpr int numbCellY = 30;

class Tank
{
	friend class Food;
	friend class Snake;
	friend class SnakeAI;
private:
	int leakLevel = 0;
	int numbFood = 0;
	std::vector<Food> foodPool;
	std::string temp = std::string(numbCellX, 'W');
	std::vector<std::string> tank2D = std::vector<std::string>(numbCellY, temp);

public:
	Tank(void);
	~Tank(void) {};

	bool CheckCollision(int x, int y);
	bool CheckWater(int x, int y);
	bool CheckAir(int x, int y);
	bool CheckFood(int x, int y);
	char CheckCell(int x, int y);

	void GenerateFood(void);
	void GenerateSnakeBody(int x, int y);
	int EatFood(int x, int y);

	void LeakWater(void);
	void ChangeCell(int x, int y, char cell);

	void Draw(void);
};

