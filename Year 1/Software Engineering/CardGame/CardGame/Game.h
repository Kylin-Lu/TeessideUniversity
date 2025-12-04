#pragma once
#include "PlayingCard.h"
#include "Deck.h"
#include "Hand.h"

#include <ostream>
#include <vector>

class Game
{
private:
	std::vector<Hand> m_hands;
	Deck m_deck;

public:
	Game(void);
	~Game(void);
	void Play(void);
	void HighestPoints(int numb_hands);
	void BlackJack(int numb_hands);
};

