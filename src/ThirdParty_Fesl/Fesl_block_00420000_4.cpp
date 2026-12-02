// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <stdio.h>
#include <EASTL/fixed_vector.h>
#include "Fesl/FeslUnknown_0041CE70.h"
#include "Fesl/FeslUnknown_0041D1C0.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00422100.h"
#include "Fesl/FeslUnknown_00422230.h"
#include "DirtySDK/TagField.h"

typedef eastl::VectorBase<
    int, eastl::fixed_vector_allocator<sizeof(int), 32, sizeof(int), 0, true, Fesl::FeslUnknown_0041CE70> >
    FeslIntVectorBase;

// From src/ThirdParty_Fesl/0x004215A0_FUN_004215A0.cpp
// FUNCTION: 0x004215A0 eastl::VectorBase<int,eastl::fixed_vector_allocator<4,32,4,0,1,Fesl::FeslUnknown_0041CE70> >::DoFree
template void FeslIntVectorBase::DoFree(int *, FeslIntVectorBase::size_type);

__forceinline Fesl::FeslUnknown_0041D1B0::~FeslUnknown_0041D1B0()
{
}

__forceinline Fesl::FeslUnknown_0041D1C0::~FeslUnknown_0041D1C0()
{
}

// From src/ThirdParty_Fesl/0x00422100_FUN_00422100.cpp
// FUNCTION: 0x00422100
Fesl::FeslUnknown_00422100::FeslUnknown_00422100()
{
    name[0] = 0;
}

static __forceinline bool ReadGroupString(Fesl::FeslUnknown_0041F960 *owner, const char *key, char *out)
{
    unsigned char *field = owner->FUN_0041FC40(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(out), 32, (unsigned char *)"");
        return true;
    }
    out[0] = 0;
    return false;
}

// From src/ThirdParty_Fesl/0x00422120_FUN_00422120.cpp
// Reads the next achievement group name and attributes.
// FUNCTION: 0x00422120
bool Fesl::FeslUnknown_00422230::FUN_00422120(FeslUnknown_00422100 *out)
{
    int storage[16];
    char *key = (char *)storage;
    sprintf(key, "achiGrpDefs.%d.name", index);
    if (!ReadGroupString(owner, key, out->name))
        return false;
    sprintf(key, "achiGrpDefs.%d.attribs.{", index);
    out->fields.FUN_0041D200(owner, key, "}");
    ++index;
    return true;
}

// FUNCTION: 0x004224B0 Fesl::FeslUnknown_0041D1C0::`scalar deleting destructor'
