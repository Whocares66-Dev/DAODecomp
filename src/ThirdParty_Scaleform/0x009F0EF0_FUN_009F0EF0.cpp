// Candidate for 0x009F0EF0 FUN_009F0EF0 (Scaleform, unnamed). Four zeroed dwords at +4, +0x18, +0x4c, +0x58.

class GFxUnnamedState {
public:
    char pad0[0x4];
    int unk4;
    char pad1[0x10];
    int unk18;
    char pad2[0x30];
    int unk4C;
    char pad3[0x8];
    int unk58;
    void FUN_009F0EF0();
};

// FUNCTION: 0x009F0EF0
void GFxUnnamedState::FUN_009F0EF0()
{
    unk4 = 0;
    unk18 = 0;
    unk4C = 0;
    unk58 = 0;
}
