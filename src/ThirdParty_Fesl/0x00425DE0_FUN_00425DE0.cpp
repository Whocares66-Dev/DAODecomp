#include <stdio.h>
struct TagObject { int Find(void* buffer); };
struct FeslThing { int pad0[2]; const char* unk8; int pad0C[7]; const char* unk28; int pad2C[7]; TagObject* unk48; int FUN_00425DE0(const char*, int); };
extern const char DAT_00AE1A84[];
namespace DirtySDK { int __cdecl TagFieldGetNumber(int value, int fallback); }
// FUNCTION: 0x00425DE0
int FeslThing::FUN_00425DE0(const char* field, int fallback)
{
    int buffer[32];
    const char* suffix = unk8;
    const char* prefix = unk28;
    _snprintf((char*)buffer, 0x80, DAT_00AE1A84, &unk28, field, &unk8);
    TagObject* object = unk48;
    int value = object->Find(buffer);
    if (value) return DirtySDK::TagFieldGetNumber(value, fallback);
    return fallback;
}

