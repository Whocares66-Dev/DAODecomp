#include <string.h>

struct FeslBuffer {
    char value;
    void FUN_00437540(const char* source);
};

// FUNCTION: 0x00437540
void FeslBuffer::FUN_00437540(const char* source) {
    if (source == 0) {
        value = 0;
        return;
    }
    strncpy(&value, source, 0x20);
}
