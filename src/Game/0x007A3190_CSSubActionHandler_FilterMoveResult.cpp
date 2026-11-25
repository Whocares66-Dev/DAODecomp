// Candidate for 0x007A3190 CSSubActionHandler::FilterMoveResult.

#include "CSSubActionHandler.h"


// FUNCTION: 0x007A3190
int __stdcall CSSubActionHandler::FilterMoveResult(void *creature, int result)
{
    if (result == 0 || result == 2) {
        if (MoveBlockedByHoldPosition(creature)) {
            return -8;
        }
    }
    return result;
}
