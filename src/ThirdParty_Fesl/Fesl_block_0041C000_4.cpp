// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AllocatorImpl.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/FeslUnknown_00436AA0.h"
#include "ServiceHubImpl.h"
#include <stdio.h>

extern Fesl::AllocatorImpl *DAT_00C1D9E0;

// From src/ThirdParty_Fesl/0x0041CF20_FUN_0041CF20.cpp
// Writes the entry count, then each key and value.
// FUNCTION: 0x0041CF20
int Fesl::TagFieldReader::vf04(void *output)
{
    FeslUnknown_00436AA0 *archive = static_cast<FeslUnknown_00436AA0 *>(output);
    archive->FUN_00436AA0(GetCount());
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    AllocatorImpl *allocator = DAT_00C1D9E0;
    char *key = static_cast<char *>(allocator->vf07_Allocate(FUN_0041D1C0(), 2));
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    allocator = DAT_00C1D9E0;
    char *value = static_cast<char *>(allocator->vf07_Allocate(vf1C(), 2));
    unsigned char *it = reinterpret_cast<unsigned char *>(FUN_0041D2B0());
    while (FUN_0041D2C0(&it, key, FUN_0041D1C0()))
    {
        archive->FUN_00436E40(key);
        FUN_00425DA0(key, reinterpret_cast<unsigned char *>(value), vf1C());
        archive->FUN_00436E40(value);
    }
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(key, 2);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(value, 2);
    return archive->stream->error;
}

// From src/ThirdParty_Fesl/0x0041E300_FUN_0041E300.cpp
// Clears the slot holding listener, if any.
// FUNCTION: 0x0041E300
void ServiceHubImpl::RemoveListener(Fesl::FeslUnknown_0041D440 *listener)
{
    for (int i = 0; i < 16; ++i)
    {
        if (listeners[i] == listener)
        {
            listeners[i] = 0;
            return;
        }
    }
}
