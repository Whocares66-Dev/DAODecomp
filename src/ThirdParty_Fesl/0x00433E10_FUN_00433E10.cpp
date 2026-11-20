struct Inner {
    void FUN_00433B10(int, int, int, int);
};

struct Wrapper {
    int unk0;
    Inner* inner;
    void FUN_00433E10(int param1, int param2);
};

// Forwards two arguments to the inner Fesl object with two zero flags.
// FUNCTION: 0x00433E10
void Wrapper::FUN_00433E10(int param1, int param2) {
    if (inner)
        inner->FUN_00433B10(0, 0, param1, param2);
}
