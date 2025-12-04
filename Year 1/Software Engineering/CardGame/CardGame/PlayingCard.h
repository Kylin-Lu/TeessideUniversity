#pragma once
#include <ostream>

class PlayingCard
{
	friend class Deck;
	friend class Hand;
private:
	int m_faceValue;
	int m_suit;

public:
	PlayingCard(void);
	PlayingCard(int suit, int face);
	~PlayingCard(void);
	void SetSuit(int suit);
	void SetFaceValue(int face);
	int GetSuit(void) const;
	int GetFaceValue(void) const;
};

inline std::ostream& operator<<(std::ostream& os, const PlayingCard& playingCard) {
	switch (playingCard.GetSuit())
	{
	case 1:
		os << "C "; // ♣
		break;
	case 2:
		os << "D "; // ♦
		break;
	case 3:
		os << "H "; // ♥
		break;
	case 4:
		os << "S "; // ♠
		break;
	}

	switch (playingCard.GetFaceValue()) {
	case 11:
		os << "J" << std::endl;
		break;
	case 12:
		os << "Q" << std::endl;
		break;
	case 13:
		os << "K" << std::endl;
		break;
	case 14:
		os << "A" << std::endl;
		break;
	default:
		os << playingCard.GetFaceValue() << std::endl;
		break;
	}

	return os;
}