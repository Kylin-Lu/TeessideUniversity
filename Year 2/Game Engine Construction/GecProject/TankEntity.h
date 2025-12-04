#pragma once

#include "CollideableEntity.h"


class TankEntity : public CollideableEntity {
public:
	TankEntity() {}
	TankEntity(class World* newOwner, Animation* newAnimation, const std::string newName, const float newSpeed, const float newScale, const sf::Vector2f newPosition = sf::Vector2f(0.0f, 0.0f)) {
		owner = newOwner;
		animation = newAnimation;
		name = newName;
		health = 1;
		damage = 1;
		collisionSize = 1.0f;
		position = newPosition;
		speed = newSpeed;

		TSA.ChangeAnimation(this, tankType + "u");
		animation->sprite.setScale(newScale, newScale);

		InitCollisionBox();
	};
	~TankEntity() {
		if (owner != nullptr) {
			owner = nullptr;
			delete owner;
		}
	}

	virtual void MovementInput(void)=0;

	void Move(void);
	virtual void ReMove(void);
	virtual void Switch(void) {};
	void Fire(void);
	void Hit(int tempDamage);
	void Respawn(sf::Vector2f newPosition);

	void EngineOverload(void);
	void CheckOverload(void);
	void Freeze(void);
	void CheckFreeze(void);

	class World* GetOwner(void) const { return owner; };

protected:
	EDirection facingDirection = EDirection::EUp;
	EDirection movingDirection = EDirection::ENone;
	ECollisionType collisionType = ECollisionType::EPixel;
	std::string tankType = "YA";

	sf::Clock engineOverloadTimer;
	sf::Clock fireCD;
	sf::Clock freezeTimer;

	class World* owner = nullptr;
	int worthScore = 0;

	bool engineOverload = false;
	bool freezed = false;
};

