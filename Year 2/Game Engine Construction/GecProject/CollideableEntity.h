#pragma once

#include "BaseEntity.h"
#include "TSAHandler.h"


class CollideableEntity : public BaseEntity {
public:
	CollideableEntity() {}
	CollideableEntity(const std::string newName, const int newHealth = 0, const sf::Vector2f newPosition = sf::Vector2f(0.0f, 0.0f), const float newSpeed = 0.0f,
		const int newDamage = 0, const float newCollisionSize = 1.0f) {
		name = newName;
		health = newHealth;
		damage = newDamage;
		collisionSize = newCollisionSize;
		position = newPosition;
		speed = newSpeed;

		InitCollisionBox();
	}
	~CollideableEntity() {}

	const int GetHealth(void) const { return health; }
	void SetHealth(const int newHealth);

	const int GetDamage(void) const { return damage; }
	void SetDamage(const int newDamage) { damage = newDamage; }

	const float GetCollisionSize(void) const { return collisionSize; }
	void SetCollisionSize(const float newCollisionSize);

	const sf::Vector2f GetSize(void) const { return size; }
	void CheckSize(void) { 
		size = sf::Vector2f(animation->rectSource.getSize().x * animation->sprite.getScale().x, 
							animation->rectSource.getSize().y * animation->sprite.getScale().y); 
	}

	const float GetSpeed(void) const { return speed; }
	void SetSpeed(const float newSpeed);

	const bool GetAlive(void) const { return alive; }
	void CheckAlive(void) { if (health <= 0) alive = false; }

	virtual void Hit(const int damage) {};

	// Other functions
	void UpdateCollisionBox(void);
	void InitCollisionBox(void);
	sf::RectangleShape* GetCollisionBox(void) { return &collisionBox; }

protected:
	int health = 0;
	int damage = 0;
	float collisionSize = 1.0f;
	sf::Vector2f size = sf::Vector2f(0.0f, 0.0f);
	float speed = 0;
	sf::RectangleShape collisionBox = sf::RectangleShape(size);
	ECollisionType collisionType = ECollisionType::EFull;
	bool alive = true;

	friend class CollisionHandler;
};