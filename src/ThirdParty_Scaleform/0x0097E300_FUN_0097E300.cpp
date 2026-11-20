struct Buffer {
    unsigned* data;
    void FUN_0097E1A0(int value);
    void FUN_0097E300();
};

// Allocates an initial buffer or shrinks it when usage is low.
// FUNCTION: 0x0097E300
void Buffer::FUN_0097E300() {
    unsigned* p = data;
    if (p == 0) {
        FUN_0097E1A0(8);
        return;
    }
    if (p[0] * 5U > p[1] * 4U + 4U) {
        FUN_0097E1A0(((volatile unsigned*)p)[1] * 2 + 2);
    }
}



