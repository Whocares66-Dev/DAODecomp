namespace Clock {
unsigned __int64 Microseconds();
}

namespace EC {
class WorldTimer {
public:
    void SetFrozen(bool value);
    char pad0[0x8];
    unsigned __int64 unk8;
    float unk10;
    char pad1[0x44];
    bool frozen;
};
}

// FUNCTION: 0x00A359E0
void EC::WorldTimer::SetFrozen(bool value)
{
    if (value == true) {
        frozen = true;
        unk10 = 0.0f;
        return;
    }
    if (frozen == true) {
        frozen = false;
        unk8 = Clock::Microseconds();
    }
}
