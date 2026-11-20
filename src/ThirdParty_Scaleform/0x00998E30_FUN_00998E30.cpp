void FUN_00998DA0();

class FUN_00998E30 {
public:
    int pad0[14];
    int unk38;
    void Set(int value);
};

// Forwards a value into the field at +0x38, then refreshes through FUN_00998DA0.
// FUNCTION: 0x00998E30
void FUN_00998E30::Set(int value)
{
    unk38 = value;
    ::FUN_00998DA0();
}
