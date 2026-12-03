#pragma once

#include <stddef.h>
#include <string.h>

namespace Fesl
{

// A 0x4C-byte record: a bounded name, up to four owned strings and a flag.
// 0x00435730 allocates one and copies a caller's record into it; 0x00433760
// copies one at +4 of an event. 0x004337B0 and 0x00433D40 release its strings
// with FUN_00431710(0, 0) before freeing it.
class NameRequest
{
  public:
    __forceinline NameRequest() : strings(0), stringCount(0), flag(0)
    {
        name[0] = 0;
    }

    NameRequest(const char *name, bool flag, const char **strings, int count); // 0x00432360
    // 0x00432360 again: OnlineFeatures::OnPersonaNameSuggested (0x004749F0) calls it with the name only.
    explicit NameRequest(const char *name);
    // The inline copy construction in 0x00433760.
    __forceinline explicit NameRequest(const NameRequest *source) : strings(0), stringCount(0), flag(0)
    {
        CopyFrom(source);
    }
    ~NameRequest(); // 0x004323B0: FUN_00431710(0, 0)

    // Frees the current strings, then copies up to four of the given ones.
    void FUN_00431710(const char **source, int count); // 0x00431710

    // The inlined copy in 0x00435730 and 0x00433760.
    __forceinline void CopyFrom(const NameRequest *source)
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

typedef char NameRequest_off_strings[offsetof(NameRequest, strings) == 0x40 ? 1 : -1];
typedef char NameRequest_size[sizeof(NameRequest) == 0x4C ? 1 : -1];

} // namespace Fesl
