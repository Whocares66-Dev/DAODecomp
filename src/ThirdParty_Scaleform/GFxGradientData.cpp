// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "../../include/GFxGradientData.h"

// FUNCTION: 0x009CE240
GFxGradientData::~GFxGradientData()
{
    if (pRecords)
        GFREE(pRecords);
}

// FUNCTION: 0x009CEFE0
GFxGradientData::GFxGradientData(GFxFillType type, UInt16 recordCount, bool linearRgb)
{
    SetRefCountMode(1);
    Type = (UByte)type;
    pRecords = 0;
    RecordCount = 0;
    SetRecordCount(recordCount);
    FocalRatio = 0.0f;
    LinearRGB = linearRgb;
}
