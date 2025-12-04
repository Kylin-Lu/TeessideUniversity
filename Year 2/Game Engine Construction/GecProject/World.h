#pragma once

#include "DocumentHandler.h"
#include "CollisionHandler.h"
#include "SFXHandler.h"

#include <SFML/Graphics.hpp>

class World {
public:
	World();
	World(sf::RenderWindow* newWindow, EDiffuculty newDiffuculty);
	~World();

	void StartWorld(void);
	void UpdateSprite(void);
	void UpdateWorld(void);
	void DrawWorld(void);

	class Player* GetPlayer(void) { return player; };
	std::vector<class Bullet*>* GetBullets(void) { return &bullets; };
	std::vector<class ExplosionAnimation*>* GetExplosions(void) { return &explosions; };

protected:
	std::vector<class Bullet*> bullets;
	std::vector<class ExplosionAnimation*> explosions;

	EDiffuculty diffuculty;

	friend class TankEntity;
	int score = 0;
	bool debugMode = true;

private:
	sf::RenderWindow* window;
	struct TextureAtlas* baseSprite;
	struct GameMap* map;

	DocumentHandler ownDocumentHandler;
	CollisionHandler ownCollisionHandler;
	SFXHandler ownSFXHandler;

	class Player* player;
	std::vector<class TankEntity*> Tanks;
	std::vector<class CollideableEntity*> collideableEntities;
	std::vector<class BaseEntity*> UIs;
	std::vector<class BaseEntity*> lifes;

	int life;
	int blockSize = 64;

	int GameOver(int score);
	void Clear(void);
	void Restart(void);

	sf::Vector2f ToWindowPos(const int x, const int y) const { return sf::Vector2f(x * blockSize, y * blockSize); }
	sf::Vector2f ToWindowPos(const float x, const float y) const { return sf::Vector2f(x * blockSize, y * blockSize); }
	sf::Vector2f ToGamePos(const int x, const int y) const { return sf::Vector2f((x + 0.5f) * blockSize, (y + 0.5f) * blockSize); }
	sf::Vector2f ToGamePos(const float x, const float y) const { return sf::Vector2f((x + 0.5f) * blockSize, (y + 0.5f) * blockSize); }
};