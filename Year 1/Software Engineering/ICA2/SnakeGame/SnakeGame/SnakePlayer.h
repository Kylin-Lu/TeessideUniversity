#pragma once
#include "Snake.h"
class SnakePlayer : public Snake
{
public:
	SnakePlayer(Tank* newpTank, sf::Color newColor, int x, int y);
	~SnakePlayer(void);

	void Update(void) override;
	void Dead(void) override;
};

