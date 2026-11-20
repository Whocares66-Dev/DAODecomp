struct ScaleValue {
    unsigned char type;
    double FUN_00983A20(int x);
    void FUN_00983360();
    void FUN_0092FB00(int x, ScaleValue* other);
};

// Forwards a value operation to another Scaleform object and caches the ratio.
// FUNCTION: 0x0092FB00
void ScaleValue::FUN_0092FB00(int x, ScaleValue* other) {
    double ratio = FUN_00983A20(x) / other->FUN_00983A20(x);
    if (type >= 5) {
        FUN_00983360();
    }
    *(double*)((char*)this + 4) = ratio;
    type = 3;
}
