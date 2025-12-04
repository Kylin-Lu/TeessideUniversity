#include "TankEntity.h"
#include "World.h"
#include "Bullet.h"
#include "ExplosionAnimation.h"


// Normal movement
void TankEntity::Move(void) {
	// State check first
	CheckFreeze();
	CheckOverload();

	float movementSpeed = speed;
	if (freezed) // set speed to 0 if freezed to prevent movement
		movementSpeed = 0;
	if (engineOverload) // double speed if engine overload
		movementSpeed *= 2;

	switch (movingDirection) {
	case EDirection::ELeft:
		position.x -= movementSpeed;
		if (animation->currentAnimation->name != tankType + "l")
			TSA.ChangeAnimation(this, tankType + "l");
		break;
	case EDirection::EUp:
		position.y -= movementSpeed;
		if (animation->currentAnimation->name != tankType + "u")
			TSA.ChangeAnimation(this, tankType + "u");
		break;
	case EDirection::ERight:
		position.x += movementSpeed;
		if (animation->currentAnimation->name != tankType + "r")
			TSA.ChangeAnimation(this, tankType + "r");
		break;
	case EDirection::EDown:
		position.y += movementSpeed;
		if (animation->currentAnimation->name != tankType + "d")
			TSA.ChangeAnimation(this, tankType + "d");
		break;
	case EDirection::ENone:
	default:
		break;
	}

	animation->sprite.setPosition(position);
	UpdateCollisionBox();
}


// Move backward for collide with walls
void TankEntity::ReMove(void) {
	float movementSpeed = speed;

	// no need for freezed because that won't move
	if (engineOverload) // double move back if engine overload
		movementSpeed *= 2;

	switch (movingDirection) {
	case EDirection::ELeft:
		position.x += movementSpeed;
		break;
	case EDirection::EUp:
		position.y += movementSpeed;
		break;
	case EDirection::ERight:
		position.x -= movementSpeed;
		break;
	case EDirection::EDown:
		position.y -= movementSpeed;
		break;
	case EDirection::ENone:
	default:
		break;
	}

	animation->sprite.setPosition(position);
	UpdateCollisionBox();
}


// Fire bullets
void TankEntity::Fire(void) {
	if (fireCD.getElapsedTime().asSeconds() >= 4.0f) { // fire cd is 4 seconds
		float tempX = -1.0f;
		float tempY = -1.0f;

		switch (facingDirection) { // calculation for centralize the bullet
		case EDirection::EUp:
			tempX = position.x + size.x / 4;
			tempY = position.y;
			break;
		case EDirection::EDown:
			tempX = position.x + size.x / 4;
			tempY = position.y + size.y;
			break;
		case EDirection::ELeft:
			tempX = position.x;
			tempY = position.y + size.y / 4;
			break;
		case EDirection::ERight:
			tempX = position.x + size.x;
			tempY = position.y + size.y / 4;
			break;
		case EDirection::ENone:
		default:
			exit(-2);
			break;
		}

		for (Bullet* i : owner->bullets) { // loop through bullets
			if (!(i->GetAlive())) { // if bullet is not using , reload the bullet
				i->Reload(sf::Vector2f(tempX, tempY), facingDirection, this);
				fireCD.restart(); // restart the count down
				SOUND.Play("Fire");
				return;
			}
		}

		std::cout << "All bullets have been loaded , please generate more ." << std::endl; // no empty bullet message
		return;
	}
}


// When Tank entity get hit by other
void TankEntity::Hit(int tempDamage) {
	health -= tempDamage;
	CheckAlive();

	if (!alive) { // if dead
		std::vector<ExplosionAnimation*>* pExplosions = owner->GetExplosions();
		owner->score += worthScore;

		for (ExplosionAnimation* i : *pExplosions) { // assign explosion animation
			if (!(i->IsActive())) {
				i->Reload(position - (size / 2.0f));
				break;
			}
		}

		SOUND.Play("Explo"); // SFX
	}
}


// Respawn the tank at position
void TankEntity::Respawn(sf::Vector2f newPosition) {
	position = newPosition;
	animation->sprite.setPosition(position);

	health = 1;
	alive = true;

	// random change a tank type
	tankType = tankType.substr(0, 1);
	tankType += char(65 + rand() % 8);

	switch (movingDirection) {
	case EDirection::ELeft:
		TSA.ChangeAnimation(this, tankType + "l");
		break;
	case EDirection::EUp:
		TSA.ChangeAnimation(this, tankType + "u");
		break;
	case EDirection::ERight:
		TSA.ChangeAnimation(this, tankType + "r");
		break;
	case EDirection::EDown:
		TSA.ChangeAnimation(this, tankType + "d");
		break;
	case EDirection::ENone:
	default:
		break;
	}
}


// Engine Overload (move with double speed)
void TankEntity::EngineOverload(void) {
	engineOverloadTimer.restart();
	engineOverload = true;
}


// Check the engine is overloaded and its end
void TankEntity::CheckOverload(void) {
	if (engineOverload) {
		if (engineOverloadTimer.getElapsedTime().asSeconds() >= 10.0f)
			engineOverload = false;
	}
}


// Freeze (no any movement input allowed)
void TankEntity::Freeze(void) {
	freezeTimer.restart();
	freezed = true;
}


// Check freezing and its end
void TankEntity::CheckFreeze(void) {
	if (freezed) {
		if (freezeTimer.getElapsedTime().asSeconds() >= 4.0f)
			freezed = false;
	}
}