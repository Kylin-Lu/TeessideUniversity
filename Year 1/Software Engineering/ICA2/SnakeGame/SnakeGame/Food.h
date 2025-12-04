#pragma once
#include <SFML/Graphics.hpp>

enum class EFoodType {
	eSnakebody,
	eCherry,
	eApple,
	eShrimp
};

class Food
{
private:
	EFoodType type;
	int x;
	int y;
	int score;
	void DrawSnakeBody(void);
	void DrawCherry(void);
	void DrawApple(void);
	void DrawShrimp(void);

public:
	Food(EFoodType typeInput,int x, int y, int scoreWorth);
	~Food(void) {};

	int GetScore(void);
	sf::Vector2f GetPosition(void);
	EFoodType GetFoodType(void);

	void Draw(void);
};

