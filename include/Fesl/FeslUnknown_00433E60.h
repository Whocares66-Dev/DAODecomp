#pragma once

#include "Fesl/FeslAlloc.h"
#include <EASTL/string.h>
#include <EASTL/vector.h>

namespace Fesl
{

// The session's 8-byte string lists at +0x04 and +0x08 (vftable 0x00AE5494, created by 0x00435070). The scalar
// deleting destructor 0x00435150 frees the strings (0x00433890) and restores the interface table 0x00AE4B7C.
class FeslUnknown_00433E60
{
  public:
    typedef eastl::vector<eastl::string *> Strings;

    virtual unsigned GetCount();               // 0x00433E40 (folded with FeslUnknown_00431B50::GetCount)
    virtual const char *GetAt(unsigned index); // 0x00433E60
    virtual ~FeslUnknown_00433E60();           // 0x00435150 (scalar deleting)

    static void operator delete(void *p, unsigned int size)
    {
        FESL::Free(p, size);
    }

    Strings *strings; // +0x04
};

typedef char FeslUnknown_00433E60_size[sizeof(FeslUnknown_00433E60) == 8 ? 1 : -1];

} // namespace Fesl
