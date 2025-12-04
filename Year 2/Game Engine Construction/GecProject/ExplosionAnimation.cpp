#include "ExplosionAnimation.h"
#include "TSAHandler.h"


ExplosionAnimation::ExplosionAnimation(Animation* newAnimation, sf::Vector2f newPosition) {
	animation = newAnimation;
	position = newPosition;
	active = false;

	TSA.ChangeAnimation(this, "Explo");
}


// Reload this explosion at the position
void ExplosionAnimation::Reload(sf::Vector2f newPosition) {
	position = newPosition;
	animation->sprite.setPosition(position);
	active = true;
	DeltaColck.restart();
}


// Check active and update the sprite
void ExplosionAnimation::Update() {
	if (DeltaColck.getElapsedTime().asSeconds() >= 1.2f)
		active = false;
	else if (active)
		TSA.UpdateSprite(this);
}