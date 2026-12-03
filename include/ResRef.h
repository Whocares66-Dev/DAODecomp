#pragma once

#include <string.h>

class ResRef
{
  public:
    ResRef();
    __forceinline ResRef(const char *name, unsigned char length)
    {
        Set(name, length);
    }
    void *Set(const char *name, unsigned char length);
    void ToString(void *outString);
    char *GetBuffer();
    char *ToCString();
    char pad_0000[0x20]; // +0x0 unproven
    unsigned char unk20; // +0x20 own, 2 files; also: char[32] name (own, 1
                         // files); overlapped by weaker: char[68] name +0x0
    union {
        char name[32];
        char f[1];
    };
};
