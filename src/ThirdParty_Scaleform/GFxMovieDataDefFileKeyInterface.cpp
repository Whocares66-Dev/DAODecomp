#include "GFxMovieDataDefFileKeyInterface.h"

struct GFxMovieDataDefFileKeyInterfaceHolder
{
    char pad0[0x10];
    int unk10;
};

unsigned __stdcall FUN_0090F0D0(const char *a, unsigned b, unsigned c);

// From src/ThirdParty_Scaleform/0x00917A10_FUN_00917A10.cpp

// FUNCTION: 0x00917A10
const char *GFxMovieDataDefFileKeyInterface::GetFileURL(GFxResourceKey::KeyHandle hdata) const
{
    return (const char *)(((GFxMovieDataDefFileKeyInterfaceHolder *)hdata)->unk10 + 0xc);
}

// From src/ThirdParty_Scaleform/0x00917A80_FUN_00917A80.cpp
// FUNCTION: 0x00917A80
size_t GFxMovieDataDefFileKeyInterface::GetHashCode(GFxResourceKey::KeyHandle hdata) const
{
    KeyData *key = (KeyData *)hdata;
    unsigned result = FUN_0090F0D0(key->bits->Data(), key->bits->Size(), 0x1505);
    unsigned value = key->x24 ^ key->x20 ^ key->x14;
    return (value >> 7) ^ key->x18 ^ value ^ result;
}

// From src/ThirdParty_Scaleform/0x00917AC0_FUN_00917AC0.cpp
// FUNCTION: 0x00917AC0
bool GFxMovieDataDefFileKeyInterface::KeyEquals(GFxResourceKey::KeyHandle hdata, const GFxResourceKey &other)
{
    if (this != other.GetKeyInterface())
        return false;
    return ((GFxMovieDataDefFileKeyInterface *)hdata)->FUN_00917A20((int)other.GetKeyData());
}

GFxMovieDataDefFileKeyInterface g_GFxMovieDataDefFileKeyInterface;

// From src/ThirdParty_Scaleform/0x0097AD60_FUN_0097AD60.cpp
// FUNCTION: 0x0097AD60
GFxResourceKey::KeyType GFxMovieDataDefFileKeyInterface::GetKeyType(GFxResourceKey::KeyHandle) const
{
    return GFxResourceKey::Key_File;
}
