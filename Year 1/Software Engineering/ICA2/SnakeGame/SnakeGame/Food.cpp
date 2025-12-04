#include <SFML/Graphics.hpp>
#include <iostream>

#include "Framework.h"
#include "Food.h"


void Food::DrawSnakeBody(void) {
	sf::CircleShape snakeBody(10.f);
	snakeBody.setFillColor(sf::Color(255, 255, 255, 255));
	snakeBody.setPosition(sf::Vector2f(x + 5, y + 5));

	DrawShape(snakeBody);
}

void Food::DrawCherry(void) {
	sf::CircleShape leftCherry(4.f);
	sf::CircleShape rightCherry(5.f);
	leftCherry.setFillColor(sf::Color(255, 0, 0, 255));
	rightCherry.setFillColor(sf::Color(255, 0, 0, 255));
	leftCherry.setPosition(sf::Vector2f(x + 4, y + 18));
	rightCherry.setPosition(sf::Vector2f(x + 16, y + 16));
	
	sf::ConvexShape cherryBranch(11);
	cherryBranch.setFillColor(sf::Color(0, 255, 0, 255));
	cherryBranch.setPoint(0, sf::Vector2f(x + 4, y + 8));
	cherryBranch.setPoint(1, sf::Vector2f(x + 26, y + 4));
	cherryBranch.setPoint(2, sf::Vector2f(x + 26, y + 6));
	cherryBranch.setPoint(3, sf::Vector2f(x + 17, y + 7));
	cherryBranch.setPoint(4, sf::Vector2f(x + 21, y + 16));
	cherryBranch.setPoint(5, sf::Vector2f(x + 19, y + 16));
	cherryBranch.setPoint(6, sf::Vector2f(x + 15, y + 8));
	cherryBranch.setPoint(7, sf::Vector2f(x + 10, y + 18));
	cherryBranch.setPoint(8, sf::Vector2f(x + 8, y + 18));
	cherryBranch.setPoint(9, sf::Vector2f(x + 13, y + 9));
	cherryBranch.setPoint(10, sf::Vector2f(x + 4, y + 10));

	DrawShape(cherryBranch);
	DrawShape(rightCherry);
	DrawShape(leftCherry);
}

void Food::DrawApple(void) {
	sf::CircleShape apple(10.f);
	apple.setFillColor(sf::Color(255, 0, 0, 255));
	apple.setPosition(sf::Vector2f(x + 5, y + 6));

	sf::ConvexShape appleBranch(5);
	appleBranch.setFillColor(sf::Color(0, 255, 0, 255));
	appleBranch.setPoint(0, sf::Vector2f(x + 18, y + 4));
	appleBranch.setPoint(1, sf::Vector2f(x + 20, y + 4));
	appleBranch.setPoint(2, sf::Vector2f(x + 18, y + 8));
	appleBranch.setPoint(3, sf::Vector2f(x + 15, y + 12));
	appleBranch.setPoint(4, sf::Vector2f(x + 15, y + 8));

	DrawShape(apple);
	DrawShape(appleBranch);
}

void Food::DrawShrimp(void) {
	sf::CircleShape shrimpEye(1.f);
	shrimpEye.setFillColor(sf::Color(0, 0, 0, 255));
	shrimpEye.setOutlineThickness(1.f);
	shrimpEye.setOutlineColor(sf::Color(255, 255, 255, 255));
	shrimpEye.setPosition(sf::Vector2f(x + 22, y + 8));

	sf::ConvexShape shrimp(11);
	shrimp.setFillColor(sf::Color(255, 255, 255, 150));
	shrimp.setPoint(0, sf::Vector2f(x + 24, y + 6));
	shrimp.setPoint(1, sf::Vector2f(x + 17, y + 8));
	shrimp.setPoint(2, sf::Vector2f(x + 6, y + 15));
	shrimp.setPoint(3, sf::Vector2f(x + 9, y + 20));
	shrimp.setPoint(4, sf::Vector2f(x + 15, y + 25));
	shrimp.setPoint(5, sf::Vector2f(x + 21, y + 21));
	shrimp.setPoint(6, sf::Vector2f(x + 24, y + 22));
	shrimp.setPoint(7, sf::Vector2f(x + 23, y + 19));
	shrimp.setPoint(8, sf::Vector2f(x + 20, y + 20));
	shrimp.setPoint(9, sf::Vector2f(x + 13, y + 15));
	shrimp.setPoint(10, sf::Vector2f(x + 21, y + 11));

	DrawShape(shrimp);
	DrawShape(shrimpEye);
}

Food::Food(EFoodType typeInput, int xPosition, int yPosition, int scoreWorth)
{
	type = typeInput;
	x = xPosition;
	y = yPosition;
	score = scoreWorth;
}

int Food::GetScore(void) {
	return score;
}

sf::Vector2f Food::GetPosition(void) {
	return sf::Vector2f(x, y);
}

EFoodType Food::GetFoodType(void) {
	return type;
}

void Food::Draw(void) {
	x *= 30;
	y *= 30;

	switch (type)
	{
	case EFoodType::eSnakebody:
		DrawSnakeBody();
		break;
	case EFoodType::eCherry:
		DrawCherry();
		break;
	case EFoodType::eApple:
		DrawApple();
		break;
	case EFoodType::eShrimp:
		DrawShrimp();
		break;
	default:
		break;
	}
}