namespace EC {
namespace Cutscene {
namespace Actor {
class ActionHeadtracking {
public:
    char pad0[0x34];
    float unk34;
    void Reset();
};
}
}
}
// FUNCTION: 0x007CD340
void EC::Cutscene::Actor::ActionHeadtracking::Reset()
{
    unk34 = 0.0f;
}
