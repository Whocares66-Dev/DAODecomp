struct ScaleformUnknown {
    int FUN_009884B0();
};

struct GFxTextEditorKit {
    int pad0[4];
    struct {
        int pad0[4];
        ScaleformUnknown* unk10;
    }* unk10;
    int pad14[3];
    unsigned int unk20;
    int pad24[16];
    union {
        unsigned short unk64;
        struct {
            unsigned short : 1;
            unsigned short selection : 1;
        };
        struct {
            unsigned int unk64Bit0 : 1;
        };
    };

    __forceinline bool Flag0() const { return unk64Bit0 ? true : false; }
    __forceinline bool Flag1() const {
        union {
            unsigned int word;
            struct {
                unsigned int : 1;
                unsigned int bit1 : 1;
            };
        } bits;
        bits.word = unk64;
        return bits.bit1 ? true : false;
    }

    __forceinline bool SelectionFlag() const {
        return selection ? true : false;
    }

    void FUN_00999880(unsigned int position, bool flag);
    void FUN_0099A960(unsigned int mask);
};

// Resets or clamps the cursor position when the text changes.
// FUNCTION: 0x0099A960
void GFxTextEditorKit::FUN_0099A960(unsigned int mask)
{
    if ((mask & 0x102) != 0) {
        if (Flag0() && !Flag1())
            return;
        FUN_00999880(0, SelectionFlag());
    } else {
        unsigned int length = unk10->unk10->FUN_009884B0();
        if (unk20 > length) {
            length = unk10->unk10->FUN_009884B0();
            FUN_00999880(length, SelectionFlag());
        }
    }
}
