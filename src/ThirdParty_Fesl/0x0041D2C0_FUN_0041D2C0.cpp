#include <string.h>
namespace DirtySDK { char* TagFieldSplit(char*, char*, int); }
struct FeslFilter {
    char pad[8];
    char unk8[32];
    char unk28[1];
    bool FUN_0041D2C0(char** input, char* output, unsigned size);
};
// Finds a matching field and copies its value into the output buffer.
// FUNCTION: 0x0041D2C0
bool FeslFilter::FUN_0041D2C0(char** input, char* output, unsigned size) {
    int storage[64];
    char* buffer = (char*)storage;
    bool result = false;
    unsigned len = strlen(unk28);
    *input = DirtySDK::TagFieldSplit(*input, buffer, 256);

    while (*input) {
        char* end = 0;
        if (!len || strstr(buffer, unk28) == buffer) {
            if (*unk8) {
                end = strstr(buffer + strlen(unk28), unk8);
                if (!end) goto next;
            }
            char* start = buffer + len;
            unsigned count; if (!*unk8) count = strlen(start); else count = end - start;
            if (count > 0) {
                result = true;
                memset((char* volatile&)output, 0, size);
                if (!start) *((char* volatile&)output) = 0;
                else {
                    if (size < count) count = size;
                    strncpy((char* volatile&)output, start, count);
                }
                break;
            }
        }
    next:
        *input = DirtySDK::TagFieldSplit(*input, buffer, 256);
    }
    return result;
}






