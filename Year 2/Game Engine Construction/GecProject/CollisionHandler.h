#pragma once

#include <iostream>

#include "CollideableEntity.h"


class CollisionHandler {
public:
	bool CheckCollisionBox(CollideableEntity* entity1, CollideableEntity* entity2);
	bool CheckCollisionPixel(CollideableEntity* entity1, CollideableEntity* entity2, sf::RenderWindow* window, bool debugMode) const;
};

