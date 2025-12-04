#include "PlayingCard.h"
#include "Deck.h"

#include <iostream>
#include <algorithm>
#include <random>

int m_nextCard;
PlayingCard m_cards[52];

Deck::Deck(void) {
	int m_nextCard = 0;
	PlayingCard m_cards[52];
}

Deck::~Deck(void) {}

// Initialize of card deck
void Deck::Build(void) {
	int c = 0; // Counter of current card

	for (int i = 1; i < 5; i++) {
		for (int j = 2; j < 15; j++) {
			m_cards[c].m_suit = i;
			m_cards[c++].m_faceValue = j;
		}
	}
}

void Deck::Shuffle(void) {
	for (int i = 0; i < 51; i++) {
		int r = rand() % (51 - i) + i;
		PlayingCard temp = m_cards[r];
		m_cards[r] = m_cards[i];
		m_cards[i] = temp;
	}
}

PlayingCard Deck::Deal(void) {
	return m_cards[m_nextCard++];
}

PlayingCard Deck::GetCard(int index) const {
	return m_cards[index];
}