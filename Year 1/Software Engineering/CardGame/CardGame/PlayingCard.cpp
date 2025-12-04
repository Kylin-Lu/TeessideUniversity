#include "PlayingCard.h"

#include <iostream>

PlayingCard::PlayingCard(void) {
	int m_suit = 0;
	int m_faceValue = 0;
}

PlayingCard::PlayingCard(int suit, int face) {
	int m_suit = suit;
	int m_faceValue = face;
}

PlayingCard::~PlayingCard(void) {}

// Setters
void PlayingCard::SetSuit(int suit) {
	m_suit = suit;
}

void PlayingCard::SetFaceValue(int face) {
	m_faceValue = face;
}

// Getters
int PlayingCard::GetSuit(void) const{
	return m_suit;
}

int PlayingCard::GetFaceValue(void) const{
	return m_faceValue;
}