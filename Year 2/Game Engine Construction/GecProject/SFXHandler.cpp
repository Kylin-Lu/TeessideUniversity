#include "SFXHandler.h"


SFXHandler* SFXHandler::m_instance = nullptr;


// Create instance of self
void SFXHandler::CreateInstance(void) {
	if (m_instance == nullptr)
		m_instance = new SFXHandler();
}


// Load SFX from file to vector
void SFXHandler::Load(const std::string name, const std::string filename) {
	sf::SoundBuffer tempSFX;
	if (!tempSFX.loadFromFile(filename))
		std::cout << "Error : file '" << filename << "' not found while loading SFX .\n";
	SFXLib[name] = tempSFX;
}


void SFXHandler::Play(const std::string name) {
	SFX.setBuffer(SFXLib[name]);
	SFX.play();
}