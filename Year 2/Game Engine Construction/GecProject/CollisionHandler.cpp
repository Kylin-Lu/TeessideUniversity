#include "CollisionHandler.h"


// Check the collision between two collideable entites by their collision box
bool CollisionHandler::CheckCollisionBox(CollideableEntity* entity1, CollideableEntity* entity2) {
	// Getting position and size of Entity 1 and 2
	sf::Vector2f pos1 = entity1->GetPosition();
	sf::Vector2f pos2 = entity2->GetPosition();
	sf::Vector2f size1 = entity1->GetSize();
	sf::Vector2f size2 = entity2->GetSize();

	if (pos1.x + size1.x <= pos2.x || // Entity 1 is on the left side of Entity 2
		pos2.x + size2.x <= pos1.x || // Entity 1 is on the right side of Entity 2
		pos1.y + size1.y <= pos2.y || // Entity 1 is on top of Entity 2
		pos2.y + size2.y <= pos1.y)   // Entity 1 is below Entity 2
		return false;

	return true;
}


// Check the collision between two collideable entites by pixel
bool CollisionHandler::CheckCollisionPixel(CollideableEntity* entity1, CollideableEntity* entity2, sf::RenderWindow* window, bool debugMode) const {
	// Getting position and size of Entity 1 and 2
	sf::Vector2f pos1 = entity1->GetCollisionBox()->getPosition();
	sf::Vector2f pos2 = entity2->GetCollisionBox()->getPosition();
	sf::Vector2f size1 = entity1->GetCollisionBox()->getSize();
	sf::Vector2f size2 = entity2->GetCollisionBox()->getSize();

	sf::Vector2f posCollide;
	sf::Vector2f sizeCollide;

	// Getting collision part on window
	if (pos1.x < pos2.x) {                    // Entity 1 is left to Entity 2
		posCollide.x = pos2.x;
		if (pos1.x + size1.x > pos2.x + size2.x)      // Entity 2 is in Entity 1
			sizeCollide.x = size2.x;
		else
			sizeCollide.x = pos1.x + size1.x - pos2.x;
	} else if (pos1.x == pos2.x) {            // Entity 1 and 2 at same x
		posCollide.x = pos1.x;
		if (size1.x == size2.x)               // Entity 1 and 2 have same size
			sizeCollide.x = size1.x;
		else if (size1.x < size2.x)           // Entity 1 width smaller than Entity 2
			sizeCollide.x = size1.x;
		else                                  // Entity 1 width larger than Entity 2
			sizeCollide.x = size2.x;
	} else {                                  // Entity 1 is right to Entity 2
		posCollide.x = pos1.x;
		if (pos1.x + size1.x < pos2.x + size2.x)      // Entity 1 is in Entity 2
			sizeCollide.x = size1.x;
		else
			sizeCollide.x = pos2.x + size2.x - pos1.x;
	}

	if (pos1.y < pos2.y) {                    // Entity 1 is up to Entity 2
		posCollide.y = pos2.y;
		if (pos1.y + size1.y > pos2.y + size2.y)      // Entity 2 is in Entity 1
			sizeCollide.y = size2.y;
		else
			sizeCollide.y = pos1.y + size1.y - pos2.y;
	}
	else if (pos1.y == pos2.y) {            // Entity 1 and 2 at same y
		posCollide.y = pos1.y;
		if (size1.y == size2.y)               // Entity 1 and 2 have same size
			sizeCollide.y = size1.y;
		else if (size1.y < size2.y)           // Entity 1 height smaller than Entity 2
			sizeCollide.y = size1.y;
		else                                  // Entity 1 height larger than Entity 2
			sizeCollide.y = size2.y;
	}
	else {                                  // Entity 1 is below to Entity 2
		posCollide.y = pos1.y;
		if (pos1.y + size1.y < pos2.y + size2.y)      // Entity 1 is in Entity 2
			sizeCollide.y = size1.y;
		else
			sizeCollide.y = pos2.y + size2.y - pos1.y;
	}

	// Collide area box (show as blue)
	sf::RectangleShape box;
	box.setSize(sizeCollide);
	box.setPosition(posCollide);
	box.setFillColor(sf::Color(0, 0, 0, 0));
	box.setOutlineColor(sf::Color(0, 0, 255, 255));
	box.setOutlineThickness(1.0f);

	if (debugMode)
		window->draw(box);

	// Check pixels
	sf::Vector2i start1(int(entity1->animation->currentAnimation->subTextures[entity1->animation->currentFrame]->left + abs(pos1.x - posCollide.x)),
						int(entity1->animation->currentAnimation->subTextures[entity1->animation->currentFrame]->height + abs(pos1.y - posCollide.y)));
	sf::Vector2i start2(int(entity2->animation->currentAnimation->subTextures[entity2->animation->currentFrame]->left + abs(pos2.x - posCollide.x)),
						int(entity2->animation->currentAnimation->subTextures[entity2->animation->currentFrame]->height + abs(pos2.y - posCollide.y)));
	for (int i = 0; i <= sizeCollide.x; i++) {
		for (int j = 0; j <= sizeCollide.y; j++) {
			if (entity1->animation->image.getPixel(start1.x + i, start1.y + j) != sf::Color(0, 0, 0) && entity2->animation->image.getPixel(start2.x + i, start2.y + j) != sf::Color(0, 0,0)) {
				return true;
			}
		}
	}

	return false;
}