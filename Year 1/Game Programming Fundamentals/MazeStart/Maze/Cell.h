#pragma once
class Cell
{
private:
	int x;
	int y;
	unsigned char R{ 0 };
	unsigned char G{ 255 };
	unsigned char B{ 0 };
	unsigned char A{ 255 };
public:
	Cell();
	~Cell();

	void locateCell(int CellX, int CellY);
	void setColour(char CellType);
	void DrawCell(int CellX, int CellY, char CellType);
};

