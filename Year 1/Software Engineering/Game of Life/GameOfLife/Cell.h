#pragma once
class Cell
{
private:
	char state{ 'd' };
	int x;
	int y;
	unsigned char R{ 0 };
	unsigned char G{ 255 };
	unsigned char B{ 0 };
	unsigned char A{ 255 };
public:
	Cell();
	~Cell();

	char CheckState(void);
	void SetState(char newState);
	void LocateCell(int CellX, int CellY);
	void SetColour(void);
	void DrawCell(int CellX, int CellY);
};

