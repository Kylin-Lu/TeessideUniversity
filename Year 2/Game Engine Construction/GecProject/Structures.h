#pragma once

#include <string>
#include <vector>
#include <SFML/Graphics.hpp>


struct GameMap {						// (12 + n + n)bytes * length
	std::vector<std::string> name;		// n bytes * length
	std::vector<std::string> type;		// n bytes * length
	std::vector<int> hp;				// 4 bytes * length
	std::vector<sf::Vector2f> position; // 8 bytes * length
};


struct SubTexture {   // (16 + n) bytes
	std::string name; // n bytes
	int left;		  // 4 bytes
	int top;		  // 4 bytes
	int width;		  // 4 bytes
	int height;		  // 4 bytes
};


struct TextureAtlas {					  // (16 + n bytes) * length + n + n
	std::string filename;				  // n bytes
	std::string imagePath;				  // n bytes
	std::vector<SubTexture*> subTextures; // (16 + n bytes) * length
};


struct AnimationGroup {					  // (16 + n bytes) * length + n
	std::string name;					  // n bytes
	std::vector<SubTexture*> subTextures; // (16 + n bytes) * length
};


struct Animation {
	sf::Texture texture;
	sf::Image image;
	sf::IntRect rectSource;
	sf::Sprite sprite;

	AnimationGroup* currentAnimation;
	int currentFrame;
	
	std::vector<AnimationGroup*> animationGroups;
};


struct RectInt { // 16 bytes
	int x;		 // 4 bytes
	int y;		 // 4 bytes
	int width;	 // 4 bytes
	int height;	 // 4 bytes
};


struct RectFloat { // 16 bytes
	float x;	   // 4 bytes
	float y;	   // 4 bytes
	float width;   // 4 bytes
	float height;  // 4 bytes
};


enum class ECollisionType {
	EFull, EPixel
};


enum class EDirection {
	ENone, EUp, EDown, ELeft, ERight
};


enum class EDiffuculty {
	EEasy, ENormal, EHard, EHell
};