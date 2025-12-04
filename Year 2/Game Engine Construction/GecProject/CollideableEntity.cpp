#include "CollideableEntity.h"
#include <iostream>


// Setter of health of collideable entity
void CollideableEntity::SetHealth(const int newHealth) {
	if (newHealth < 0.0f) {
		std::cout << "Error : Data newHealth out of range (0.0f <= x)";
		return;
	}

	health = newHealth;
	return;
}


// Setter of collision size of collideable entity
void CollideableEntity::SetCollisionSize(const float newCollisionSize) {
	if (newCollisionSize <= 0.0f || newCollisionSize > 1.0f) {
		std::cout << "Error : Data newCollisionSize out of range (0.0f < x <= 1.0f)";
		return;
	}

	collisionSize = newCollisionSize;
	return;
}


// Setter of speed of collideable entity
void CollideableEntity::SetSpeed(const float newSpeed) {
	if (newSpeed < 0.0f) {
		std::cout << "Error : Data newSpeed out of range (0.0f <= x)";
		return;
	}

	speed = newSpeed;
	return;
}


// Update the collision box of collideable entity
void CollideableEntity::UpdateCollisionBox(void) {
	if (collisionSize == 1.0f) { // When collision box is 100%
		collisionBox.setSize(size);
		collisionBox.setPosition(position);
	} else { // When collision box is smaller
		float diffX = size.x * (1 - collisionSize);
		float diffY = size.y * (1 - collisionSize);
		collisionBox.setSize(sf::Vector2f(size.x - diffX, size.y - diffY));
		collisionBox.setPosition(sf::Vector2f(position.x + diffX / 2, position.y + diffY / 2));
	}

	return;
}


// Initialization of collision box
void CollideableEntity::InitCollisionBox(void) {
	CheckSize();
	UpdateCollisionBox();

	collisionBox.setFillColor(sf::Color(0, 0, 0, 0));
	collisionBox.setOutlineColor(sf::Color(255, 0, 0, 255));
	collisionBox.setOutlineThickness(1.0f);
}