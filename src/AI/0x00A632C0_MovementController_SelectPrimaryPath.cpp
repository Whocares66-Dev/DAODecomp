class MovementController {
public:
    char pad0[0x10];
    int x;
    int y;
    void SelectPrimaryPath();
};
// FUNCTION: 0x00A632C0
void MovementController::SelectPrimaryPath()
{
    x = y;
}
