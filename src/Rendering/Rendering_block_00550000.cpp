#include "GraphicsStructures/ParticleVertexPool.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {

}

extern GraphicsStructures::ParticleVertexPool* g_particleStandardVertexPool;
extern GraphicsStructures::ParticleVertexPool* g_particleTangentVertexPool;

namespace GraphicsStructures {
void ResetParticleVertexPools();
}

namespace GraphicsStructures {
struct SpriteParticle {
    char pad[0x80];
};

template <class T>
class Array {
public:
    Array(int growBy);
    ~Array();
    void* operator[](unsigned int index);
private:
    int unk0, unk4, unk8;
};

template <>
class Array<SpriteParticle> {
public:
    Array(int growBy);
    ~Array();
    void* operator[](unsigned int index);
private:
    int unk0, unk4, unk8;
};
}

namespace GraphicsStructures {

class PhysicsFlags {
public:
    char pad0[0x130];
    unsigned char flags130;
};

class ObjectNodeEmitterSprite {
public:
    virtual ~ObjectNodeEmitterSprite();
    void UnregisterPhysics(void* physicsWorld);
private:
    char pad0[0x30c];
    PhysicsFlags* unk310;
};

}

// From src/Rendering/0x00550010_GraphicsStructures_ResetParticleVertexPools.cpp
// FUNCTION: 0x00550010
void GraphicsStructures::ResetParticleVertexPools()
{
    g_particleStandardVertexPool->Reset();
    g_particleTangentVertexPool->Reset();
}

// From src/Rendering/0x005502B0_GraphicsStructures_Array_operator.cpp
// FUNCTION: 0x005502B0
void* GraphicsStructures::Array<GraphicsStructures::SpriteParticle>::operator[](unsigned int index)
{
    return (void*)(index * 0x80 + unk0);
}

// From src/Rendering/0x00550310_GraphicsStructures_ObjectNodeEmitterSprite_UnregisterPhysics.cpp
// FUNCTION: 0x00550310
void GraphicsStructures::ObjectNodeEmitterSprite::UnregisterPhysics(void* physicsWorld)
{
    if (unk310->flags130 & 1) {
        void** pw = *(void***)physicsWorld;
        ((void (__thiscall*)(void*, void*))pw[19])(physicsWorld, (char*)this + 0x314);
        unsigned int count = 0;
        unsigned int n = ((unsigned int (__thiscall*)(void*))(*(void***)this)[39])(this);
        if (n > 0) {
            do {
                ++count;
                n = ((unsigned int (__thiscall*)(void*))(*(void***)this)[39])(this);
            } while (count < n);
        }
    }
}
