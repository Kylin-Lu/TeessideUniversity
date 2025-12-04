#pragma once

#include "CollideableEntity.h"


class Bullet : public CollideableEntity
{
public:
	Bullet() {}
	Bullet(Animation* newAnimation, const sf::Vector2f newPosition, EDirection newDirection);
	~Bullet() { owner = nullptr; delete owner; }

	void Reload(const sf::Vector2f newPosition, EDirection newDirection, class TankEntity* newOwner);
	void Move(void);
	void Hit();

	class TankEntity* GetOwner(void) const { return owner; };

private:
	EDirection direction = EDirection::ENone;
	class TankEntity* owner = nullptr;
};