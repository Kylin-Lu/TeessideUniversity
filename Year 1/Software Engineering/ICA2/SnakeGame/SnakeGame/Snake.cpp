#include <SFML/Graphics.hpp>
#include <iostream>

#include "Framework.h"
#include "Snake.h"
#include "Tank.h"

sf::RectangleShape body(sf::Vector2f(30.f, 30.f));
sf::CircleShape eye(4.f);
sf::ConvexShape tail(3);

Snake::Snake(void) {
}

Snake::~Snake(void) {
	p = pHead;

	while (p != nullptr) {
		pTank->ChangeCell(p->xPosition, p->yPosition, 'W');
		p = p->next;
	}
}

void Snake::DrawHead(int x, int y) {
	x *= 30;
	y *= 30;

	body.setPosition(sf::Vector2f(x, y));
	body.setFillColor(color);

	DrawShape(body);

	eye.setFillColor(sf::Color(0, 0, 0, 255));
	eye.setOutlineThickness(1.f);
	eye.setOutlineColor(sf::Color(255, 255, 255, 255));

	switch (pHead->direction)
	{
	case EDirection::eNorth:
		eye.setPosition(sf::Vector2f(x + 3, y + 3));
		DrawShape(eye);
		eye.setPosition(sf::Vector2f(x + 18, y + 3));
		DrawShape(eye);
		break;
	case EDirection::eSouth:
		eye.setPosition(sf::Vector2f(x + 3, y + 18));
		DrawShape(eye);
		eye.setPosition(sf::Vector2f(x + 18, y + 18));
		DrawShape(eye);
		break;
	case EDirection::eEast:
		eye.setPosition(sf::Vector2f(x + 18, y + 3));
		DrawShape(eye);
		eye.setPosition(sf::Vector2f(x + 18, y + 18));
		DrawShape(eye);
		break;
	case EDirection::eWest:
		eye.setPosition(sf::Vector2f(x + 3, y + 3));
		DrawShape(eye);
		eye.setPosition(sf::Vector2f(x + 3, y + 18));
		DrawShape(eye);
		break;
	default:
		break;
	}
}

void Snake::DrawBody(int x, int y) {
	x *= 30;
	y *= 30;

	body.setPosition(sf::Vector2f(x, y));
	DrawShape(body);
}

void Snake::DrawTail(int x, int y) {
	x *= 30;
	y *= 30;

	tail.setFillColor(color);

	switch (pTail->direction)
	{
	case EDirection::eNorth:
		tail.setPoint(0, sf::Vector2f(x, y));
		tail.setPoint(1, sf::Vector2f(x + 30, y));
		tail.setPoint(2, sf::Vector2f(x + 15, y + 30));
		break;
	case EDirection::eSouth:
		tail.setPoint(0, sf::Vector2f(x + 30, y + 30));
		tail.setPoint(1, sf::Vector2f(x, y + 30));
		tail.setPoint(2, sf::Vector2f(x + 15, y));
		break;
	case EDirection::eEast:
		tail.setPoint(0, sf::Vector2f(x + 30, y));
		tail.setPoint(1, sf::Vector2f(x + 30, y + 30));
		tail.setPoint(2, sf::Vector2f(x, y + 15));
		break;
	case EDirection::eWest:
		tail.setPoint(0, sf::Vector2f(x, y));
		tail.setPoint(1, sf::Vector2f(x, y + 30));
		tail.setPoint(2, sf::Vector2f(x + 30, y + 15));
		break;
	default:
		break;
	}

	DrawShape(tail);
}


int Snake::GetScore(void) {
	return score;
}

bool Snake::IsAlive(void) {
	return alive;
}

bool Snake::CollideCheck(EDirection checkDirection) {
	int checkCellX = pHead->xPosition;
	int checkCellY = pHead->yPosition;

	switch (checkDirection)
	{
	case EDirection::eNorth:
		checkCellY--;
		break;
	case EDirection::eSouth:
		checkCellY++;
		break;
	case EDirection::eEast:
		checkCellX++;
		break;
	case EDirection::eWest:
		checkCellX--;
		break;
	default:
		break;
	}

	return pTank->CheckCollision(checkCellX, checkCellY);
}

