namespace EC {
namespace Cutscene {
class Actor {
public:
    bool SnapToWalkmesh(float* position);
    bool TraceGroundHeight(float* position, float range);
};
}
}

// FUNCTION: 0x007DA4F0
bool EC::Cutscene::Actor::SnapToWalkmesh(float* position)
{
    if (TraceGroundHeight(position, 2.0f))
        return true;
    return TraceGroundHeight(position, 100000.0f);
}
