class MovementController {
public:
    void SetState(int state);
    void SetMoving(bool moving);
};

// FUNCTION: 0x00A639C0
void MovementController::SetMoving(bool moving)
{
    if (moving)
    {
        SetState(2);
        return;
    }
    SetState(1);
}
