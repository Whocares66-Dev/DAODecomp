// Candidate for 0x007D1260 EC::Cutscene::Actor::ActionDrawWeapon::Reset. Check: python tools/daocheck.py <this file>

namespace EC {
namespace Cutscene {
namespace Actor {
class ActionDrawWeapon {
public:
    void AttachSlot(int slot, unsigned int id);
    void Reset();
};
}
}
}

// FUNCTION: 0x007D1260
void EC::Cutscene::Actor::ActionDrawWeapon::Reset()
{
    AttachSlot(3, 0x7083f7d4);
    AttachSlot(4, 0xa4c2c80b);
}
