#pragma once
class Shape
{
public:
	int x;
	int y;
	int movX;
	int movY;
	unsigned char R{ 255 };
	unsigned char G{ 0 };
	unsigned char B{ 0 };
	unsigned char A{ 255 };

	Shape();
	~Shape();

	void resetMov(int movXMax = 20, int movYMax = 20);
	void setColour();
	unsigned char getRed();
	unsigned char getGreen();
	unsigned char getBlue();
	unsigned char getAlpha();
};

