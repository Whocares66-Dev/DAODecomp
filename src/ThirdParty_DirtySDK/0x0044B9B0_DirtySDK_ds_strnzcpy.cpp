#include <string.h>

namespace DirtySDK {

// FUNCTION: 0x0044B9B0
char* ds_strnzcpy(char* dst, const char* src, size_t count) {
    strncpy(dst, src, count);
    dst[count - 1] = '\0';
    return dst;
}

}
