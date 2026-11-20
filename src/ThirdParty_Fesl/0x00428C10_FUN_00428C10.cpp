namespace Fesl {
class FeslDateTime {
public:
    char pad0[0x18];
    unsigned int unk18;
    char pad1[0x0c];
    unsigned int unk28;
    void Reset();
};
}

// FUNCTION: 0x00428C10
void __stdcall FUN_00428C10(Fesl::FeslDateTime* value)
{
    value->Reset();
    value->unk18 = 0x50494e47;
    value->unk28 = 3;
}

