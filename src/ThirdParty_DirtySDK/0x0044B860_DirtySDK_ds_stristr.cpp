#include <ctype.h>
namespace DirtySDK {
// FUNCTION: 0x0044B860
unsigned char* ds_stristr(unsigned char* haystack, unsigned char* needle) {
    if (haystack && *haystack && needle && *needle) {
        int first = tolower(*needle);
        while (*haystack) {
            unsigned char* p = needle;
            if (tolower(*haystack) == first) {
                int offset = haystack - needle;
                for (++p; ; ++p) {
                    if (!*p) return haystack;
                    if (!p[offset]) break;
                if (tolower(p[offset]) != tolower(*p)) break;
                }
            }
            ++haystack;
        }
    }
    return 0;
}
}
