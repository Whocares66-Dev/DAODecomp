// Candidate for 0x006BA810 CCCreature::IsPickable.

class Stub {
public:
    int unk0;
    unsigned char GetByte_0xC();
};

class CCCreature {
public:
    int pad0[0x42C / 4];          // 0x000 - 0x42B
    unsigned char field_0x42C;    // 0x42C
    int pad1[(0x4F8 - 0x430) / 4];// 0x430 - 0x4F7
    Stub isInParty;               // 0x4F8
    int pad2[(0x7F0 - 0x4FC) / 4];// 0x4FC - 0x7EF
    int stealthMode;              // 0x7F0
    int IsPickable();
};

// FUNCTION: 0x006BA810
int CCCreature::IsPickable()
{
    if (field_0x42C == 0 || stealthMode != 0) {
        if (isInParty.GetByte_0xC() == 0)
            return false;
    }
    return true;
}
