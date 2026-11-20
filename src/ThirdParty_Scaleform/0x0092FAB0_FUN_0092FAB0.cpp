#pragma pack(push, 4)
struct FUN_0092FAB0_Type {
    unsigned char state;
    double value;
    double FUN_00983A20(int* arg);
    void FUN_00983360();
    void FUN_0092FAB0(int* arg, FUN_0092FAB0_Type* other);
};
#pragma pack(pop)

// FUN_0092FAB0 multiplies values from two objects and stores the result.
// FUNCTION: 0x0092FAB0
void FUN_0092FAB0_Type::FUN_0092FAB0(int* arg, FUN_0092FAB0_Type* other) {
    double first = other->FUN_00983A20(arg);
    double result = FUN_00983A20(arg) * first;
    if (state >= 5) {
        FUN_00983360();
    }
    value = result;
    state = 3;
}
