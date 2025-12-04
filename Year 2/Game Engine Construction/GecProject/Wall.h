#pragma once
#include "CollideableEntity.h"


class Wall : public CollideableEntity {
public:
	Wall() {}
	Wall(const std::string newName, const sf::Vector2f newPosition, const sf::Vector2f newSize) {
		name = newName;
		health = 9999;
		damage = 0;
		collisionSize = 1.0f;
		position = newPosition;
		size = newSize;

		// collision box outline
		collisionBox.setOutlineColor(sf::Color(255, 0, 0, 255));
		collisionBox.setOutlineThickness(1.0f);

		// filling and size
		collisionBox.setFillColor(sf::Color(127, 127, 127));
		collisionBox.setPosition(position);
		collisionBox.setSize(newSize);
	}
	~Wall() {}

	void Hit(const int damage) {};
};

