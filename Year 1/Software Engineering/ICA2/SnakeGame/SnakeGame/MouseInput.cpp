#include <SFML/Graphics.hpp>
#include <iostream>
#include "MouseInput.h"


bool IsButtonPressed(EButton whichButton) {
	switch (whichButton) {
	case EButton::eLeft:
		return sf::Mouse::isButtonPressed(sf::Mouse::Left);
	case EButton::eRight:
		return sf::Mouse::isButtonPressed(sf::Mouse::Right);
	case EButton::eMiddle:
		return sf::Mouse::isButtonPressed(sf::Mouse::Middle);
	default:
		std::cerr << "unknown button" << std::endl;
		break;
	}

	return false;
}

void GetMousePosition(sf::Window& gWindow, int& x, int& y) {
	sf::Vector2i position = sf::Mouse::getPosition(gWindow);

	x = position.x;
	y = position.y;
}
