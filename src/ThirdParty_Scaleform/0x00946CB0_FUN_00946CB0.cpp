struct InputRecord { int unk0; unsigned begin; unsigned end; int pad0C[4]; int unk1C; int unk20;
    __forceinline int Get() { if (unk1C) return unk1C; return unk20; }
};
class ScaleformObject {
public:
    int pad0[1]; int current; int pad08[4]; int count;
    void FUN_00945E70();
    void FUN_00946CB0(InputRecord* input);
};
// Advances the current field when the input range is exhausted.
// FUNCTION: 0x00946CB0
void ScaleformObject::FUN_00946CB0(InputRecord* input)
{
    if (input->begin >= input->end) {
        int value = input->Get();
        ++count;
        current = value;
        FUN_00945E70();
    }
}
