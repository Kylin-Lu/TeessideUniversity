#pragma once

#include <iostream>
#include <map>
#include <SFML/Audio.hpp>

#include "Structures.h"


class SFXHandler {
public:
	SFXHandler() { std::cout << "SFXHandler is online .\n"; };
	~SFXHandler() {
		SFXLib.erase(SFXLib.begin(), SFXLib.end());
		SFXLib.clear();

		std::cout << "SFXHandler is down , memory released .\n";
	};

	static void CreateInstance(void);
	static SFXHandler& GetInstance(void) { return *m_instance; }
	static void DeleteInstance(void) { delete m_instance; }

	void Load(const std::string name, const std::string filename);
	void Play(const std::string name);

private:
	static SFXHandler* m_instance;
	sf::Sound SFX;
	std::map<std::string, sf::SoundBuffer> SFXLib;
};

#define SOUND SFXHandler::GetInstance()