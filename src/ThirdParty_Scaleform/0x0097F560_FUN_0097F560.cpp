struct FUN_0097F560Storage { unsigned size; unsigned capacity; };
struct FUN_0097F560Owner {
    FUN_0097F560Storage* storage;
    void FUN_0097F3F0(int value);
    void FUN_0097F560();
};
// Checks whether the buffer should be allocated or resized.
// FUNCTION: 0x0097F560
void FUN_0097F560Owner::FUN_0097F560() {
    FUN_0097F560Storage* p = storage;
    if (p == 0) {
        FUN_0097F3F0(8);
        return;
    }
    if (p[0].size * 5U > p[0].capacity * 4U + 4U) {
        FUN_0097F3F0(((volatile unsigned*)&p[0])[1] * 2 + 2);
    }
}
