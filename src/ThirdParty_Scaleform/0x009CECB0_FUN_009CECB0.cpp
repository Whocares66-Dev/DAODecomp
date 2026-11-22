#include "GFxGradientData.h"  // verified class header (tools/adopt.py)
#include "GFxGradientImageResourceKey.h"

struct GradientColor {
    unsigned value;
    __forceinline GradientColor(const GradientColor& other) : value(other.value) {}
    __forceinline bool operator!=(GradientColor rhs) const { return value != rhs.value; }
};

struct GradientRecord {
    unsigned char unk0;
    GradientColor unk4;

    __forceinline GradientRecord(const GradientRecord& source)
        : unk0(source.unk0), unk4(source.unk4) {}

    __forceinline bool operator!=(const GradientRecord& rhs) const {
        return unk0 != rhs.unk0 || unk4 != rhs.unk4;
    }
};



// Compares gradient metadata and the position and color of each gradient record.
// FUNCTION: 0x009CECB0
bool GFxGradientImageResourceValue::FUN_009CECB0(int value) {
    const GFxGradientData& gradient = *reinterpret_cast<const GFxGradientData*>(this);
    const GFxGradientData& other = *reinterpret_cast<const GFxGradientData*>(value);
    if (gradient.field_12 != other.field_12 || gradient.field_11 != other.field_11 ||
        gradient.field_18 != other.field_18 || gradient.field_10 != other.field_10)
        return false;

    for (unsigned i = 0; i < gradient.field_12; ++i) {
        if (static_cast<const GradientRecord*>(gradient.data)[i] != static_cast<const GradientRecord*>(other.data)[i])
            return false;
    }
    return true;
}

