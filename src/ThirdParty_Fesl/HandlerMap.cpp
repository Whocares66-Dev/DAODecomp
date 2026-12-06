// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/HandlerMap.h"
#include "Fesl/FeslUnknown_00425940.h"
#include "Fesl/AllocatorImpl.h"
#include <EASTL/string.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

template <> eastl::string &eastl::string::append(const char *begin, const char *finish);

// FUNCTION: 0x0042A250 eastl::basic_string<char,eastl::allocator>::assign
template <> eastl::string &eastl::string::assign(const char *begin, const char *finish)
{
    unsigned count = finish - begin;
    if (count <= static_cast<unsigned>(mpEnd - mpBegin))
    {
        memmove(mpBegin, begin, count);
        char *oldEnd = mpEnd;
        char *dest = mpBegin + count;
        if (dest != oldEnd)
        {
            memmove(dest, oldEnd, mpEnd - oldEnd + 1);
            mpEnd += dest - oldEnd;
        }
    }
    else
    {
        memmove(mpBegin, begin, mpEnd - mpBegin);
        append(begin + (mpEnd - mpBegin), finish);
    }
    return *this;
}
