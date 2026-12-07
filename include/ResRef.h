#pragma once

#include <string.h>
namespace ECBase { class ECString; }

class ResRef
{
  public:
    ResRef();
    __forceinline ResRef(const char *name, unsigned char length)
    {
        Set(name, length);
    }
    void *Set(const char *name, unsigned char length);
    void ToString(ECBase::ECString *outString);
    char *GetBuffer();
    char *ToCString();
    char pad_0000[0x20]; // +0x0 unproven
    unsigned char unk20; // +0x20
    union {
        char name[32];
        char f[1];
    };
};
