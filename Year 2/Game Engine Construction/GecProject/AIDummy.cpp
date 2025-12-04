#include "AIDummy.h"


void AIDummy::AIMove() {
	if (DeltaClock.getElapsedTime().asSeconds() >= 2.0f) { // change direction every 2 seconds
		DeltaClock.restart();

		switch (rand() % 5) { // random movement
		case 0:
			movingDirection = EDirection::ELeft;
			facingDirection = EDirection::ELeft;
			break;
		case 1:
			movingDirection = EDirection::EUp;
			facingDirection = EDirection::EUp;
			break;
		case 2:
			movingDirection = EDirection::ERight;
			facingDirection = EDirection::ERight;
			break;
		case 3:
			movingDirection = EDirection::EDown;
			facingDirection = EDirection::EDown;
			break;
		case 4:
		default:
			movingDirection = EDirection::ENone;
			break;
		}
	}

	if (fireCD.getElapsedTime().asSeconds() >= 5.0f) { // fire every 5 seconds
		Fire();
		fireCD.restart();
	}

	Move();
}