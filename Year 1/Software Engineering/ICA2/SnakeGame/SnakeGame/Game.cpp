#include <iostream>
#include <vector>
#include <SFML/Graphics.hpp>

#include "Framework.h"
#include "MouseInput.h"
#include "KeyboardInput.h"
#include "Snake.h"
#include "SnakeAI.h"
#include "SnakePlayer.h"
#include "Food.h"
#include "Tank.h"
#include "Game.h"

// Screen dimensions
int gScreenWidth = 900;
int gScreenHeight = 900;

// Delay to slow things down
int gTimeDelayMS = 250;

Game::Game(bool isSecondPlayer, int numbOfAI) {
	secondPlayer = isSecondPlayer;
	numbAI = numbOfAI;
}


void Game::StartGame(void) {
	std::cout << "SnakeGame: Starting" << std::endl;

	StartFramework();

	tank.GenerateFood();

	Snake* pPlayer1 = new SnakePlayer(pTank, sf::Color(255, 255, 0, 255), 12, 12);
	Snake* pPlayer2 = new SnakePlayer(pTank, sf::Color(255, 0, 0, 255), 24, 12);

	if (!secondPlayer) {
		pPlayer2->~Snake();
	}

	for (int i = 0; i < numbAI; i++) {
		snakeAIPool.push_back(new SnakeAI(pTank));
	}
	
	while (UpdateFramework())
	{
		tank.Draw();

		// Generate food
		tank.GenerateFood();

		// Player's movement is prior to AI
		// Player1 movement
		if (pPlayer1->IsAlive()) {
			switch (GetArrowKeyPressed()) {
			case EKeyPressed::eUp:
				pPlayer1->SetDirection(EDirection::eNorth);
				break;
			case EKeyPressed::eDown:
				pPlayer1->SetDirection(EDirection::eSouth);
				break;
			case EKeyPressed::eLeft:
				pPlayer1->SetDirection(EDirection::eWest);
				break;
			case EKeyPressed::eRight:
				pPlayer1->SetDirection(EDirection::eEast);
				break;
			default:
				break;
			}

			pPlayer1->Update();
		}

		// Player2 movement
		if (secondPlayer) {
			if (pPlayer2->IsAlive()) {
				switch (GetLetterKeyPressed()) {
				case EKeyPressed::eW:
					pPlayer2->SetDirection(EDirection::eNorth);
					break;
				case EKeyPressed::eS:
					pPlayer2->SetDirection(EDirection::eSouth);
					break;
				case EKeyPressed::eA:
					pPlayer2->SetDirection(EDirection::eWest);
					break;
				case EKeyPressed::eD:
					pPlayer2->SetDirection(EDirection::eEast);
					break;
				default:
					break;
				}

				pPlayer2->Update();
			}
		}

		// AI movement
		for (SnakeAI* p : snakeAIPool) {
			if (p->alive) {
				p->Update();
			}
		}

		if (!(pPlayer1->alive)) {
			if ((!secondPlayer) || (secondPlayer && (!(pPlayer2->alive)))) {
				EndFramework();
				break;
			}
		}
	}

	std::cout << "SnakeGame: Finished" << std::endl;

	std::cout << "\n=== Score board ===" << std::endl;
	std::cout << "Player 1 : " << pPlayer1->GetScore() << std::endl;
	if (secondPlayer)
		std::cout << "Player 2 : " << pPlayer2->GetScore() << std::endl;
	for (int i = 0; i < numbAI; i++)
		std::cout << "AI " << i << " : " << snakeAIPool[i]->GetScore() << std::endl;
}