#pragma once

#include <string>
#include <vector>

#include <SFML/Graphics.hpp>
#include "Structures.h"


class BaseEntity {
public:
	BaseEntity() {}
	BaseEntity(const std::string newName, const sf::Vector2f newPosition) {
		name = newName;
		position = newPosition;
	}
	BaseEntity(Animation* newAnimation, const sf::Vector2f newPosition);
	~BaseEntity() {
		if (animation != nullptr) {
			for (AnimationGroup* i : animation->animationGroups) {
				i->subTextures.clear();
				i->subTextures.resize(0);
				delete i;
			}
			animation->animationGroups.clear();
			animation->animationGroups.resize(0);
			delete animation;
		}
	}

	const std::string GetName(void) const { return name; }
	void SetName(const std::string newName) { name = newName; }

	const sf::Vector2f GetPosition(void) const { return position; }
	void SetPosition(const sf::Vector2f newPosition) { position = newPosition; }

	Animation* GetAnimation(void) const { return animation; }
	void SetAnimation(Animation* newAnimation) { animation = newAnimation; }

	sf::Sprite GetSprite(void) const { return animation->sprite; }

protected:
	std::string name = "none";
	sf::Vector2f position = sf::Vector2f(0.0f, 0.0f);
	Animation* animation = nullptr;
};
