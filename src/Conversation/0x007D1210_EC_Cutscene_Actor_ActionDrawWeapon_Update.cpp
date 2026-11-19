namespace EC {
namespace Cutscene {
namespace Actor {
class ActionDrawWeapon {
public:
    void AttachSlot(int slot, unsigned int id);
    void Update(float dt, float tLocal);
    char pad0[0x28];
    bool unk28;
    bool unk29;
};
}
}
}

// FUNCTION: 0x007D1210
void EC::Cutscene::Actor::ActionDrawWeapon::Update(float dt, float tLocal)
{
    if (unk28) {
        AttachSlot(3, 0x48859b70);
    } else {
        AttachSlot(3, 0x7083f7d4);
    }
    if (unk29) {
        AttachSlot(4, 0x9cc4a4af);
    } else {
        AttachSlot(4, 0xa4c2c80b);
    }
}
