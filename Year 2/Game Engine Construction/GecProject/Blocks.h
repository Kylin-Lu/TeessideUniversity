#pragma once

#include "CollideableEntity.h"


class Blocks : public CollideableEntity {
public:
	Blocks() {}
	Blocks(Animation* newAnimation, const sf::Vector2f newPosition, const int newhealth) {
		animation = newAnimation;
		position = newPosition;
		health = newhealth;

		animation->sprite.setPosition(position);

		InitCollisionBox();
	}
	~Blocks() {}

	void CheckAlive(void) { if (health <= 0) alive = false; }
	void Hit(const int tempDamage) { health -= tempDamage; CheckAlive(); }
};

