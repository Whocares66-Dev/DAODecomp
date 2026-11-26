// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR

class FeslObj_424040 {
public:
    char pad0[0x44];
    int unk44;

    int FUN_00424040() const;
};

// Returns the 32-bit field at +0x44 (vftable 0x00AE3428 slot 34; COMDAT-folded with several other +0x44 virtual getters).
// FUNCTION: 0x00424040
int FeslObj_424040::FUN_00424040() const
{
    return unk44;
}
