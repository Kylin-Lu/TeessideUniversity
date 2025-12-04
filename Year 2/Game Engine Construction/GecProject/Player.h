#pragma once

#include "TankEntity.h"
#include "InputHandler.h"


class Player : public TankEntity {
public:
	Player(class World* newOwner, Animation* newAnimation, const std::string newName, const float newSpeed, const float newScale, const sf::Vector2f newPosition = sf::Vector2f(0.0f, 0.0f)) {
		owner = newOwner;
		animation = newAnimation;
		name = newName;
		health = 1;
		damage = 1;
		collisionSize = 1.0f;
		position = newPosition;
		speed = newSpeed;

		tankType = "S";
		tankType += char(65 + rand() % 8);

		animation->sprite.setScale(newScale, newScale);
		TSA.ChangeAnimation(this, tankType + "u");

		InitCollisionBox();
	}
	~Player() {}

	void MovementInput(void) override;
};

