struct Buffer {
    unsigned* data;
    void FUN_00936340(int value);
    void FUN_00936610();
};

// Allocates an initial buffer or adjusts its size based on its header counts.
// FUNCTION: 0x00936610
void Buffer::FUN_00936610() {
    unsigned* p = data;
    if (p == 0) {
        FUN_00936340(8);
        return;
    }
    if (p[0] * 5U > p[1] * 4U + 4U) {
        FUN_00936340(((volatile unsigned*)p)[1] * 2 + 2);
    }
}
