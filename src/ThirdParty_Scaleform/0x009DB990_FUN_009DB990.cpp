struct FUN_009CF450;

struct GFxLineStyle {
    virtual ~GFxLineStyle();
    unsigned short unk4, pad6;
    volatile int unk8;
    FUN_009CF450* unkC;
    unsigned short unk10, pad12;
    float unk14;

    __forceinline void ToggleFlags(unsigned short bits) {
        unk10 ^= bits;
    }

    GFxLineStyle* Assign(GFxLineStyle*);
};

struct Array {
    GFxLineStyle* data;
    unsigned size;

    void FUN_00947970(unsigned newSize);

    __forceinline void Append(GFxLineStyle* style) {
        unsigned newSize = size + 1;
        FUN_00947970(newSize);
        data[newSize - 1].Assign(style);
    }
};

struct GFxShapeWithStyles {
    char pad0[0x68];
    Array lineStyles;
};

struct GFxDrawingContext {
    char pad0[0x10];
    GFxShapeWithStyles* shape;
    char pad14[8];
    unsigned lineStyleIndex;
    char pad20[0x54];
    GFxLineStyle lineStyle;
    char pad8c;
    char dirty;

    void FUN_009DB990(float width, int color, bool hinting, unsigned scaleFlags,
                      unsigned capFlags, unsigned joinFlags, float miterLimit);
};

// Sets the current line style, appends it to the shape, and records its one-based index.
// FUNCTION: 0x009DB990
void GFxDrawingContext::FUN_009DB990(float width, int color, bool hinting, unsigned scaleFlags,
                                     unsigned capFlags, unsigned joinFlags, float miterLimit) {
    GFxDrawingContext* self = this;
    GFxLineStyle* style = &self->lineStyle;

    self->lineStyle.unk4 = (unsigned short)width;
    self->lineStyle.unk8 = color;

    unsigned short* flags = &style->unk10;
    *flags &= ~1;
    if (hinting) {
        *flags |= 1;
    }
    *flags = (*flags & ~6) | (scaleFlags & 6);
    *flags = (*(volatile unsigned short*)flags & 0xff3f) | (capFlags & 0xc0);
    *flags = (*flags & 0xfcff) | ((capFlags & 0xc0) << 2);
    self->lineStyle.ToggleFlags((*(unsigned char*)flags ^ joinFlags) & 0x30);
    self->lineStyle.unk14 = miterLimit;

    GFxShapeWithStyles* shape = self->shape;
    shape->lineStyles.Append(style);
    self->lineStyleIndex = shape->lineStyles.size;
    self->dirty = 1;
}
