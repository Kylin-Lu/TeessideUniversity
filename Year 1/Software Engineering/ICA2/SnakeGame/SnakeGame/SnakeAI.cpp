#include <iostream>
#include <cmath>

#include "SnakeAI.h"

SnakeAI::SnakeAI(Tank* newpTank) {
	pTank = newpTank;

	// Random generation of Color andPosition
	color = sf::Color(rand() % 255, rand() % 255, rand() % 255, 255);
	int x = rand() % 30;
	int y = rand() % 28;

	// Snake shape
	sf::RectangleShape body(sf::Vector2f(30.f, 30.f));
	sf::CircleShape eye(4.f);
	sf::ConvexShape tail(3);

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
	pTank->ChangeCell(x, y + 2, 'S');
	pHead->next = pBody;

	pTail->part = ESnakePart::eTail;
	pTail->xPosition = x;
	pTail->yPosition = y + 2;
	pTank->ChangeCell(x, y + 2, 'S');
	pBody->next = pTail;
	pTail->next = nullptr;

	// Find a food on map as target
	FindTarget();
}

SnakeAI::~SnakeAI(void) {}


// Find a food in tank and set as target
void SnakeAI::FindTarget(void) {
	float minDistance = 999.f;
	sf::Vector2f foodLocation;
	
	// Search through food pool
	// Using straight line distance to compare
	for (Food food : pTank->foodPool) {
		foodLocation = food.GetPosition();
		float distance = std::sqrtf(std::powf((pHead->xPosition - foodLocation.x), 2) + std::powf((pHead->yPosition - foodLocation.y), 2));

		if (distance < minDistance) {
			target = foodLocation;
			minDistance = distance;
		}
	}
}

// Check the target is still exist or not
bool SnakeAI::CheckTarget(void) {
	return pTank->CheckFood(target.x, target.y);
}

// AI move decision toward target
void SnakeAI::TowardTarget(void) {
	if (pHead->xPosition == target.x) {
		if (pHead->yPosition < target.y) {
			if (pHead->direction == EDirection::eNorth) {
				SetDirection(EDirection::eWest);
			}
			else {
				SetDirection(EDirection::eSouth);
			}
		}
		else {
			if (pHead->direction == EDirection::eSouth) {
				SetDirection(EDirection::eEast);
			}
			else {
				SetDirection(EDirection::eNorth);
			}
		}
	}
	else if (pHead->xPosition < target.x) {
		if (pHead->direction == EDirection::eWest) {
			SetDirection(EDirection::eNorth);
		}
		else {
			SetDirection(EDirection::eEast);
		}
	}
	else {
		if (pHead->direction == EDirection::eEast) {
			SetDirection(EDirection::eSouth);
		}
		else {
			SetDirection(EDirection::eWest);
		}
	}
}


// Update of AI Snake
void SnakeAI::Update(void) {
	// AI decision of target
	if (!(CheckTarget())) {
		FindTarget();
	}
	TowardTarget();

	// AI decision for collision
	if (CollideCheck(pHead->direction)) { // If snake will collide with something
		int prop = rand() % 100; // Different turning choice

		switch (pHead->direction)
		{
		case EDirection::eNorth:
			if (prop < 50) {
				if (!(CollideCheck(EDirection::eEast))) {
					SetDirection(EDirection::eEast);
				}
				else {
					SetDirection(EDirection::eWest);
				}
			}
			else {
				if (!(CollideCheck(EDirection::eWest))) {
					SetDirection(EDirection::eWest);
				}
				else {
					SetDirection(EDirection::eEast);
				}
			}
			break;

		case EDirection::eSouth:
			if (prop < 50) {
				if (!(CollideCheck(EDirection::eEast))) {
					SetDirection(EDirection::eEast);
				}
				else {
					SetDirection(EDirection::eWest);
				}
			}
			else {
				if (!(CollideCheck(EDirection::eWest))) {
					SetDirection(EDirection::eWest);
				}
				else {
					SetDirection(EDirection::eEast);
				}
			}
			break;

		case EDirection::eEast:
			if (prop < 50) {
					if (!(CollideCheck(EDirection::eNorth))) {
						SetDirection(EDirection::eNorth);
					}
					else {
						SetDirection(EDirection::eSouth);
					}
			}
			else {
				if (!(CollideCheck(EDirection::eSouth))) {
					SetDirection(EDirection::eSouth);
				}
				else {
					SetDirection(EDirection::eNorth);
				}
			}
			break;

		case EDirection::eWest:
			if (prop < 50) {
				if (!(CollideCheck(EDirection::eNorth))) {
					SetDirection(EDirection::eNorth);
				}
				else {
					SetDirection(EDirection::eSouth);
				}
			}
			else {
				if (!(CollideCheck(EDirection::eSouth))) {
					SetDirection(EDirection::eSouth);
				}
				else {
					SetDirection(EDirection::eNorth);
				}
			}
			break;

		default:
			break;
		}
	}
	
	// Check if Snake collide with something after turning
	if (CollideCheck(pHead->direction)) {
		Dead();
		return;
	}

	// Check if Snake ate a food
	FoodCheck();

	// Move and Draw
	Move();
	Draw();
}

// Dead of AI Snake
void SnakeAI::Dead(void) {
	alive = false;
	p = pHead;

	// Generate snake body in tank
	while (p != nullptr) {
		pTank->GenerateSnakeBody(p->xPosition, p->yPosition);
		p = p->next;
	}

	std::cout << "Snake AI dead , with " << score << " points ." << std::endl;
}
