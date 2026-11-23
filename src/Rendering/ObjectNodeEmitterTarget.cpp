#include "../../include/GraphicsStructures/ObjectNodeEmitterTarget.h"
#include "GraphicsStructures/Dependency.h"  // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();


struct Guard {
    ~Guard() {}
};

// From src/Rendering/0x00568F20_GraphicsStructures_ObjectNodeEmitterTarget_SetFollowObject.cpp
// FUNCTION: 0x00568F20
void GraphicsStructures::ObjectNodeEmitterTarget::SetFollowObject(Dependency* target)
{
    followDependency = target;
}

// From src/Rendering/0x00568F30_GraphicsStructures_ObjectNodeEmitterTarget_ClearAttachDependency.cpp
// FUNCTION: 0x00568F30
void GraphicsStructures::ObjectNodeEmitterTarget::ClearAttachDependency()
{
    followDependency = 0;
}

// From src/Rendering/0x00568F40_GraphicsStructures_ObjectNodeEmitterTarget_DeleteAttachDependency.cpp
// FUNCTION: 0x00568F40
void GraphicsStructures::ObjectNodeEmitterTarget::DeleteAttachDependency()
{
    if (followDependency) {
        delete followDependency;
        followDependency = 0;
    }
}

// From src/Rendering/0x00568F70_GraphicsStructures_ObjectNodeEmitterTarget_UpdateWorldTransform.cpp
// FUNCTION: 0x00568F70
void GraphicsStructures::ObjectNodeEmitterTarget::UpdateWorldTransform(void* a, void* b, void* c)
{
    Math::Matrix4x4f inv;
    Math::Matrix4x4f prod;
    if (followDependency != 0) {
        // Both attach dependency implementations take only this at slot 4.
        typedef bool (__thiscall *UpdateDependency)(Dependency*);
        reinterpret_cast<UpdateDependency>((*reinterpret_cast<void***>(followDependency))[4])(followDependency);
        typedef float (__thiscall *Vf)(void*);
        Math::Vector3f sc;
        float s = ((Vf)(*(void***)owner)[56])(owner);
        sc.x = s;
        sc.y = s;
        sc.z = s;
        UpdateChildren(children.size(), &sc, &inv, &prod);
    } else {
        ObjectNode::UpdateWorldTransform(a, b, c);
    }
}

// From src/Rendering/0x005B0AE0_GraphicsStructures_ObjectNodeEmitterTarget_ObjectNodeEmitterTarget.cpp
// FUNCTION: 0x005B0AE0
void* __cdecl GraphicsStructures::ObjectNodeEmitterTarget::CreateObjectNodeEmitterTarget(void* mem, void* owner, void* blueprint)
{
    return new (mem) GraphicsStructures::ObjectNodeEmitterTarget(owner, blueprint);
}
