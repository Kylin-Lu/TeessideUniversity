#include "Game.h"
#include "PlayingCard.h"
#include "Deck.h"
#include "Hand.h"

#include <iostream>
#include <vector>

std::vector<Hand> m_hands;
Deck m_deck;

Game::Game(void) {
	std::vector<Hand> m_hands;
	Deck m_deck;
}

Game::~Game(void) {}

void Game::Play(void) {
	m_deck.Build();
	m_deck.Shuffle();
	std::cout << "The deck after shuffled is : " << std::endl << m_deck;

	// Get number of player
	int numb_hands = 0;
	while ((numb_hands < 2) || (numb_hands > 5)) {
		std::cout << "Please enter the number of players (in range of 2 to 5) : " ;
		std::cin >> numb_hands;
	}
	std::vector<Hand> m_hands(numb_hands);
	std::cout << std::endl;

	// Main game
	int gameType = -1;
	while ((gameType < 1) || (gameType > 2)) {
		std::cout << "1 for highest points" << std::endl;
		std::cout << "2 for black jack" << std::endl;
		std::cout << "Please enter the number to choose the game type : " << std::endl;
	}

	switch (gameType)
	{
	case 1:
		HighestPoints(numb_hands);
		break;
	case 2:
		BlackJack(numb_hands);
		break;
	default:
		std::cout << "Error - Invalied game type detected ." << std::endl;
		break;
	}
}

void Game::HighestPoints(int numb_hands) {
	int top_score = 0;
	int winner = -1;
	bool draw = false;

	for (int i = 0; i < numb_hands; i++) {
		// Dealing cards
		for (int j = 0; j < 5; j++) {
			m_hands[i].Add(m_deck.Deal());
		}
		std::cout << "Player " << i + 1 << " 's cards : " << std::endl << m_hands[i] << std::endl;

		// Check score
		if (m_hands[i].Value() > top_score) {
			top_score = m_hands[i].Value();
			winner = i + 1;
			draw = false;
		}
		else if (m_hands[i].Value() == top_score) {
			draw = true;
		}
	}

	// End of game
	if (draw) {
		std::cout << "Draw game !" << std::endl;
	}
	else {
		std::cout << "Player " << winner << " wins the game with " << top_score << " points !" << std::endl;
	}
}

void Game::BlackJack(int numb_hands) {
	std::vector<bool> endDeal(numb_hands);

	// Dealing cards for first time
	for (int i = 0; i < numb_hands; i++) {
		m_hands[i].Add(m_deck.Deal());
		m_hands[i].Add(m_deck.Deal());
		std::cout << "Player " << i + 1 << " 's cards : " << std::endl << m_hands[i] << std::endl;
		std::cout << "Player " << i + 1 << " 's value : " << m_hands[i].ValueBlackJack() << std::endl;
	}

	std::cout << std::endl;

	// Game body
	bool finished = false;
	for (int i = 0; i < 3; i++) {
		// If anyone get 21 points
		if (finished) { 
			break;
		}
		else{
			// Check for 21
			for (int j = 0; j < numb_hands; j++) {
				if (m_hands[j].ValueBlackJack() == 21) {
					std::cout << "Player " << j + 1 << " wins the game ! " << std::endl;
					finished = true;
				}
			}

			// Deal more cards
			for (int j = 0; j < numb_hands; j++) {
				if (!endDeal[j]) {
					// Ask if player wants more card
					char moreCard = 'a';
					while ((moreCard != 'Y') && (moreCard != 'N') && (moreCard != 'y') && (moreCard != 'n')) {
						std::cout << "Now is player " << j + 1 << "'s turn , do you want one more card ? " << std::endl;
						std::cout << "[Y] Yes      [N] No" << std::endl;
						std::cin >> moreCard;
					}

					if ((moreCard == 'Y') || (moreCard == 'y')) {
						m_hands[j].Add(m_deck.Deal());
						std::cout << "Player " << j + 1 << " 's cards : " << std::endl << m_hands[j] << std::endl;
						std::cout << "Player " << j + 1 << " 's value : " << m_hands[j].ValueBlackJack() << std::endl;

						// When player get over 21 points after deal
						if (m_hands[j].ValueBlackJack() > 21) {
							std::cout << "You have over 21 points . You lost ." << std::endl;
							endDeal[j] = true;
						}
					}
					else {
						endDeal[j] = true;
					}
				}
			}
		}
	}

	if (!finished) {
		int highestPoint;
		std::vector<int> winner;

	}
}