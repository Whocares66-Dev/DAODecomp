#include <string.h>

class ResRef {
public:
    char pad0[0x21];     // +0x00..+0x20
    char name[0x20];      // +0x21
    void* Set(const char* name, unsigned char length);
};

// FUNCTION: 0x00A29E70
void* ResRef::Set(const char* name, unsigned char length)
{
    if (name != 0) {
        if (length >= 0x20) {
            length = 0x20;
        }
        unsigned char count = (unsigned char)(0x20 - length);
        memset((char*)this + (0x41 - count), 0, count);
        memcpy(this->name, name, 0x20 - count);
        return this;
    }
    for (int i = 0; i < 0x20; i++) {
        this->name[i] = 0;
    }
    return this;
}
