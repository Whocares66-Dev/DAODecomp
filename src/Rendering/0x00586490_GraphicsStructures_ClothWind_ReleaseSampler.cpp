// Candidate for 0x00586490 GraphicsStructures::ClothWind::ReleaseSampler.

#include "Graphics.h"  // verified class header (tools/adopt.py)
class WindSamplerOwner {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void ReleaseSampler(void* sampler);
};

class GraphicsDevice {
public:
    char pad0[0x80];
    WindSamplerOwner* samplerOwner;
};

extern Graphics* g_graphics;

namespace GraphicsStructures {
class ClothWind {
public:
    char pad0[0xC0];
    void* worldWindSampler;
    void ReleaseSampler();
};
}

// FUNCTION: 0x00586490
void GraphicsStructures::ClothWind::ReleaseSampler()
{
    if (worldWindSampler != 0) {
        GraphicsDevice* dev = reinterpret_cast<GraphicsDevice* (__thiscall*)(Graphics*)>((*reinterpret_cast<void***>(g_graphics))[9])(g_graphics);
        if (dev != 0) {
            WindSamplerOwner* owner = dev->samplerOwner;
            if (owner != 0) {
                owner->ReleaseSampler(worldWindSampler);
            }
        }
        worldWindSampler = 0;
    }
}
