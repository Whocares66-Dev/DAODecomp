struct FUN_00934A90_Target {
    void FUN_00934A90(unsigned value);
};
struct FUN_009539F0_Object {
    int unk0[2];
    FUN_00934A90_Target target;
    void FUN_009539F0(unsigned value);
};
// Forwards to the embedded object at +8, replacing zero with one.
// FUNCTION: 0x009539F0
void FUN_009539F0_Object::FUN_009539F0(unsigned value)
{
    if (value < 1)
        value = 1;
    target.FUN_00934A90(value);
}

