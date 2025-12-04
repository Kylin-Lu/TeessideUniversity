#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>

#include "Structures.h"
#include "BaseEntity.h"


class TSAHandler {
public:
	TSAHandler() {
		std::cout << "TSAHandler is online .\n";
		std::cout << "Scale default set to 1 , if you want to enlarge or reduce , please call the one with scale input .\n";

		scale = 1;
	};
	TSAHandler(const int newScale) {
		std::cout << "TSAHandler is online .\n";
		std::cout << "Scale default set to " << newScale << " .\n";

		scale = newScale;
	};
	~TSAHandler() {
		std::cout << "TSAHandler is down , memory released .\n";
	};

	static void CreateInstance(void);
	static void CreateInstance(const int newScale);
	static TSAHandler& GetInstance(void) { return *m_instance; }
	static void DeleteInstance(void) { delete m_instance; }

	Animation* NewAnimation(TextureAtlas* pTextureAtlas);
	Animation* NewAnimation(TextureAtlas* pTextureAtlas, std::string specificAnimationGroup);

	void ChangeAnimation(Animation* pAnimation);
	void ChangeAnimation(BaseEntity* entity);
	void ChangeAnimation(Animation* pAnimation, std::string animationGroupName);
	void ChangeAnimation(BaseEntity* entity, std::string animationGroupName);

	void UpdateSprite(BaseEntity* entity);

	void Draw(sf::Shape* shape, sf::RenderWindow* window) { window->draw(*shape); }
	void Draw(BaseEntity* entity, sf::RenderWindow* window) { window->draw(entity->GetSprite()); }

private:
	int scale;
	static TSAHandler* m_instance;
};

#define TSA TSAHandler::GetInstance()