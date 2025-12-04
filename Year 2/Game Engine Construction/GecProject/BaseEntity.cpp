#include "BaseEntity.h"
#include "TSAHandler.h"


// Normal constructor
BaseEntity::BaseEntity(Animation* newAnimation, const sf::Vector2f newPosition) {
	position = newPosition;
	animation = newAnimation;
	animation->sprite.setPosition(position);
}