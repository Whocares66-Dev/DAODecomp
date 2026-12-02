#include "GraphicsStructures/ObjectNodeLight.h"
#include "CRoom.h"

// The exe calls the 4-byte element's At out of line here (0x005B74E0).
template <> void *ECBase::ECDynArray<int>::At(unsigned int n);

// From
// src/Rendering/0x0053CAF0_GraphicsStructures_ObjectNodeLight_ObjectNodeLight.cpp
// FUNCTION: 0x0053CAF0
GraphicsStructures::ObjectNodeLight::ObjectNodeLight(Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNode(owner, blueprint)
{
    score = 0.0f;
    room = 0;
    affectDomain = 0;
    priority = false;
    canBeOccluded = false;
    version = 0;
    mmhId = -1;
}

// From
// src/Rendering/0x0053CC30_GraphicsStructures_ObjectNodeLight_MarkPriority.cpp
// FUNCTION: 0x0053CC30
void GraphicsStructures::ObjectNodeLight::MarkPriority()
{
    priority = true;
}

// From
// src/Rendering/0x0053CC50_GraphicsStructures_ObjectNodeLight_ObjectNodeLight.cpp
namespace GraphicsStructures
{
} // namespace GraphicsStructures

template <class T> __forceinline T *RangeEnd(ECBase::ECDynArray<T> &v)
{
    return v.size() != 0 ? &*(v.end() - 1) + 1 : 0;
}

// From
// src/Rendering/0x0053D210_GraphicsStructures_ObjectNodeLight_PassesRoomTest.cpp
namespace GraphicsStructures
{
} // namespace GraphicsStructures
