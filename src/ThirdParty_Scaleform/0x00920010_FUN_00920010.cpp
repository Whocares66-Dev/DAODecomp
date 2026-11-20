class Holder {
public:
    void Reset();
    void FUN_0091FFD0(void* first, unsigned second);
    void FUN_00920010(void* first, unsigned second);
};

// Forwards two arguments to the wrapped holder operation after resetting it.
// FUNCTION: 0x00920010
void Holder::FUN_00920010(void* first, unsigned second) {
    Reset();
    FUN_0091FFD0(first, second);
}