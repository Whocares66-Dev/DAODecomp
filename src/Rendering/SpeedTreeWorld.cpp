#include "../../include/GraphicsStructures/SpeedTreeWorld.h"

namespace Core { class Vector { public: template<class T> void VectorRemoveValue(T const&); }; }
namespace ECBase {
template<class T> class ECDynArray {
public:
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
 T& operator[](unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first + n); }
 T* At(unsigned int index) { if (index < size()) return &(*this)[index]; return &s_default; }
 void DeleteAll(bool);
 T* first; T* last; static T s_default;
};
}

extern float g_debugSpeedTreeWorldTime;

struct Vec3 {
    float x, y, z;
};

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class CSpeedTreeRT {
public:
    static void GetCamera(Vec3* pos, Vec3* dir);
};

void* operator_new(unsigned int size);

inline void* operator new(unsigned int, void* p) { return p; }

// From src/Rendering/0x0052D060_GraphicsStructures_SpeedTreeWorld_GetWindByFraction.cpp
namespace GraphicsStructures {
// FUNCTION: 0x0052D060
void* SpeedTreeWorld::GetWindByFraction(void* position, float fraction)
{
    if (windWorld != 0) {
        unsigned n = windWorld->vf04();
        if (n > 0) {
            double d = fraction - 0.00001f;
            float f = (float)n;
            unsigned t = (unsigned)(f * d);
            return windWorld->vf08(t);
        }
    }
    return 0;
}

}

// From src/Rendering/0x0052E5A0_GraphicsStructures_SpeedTreeWorld_Update.cpp
namespace GraphicsStructures {
// FUNCTION: 0x0052E5A0
void SpeedTreeWorld::Update()
{
    float now = g_debugSpeedTreeWorldTime;
    volatile float diff = now - unk8;
    if (diff > 0.001f && windWorld != 0) {
        Vec3 pos;
        Vec3 dir;
        CSpeedTreeRT::GetCamera(&pos, &dir);
        Vec4 v;
        v.x = pos.x;
        v.y = pos.y;
        v.z = pos.z;
        windWorld->vf0C(now, &v, 1, 1);
        unk8 = now;
    }
}

}

// From src/Rendering/0x005324E0_GraphicsStructures_SpeedTreeWorld_UpdateWindProxies.cpp
namespace GraphicsStructures {
// FUNCTION: 0x005324E0
void SpeedTreeWorld::UpdateWindProxies()
{
    unsigned int count = windProxies.size();
    for (unsigned int i = 0; i < count; ++i) {
        (*((ECBase::ECDynArray<WindProxy*>*)&windProxies.first)->At(i))->UpdateWind();
    }
}

}

// From src/Rendering/0x005329C0_GraphicsStructures_SpeedTreeWorld_SetWind.cpp
// FUNCTION: 0x005329C0
void GraphicsStructures::SpeedTreeWorld::SetWind(void* wind)
{
    unk4 = wind;
    UpdateWindProxies();
}

// From src/Rendering/0x005331C0_GraphicsStructures_SpeedTreeWorld_DestroyWindProxy.cpp
// FUNCTION: 0x005331C0
void GraphicsStructures::SpeedTreeWorld::DestroyWindProxy(WindProxy* proxy)
{
    WindProxy* p = proxy;
    ((Core::Vector*)&windProxies)->VectorRemoveValue<void*>(proxy);
    if (p != 0) {
        delete p;
    }
}

// From src/Rendering/0x005364A0_GraphicsStructures_SpeedTreeWorld_SpeedTreeWorld.cpp
// FUNCTION: 0x005364A0
GraphicsStructures::SpeedTreeWorld::SpeedTreeWorld()
    : unk4(0), unk8(0.0f), windProxies(0)
{
}

// From src/Rendering/0x00536500_GraphicsStructures_SpeedTreeWorld_SpeedTreeWorld.cpp
// FUNCTION: 0x00536500
GraphicsStructures::SpeedTreeWorld::~SpeedTreeWorld()
{
    ((ECBase::ECDynArray<void*>*)&windProxies)->DeleteAll(true);
}

// From src/Rendering/0x00536570_GraphicsStructures_SpeedTreeWorld_CreateWindProxy.cpp
namespace GraphicsStructures {
// FUNCTION: 0x00536570
void* SpeedTreeWorld::CreateWindProxy(void* position)
{
    void* mem = operator_new(0x30);
    WindProxy* proxy = mem ? new (mem) WindProxy(this, position) : 0;
    position = proxy;
    proxy->UpdateWind();
    windProxies.push_back((unsigned int&)position);
    return proxy;
}

}

