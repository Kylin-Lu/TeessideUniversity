#include <SFML/Graphics.hpp>
#include "KeyboardInput.h"

EKeyPressed GetArrowKeyPressed(void) {
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		return EKeyPressed::eLeft;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		return EKeyPressed::eRight;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		return EKeyPressed::eUp;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		return EKeyPressed::eDown;
	
	return EKeyPressed::eNone;
}

EKeyPressed GetLetterKeyPressed(void) {
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
		return EKeyPressed::eW;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
		return EKeyPressed::eA;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
		return EKeyPressed::eS;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
		return EKeyPressed::eD;

	return EKeyPressed::eNone;
}

EKeyPressed GetNumbKeyPressed(void) {
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num0))
		return EKeyPressed::eN0;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
		return EKeyPressed::eN1;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
		return EKeyPressed::eN2;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3))
		return EKeyPressed::eN3;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num4))
		return EKeyPressed::eN4;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num5))
		return EKeyPressed::eN5;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num6))
		return EKeyPressed::eN6;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num7))
		return EKeyPressed::eN7;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num8))
		return EKeyPressed::eN8;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num9))
		return EKeyPressed::eN9;

	return EKeyPressed::eNone;
}

EKeyPressed GetNumbPadKeyPressed(void) {
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad0))
		return EKeyPressed::eNP0;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad1))
		return EKeyPressed::eNP1;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad2))
		return EKeyPressed::eNP2;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad3))
		return EKeyPressed::eNP3;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad4))
		return EKeyPressed::eNP4;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad5))
		return EKeyPressed::eNP5;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad6))
		return EKeyPressed::eNP6;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad7))
		return EKeyPressed::eNP7;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad8))
		return EKeyPressed::eNP8;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad9))
		return EKeyPressed::eNP9;

	return EKeyPressed::eNone;
}