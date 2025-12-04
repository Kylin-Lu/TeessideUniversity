#include "Player.h"
#include "TSAHandler.h"


void Player::MovementInput() {
	engineOverload = INPUT.IsLShiftKeyPressed();

	switch (INPUT.GetWASDKeyPressed()){
	case EKeyboard::eA:
		movingDirection = EDirection::ELeft;
		facingDirection = EDirection::ELeft;
		break;
	case EKeyboard::eW:
		movingDirection = EDirection::EUp;
		facingDirection = EDirection::EUp;
		break;
	case EKeyboard::eD:
		movingDirection = EDirection::ERight;
		facingDirection = EDirection::ERight;
		break;
	case EKeyboard::eS:
		movingDirection = EDirection::EDown;
		facingDirection = EDirection::EDown;
		break;
	case EKeyboard::eNone:
	default:
		movingDirection = EDirection::ENone;
		break;
	}

	if (INPUT.IsKeybordKeyPressed(EKeyboard::eJ))
		Fire();

	Move();
}




