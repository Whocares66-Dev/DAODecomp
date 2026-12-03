// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <EASTL/fixed_vector.h>
#include "Fesl/FeslUnknown_0041CE70.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AchievementGroupDefinition.h"
#include "Fesl/NextChunkReader.h"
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

__forceinline Fesl::TagFieldReader::~TagFieldReader()
{
}

// From src/ThirdParty_Fesl/0x00422100_FUN_00422100.cpp
// FUNCTION: 0x00422100
Fesl::AchievementGroupDefinition::AchievementGroupDefinition()
{
    name[0] = 0;
}

static __forceinline bool ReadGroupString(Fesl::TxnPacket *owner, const char *key, char *out)
{
    unsigned char *field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(out), 32, (unsigned char *)"");
        return true;
    }
    out[0] = 0;
    return false;
}

// FUNCTION: 0x004224B0 Fesl::TagFieldReader::`scalar deleting destructor'
