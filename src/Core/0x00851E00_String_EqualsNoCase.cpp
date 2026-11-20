#include <string>
#include <ctype.h>

// FUNCTION: 0x00851E00
int EqualsNoCase(const std::wstring* a, const std::wstring* b)
{
    if (a->size() != b->size())
        return -1;
    std::wstring::const_iterator i = a->begin();
    std::wstring::const_iterator j = b->begin();
    if (a->size() != b->size())
        return -1;
    while (i != a->end()) {
        if (j == b->end())
            return 0;
        if (toupper(*i) != toupper(*j))
            return -1;
        ++i;
        ++j;
    }
    return 0;
}
