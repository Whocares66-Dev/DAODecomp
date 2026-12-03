#include "GFxResourceData/DataInterface.h"

// Storage for concrete resource creators, viewed here through their
// DataInterface base.
class GFxFontResourceCreator;
class GFxGradientImageResourceCreator;
extern GFxFontResourceCreator g_gfxFontResourceCreator;
extern unsigned char DAT_00C3FAF0[];
extern GFxGradientImageResourceCreator g_gfxGradientImageResourceCreator;

// From src/ThirdParty_Scaleform/0x00AD9060_FUN_00AD9060.cpp
// FUNCTION: 0x00AD9060
void FUN_00AD9060()
{
    reinterpret_cast<GFxResourceData::DataInterface *>(&g_gfxFontResourceCreator)
        ->GFxResourceData::DataInterface::~DataInterface();
}

// From src/ThirdParty_Scaleform/0x00AD9070_FUN_00AD9070.cpp
// FUNCTION: 0x00AD9070
void FUN_00AD9070()
{
    reinterpret_cast<GFxResourceData::DataInterface *>(DAT_00C3FAF0)->GFxResourceData::DataInterface::~DataInterface();
}

// From src/ThirdParty_Scaleform/0x00AD9210_FUN_00AD9210.cpp
// FUNCTION: 0x00AD9210
void FUN_00AD9210()
{
    reinterpret_cast<GFxResourceData::DataInterface *>(&g_gfxGradientImageResourceCreator)
        ->GFxResourceData::DataInterface::~DataInterface();
}

// FUNCTION: 0x0091DE70 GFxResourceData::DataInterface::`scalar deleting destructor'
