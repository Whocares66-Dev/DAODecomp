class MovementController {
public:
    char pad0[0xf0];
    int state;
    void SetState(int state);
    void RequestStop();
};

// FUNCTION: 0x00A63AC0
void MovementController::RequestStop()
{
    int s = state;
    if (s == 1 || s == 2) {
        SetState(3);
    }
    else if (s == 4) {
        SetState(0);
    }
}
