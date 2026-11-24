#include "../../include/GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/ObjectNodeCrustBlueprint.h"



class AttachDependency {
public:
    virtual ~AttachDependency() {}
};

namespace GraphicsStructures {
class AttachDependency {
public:
    virtual ~AttachDependency();
};
}

// From src/Rendering/0x0057B820_GraphicsStructures_ObjectNodeCrust_ObjectNodeCrust.cpp
// FUNCTION: 0x0057B820
GraphicsStructures::ObjectNodeCrust::ObjectNodeCrust(Object* owner, ObjectNodeBlueprint* blueprint)
    : ObjectNode(owner, blueprint)
{
    unk184 = 0;
    unk180 = static_cast<ObjectNodeCrustBlueprint*>(blueprint)->GetHookID();
}

// From src/Rendering/0x0057B8B0_GraphicsStructures_ObjectNodeCrust_ObjectNodeCrust.cpp
// FUNCTION: 0x0057B8B0
GraphicsStructures::ObjectNodeCrust::~ObjectNodeCrust()
{
    if (attachDependency)
        delete attachDependency;
}

// From src/Rendering/0x0057B930_GraphicsStructures_ObjectNodeCrust_GetHookID.cpp
// FUNCTION: 0x0057B930
int GraphicsStructures::ObjectNodeCrust::GetHookID()
{
    return unk180;
}

// From src/Rendering/0x0057B940_GraphicsStructures_ObjectNodeCrust_SetAttachDependency.cpp
// FUNCTION: 0x0057B940
void GraphicsStructures::ObjectNodeCrust::SetAttachDependency(void* dependency)
{
    unk184 = dependency;
}

// From src/Rendering/0x0057B950_GraphicsStructures_ObjectNodeCrust_GetAttachDependency.cpp
// FUNCTION: 0x0057B950
int GraphicsStructures::ObjectNodeCrust::GetAttachDependency()
{
    return (int)unk184;
}

// From src/Rendering/0x0057B960_GraphicsStructures_ObjectNodeCrust_ClearAttachDependency.cpp
// FUNCTION: 0x0057B960
void GraphicsStructures::ObjectNodeCrust::ClearAttachDependency()
{
    unk184 = 0;
}

// From src/Rendering/0x0057B970_GraphicsStructures_ObjectNodeCrust_DeleteAttachDependency.cpp
// FUNCTION: 0x0057B970
void GraphicsStructures::ObjectNodeCrust::DeleteAttachDependency()
{
    if (attachDependency) {
        delete attachDependency;
        attachDependency = 0;
    }
}

// From src/Rendering/0x0057B9A0_GraphicsStructures_ObjectNodeCrust_GetMemoryFootprint.cpp
// FUNCTION: 0x0057B9A0
void GraphicsStructures::ObjectNodeCrust::GetMemoryFootprint(int* a, int* b)
{
    int* pa = a;
    int* pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x190;
    ObjectNode::GetMemoryFootprint((int*)&a, (int*)&b);
    *pa += (int)a;
    *pb += (int)b;
}

// From src/Rendering/0x005B3020_GraphicsStructures_ObjectNodeCrust_ObjectNodeCrust.cpp
// FUNCTION: 0x005B3020
void* __cdecl GraphicsStructures::ObjectNodeCrust::Create(void* memory, void* a, void* b)
{
    return new (memory) GraphicsStructures::ObjectNodeCrust((Object*)a, (ObjectNodeBlueprint*)b);
}


