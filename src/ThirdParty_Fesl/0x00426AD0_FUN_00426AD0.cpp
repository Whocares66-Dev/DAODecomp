// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR

class FeslObj_426AD0 {
public:
    char pad0[0x1A];
    bool unk1A;

    void FUN_00426AD0();
};

// Sets the boolean flag at +0x1A to true (vftable 0x00AE3970 slot 8).
// FUNCTION: 0x00426AD0
void FeslObj_426AD0::FUN_00426AD0()
{
    unk1A = true;
}
