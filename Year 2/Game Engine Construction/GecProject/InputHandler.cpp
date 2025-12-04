#include <iostream>

#include "InputHandler.h"


InputHandler* InputHandler::m_instance = nullptr;


// Create instance of self
void InputHandler::CreateInstance(void) {
	if (m_instance == nullptr)
		m_instance = new InputHandler;
}


EButton InputHandler::GetMouseButtonPressed(void) const {
	if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
		return EButton::eLeft;
	if (sf::Mouse::isButtonPressed(sf::Mouse::Right))
		return EButton::eRight;
	if (sf::Mouse::isButtonPressed(sf::Mouse::Middle))
		return EButton::eMiddle;
	return EButton::eNone;
}


bool InputHandler::IsLShiftKeyPressed() const {
	return sf::Keyboard::isKeyPressed(sf::Keyboard::LShift);
}


bool InputHandler::IsSpaceBarPressed() const {
	return sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
}

bool InputHandler::IsKeybordKeyPressed(EKeyboard key) const {
	switch (key)
	{
	case EKeyboard::eLeft:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Left);
	case EKeyboard::eUp:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Up);
	case EKeyboard::eRight:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Right);
	case EKeyboard::eDown:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Down);
	case EKeyboard::eQ:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Q);
	case EKeyboard::eW:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::W);
	case EKeyboard::eE:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::E);
	case EKeyboard::eR:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::R);
	case EKeyboard::eT:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::T);
	case EKeyboard::eY:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Y);
	case EKeyboard::eU:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::U);
	case EKeyboard::eI:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::I);
	case EKeyboard::eO:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::O);
	case EKeyboard::eP:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::P);
	case EKeyboard::eA:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::A);
	case EKeyboard::eS:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::S);
	case EKeyboard::eD:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::D);
	case EKeyboard::eF:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::F);
	case EKeyboard::eG:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::G);
	case EKeyboard::eH:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::H);
	case EKeyboard::eJ:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::J);
	case EKeyboard::eK:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::K);
	case EKeyboard::eL:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::L);
	case EKeyboard::eZ:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Z);
	case EKeyboard::eX:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::X);
	case EKeyboard::eC:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::C);
	case EKeyboard::eV:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::V);
	case EKeyboard::eB:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::B);
	case EKeyboard::eN:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::N);
	case EKeyboard::eM:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::M);
	case EKeyboard::eN0:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Num0);
	case EKeyboard::eN1:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Num1);
	case EKeyboard::eN2:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Num2);
	case EKeyboard::eN3:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Num3);
	case EKeyboard::eN4:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Num4);
	case EKeyboard::eN5:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Num5);
	case EKeyboard::eN6:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Num6);
	case EKeyboard::eN7:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Num7);
	case EKeyboard::eN8:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Num8);
	case EKeyboard::eN9:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Num9);
	case EKeyboard::eNP0:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad0);
	case EKeyboard::eNP1:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad1);
	case EKeyboard::eNP2:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad2);
	case EKeyboard::eNP3:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad3);
	case EKeyboard::eNP4:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad4);
	case EKeyboard::eNP5:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad5);
	case EKeyboard::eNP6:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad6);
	case EKeyboard::eNP7:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad7);
	case EKeyboard::eNP8:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad8);
	case EKeyboard::eNP9:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad9);
	case EKeyboard::eSpace:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
	case EKeyboard::eTab:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Tab);
	case EKeyboard::eLShift:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::LShift);
	case EKeyboard::eLCtrl:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::LControl);
	case EKeyboard::eBack:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::BackSpace);
	case EKeyboard::eEnter:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::Enter);
	case EKeyboard::eRShift:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);
	case EKeyboard::eRCtrl:
		return sf::Keyboard::isKeyPressed(sf::Keyboard::RControl);
	case EKeyboard::eNone:
	default:
		break;
	}
}


void InputHandler::GetMousePosition(sf::Window& gWindow, int& x, int& y) {
	sf::Vector2i position = sf::Mouse::getPosition(gWindow);

	x = position.x;
	y = position.y;
}


EKeyboard InputHandler::GetWASDKeyPressed(void) const {
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
		return EKeyboard::eW;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
		return EKeyboard::eA;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
		return EKeyboard::eS;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
		return EKeyboard::eD;

	return EKeyboard::eNone;
}


EKeyboard InputHandler::GetArrowKeyPressed(void) const {
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		return EKeyboard::eLeft;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		return EKeyboard::eRight;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		return EKeyboard::eUp;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		return EKeyboard::eDown;

	return EKeyboard::eNone;
}


EKeyboard InputHandler::GetLetterKeyPressed(void) const {
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
		return EKeyboard::eW;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
		return EKeyboard::eA;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
		return EKeyboard::eS;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
		return EKeyboard::eD;

	return EKeyboard::eNone;
}


EKeyboard InputHandler::GetNumbKeyPressed(void) const {
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num0))
		return EKeyboard::eN0;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
		return EKeyboard::eN1;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
		return EKeyboard::eN2;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3))
		return EKeyboard::eN3;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num4))
		return EKeyboard::eN4;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num5))
		return EKeyboard::eN5;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num6))
		return EKeyboard::eN6;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num7))
		return EKeyboard::eN7;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num8))
		return EKeyboard::eN8;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num9))
		return EKeyboard::eN9;

	return EKeyboard::eNone;
}


EKeyboard InputHandler::GetNumbPadKeyPressed(void) const {
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad0))
		return EKeyboard::eNP0;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad1))
		return EKeyboard::eNP1;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad2))
		return EKeyboard::eNP2;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad3))
		return EKeyboard::eNP3;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad4))
		return EKeyboard::eNP4;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad5))
		return EKeyboard::eNP5;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad6))
		return EKeyboard::eNP6;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad7))
		return EKeyboard::eNP7;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad8))
		return EKeyboard::eNP8;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad9))
		return EKeyboard::eNP9;

	return EKeyboard::eNone;
}