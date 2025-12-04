#include "Hand.h"
#include "PlayingCard.h"

#include <vector>
#include <iostream>

std::vector<PlayingCard> cards;

Hand::Hand(void){
	std::vector<PlayingCard> cards;
}

Hand::~Hand(void){}

void Hand::Add(PlayingCard card) {
	if (Hand::Size() < 5) {
		cards.push_back(card);
	}
}

int Hand::Size(void) const {
	return cards.size();
}

int Hand::Value(void) {
	int score = 0;

	for (PlayingCard card : cards) {
		score += card.GetFaceValue();
	}

	return score;
}

int Hand::ValueBlackJack(void) {
	int score = 0;
	int numbAce = 0;
	int faceValue = -1;

	for (PlayingCard card : cards) {
		faceValue = card.GetFaceValue();

		// Redefine face value for J,Q,K,A
		if (faceValue > 10) {
			if (faceValue == 14){ // If Ace
				numbAce++;
				faceValue = 11;
			}
			else {
				faceValue = 10;
			}
		}

		// Check score
		if ((score + faceValue > 21) && (numbAce > 0)) { // When over 21 and there's Ace in hand
			score = score + faceValue - 10;
			numbAce--;
		}
		else {
			score = score + faceValue;
		}
	}

	return score;
}

PlayingCard Hand::GetCard(int index) const {
	return cards[index];
}