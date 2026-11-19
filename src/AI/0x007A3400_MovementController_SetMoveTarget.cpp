struct Vector3 {
    float x;
    float y;
    float z;
    __forceinline void Set(float a, float b, float c) { x = a; y = b; z = c; }
};

class MovementController {
public:
    char pad0[0xc0];
    Vector3 moveTargetPoint;
    char pad1[0xd0 - 0xc0 - sizeof(Vector3)];
    int moveTargetId;
    char pad2[0xf7 - 0xd4];
    bool aimAtStrikePoint;
    bool hasMoveTarget;
    void SetMoveTarget(int targetId, bool flag);
};

// FUNCTION: 0x007A3400
void MovementController::SetMoveTarget(int targetId, bool flag)
{
    if (targetId != -1) {
        moveTargetPoint.Set(0.0f, 0.0f, 0.0f);
        moveTargetId = targetId;
        aimAtStrikePoint = flag;
        hasMoveTarget = true;
    }
}
