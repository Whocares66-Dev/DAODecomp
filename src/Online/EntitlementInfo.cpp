#include <string>
#include "Online/EntitlementInfo.h"

// From src/Online/0x00474190_Online_EntitlementInfo_EntitlementInfo.cpp
// FUNCTION: 0x00474190
Online::EntitlementInfo::EntitlementInfo()
{
}

// From src/Online/0x004741E0_Online_EntitlementInfo_EntitlementInfo.cpp
// FUNCTION: 0x004741E0
Online::EntitlementInfo::~EntitlementInfo()
{
}

// FUNCTION: 0x00475170
Online::EntitlementInfo::EntitlementInfo(const EntitlementInfo &src)
    : w00(src.w00), unk1c(src.unk1c), unk20(src.unk20), w24(src.w24)
{
}
