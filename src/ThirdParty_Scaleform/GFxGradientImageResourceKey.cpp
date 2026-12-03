#include "GFxGradientImageResourceKey.h"
#include "gfx/GRefCount.h"
#include "gfx/GFxStyles.h"

// From src/ThirdParty_Scaleform/0x009CED40_FUN_009CED40.cpp
// FUNCTION: 0x009CED40
GFxResourceKey::KeyType GFxGradientImageResourceKey::GetKeyType(GFxResourceKey::KeyHandle) const
{
    return GFxResourceKey::Key_Gradient;
}

// The exe shares these two with the other key interfaces' (0x009CED30, 0x0095EB50).
void GFxGradientImageResourceKey::AddRef(GFxResourceKey::KeyHandle hdata)
{
    ((GRefCountBaseImpl *)hdata)->AddRef();
}

void GFxGradientImageResourceKey::Release(GFxResourceKey::KeyHandle hdata)
{
    ((GRefCountBaseImpl *)hdata)->Release();
}

// From src/ThirdParty_Scaleform/0x009CED50_FUN_009CED50.cpp
// FUNCTION: 0x009CED50
size_t GFxGradientImageResourceKey::GetHashCode(GFxResourceKey::KeyHandle hdata) const
{
    return ((GFxGradientData *)hdata)->GetHashCode();
}

// From src/ThirdParty_Scaleform/0x009CED60_FUN_009CED60.cpp
// FUNCTION: 0x009CED60
bool GFxGradientImageResourceKey::KeyEquals(GFxResourceKey::KeyHandle hdata, const GFxResourceKey &other)
{
    if (this != other.GetKeyInterface())
        return false;
    return *((GFxGradientData *)hdata) == *((GFxGradientData *)other.GetKeyData());
}

// The gradient key interface object (0x00C1B7B0). Its class has the implicit
// destructor, so the compiler makes its deleting destructor (with the vftable)
// and the atexit destructor of this object.
// FUNCTION: 0x0097AE20 GFxGradientImageResourceKey::`scalar deleting destructor'
// FUNCTION: 0x00AD9220 `dynamic atexit destructor for 'g_GFxGradientImageResourceKey''
GFxGradientImageResourceKey g_GFxGradientImageResourceKey;