void Snake::FoodCheck(void) {
	int checkCellX = pHead->xPosition;
	int checkCellY = pHead->yPosition;

	switch (pHead->direction)
	{
	case EDirection::eNorth:
		checkCellY--;
		break;
	case EDirection::eSouth:
		checkCellY++;
		break;
	case EDirection::eEast:
		checkCellX++;
		break;
	case EDirection::eWest:
		checkCellX--;
		break;
	default:
		break;
	}

	if (pTank->CheckFood(checkCellX, checkCellY)) {
		Grow(pTank->EatFood(checkCellX, checkCellY));
	}
}

void Snake::SetDirection(EDirection newDirection) {
	switch (pHead->direction)
	{
	case EDirection::eNorth:
		if (newDirection != EDirection::eSouth) {
			pHead->direction = newDirection;
		}
		break;
	case EDirection::eSouth:
		if (newDirection != EDirection::eNorth) {
			pHead->direction = newDirection;
		}
		break;
	case EDirection::eEast:
		if (newDirection != EDirection::eWest) {
			pHead->direction = newDirection;
		}
		break;
	case EDirection::eWest:
		if (newDirection != EDirection::eEast) {
			pHead->direction = newDirection;
		}
		break;
	default:
		break;
	}
}


void Snake::Move(void) {
	p = pHead;
	p = p->next;

	EDirection swarpDirection = EDirection::eNorth;
	int swarpX = 0;
	int swarpY = 0;
	
	EDirection tempDirection = p->direction;
	int tempX = p->xPosition;
	int tempY = p->yPosition;

	p->direction = pHead->direction;
	p->xPosition = pHead->xPosition;
	p->yPosition = pHead->yPosition;

	// Movement for head
	switch (pHead->direction)
	{
	case(EDirection::eNorth):
		pHead->yPosition--;
		pTank->ChangeCell(pHead->xPosition, pHead->yPosition, 'S');
		break;
	case(EDirection::eSouth):
		pHead->yPosition++;
		pTank->ChangeCell(pHead->xPosition, pHead->yPosition, 'S');
		break;
	case(EDirection::eEast):
		pHead->xPosition++;
		pTank->ChangeCell(pHead->xPosition, pHead->yPosition, 'S');
		break;
	case(EDirection::eWest):
		pHead->xPosition--;
		pTank->ChangeCell(pHead->xPosition, pHead->yPosition, 'S');
		break;
	default:
		break;
	}

	// Movement for body and tail
	p = p->next;
	while (p != nullptr) {
		swarpDirection = p->direction;
		swarpX = p->xPosition;
		swarpY = p->yPosition;

		p->direction = tempDirection;
		p->xPosition = tempX;
		p->yPosition = tempY;

		tempDirection = swarpDirection;
		tempX = swarpX;
		tempY = swarpY;

		p = p->next;
	}
	pTank->ChangeCell(tempX, tempY, 'W');
}

void Snake::Grow(int newScore) {
	score += newScore;

	for (int i = 0; i < newScore; i++) {
		p = pBody;

		while (p->next->part != ESnakePart::eTail) {
			p = p->next;
		}

		SnakeNode* pNewBody = new SnakeNode;
		pNewBody->part = ESnakePart::eBody;
		pNewBody->direction = pTail->direction;
		pNewBody->xPosition = pTail->xPosition;
		pNewBody->yPosition = pTail->yPosition;

		switch (pTail->direction)
		{
		case EDirection::eNorth:
			pTail->yPosition++;
			break;
		case EDirection::eSouth:
			pTail->yPosition--;
			break;
		case EDirection::eEast:
			pTail->xPosition++;
			break;
		case EDirection::eWest:
			pTail->yPosition--;
			break;
		default:
			break;
		}

		p->next = pNewBody;
		pNewBody->next = pTail;
		pTank->ChangeCell(pTail->xPosition, pTail->yPosition, 'S');
	}

	Draw();
}

void Snake::Draw(void) {
	p = pHead;
	while (p != nullptr) {
		switch (p->part)
		{
		case ESnakePart::eHead:
			DrawHead(p->xPosition, p->yPosition);
			break;
		case ESnakePart::eBody:
			DrawBody(p->xPosition, p->yPosition);
			break;
		case ESnakePart::eTail:
			DrawTail(p->xPosition, p->yPosition);
			break;
		default:
			break;
		}
		p = p->next;
	}
}

void Snake::Update(void) {
}

void Snake::Dead(void) {
}