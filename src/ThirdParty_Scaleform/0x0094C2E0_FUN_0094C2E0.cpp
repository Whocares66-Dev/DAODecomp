// Calls FUN_0094C290 with the two fields at +0x0C and +0x10 when the fields at +0x14 / +0x18 differ from them.
class ScaleformObject {
public:
    int pad0[3];
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    void FUN_0094C290(int first, int second);
    void FUN_0094C2E0();
};

// FUNCTION: 0x0094C2E0
void ScaleformObject::FUN_0094C2E0()
{
    if (unk14 != unk0C || unk18 != unk10) {
        FUN_0094C290(unk0C, unk10);
    }
}
