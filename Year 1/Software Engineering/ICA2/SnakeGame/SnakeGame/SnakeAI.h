#pragma once
#include "Snake.h"

class SnakeAI : public Snake
{
private:
	sf::Vector2f target = sf::Vector2f(1.f, 1.f);

	void FindTarget(void);
	bool CheckTarget(void);
	void TowardTarget(void);

public:
	SnakeAI(Tank* newpTank);
	~SnakeAI(void);

	void Update(void) override;
	void Dead(void) override;
};

