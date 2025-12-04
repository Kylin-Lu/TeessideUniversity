#pragma once
#include "Cell.h"
#include "main.h"

constexpr int numbCellX{ 40 };
constexpr int numbCellY{ 40 };

class CultureDish
{
private:
	Cell(*dish)[numbCellX] = new Cell[numbCellY][numbCellX];
public:
	CultureDish();
	CultureDish(int numbCellX, int numbCellY);
	~CultureDish();

	char CheckCell(int x, int y);
	void SetCellLive(int x, int y);
	void ChangeCellState(int x, int y);
	void UpdateDish(void);
	void ShowDish(void);
	void Start(void);
};

