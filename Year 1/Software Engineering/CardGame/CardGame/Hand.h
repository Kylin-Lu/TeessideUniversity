#pragma once
#include "PlayingCard.h"

#include <vector>

class Hand
{
private:
	std::vector<PlayingCard> cards;

public:
	Hand(void);
	~Hand(void);
	void Add(PlayingCard card);
	int Size(void) const;
	int Value(void);
	int ValueBlackJack(void);
	PlayingCard GetCard(int index) const;
};

inline std::ostream& operator<<(std::ostream& os, const Hand& hand) {
	for (int i = 0; i < hand.Size(); i++) {
		os << hand.GetCard(i);
	}

	return os;
}