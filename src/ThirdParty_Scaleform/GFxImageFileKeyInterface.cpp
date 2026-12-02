#include "GFxImageFileKeyInterface.h"
#include "gfx/GRefCount.h"

struct HashInput
{
    unsigned *data;
    unsigned size;
};

int __stdcall FUN_0090F0D0(const unsigned *data, unsigned value, unsigned seed);

__forceinline HashInput ReadHashInput(unsigned *p)
{
    HashInput r;
    r.size = *p & 0x7fffffff;
    r.data = p + 3;
    return r;
}

struct Key
{
    char *value;
};

struct GFxImageFileKeyInterfaceType
{
    char *value;
    bool Compare(const Key &other) const;
};

__forceinline int CompareKeys(int a, int *b)
{
    if (*(int *)(a + 0x10) == *(int *)((char *)b + 0x10) && *(int *)(a + 0x14) == *(int *)((char *)b + 0x14) &&
        ((GFxImageFileKeyInterfaceType *)(*(int *)(a + 0x18) + 0x18))
            ->Compare(*(Key *)(*(int *)((char *)b + 0x18) + 0x18)))
        return 1;
    return 0;
}

// The exe shares these two with the other key interfaces' (0x009CED30, 0x0095EB50).
void GFxImageFileKeyInterface::AddRef(GFxResourceKey::KeyHandle hdata)
{
    ((GRefCountBaseImpl *)hdata)->AddRef();
}

void GFxImageFileKeyInterface::Release(GFxResourceKey::KeyHandle hdata)
{
    ((GRefCountBaseImpl *)hdata)->Release();
}

// From src/ThirdParty_Scaleform/0x0097AE40_FUN_0097AE40.cpp
// FUNCTION: 0x0097AE40
size_t GFxImageFileKeyInterface::GetHashCode(GFxResourceKey::KeyHandle hdata) const
{
    int param_1 = (int)hdata;
    unsigned *image = *(unsigned **)(param_1 + 0x18);
    unsigned *key = *(unsigned **)((char *)image + 0x18);
    HashInput input = ReadHashInput(key);
    unsigned hash = FUN_0090F0D0(input.data, input.size, 0x1505);
    unsigned value = *(unsigned *)(param_1 + 0x14) ^ *(unsigned *)(param_1 + 0x10);
    return (value >> 7) ^ *(unsigned *)((char *)image + 0x10) ^ value ^ hash;
}

// From src/ThirdParty_Scaleform/0x0097AE80_FUN_0097AE80.cpp
// FUNCTION: 0x0097AE80
bool GFxImageFileKeyInterface::KeyEquals(GFxResourceKey::KeyHandle hdata, const GFxResourceKey &other)
{
    int param_1 = (int)hdata;
    if (this != other.GetKeyInterface())
        return false;
    int result = CompareKeys(param_1, (int *)other.GetKeyData());
    return *(bool *)&result;
}

// From src/ThirdParty_Scaleform/0x0097AED0_FUN_0097AED0.cpp
// FUNCTION: 0x0097AED0
const char *GFxImageFileKeyInterface::GetFileURL(GFxResourceKey::KeyHandle p) const
{
    return (const char *)(*reinterpret_cast<int *>(*reinterpret_cast<int *>(static_cast<char *>(p) + 0x18) + 0x18) +
                          0x0C);
}

GFxImageFileKeyInterface g_GFxImageFileKeyInterface;

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
GFxResourceKey::KeyType GFxImageFileKeyInterface::GetKeyType(void *) const
{
    return (GFxResourceKey::KeyType)2;
}
