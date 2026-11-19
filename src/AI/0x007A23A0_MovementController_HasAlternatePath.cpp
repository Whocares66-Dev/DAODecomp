class MovementPath;

class MovementController {
public:
    char pad0[0x18];
    MovementPath* alternatePath;
    bool alternateInUse;
    int HasAlternatePath();
};

// FUNCTION: 0x007A23A0
int MovementController::HasAlternatePath()
{
    if (alternateInUse && alternatePath != 0) {
        return 1;
    }
    return 0;
}
