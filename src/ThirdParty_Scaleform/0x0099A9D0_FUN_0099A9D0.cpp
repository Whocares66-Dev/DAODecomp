struct Holder { void FUN_00994170(unsigned, unsigned); };
struct GFxTextEditorKit {
    int pad0[4];
    Holder* unk10;
    int pad14[20];
    union {
        unsigned short unk64;
        struct { unsigned short : 1; unsigned short selection : 1; };
        struct { unsigned int unk64Bit0 : 1; };
    };
    __forceinline bool Flag0() const { return unk64Bit0 ? true : false; }
    __forceinline bool Flag1() const {
        union {
            unsigned int word;
            struct { unsigned int : 1; unsigned int bit1 : 1; };
        } bits;
        bits.word = unk64;
        return bits.bit1 ? true : false;
    }
    __forceinline bool SelectionFlag() const { return selection ? true : false; }
    void FUN_00999880(unsigned, bool);
    void FUN_0099A9D0(unsigned, unsigned);
};
// Conditionally updates the cursor, then forwards the selection range to the contained object.
// FUNCTION: 0x0099A9D0
void GFxTextEditorKit::FUN_0099A9D0(unsigned first, unsigned second) {
    if (!Flag0() || Flag1()) FUN_00999880(second, SelectionFlag());
    unk10->FUN_00994170(first, second);
}
