struct Elem16 {
    int a, b, c, d;
    void FUN_00983480(const Elem16& other);
};
struct Tail {
    Elem16* data;
    unsigned count;
    int unk8;
    void FUN_00924320(int n);
    void FUN_00924FF0(const Tail& other);
};
// Copies the source's 16-byte elements into this buffer after preparing its storage.
// FUNCTION: 0x00924FF0
void Tail::FUN_00924FF0(const Tail& other) {
    FUN_00924320(other.count);
    for (unsigned i = 0; i < count; ++i) {
        data[i].FUN_00983480(other.data[i]);
    }
}
