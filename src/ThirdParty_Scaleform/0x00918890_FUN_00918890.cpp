#include <windows.h>

typedef struct {
    int unk0;
    LONG unk4;
    LONG unk8;
} RefCounted;

typedef struct {
    int unk0;
    RefCounted* unk4;
    int unk8;
    void* FUN_00918890(const int* other);
} Object;

// Copies three fields and increments the shared object's reference count.
// FUNCTION: 0x00918890
void* Object::FUN_00918890(const int* other)
{
    unk0 = other[0];
    unk4 = (RefCounted*)other[1];
    InterlockedExchangeAdd(&unk4->unk8, 1);
    unk8 = other[2];
    return this;
}
