#include "OC3Ent/Face/FxArchiveStoreMemoryNoCopy.h"

// FUNCTION: 0x00A1C3F0
bool OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vfunction1()
{
    if (buffer != 0 && size > 0)
        return true;
    return false;
}

// FUNCTION: 0x00A1C410
unsigned char OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vfunction2()
{
    return buffer != 0 && size != 0;
}

// FUNCTION: 0x00A1C430
bool OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vfunction5(void *dest, unsigned int count)
{
    if (buffer != 0 && count <= size - cursor)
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

void OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vf1C(int value)
{
    cursor = value;
}

int OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vf20()
{
    return size;
}

unsigned OC3Ent::Face::FxArchiveStoreMemoryNoCopy::GetKind()
{
    return 0x14;
}

// FUNCTION: 0x00A1C480
void OC3Ent::Face::FxArchiveStoreMemoryNoCopy::Destroy()
{
    this->~FxArchiveStoreMemoryNoCopy();
}

// FUNCTION: 0x00A1C490
OC3Ent::Face::FxArchiveStoreMemoryNoCopy *OC3Ent::Face::FxArchiveStoreMemoryNoCopy::Create(const void *memory,
                                                                                           unsigned int size)
{
    return new FxArchiveStoreMemoryNoCopy(memory, size);
}
