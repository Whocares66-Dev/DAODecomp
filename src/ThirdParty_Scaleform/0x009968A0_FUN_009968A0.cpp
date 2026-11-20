class ScaleformObject {
public:
    bool ProcessFlags();
    int FUN_00993520(unsigned int index, float value);
    int FUN_009968A0(unsigned int index, float value);
    char pad0[0x30];
    unsigned int unk30;
};
// FUNCTION: 0x009968A0
int ScaleformObject::FUN_009968A0(unsigned int index, float value) {
    if (index >= unk30)
        return -1;
    ProcessFlags();
    return FUN_00993520(index, value);
}
