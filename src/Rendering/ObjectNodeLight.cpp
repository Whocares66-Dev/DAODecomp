#include "GraphicsStructures/ObjectNodeLight.h"
#include "CRoom.h"

// The exe calls the 4-byte element's At out of line here (0x005B74E0).
template <> void *ECBase::ECDynArray<int>::At(unsigned int n);

// From
// src/Rendering/0x0053C860_GraphicsStructures_ObjectNodeLight_GetExportValue.cpp
// FUNCTION: 0x0053C860
void *GraphicsStructures::ObjectNodeLight::GetExportValue(int id, unsigned char *type)
{
    return GraphicsStructures::ObjectNode::GetExportValue(id, type);
}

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
// FUNCTION: 0x0053CC50
ObjectNodeLight::~ObjectNodeLight()
{
}
} // namespace GraphicsStructures

// From src/Rendering/0x0053CD90_GraphicsStructures_ObjectNodeLight_Color.cpp
// FUNCTION: 0x0053CD90
void GraphicsStructures::ObjectNodeLight::Color(float *out)
{
    if (useVariationTint == 0)
    {
        const float *color = reinterpret_cast<const float *>(this + 1);
        *(int *)&out[0] = *(const int *)&color[0];
        *(int *)&out[1] = *(const int *)&color[1];
        *(int *)&out[2] = *(const int *)&color[2];
        *(int *)&out[3] = *(const int *)&color[3];
        return;
    }
    float *t = &owner->variationTint.x;
    const float *color = reinterpret_cast<const float *>(this + 1);
    out[0] = color[0] * t[0];
    out[1] = color[1] * t[1];
    out[2] = color[2] * t[2];
    out[3] = color[3] * t[3];
}

template <class T> __forceinline T *RangeEnd(ECBase::ECDynArray<T> &v)
{
    return v.size() != 0 ? &*(v.end() - 1) + 1 : 0;
}
// From src/Rendering/0x0053D150_GraphicsStructures_ObjectNodeLight_SetRoom.cpp
// FUNCTION: 0x0053D150
void GraphicsStructures::ObjectNodeLight::SetRoom(void *roomArg)
{
    CRoom *r = (CRoom *)roomArg;
    int id = -1;
    if (r)
        id = r->roomId;
    roomId = id;
    room = r;
    ECBase::ECDynArray<ObjectNode *> &nodes = children;
    for (ObjectNode **it = nodes.Begin(); it != RangeEnd(nodes); ++it)
        (*it)->SetRoom(r);
}

// From
// src/Rendering/0x0053D210_GraphicsStructures_ObjectNodeLight_PassesRoomTest.cpp
namespace GraphicsStructures
{
// FUNCTION: 0x0053D210
bool ObjectNodeLight::PassesRoomTest(int roomId)
{
    CRoom *currentRoom;
    if (roomId != -1)
    {
        currentRoom = room;
        if (currentRoom != 0)
        {
            if (roomId == this->roomId)
                return true;
            ECBase::ECDynArray<int> &list = currentRoom->lightVisList;
            unsigned int count = list.Count();
            if (count == 0)
                return false;
            if (count == 1)
            {
                if (*(int *)list.At(0) == -1)
                    return true;
            }
            return list.VectorContains(roomId) ? true : false;
        }
    }
    return true;
}
} // namespace GraphicsStructures
