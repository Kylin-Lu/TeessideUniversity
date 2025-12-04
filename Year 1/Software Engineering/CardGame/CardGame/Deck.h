#pragma once
#include "PlayingCard.h"

#include <ostream>
#include <vector>

class Deck
{
private:
	int m_nextCard = 0;
	PlayingCard m_cards[52];

public:
	Deck(void);
	~Deck(void);
	void Build(void);
	void Shuffle(void);
	PlayingCard Deal(void);
	PlayingCard GetCard(int index) const;
};

inline std::ostream& operator<<(std::ostream& os, const Deck& deck) {
	for (int i = 0; i < 52; i++) {
		os << deck.GetCard(i);
	}

	return os;
}