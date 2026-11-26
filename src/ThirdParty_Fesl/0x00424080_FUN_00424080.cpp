// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR

class FeslObj_424080 {
public:
    char pad0[0x50];
    float unk50;

    float FUN_00424080() const;
};

// Returns the float field at +0x50 (vftable 0x00AE3428 slot 29).
// FUNCTION: 0x00424080
float FeslObj_424080::FUN_00424080() const
{
    return unk50;
}
