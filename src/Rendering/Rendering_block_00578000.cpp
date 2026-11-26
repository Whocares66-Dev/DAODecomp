#include "Multithreading/ThreadManager.h"
#include "GraphicsStructures/ConstructObjectTask.h"  // verified class header (tools/adopt.py)

extern unsigned int g_graphicsThreadId;

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId();
}

namespace Stub {
int __cdecl ReturnMaxInt();
}

namespace Multithreading {
unsigned int GetCurrentThreadId();

}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    virtual ~GraphicsStructuresManager();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
    virtual void* CreateObjectFromArgs(void* name, void* name2, int a, int b, int c, void* name3, void* variant);
    virtual void* CreateObject(void* objectParams);
    virtual void* CreateObjectDirect(void* name, void* objectName, int a3, int pool, int w1, int w2, int w3, void* replaceNode, void* variant, void* lightmaps);
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* p);
};
}

namespace GraphicsStructures {
class ModelHierarchyReader {
public:
    char pad0[0x24];
    Multithreading::SynchSafePointer GetBlueprint();
};
}

namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f() : x(0.0f), y(0.0f), z(0.0f) {}
};
}

namespace GraphicsStructures {
class SpriteParticle {
public:
    SpriteParticle();
    Math::Vector4f position;
    Math::Vector4f velocity;
    float age;
    float inverseLife;
    float scale;
    float rotationSpeed;
    float flipbookPosition;
    char pad34[0x0C];
    Math::Vector4f axisA;
    Math::Vector4f axisB;
    Math::Vector4f normal;
    float roll;
    bool movementSpreadDisabled;
    bool touchedWorld;
};
}

// From src/Rendering/0x00578340_GraphicsStructures_GraphicsStructuresManager_CreateObject.cpp
// FUNCTION: 0x00578340
void* GraphicsStructures::GraphicsStructuresManager::CreateObject(void* objectParams)
{
    if (Multithreading::GetCurrentThreadId() != g_graphicsThreadId) {
        static Multithreading::Event s_doneEvent(0, 0);
        static ConstructObjectTask s_task;
        s_doneEvent.Reset();
        s_task.Reset(&s_doneEvent, objectParams, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId());
        ((Multithreading::ThreadManager*)Multithreading::ThreadManager::Get())->QueueTask((Multithreading::Task*)&s_task, 0);
        s_doneEvent.Wait(0xffffffff);
        return (void*)s_task.unk18;
    }
    char* o = (char*)objectParams;
    return this->CreateObjectDirect(objectParams, o + 0x1c, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(),
                                    *(int*)(o + 0x38), *(int*)(o + 0x3c), *(int*)(o + 0x40),
                                    o + 0x44, o + 0x60, o + 0x7c);
}

// From src/Rendering/0x0057A510_GraphicsStructures_ModelHierarchyReader_GetBlueprint.cpp
// FUNCTION: 0x0057A510
Multithreading::SynchSafePointer GraphicsStructures::ModelHierarchyReader::GetBlueprint()
{
    volatile int zero = 0;
    return Multithreading::SynchSafePointer((char*)this + 0x24);
}

// From src/Rendering/0x0057BD40_GraphicsStructures_SpriteParticle_SpriteParticle.cpp
// FUNCTION: 0x0057BD40
GraphicsStructures::SpriteParticle::SpriteParticle()
    : age(0.0f), inverseLife(0.0f), scale(0.0f), rotationSpeed(0.0f), flipbookPosition(0.0f), roll(0.0f)
{
    movementSpreadDisabled = false;
    touchedWorld = false;
}
