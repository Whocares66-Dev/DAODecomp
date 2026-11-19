namespace Pathfinding {
class PathFollower {
public:
    void Reset();
    int unk0;
    int unk4;
    float moverRadius;
};
}

// FUNCTION: 0x00A474A0
void Pathfinding::PathFollower::Reset()
{
    unk0 = -1;
    moverRadius = 0.0f;
    unk4 = -1;
}
