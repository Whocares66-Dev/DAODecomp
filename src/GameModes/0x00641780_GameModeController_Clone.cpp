
#include "GameModeController.h"

// FUNCTION: 0x00641780
SmartData::SmartObject* GameModeController::Clone()
{
    return new GameModeController(*this);
}
