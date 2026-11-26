// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR

class FeslObj_423FD0 {
public:
    char pad0[0x04];
    unsigned int flags;

    unsigned int FUN_00423FD0() const;
};

// Returns bit 0 of the flags word at +0x04 (vftable 0x00AE3428 slot 3).
// FUNCTION: 0x00423FD0
unsigned int FeslObj_423FD0::FUN_00423FD0() const
{
    return flags & 1;
}
