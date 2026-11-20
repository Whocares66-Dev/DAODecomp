#include <string.h>

struct Buffer {
    char data[0x440];
    char* Copy(const char* source);
};

// Copies the first 0x400 bytes and then the trailing 0x40-byte region.
// FUNCTION: 0x00431300
char* Buffer::Copy(const char* source)
{
    if (source == 0) {
        data[0] = 0;
    } else {
        strncpy(data, source, 0x400);
    }

    const char* tail = (const char*)((unsigned int)source + 0x400);
    char* destination = data + 0x400;
    if (tail == 0) {
        *destination = 0;
        return data;
    }

    strncpy(destination, tail, 0x40);
    return data;
}
