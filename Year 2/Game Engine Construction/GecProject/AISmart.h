#pragma once

#include "AI.h"


class AISmart : public AI {
public:
	AISmart(class World* newOwner, Animation* newAnimation, const std::string newName, const float newSpeed, const float newScale, const sf::Vector2f newPosition = sf::Vector2f(0.0f, 0.0f)) {
		owner = newOwner;
		animation = newAnimation;
		name = newName;
		health = 1;
		damage = 1;
		worthScore = 500;
		collisionSize = 1.0f;
		position = newPosition;
		speed = newSpeed;
		movingDirection = EDirection::EUp;

		tankType = "R";
		tankType += char(65 + rand() % 8);

		TSA.ChangeAnimation(this, tankType + "u");
		animation->sprite.setScale(newScale, newScale);

		InitCollisionBox();

		TrackTarget();
	}
	~AISmart() {}

	void AIMove(void) override;
	void ReMove(void) override;

	void TrackTarget(void);

protected:
	sf::Vector2f targetPosition;
	EDirection backUpDirection = EDirection::ENone;

	bool fire = false;
};