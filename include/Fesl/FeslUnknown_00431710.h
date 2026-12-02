#pragma once

#include <stddef.h>
#include <string.h>

namespace Fesl
{

// A 0x4C-byte record: a bounded name, up to four owned strings and a flag.
// 0x00435730 allocates one and copies a caller's record into it; 0x00433760
// copies one at +4 of an event. 0x004337B0 and 0x00433D40 release its strings
// with FUN_00431710(0, 0) before freeing it.
class FeslUnknown_00431710
{
  public:
    __forceinline FeslUnknown_00431710() : strings(0), stringCount(0), flag(0)
    {
        name[0] = 0;
    }

    FeslUnknown_00431710(const char *name, bool flag, const char **strings, int count); // 0x00432360
    // The inline copy construction in 0x00433760.
    __forceinline explicit FeslUnknown_00431710(const FeslUnknown_00431710 *source)
        : strings(0), stringCount(0), flag(0)
    {
        CopyFrom(source);
    }
    ~FeslUnknown_00431710(); // 0x004323B0: FUN_00431710(0, 0)

    // Frees the current strings, then copies up to four of the given ones.
    void FUN_00431710(const char **source, int count); // 0x00431710

    // The inlined copy in 0x00435730 and 0x00433760.
    __forceinline void CopyFrom(const FeslUnknown_00431710 *source)
    {
        if (!source)
            name[0] = 0;
        else
            strncpy(name, source->name, sizeof(name));
        flag = source->flag;
        FUN_00431710(const_cast<const char **>(source->strings), source->stringCount);
    }

    char name[64];
    char **strings;  // +0x40
    int stringCount; // +0x44
    bool flag;       // +0x48
};

typedef char FeslUnknown_00431710_off_strings[offsetof(FeslUnknown_00431710, strings) == 0x40 ? 1 : -1];
typedef char FeslUnknown_00431710_size[sizeof(FeslUnknown_00431710) == 0x4C ? 1 : -1];

} // namespace Fesl
