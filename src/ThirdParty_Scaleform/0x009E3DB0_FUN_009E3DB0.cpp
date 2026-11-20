class ScaleformBuffer {
public:
    int pad[59];
    int* unkEC;
    unsigned unkF0;
    unsigned unkF4;
    unsigned FUN_009E3DB0();
};
// FUNCTION: 0x009E3DB0
// Scans the pointer-indexed slots backward and returns the first nonzero index.
unsigned ScaleformBuffer::FUN_009E3DB0() {
    unsigned i = unkF4;
    if (i >= unkF0) {
        do {
            if (unkEC[i] != 0)
                return i;
            --i;
        } while (i >= unkF0);
    }
    return 0;
}
