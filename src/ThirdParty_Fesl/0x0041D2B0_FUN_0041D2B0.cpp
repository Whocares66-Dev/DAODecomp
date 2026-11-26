// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR

struct FeslD2B0Inner {
    char pad0[0xC];
    int unk0C;
};

class FeslD2B0Owner {
public:
    char pad0[0x48];
    FeslD2B0Inner* unk48;

    int FUN_0041D2B0() const;
};

// Returns the dword at +0xC of the object pointed to at +0x48 (vftable 0x00AE1A28 slot 18).
// FUNCTION: 0x0041D2B0
int FeslD2B0Owner::FUN_0041D2B0() const
{
    return unk48->unk0C;
}
