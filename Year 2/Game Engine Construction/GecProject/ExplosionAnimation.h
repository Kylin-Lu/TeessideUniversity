#pragma once

#include "BaseEntity.h"


class ExplosionAnimation : public BaseEntity
{
public:
	ExplosionAnimation() {}
	ExplosionAnimation(Animation* newAnimation, sf::Vector2f newPosition);
	~ExplosionAnimation() {}

	void Reload(sf::Vector2f newPosition);
	void Update(void);

	bool IsActive(void) const { return active; };

private:
	sf::Clock DeltaColck;

	bool active = false;
};

