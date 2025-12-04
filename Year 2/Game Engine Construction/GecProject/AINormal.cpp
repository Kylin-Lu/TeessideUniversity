#include "AINormal.h"


void AINormal::AIMove() {
	if (movingDirection == EDirection::ENone) { // change direction if none direction
		switch (rand() % 4) { // random movement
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
		default:
			movingDirection = EDirection::ENone;
			break;
		}
	}

	Move();
}


void AINormal::ReMove(void) {
	Fire();
	TankEntity::ReMove();
	movingDirection = EDirection::ENone;
}

