// Candidate for 0x007A3190 CSSubActionHandler::FilterMoveResult.

class CSSubActionHandler {
public:
    int pad0;
    static int __stdcall FilterMoveResult(void *creature, int result);
    static bool __stdcall MoveBlockedByHoldPosition(void *creature);
};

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
