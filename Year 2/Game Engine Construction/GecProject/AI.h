#pragma once

#include "TankEntity.h"


class AI : public TankEntity
{
public:
	AI() {}
	~AI() {}

	virtual void AIMove(void) = 0;
	void Switch(void) override {
		switch (movingDirection)
		{
		case EDirection::EUp:
			movingDirection = EDirection::EDown;
			break;
		case EDirection::EDown:
			movingDirection = EDirection::EUp;
			break;
		case EDirection::ELeft:
			movingDirection = EDirection::ERight;
			break;
		case EDirection::ERight:
			movingDirection = EDirection::ELeft;
			break;
		case EDirection::ENone:
			break;
		default:
			break;
		}
	}
	void MovementInput(void) override { AIMove(); };

protected:
	sf::Clock DeltaClock;
};