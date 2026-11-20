#pragma pack(push, 4)
struct Thing {
    unsigned char state;
    double value;
    double FUN_00983A20(void* p);
    void FUN_00983360();
    void FUN_0092FA60(void* a, Thing* b);
};
#pragma pack(pop)
// Subtracts the converted value of the second operand from this value.
// FUNCTION: 0x0092FA60
void Thing::FUN_0092FA60(void* a, Thing* b) {
    double result = FUN_00983A20(a) - b->FUN_00983A20(a);
    if (state >= 5) FUN_00983360();
    value = result;
    state = 3;
}
