#pragma once
#include <SFML/Graphics.hpp>

enum class EKeyboard {
	eNone, eLeft, eUp, eRight, eDown,
	eQ,	eW,	eE,	eR,	eT,	eY,	eU,	eI,	eO,	eP,
	eA,	eS,	eD,	eF,	eG,	eH,	eJ,	eK,	eL,
	eZ,	eX,	eC,	eV,	eB,	eN,	eM,
	eN0, eN1, eN2, eN3, eN4, eN5, eN6, eN7, eN8, eN9, 
	eNP0, eNP1,	eNP2, eNP3,	eNP4, eNP5,	eNP6, eNP7,	eNP8, eNP9,
	eSpace, eTab, eLShift, eLCtrl, eBack, eEnter, eRShift, eRCtrl
};

enum class EButton { eNone, eLeft, eRight, eMiddle };

class InputHandler {
public:
	static void CreateInstance(void);
	static InputHandler& GetInstance(void) { return *m_instance; }
	static void DeleteInstance(void) { delete m_instance; }

	bool IsLShiftKeyPressed(void) const;
	bool IsSpaceBarPressed(void) const;
	bool IsKeybordKeyPressed(EKeyboard key) const;

	void GetMousePosition(sf::Window& gWindow, int& x, int& y);

	EKeyboard GetArrowKeyPressed(void) const;
	EButton GetMouseButtonPressed(void) const;
	EKeyboard GetWASDKeyPressed(void) const;
	EKeyboard GetLetterKeyPressed(void) const;
	EKeyboard GetNumbKeyPressed(void) const;
	EKeyboard GetNumbPadKeyPressed(void) const;
	static InputHandler* m_instance;
};


#define INPUT InputHandler::GetInstance()
