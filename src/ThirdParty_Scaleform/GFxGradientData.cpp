// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "../../include/GFxGradientData.h"

// FUNCTION: 0x009CE240
void GFxGradientData::Destroy() {
    *(int*)this = (int)&GFxGradientData::vftable;
    if (data)
        GMemory::Free(data);
    GRefCountBaseImpl::~GRefCountBaseImpl();
}

// Initializes gradient data and its reference-counting mode.
// FUNCTION: 0x009CEFE0
GFxGradientData::GFxGradientData(unsigned char a, unsigned int b, unsigned char c)
    : GRefCountBase<GFxGradientData>()
{
    SetRefCountMode(1);
    field_11 = a;
    field_14 = 0;
    field_12 = 0;
    FUN_009CEC10((unsigned short)b);
    field_18 = 0.0f;
    field_10 = c;
}

