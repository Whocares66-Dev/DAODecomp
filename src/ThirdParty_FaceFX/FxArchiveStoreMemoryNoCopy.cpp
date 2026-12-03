#include "OC3Ent/Face/FxArchiveStoreMemoryNoCopy.h"

namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned int);
}
} // namespace OC3Ent

// From src/ThirdParty_FaceFX/0x00A1C3F0_FUN_00A1C3F0.cpp
// FUNCTION: 0x00A1C3F0
bool OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vfunction1()
{
    if (unkC != 0 && unk4 > 0)
        return true;
    return false;
}

// From src/ThirdParty_FaceFX/0x00A1C410_FUN_00A1C410.cpp
// FUNCTION: 0x00A1C410
unsigned char OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vfunction2()
{
    return unk0C != 0 && unk04 != 0;
}

// From src/ThirdParty_FaceFX/0x00A1C430_FUN_00A1C430.cpp
// FUNCTION: 0x00A1C430
bool OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vfunction5(void *dest, unsigned int count)
{
    if (buffer != 0 && count <= end - cursor)
    {
        memcpy(dest, static_cast<char *>(buffer) + cursor, count);
        cursor += count;
        return true;
    }
    return false;
}

// FUNCTION: 0x00A1C470
bool OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vf14(const void *, unsigned int)
{
    return false;
}

// From src/ThirdParty_FaceFX/0x00A1C480_FUN_00A1C480.cpp
// FUNCTION: 0x00A1C480
void OC3Ent::Face::FxArchiveStoreMemoryNoCopy::FUN_00A1C480()
{
    this->~FxArchiveStoreMemoryNoCopy();
}

// From src/ThirdParty_FaceFX/0x00A1C490_FUN_00A1C490.cpp
// FUNCTION: 0x00A1C490
OC3Ent::Face::FxArchiveStoreMemoryNoCopy *OC3Ent::Face::FxArchiveStoreMemoryNoCopy::FUN_00A1C490(unsigned size,
                                                                                                 unsigned *data)
{
    OC3Ent::Face::FxArchiveStoreMemoryNoCopy *p =
        (OC3Ent::Face::FxArchiveStoreMemoryNoCopy *)OC3Ent::Face::FxAlloc(0x14);
    if (p)
    {
        new (p) OC3Ent::Face::FxArchiveStoreMemoryNoCopy(size, data);
        return p;
    }
    return 0;
}

// The store's trivial virtuals: the exe folds each with other functions of these bytes (the Stub:: addresses).
bool OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vf08()
{
    return false;
}

bool OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vf0C()
{
    return true;
}

unsigned OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vf18()
{
    return cursor;
}

void OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vf1C(unsigned value)
{
    cursor = value;
}

int OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vf20()
{
    return unk4;
}

unsigned OC3Ent::Face::FxArchiveStoreMemoryNoCopy::GetKind()
{
    return 0x14;
}
