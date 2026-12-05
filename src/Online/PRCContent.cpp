// The original translation unit of the object 0x004A98E0..0x004A9DE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/OnlinePCH.h"
#include <limits>
#include "PRCContent.h"
#include "PRCInstalledContent.h"
#include "AddInRecord.h"

// Next unique content identifier (PRCContent::s_nextId in the executable).
int PRCContent::s_nextId;

#include "SmartData/SmartObject.h"
#include "SmartData/TokenManager.h"

// FUNCTION: 0x004A98E0
PRCContent::PRCContent() : a58(0), a68(0), a78(false), a88(false), a98(false), aA8(ECBase::ECString())
{
    AddNamedMember(L"UniqueId", &a58);
    AddNamedMember(L"DirtyFlags", &a68);
    AddNamedMember(L"DetailsViewed", &a78);
    AddNamedMember(L"BioWareContent", &a88);
    AddNamedMember(L"MeetsRequirements", &a98);
    AddNamedMember(L"GameVersion", &aA8);
    a58.Set(s_nextId++);
    a68.Set(3);
    a78.Set(false);
}

// From src/Data/0x004A9C40_SmartData_SmartObject_GetClassInfo.cpp
// FUNCTION: 0x004A9C40
Messages::ClassInfo *SmartData::SmartObject::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/Data/0x004A9C80_SmartData_SmartObject_Clone.cpp
// FUNCTION: 0x004A9C80
SmartData::SmartObject *SmartData::SmartObject::Clone()
{
    return new SmartObject(*this);
}

// FUNCTION: 0x004A9D20
PRCContent::~PRCContent()
{
}

#pragma bss_seg(push, ".bss$inf1")
static float DAT_00c2b2ec = std::numeric_limits<float>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$inf2")
static double DAT_00c2b2f0 = std::numeric_limits<double>::infinity();
#pragma bss_seg(pop)

// FUNCTION: 0x00ACEB10 `dynamic initializer for 'DAT_00c2b2ec''
// FUNCTION: 0x00ACEB20 `dynamic initializer for 'DAT_00c2b2f0''
