#include <new>
#include "GraphicsStructures/SpeedTreeWorld.h"
#include "CSpeedTreeRT.h"
#include "Math/Vector4f.h"

// Storage stays with the caller if construction throws. VC8 otherwise emits
// an unwind handler for the standard placement delete.
namespace
{
enum InPlace
{
    inPlace
};
} // namespace
__forceinline void *operator new(size_t, void *storage, InPlace) throw()
{
    return storage;
}

float g_debugSpeedTreeWorldTime;

// From
// src/Rendering/0x0052D060_GraphicsStructures_SpeedTreeWorld_GetWindByFraction.cpp
namespace GraphicsStructures
{
// FUNCTION: 0x0052D500 Graphics::IWindWorld::~IWindWorld
// FUNCTION: 0x0052D060
void *SpeedTreeWorld::GetWindByFraction(void *position, float fraction)
{
    if (windWorld != 0)
    {
        unsigned n = windWorld->GetParam();
        if (n > 0)
        {
            double d = fraction - 0.00001f;
            float f = (float)n;
            unsigned t = (unsigned)(f * d);
            return windWorld->GetWindInstance(t);
        }
    }
    return 0;
}

} // namespace GraphicsStructures

// From src/Rendering/0x0052E5A0_GraphicsStructures_SpeedTreeWorld_Update.cpp
namespace GraphicsStructures
{

} // namespace GraphicsStructures

// From
// src/Rendering/0x005324E0_GraphicsStructures_SpeedTreeWorld_UpdateWindProxies.cpp
namespace GraphicsStructures
{

} // namespace GraphicsStructures

// From
// src/Rendering/0x00536570_GraphicsStructures_SpeedTreeWorld_CreateWindProxy.cpp
namespace GraphicsStructures
{

} // namespace GraphicsStructures
