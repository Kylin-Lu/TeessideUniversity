#include <iostream>

#include "SnakePlayer.h"

SnakePlayer::SnakePlayer(Tank* newpTank, sf::Color newColor, int x, int y) {
	pTank = newpTank;

	sf::RectangleShape body(sf::Vector2f(30.f, 30.f));
	sf::CircleShape eye(4.f);
	sf::ConvexShape tail(3);

	color = newColor;
	body.setFillColor(color);

	eye.setFillColor(sf::Color(0, 0, 0, 255));
	eye.setOutlineThickness(1.f);
	eye.setOutlineColor(sf::Color(255, 255, 255, 255));

	tail.setFillColor(color);

	pHead->part = ESnakePart::eHead;
	pHead->xPosition = x;
	pHead->yPosition = y;
	pTank->ChangeCell(x, y, 'S');

	pBody->part = ESnakePart::eBody;
	pBody->xPosition = x;
	pBody->yPosition = y + 1;
	pTank->ChangeCell(x, y + 1, 'S');
	pHead->next = pBody;

	pTail->part = ESnakePart::eTail;
	pTail->xPosition = x;
	pTail->yPosition = y + 2;
	pTank->ChangeCell(x, y + 2, 'S');
	pBody->next = pTail;
	pTail->next = nullptr;
}

SnakePlayer::~SnakePlayer(void) {
	p = pHead;

	while (p != nullptr) {
		pTank->ChangeCell(p->xPosition, p->yPosition, 'W');
		p = p->next;
	}
};


// Update of Player Snake
void SnakePlayer::Update(void) {
	if (CollideCheck(pHead->direction)) {
		Dead();
		return;
	}

	FoodCheck();
	Move();
	Draw();
}

// Dead of Player Snake
void SnakePlayer::Dead(void) {
	alive = false;
	p = pHead;

	// Generate snake body in tank
	while (p != nullptr) {
		pTank->GenerateSnakeBody(p->xPosition, p->yPosition);
		p = p->next;
	}

	std::cout << "Snake Player dead , with " << score << " points ." << std::endl;
}
