struct FUN_0094DBF0_owner {
    int pad0[0x7d8 / 4];
    struct { float x, y; } values[4];
    unsigned flags;
    void SetValue(unsigned index, const float* value);
};
// Stores one of four two-float values and marks its index as initialized.
// FUNCTION: 0x0094DBF0
void FUN_0094DBF0_owner::SetValue(unsigned index, const float* value) {
    if (index < 4) {
        flags |= 1 << index;
        values[index].x = value[0];
        values[index].y = value[1];
    }
}
