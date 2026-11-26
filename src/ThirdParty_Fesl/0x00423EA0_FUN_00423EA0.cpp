// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR

class FeslObj_423EA0 {
public:
    char pad0[0x1C];
    bool unk1C;

    bool FUN_00423EA0() const;
};

// Returns the boolean flag at +0x1C (vftable 0x00AE3368 slot 24).
// FUNCTION: 0x00423EA0
bool FeslObj_423EA0::FUN_00423EA0() const
{
    return unk1C;
}
