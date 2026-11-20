struct Buffer {
    unsigned* data;
    void FUN_00915200(int value);
    void FUN_00915360();
};

// Allocates an initial buffer or grows it when usage is high.
// FUNCTION: 0x00915360
void Buffer::FUN_00915360() {
    unsigned* p = data;
    if (p == 0) {
        FUN_00915200(8);
        return;
    }
    if (p[0] * 5U > p[1] * 4U + 4U) {
        FUN_00915200(((volatile unsigned*)p)[1] * 2 + 2);
    }
}
