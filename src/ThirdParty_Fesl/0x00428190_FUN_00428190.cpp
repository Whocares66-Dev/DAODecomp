// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR

class FeslObj_428190 {
public:
    char pad0[0x118];
    int unk118;

    void* FUN_00428190();
};

// Returns a pointer to the subobject/field at +0x118 (vftable 0x00AE3CB0 slot 11).
// FUNCTION: 0x00428190
void* FeslObj_428190::FUN_00428190()
{
    return &unk118;
}
