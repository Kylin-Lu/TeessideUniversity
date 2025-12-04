#pragma once
enum class EButton
{
	eLeft,
	eRight,
	eMiddle
};

bool IsButtonPressed(EButton whichButton);
void GetMousePosition(sf::Window& gWindow, int& x, int& y);