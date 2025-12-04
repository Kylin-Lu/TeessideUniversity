#pragma once
#include <SFML/Graphics.hpp>
#include "Tank.h"

enum class ESnakePart {
	eHead,
	eBody,
	eTail,
};

enum class EDirection {
	eNorth,
	eSouth,
	eEast,
	eWest
};

class Snake
{
protected:
	int score = 0;
	int breath = 20;
	sf::Color color;
	Tank* pTank;

	struct SnakeNode
	{
		ESnakePart part;
		EDirection direction = EDirection::eNorth;
		int xPosition;
		int yPosition;
		SnakeNode* next;
	};

	SnakeNode* pHead = new SnakeNode;
	SnakeNode* pBody = new SnakeNode;
	SnakeNode* pTail = new SnakeNode;
	SnakeNode* p = pHead;

	void DrawHead(int x, int y);
	void DrawBody(int x, int y);
	void DrawTail(int x, int y);

public:
	bool alive = true;

	Snake(void);
	~Snake(void);
	
	int GetScore(void);
	bool IsAlive(void);
	bool CollideCheck(EDirection checkDirection);
	void FoodCheck(void);

	void SetDirection(EDirection newDirection);

	void Move(void);
	void Grow(int newScore);
	void Draw(void);
	virtual void Update(void);
	virtual void Dead(void);
};