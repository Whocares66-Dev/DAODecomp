#include "../../include/GraphicsStructures/ObjectNodeCrust.h"

namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void* GetBlueprintValue();
};
}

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
GraphicsStructures::ObjectNodeCrust::ObjectNodeCrust(void* owner, void* blueprint)
    : ObjectNode(owner, blueprint)
{
    unk184 = 0;
    unk180 = (int)((ObjectNodeBlueprint*)blueprint)->GetBlueprintValue();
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
void* __cdecl GraphicsStructures::ObjectNodeCrust::CreateObjectNodeCrust(void* memory, void* a, void* b)
{
    return new (memory) GraphicsStructures::ObjectNodeCrust(a, b);
}


