#include <new>
#include "GraphicsStructures/SpeedTreeWorld.h"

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

extern template GraphicsStructures::SpeedTreeWorld::WindProxy
    *ECBase::ECDynArray<GraphicsStructures::SpeedTreeWorld::WindProxy *>::s_default;

// out of line, as the exe calls it (the 4-byte element fold, 0x004E6930 for
// <unsigned int>)
namespace std
{
template <>
void vector<GraphicsStructures::SpeedTreeWorld::WindProxy *>::push_back(
    GraphicsStructures::SpeedTreeWorld::WindProxy *const &value);
}

// ~IWindWorld is an inline empty body in the original (SpeedTreeWorld's
// destructor stores its vftable and ends).
__forceinline Graphics::IWindWorld::~IWindWorld()
{
}

namespace Core
{
class Vector
{
  public:
    template <class T> void VectorRemoveValue(T const &);
};
} // namespace Core

extern float g_debugSpeedTreeWorldTime;

struct Vec3
{
    float x, y, z;
};

__declspec(align(16)) struct Vec4
{
    float x, y, z, w;
};

class CSpeedTreeRT
{
  public:
    static void GetCamera(Vec3 *pos, Vec3 *dir);
};

// From
// src/Rendering/0x0052D060_GraphicsStructures_SpeedTreeWorld_GetWindByFraction.cpp
namespace GraphicsStructures
{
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
// FUNCTION: 0x0052E5A0
void SpeedTreeWorld::Update()
{
    float now = g_debugSpeedTreeWorldTime;
    volatile float diff = now - unk8;
    if (diff > 0.001f && windWorld != 0)
    {
        Vec3 pos;
        Vec3 dir;
        CSpeedTreeRT::GetCamera(&pos, &dir);
        Vec4 v;
        v.x = pos.x;
        v.y = pos.y;
        v.z = pos.z;
        windWorld->Advance(now, &v, true, true);
        unk8 = now;
    }
}

} // namespace GraphicsStructures

// From
// src/Rendering/0x005324E0_GraphicsStructures_SpeedTreeWorld_UpdateWindProxies.cpp
namespace GraphicsStructures
{
// FUNCTION: 0x005324E0
void SpeedTreeWorld::UpdateWindProxies()
{
    unsigned int count = windProxies.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        windProxies[i]->UpdateWind();
    }
}

} // namespace GraphicsStructures

// From src/Rendering/0x005329C0_GraphicsStructures_SpeedTreeWorld_SetWind.cpp
// FUNCTION: 0x005329C0
void GraphicsStructures::SpeedTreeWorld::SetWind(void *wind)
{
    unk4 = wind;
    UpdateWindProxies();
}

// From
// src/Rendering/0x005331C0_GraphicsStructures_SpeedTreeWorld_DestroyWindProxy.cpp
// FUNCTION: 0x005331C0
void GraphicsStructures::SpeedTreeWorld::DestroyWindProxy(WindProxy *proxy)
{
    WindProxy *p = proxy;
    ((Core::Vector *)&windProxies)->VectorRemoveValue<void *>(proxy);
    if (p != 0)
    {
        delete p;
    }
}

// From
// src/Rendering/0x005364A0_GraphicsStructures_SpeedTreeWorld_SpeedTreeWorld.cpp
// FUNCTION: 0x005364A0
GraphicsStructures::SpeedTreeWorld::SpeedTreeWorld() : unk4(0), unk8(0.0f), windProxies(0)
{
}

// From
// src/Rendering/0x00536500_GraphicsStructures_SpeedTreeWorld_SpeedTreeWorld.cpp
// FUNCTION: 0x00536500
GraphicsStructures::SpeedTreeWorld::~SpeedTreeWorld()
{
    windProxies.DeleteAll(true);
}

// From
// src/Rendering/0x00536570_GraphicsStructures_SpeedTreeWorld_CreateWindProxy.cpp
namespace GraphicsStructures
{
// FUNCTION: 0x00536570
void *SpeedTreeWorld::CreateWindProxy(void *position)
{
    void *mem = ::operator new(0x30);
    WindProxy *proxy = mem ? ::new (mem, inPlace) WindProxy(this, position) : 0;
    position = proxy;
    proxy->UpdateWind();
    windProxies.push_back((WindProxy *&)position);
    return proxy;
}

} // namespace GraphicsStructures
