static struct {
    virtual void vf00();
    virtual void vf04(void*, int, int);
    int pad04[35];
    int unk90[32];
    int unk110;
    // Forwards a range at offset 0x90, using the default length when needed.
    // FUNCTION: 0x00428100
    __declspec(noinline) void FUN_00428100(int a, int b, int length, int d) {
        if (length <= 0)
            length = unk110;
        vf04(unk90, length, d);
    }
} object;

void force_emit() { object.FUN_00428100(0, 0, 0, 0); }

