#include "AISmart.h"
#include "Player.h"
#include "World.h"


void AISmart::AIMove(void) {
	if (DeltaClock.getElapsedTime().asSeconds() >= 0.5f) { // update every 0.5 seconds
		DeltaClock.restart();

		TrackTarget();
	}
	if (fire)
		Fire();

	Move();
}


void AISmart::ReMove(void) {
	TankEntity::ReMove();

	fire = false;
	movingDirection = backUpDirection;
	facingDirection = backUpDirection;
}


// Track the player by its position
void AISmart::TrackTarget(void) {
	targetPosition = owner->GetPlayer()->GetPosition(); // get player's position as target position

	// Calculate the difference between
	float diffX = position.x - targetPosition.x;
	float diffY = position.y - targetPosition.y;
	
	if (abs(diffX) < abs(diffY)) { // diff on Y > X , move on Y(up/down)
		if (abs(diffX) < size.x / 2) { // already in fire zone
			fire = true;
		} else {
			fire = false;
		}

		if (diffY < 0) { // AI on top of player
			movingDirection = EDirection::EDown;
			facingDirection = EDirection::EDown;
		} else { // AI below player
			movingDirection = EDirection::EUp;
			facingDirection = EDirection::EUp;
		}

		if (diffX < 0) { // AI on the left of player
			backUpDirection = EDirection::ERight;
		} else { // AI on the right of player
			backUpDirection = EDirection::ELeft;
		}
	} else { // diff on X > Y , move on X(left/right)
		if (abs(diffY) < size.y / 2) { // already in fire zone
			fire = true;
		}
		else {
			fire = false;
		}

		if (diffX < 0) { // AI on the left of player
			movingDirection = EDirection::ERight;
			facingDirection = EDirection::ERight;
		}
		else { // AI on the right of player
			movingDirection = EDirection::ELeft;
			facingDirection = EDirection::ELeft;
		}

		if (diffY < 0) { // AI on top of player
			backUpDirection = EDirection::EDown;
		}
		else { // AI below player
			backUpDirection = EDirection::EUp;
		}
	}
}