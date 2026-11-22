#include "../../include/GFxResourceData/DataInterface.h"

// Storage for concrete resource creators, viewed here through their DataInterface base.
extern unsigned char DAT_00C17D28[];
extern unsigned char DAT_00C3FAF0[];
extern unsigned char DAT_00C1B7AC[];

// From src/ThirdParty_Scaleform/0x00AD9060_FUN_00AD9060.cpp
// FUNCTION: 0x00AD9060
void GFxResourceData::DataInterface::FUN_00AD9060()
{
    reinterpret_cast<GFxResourceData::DataInterface*>(DAT_00C17D28)->GFxResourceData::DataInterface::~DataInterface();
}

// From src/ThirdParty_Scaleform/0x00AD9070_FUN_00AD9070.cpp
// FUNCTION: 0x00AD9070
void GFxResourceData::DataInterface::FUN_00AD9070()
{
    reinterpret_cast<GFxResourceData::DataInterface*>(DAT_00C3FAF0)->GFxResourceData::DataInterface::~DataInterface();
}

// From src/ThirdParty_Scaleform/0x00AD9210_FUN_00AD9210.cpp
// FUNCTION: 0x00AD9210
void GFxResourceData::DataInterface::FUN_00AD9210()
{
    reinterpret_cast<GFxResourceData::DataInterface*>(DAT_00C1B7AC)->GFxResourceData::DataInterface::~DataInterface();
}

// FUNCTION: 0x0091DE70 GFxResourceData::DataInterface::`scalar deleting destructor'
