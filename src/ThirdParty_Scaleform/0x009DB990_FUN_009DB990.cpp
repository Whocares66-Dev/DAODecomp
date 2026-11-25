#include "GFxLineStyle.h"  // verified class header (tools/adopt.py)
struct Array {
    GFxLineStyle* data;
    unsigned size;

    void FUN_00947970(unsigned newSize);

    __forceinline void Append(GFxLineStyle* style) {
        unsigned newSize = size + 1;
        FUN_00947970(newSize);
        data[newSize - 1] = *style;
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
    lineStyle.SetWidth((UInt16)width);
    lineStyle.SetColor(GColor(color));
    lineStyle.SetHinting(hinting);
    lineStyle.SetScaling((GFxLineStyle::LineStyle)scaleFlags);
    lineStyle.SetCaps((GFxLineStyle::LineStyle)capFlags);
    lineStyle.SetJoin((GFxLineStyle::LineStyle)joinFlags);
    lineStyle.SetMiterSize(miterLimit);

    GFxShapeWithStyles* shape = this->shape;
    shape->lineStyles.Append(&lineStyle);
    lineStyleIndex = shape->lineStyles.size;
    dirty = 1;
}


