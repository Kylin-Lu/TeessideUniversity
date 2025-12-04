#pragma once

#include "AI.h"


class AINormal : public AI {
public:
	AINormal(class World* newOwner, Animation* newAnimation, const std::string newName, const float newSpeed, const float newScale, const sf::Vector2f newPosition = sf::Vector2f(0.0f, 0.0f)) {
		owner = newOwner;
		animation = newAnimation;
		name = newName;
		health = 1;
		damage = 1;
		worthScore = 200;
		collisionSize = 1.0f;
		position = newPosition;
		speed = newSpeed;
		movingDirection = EDirection::EUp;

		tankType = "G";
		tankType += char(65 + rand() % 8);

		TSA.ChangeAnimation(this, tankType + "u");
		animation->sprite.setScale(newScale, newScale);

		InitCollisionBox();
	}
	~AINormal() {}

	void AIMove(void) override;
	void ReMove(void) override;
};

