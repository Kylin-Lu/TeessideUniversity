#include "Bullet.h"
#include "ExplosionAnimation.h"
#include "TankEntity.h"
#include "World.h"

#include "TSAHandler.h"


// Normal constructor
Bullet::Bullet(Animation* newAnimation, const sf::Vector2f newPosition, EDirection newDirection) {
	position = newPosition;
	animation = newAnimation;
	direction = newDirection;

	owner = nullptr;
	alive = false;
	health = 1;
	damage = 1;
	collisionSize = 1.0f;
	speed = 2.0f;

	TSA.ChangeAnimation(this, "Bulletu");

	InitCollisionBox();
}


// Reload a bullet with new data
void Bullet::Reload(const sf::Vector2f newPosition, EDirection newDirection, TankEntity* newOwner) {
	position = newPosition;
	direction = newDirection;
	owner = newOwner;

	health = 1;
	alive = true;

	switch (direction)
	{
	case EDirection::EUp:
		TSA.ChangeAnimation(this, "Bulletu");
		break;
	case EDirection::EDown:
		TSA.ChangeAnimation(this, "Bulletd");
		break;
	case EDirection::ELeft:
		TSA.ChangeAnimation(this, "Bulletl");
		break;
	case EDirection::ERight:
		TSA.ChangeAnimation(this, "Bulletr");
		break;
	case EDirection::ENone:
	default:
		break;
	}

	animation->sprite.setPosition(position);
	UpdateCollisionBox();
}


// Movement of bullet
void Bullet::Move(void) {
	if (alive) {
		switch (direction) {
		case EDirection::ELeft:
			position.x -= speed;
			break;
		case EDirection::EUp:
			position.y -= speed;
			break;
		case EDirection::ERight:
			position.x += speed;
			break;
		case EDirection::EDown:
			position.y += speed;
			break;
		case EDirection::ENone:
		default:
			break;
		}

		animation->sprite.setPosition(position);
		UpdateCollisionBox();
	}
}


// When Bullet hit a target
void Bullet::Hit() {
	std::vector<ExplosionAnimation*>* pExplosions = owner->GetOwner()->GetExplosions();

	for (ExplosionAnimation* i : *pExplosions) { // assign explosion animation
		if (!(i->IsActive())) {
			i->Reload(position - (size / 2.0f));
			break;
		}
	}

	SOUND.Play("Hit"); // SFX

	// reset variables
	position = sf::Vector2f(-1.0f, -1.0f);
	direction = EDirection::ENone;
	owner = nullptr;
	alive = false;

	animation->sprite.setPosition(position);
	UpdateCollisionBox();
}