#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include <string.h>
#include "Physics/PhysicsActor.h"

template<> void std::vector<NxShape*>::push_back(NxShape* const& value);  // out of line
template<> void std::vector<NxShape*>::resize(size_type count);  // out of line, 0x0081EEA0

namespace Physics {
NxShapeDesc* __fastcall MakeTriggerBoxShapeDesc(NxShape* const& shape, float margin);  // 0x0081C9B0
float __cdecl GetShapeVolume(NxShape* shape);
unsigned char __cdecl GetShapeAllowEmitterSpawn(NxShape* shape);
void* __cdecl GetShapeOwner(NxShape* shape);
void __cdecl SetShapeVolume(NxShape* shape, float volume);
void __cdecl SetShapeAllowEmitterSpawn(NxShape* shape, unsigned char allow);
void __cdecl SetShapeOwner(NxShape* shape, void* owner);
}

// FUNCTION: 0x00820120
void Physics::PhysicsActor::CreateTriggerShapes(float margin) {
    ECBase::ECDynArray<NxShape*>* sh = &triggerShapes;
    unsigned count = sh->InlineSize();
    for (unsigned i = 0; i < count; ++i) {
        NxShape** slot = &(*sh)[i];
        (*slot)->getActor().releaseShape(**slot);
    }
    sh->resize(0);
    unsigned count2 = shapes.size();
    unsigned i = 0; if (count2 > 0) do {
        NxShape** slot = &shapes[i];
        NxShapeDesc* desc = MakeTriggerBoxShapeDesc(*slot, margin);
        if (desc) {
            char* name = (char*)::operator new(8);
            desc->name = name;
            if (name)
                memcpy(name, "Trigger", 8);
            desc->group = 3;
            desc->mass = -1.0f;
            desc->groupsMask = (*slot)->getGroupsMask();
            desc->shapeFlags |= 7;
            NxShape* shape = (*slot)->getActor().createShape(*desc);
            NxShape* storedShape = shape;
            SetShapeVolume(shape, GetShapeVolume(*slot));
            SetShapeOwner(shape, GetShapeOwner(*slot));
            SetShapeAllowEmitterSpawn(shape, GetShapeAllowEmitterSpawn(*slot));
            triggerShapes.push_back(storedShape);
            delete desc;
        }
        ++i;
    } while (i < count2);
}