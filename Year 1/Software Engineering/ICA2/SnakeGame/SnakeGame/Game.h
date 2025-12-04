#pragma once
#include <vector>

#include "Snake.h"
#include "SnakeAI.h"
#include "SnakePlayer.h"
#include "Food.h"
#include "Tank.h"

class Game
{
private:
	Tank tank;
	Tank* pTank = &tank;
	std::vector<SnakeAI*> snakeAIPool;

	int numbAI = 1;
	bool secondPlayer = false;

public:
	Game(bool isSecondPlayer, int numbOfAI);

	void StartGame(void);
};

